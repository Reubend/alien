# [Alien pure view (python) | 51 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)

# Emits a string-or-slice decode form assigning byte pointer `bvar` and length `lvar` from word `wvar`/`tvar`.
# local
def xa_air_rt_w1d_str_or_slice(wvar, tvar, bvar, lvar, spvar, bsvar, err):
    return xa_air_rt_pal_ffi_sub(
        [
            sym("if"),
            [sym("=="), sym("__t__"), 2],
            [
                sym("progn"),
                [
                    sym("set!"),
                    sym("__l__"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("__w__"), 2]], 8]
                ],
                [sym("set!"), sym("__b__"), [sym("+"), [sym("-"), sym("__w__"), 2], 16]]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), sym("__t__"), 5],
                    [
                        sym("=="),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("__w__"), 5]], 0], 248],
                        200
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("__sp__"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("__w__"), 5]]],
                        [sym("__bs__"), sym("val"), [sym("load"), sym("val"), sym("__sp__"), 8]]
                    ],
                    [sym("set!"), sym("__l__"), [sym("load"), sym("i64"), sym("__sp__"), 24]],
                    [
                        sym("set!"),
                        sym("__b__"),
                        [
                            sym("+"),
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("__bs__")], 2], 16],
                            [sym("load"), sym("i64"), sym("__sp__"), 16]
                        ]
                    ]
                ],
                sym("__err__")
            ]
        ],
        [
            cons(sym("__w__"), wvar),
            cons(sym("__t__"), tvar),
            cons(sym("__b__"), bvar),
            cons(sym("__l__"), lvar),
            cons(sym("__sp__"), spvar),
            cons(sym("__bs__"), bsvar),
            cons(sym("__err__"), err)
        ]
    )

# Part 1 of the Group C slice/string routine bundle (`rt_slice_chk` .. `rt_b_slice_ref`).
# local
def xa_air_rt_w1d_slice_part_01():
    return [
        [
            sym("routine"),
            "rt_slice_chk",
            [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
                    [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("!="), [sym("and"), sym("wj"), 7], 0]],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                        [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3]],
                        [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                        [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7]],
                        [sym("slen"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ts"), 2],
                        [
                            sym("set!"),
                            sym("slen"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("ts"), 5],
                                [
                                    sym("=="),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 0], 248],
                                    200
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("slen"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 24]
                            ],
                            [sym("tailcall"), "rt_w1d_err_not_str_val"]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("si"), 0],
                            [sym(">"), sym("si"), sym("sj")],
                            [sym(">"), sym("sj"), sym("slen")]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [sym("ret"), [None]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_slice_alloc_slow",
            [[sym("bstr"), sym("val")], [sym("off"), sym("i64")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 32]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, 8392],
                [sym("store"), sym("val"), sym("pp"), 8, sym("bstr")],
                [sym("store"), sym("i64"), sym("pp"), 16, sym("off")],
                [sym("store"), sym("i64"), sym("pp"), 24, sym("slen")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_slice",
            [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("w1"), sym("i64"), [sym("val->i64"), sym("start")]],
                    [sym("w2"), sym("i64"), [sym("val->i64"), sym("end")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("w1"), 7], 0], [sym("!="), [sym("and"), sym("w2"), 7], 0]],
                    [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                        [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7]],
                        [sym("bstr"), sym("val"), sym("s")],
                        [sym("off0"), sym("i64"), 0],
                        [sym("len0"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ts"), 2],
                        [
                            sym("set!"),
                            sym("len0"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("ts"), 5],
                                [
                                    sym("=="),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 0], 248],
                                    200
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]]]],
                                [sym("set!"), sym("bstr"), [sym("load"), sym("val"), sym("sp"), 8]],
                                [sym("set!"), sym("off0"), [sym("load"), sym("i64"), sym("sp"), 16]],
                                [sym("set!"), sym("len0"), [sym("load"), sym("i64"), sym("sp"), 24]]
                            ],
                            [sym("tailcall"), "rt_w1d_err_not_str_val"]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("si"), sym("i64"), [sym("sar"), sym("w1"), 3]],
                            [sym("ei"), sym("i64"), [sym("sar"), sym("w2"), 3]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("si"), 0],
                                [sym(">"), sym("si"), sym("ei")],
                                [sym(">"), sym("ei"), sym("len0")]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("cur"), sym("i64"), [sym("hp-get")]],
                                [sym("lim"), sym("i64"), [sym("hl-get")]],
                                [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 32]]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("u>="), sym("nxt"), sym("cur")], [sym("u<="), sym("nxt"), sym("lim")]],
                                [
                                    sym("progn"),
                                    [sym("hp-set"), sym("nxt")],
                                    [
                                        sym("let"),
                                        [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                                        [sym("store"), sym("i64"), sym("pp"), 0, 8392],
                                        [sym("store"), sym("val"), sym("pp"), 8, sym("bstr")],
                                        [sym("store"), sym("i64"), sym("pp"), 16, [sym("+"), sym("off0"), sym("si")]],
                                        [sym("store"), sym("i64"), sym("pp"), 24, [sym("-"), sym("ei"), sym("si")]],
                                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
                                    ]
                                ]
                            ],
                            [
                                sym("tailcall"),
                                "rt_w1d_slice_alloc_slow",
                                sym("bstr"),
                                [sym("+"), sym("off0"), sym("si")],
                                [sym("-"), sym("ei"), sym("si")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_slicep",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 5], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0]]],
                    [sym("ret"), [sym("if"), [sym("=="), [sym("and"), sym("hdr"), 248], 200], [sym("true")], [None]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_slice_len",
            [[sym("sl"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("sl")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_not_slice_val"]
                ],
                [
                    sym("let"),
                    [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("sp"), 0], 248], 200],
                        [sym("tailcall"), "rt_w1d_err_not_slice_val"]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), sym("sp"), 24], 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_slice_ref",
            [[sym("sl"), sym("val")], [sym("idx"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("sl")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_not_slice_val"]
                ],
                [
                    sym("let"),
                    [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("sp"), 0], 248], 200],
                        [sym("tailcall"), "rt_w1d_err_not_slice_val"]
                    ],
                    [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("tailcall"), "rt_prim_oob_val"]],
                    [
                        sym("let*"),
                        [
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24]],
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
                            sym("let*"),
                            [
                                [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8]],
                                [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]],
                                [
                                    sym("b"),
                                    sym("i8"),
                                    [
                                        sym("load"),
                                        sym("i8"),
                                        [sym("i64->ptr"), [sym("val->i64"), sym("bstr")]],
                                        [sym("+"), [sym("+"), 14, sym("off")], sym("i")]
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("zext"), sym("i64"), sym("b")], 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 2 of the Group C slice/string routine bundle (`rt_b_slice_eq` .. `rt_b_slice_to_symbol`).
# local
def xa_air_rt_w1d_slice_part_02():
    return xa_air_rt_pal_ffi_sub(
        [
            [
                sym("routine"),
                "rt_b_slice_eq",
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
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("wa"), 7], 2],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("wb"), 7], 2],
                                [
                                    sym("tailcall"),
                                    "rt_w1d_eq_bytes_val",
                                    [sym("+"), sym("wa"), 14],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8],
                                    [sym("+"), sym("wb"), 14],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2]], 8]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), [sym("and"), sym("wb"), 7], 5],
                                    [
                                        sym("!="),
                                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5]], 0], 248],
                                        200
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
                            ],
                            [
                                sym("let"),
                                [[sym("spb"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5]]]],
                                [
                                    sym("tailcall"),
                                    "rt_w1d_eq_bytes_val",
                                    [sym("+"), sym("wa"), 14],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8],
                                    [
                                        sym("+"),
                                        [sym("+"), [sym("val->i64"), [sym("load"), sym("val"), sym("spb"), 8]], 14],
                                        [sym("load"), sym("i64"), sym("spb"), 16]
                                    ],
                                    [sym("load"), sym("i64"), sym("spb"), 24]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wa"), 7], 5],
                            [
                                sym("!="),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5]], 0], 248],
                                200
                            ]
                        ],
                        [sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("spa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5]]],
                            [
                                sym("pa"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("val->i64"), [sym("load"), sym("val"), sym("spa"), 8]], 14],
                                    [sym("load"), sym("i64"), sym("spa"), 16]
                                ]
                            ],
                            [sym("la"), sym("i64"), [sym("load"), sym("i64"), sym("spa"), 24]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("wb"), 7], 2],
                            [
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_val",
                                sym("pa"),
                                sym("la"),
                                [sym("+"), sym("wb"), 14],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2]], 8]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("and"), sym("wb"), 7], 5],
                                [
                                    sym("!="),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5]], 0], 248],
                                    200
                                ]
                            ],
                            [sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
                        ],
                        [
                            sym("let"),
                            [[sym("spb"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5]]]],
                            [
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_val",
                                sym("pa"),
                                sym("la"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("val->i64"), [sym("load"), sym("val"), sym("spb"), 8]], 14],
                                    [sym("load"), sym("i64"), sym("spb"), 16]
                                ],
                                [sym("load"), sym("i64"), sym("spb"), 24]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_w1d_slice_eq_full",
                [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let*"),
                    [
                        [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                        [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
                        [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7]],
                        [sym("tb"), sym("i64"), [sym("and"), sym("wb"), 7]],
                        [sym("ba"), sym("i64"), 0],
                        [sym("la"), sym("i64"), 0],
                        [sym("bb"), sym("i64"), 0],
                        [sym("lb"), sym("i64"), 0]
                    ],
                    sym("__dec_a__"),
                    sym("__dec_b__"),
                    [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), [None]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("la"), 6]]]
                    ],
                    [sym("if"), [sym("=="), sym("ba"), sym("bb")], [sym("ret"), [sym("true")]]],
                    [
                        sym("ret"),
                        [
                            sym("if"),
                            [sym("!="), [sym("call"), "rt_w1d_eq_bytes_raw", sym("ba"), sym("la"), sym("bb"), sym("lb")], 0],
                            [sym("true")],
                            [None]
                        ]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_b_slice_to_string",
                [[sym("sl"), sym("val")]],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("val->i64"), sym("sl")]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [sym("progn"), [sym("call-void"), "rt_err_not_slice"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                            200
                        ],
                        [sym("progn"), [sym("call-void"), "rt_err_not_slice"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let"),
                        [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 24]]],
                        [sym("if"), [sym("<="), sym("slen"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                        [
                            sym("if"),
                            [sym("=="), sym("slen"), 1],
                            [
                                sym("let*"),
                                [
                                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]]],
                                    [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8]],
                                    [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]],
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [
                                                sym("load"),
                                                sym("i8"),
                                                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2], 16]],
                                                sym("off")
                                            ]
                                        ]
                                    ],
                                    [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
                                ],
                                [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24]], 2]]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("slen")]],
                                [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]],
                                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("sl")], 5]]],
                                [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8]],
                                [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]],
                                [
                                    sym("src"),
                                    sym("i64"),
                                    [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2], 16], sym("off")]
                                ]
                            ],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                                [sym("i64->ptr"), sym("src")],
                                sym("slen")
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_w1d_slice_to_symbol_long",
                [[sym("sl"), sym("val")]],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [[sym("s"), sym("val"), [sym("call"), "rt_b_slice_to_string", sym("sl")]]],
                    [sym("tailcall"), "rt_b_string_to_symbol", sym("s")]
                ]
            ],
            [
                sym("routine"),
                "rt_b_slice_to_symbol",
                [[sym("sl"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("val->i64"), sym("sl")]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [sym("tailcall"), "rt_w1d_err_not_slice_val"]
                    ],
                    [
                        sym("let"),
                        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("sp"), 0], 248], 200],
                            [sym("tailcall"), "rt_w1d_err_not_slice_val"]
                        ],
                        [
                            sym("let"),
                            [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24]]],
                            [
                                sym("if"),
                                [sym("<="), sym("slen"), 512],
                                [
                                    sym("let*"),
                                    [
                                        [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8]],
                                        [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]],
                                        [
                                            sym("src"),
                                            sym("i64"),
                                            [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2], 16], sym("off")]
                                        ]
                                    ],
                                    [sym("tailcall"), "rt_intern_buf_ptr", sym("src"), sym("slen")]
                                ],
                                [sym("tailcall"), "rt_w1d_slice_to_symbol_long", sym("sl")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            cons(
                sym("__dec_a__"),
                xa_air_rt_w1d_str_or_slice(sym("wa"), sym("ta"), sym("ba"), sym("la"), sym("sp"), sym("bs"), [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]])
            ),
            cons(
                sym("__dec_b__"),
                xa_air_rt_w1d_str_or_slice(sym("wb"), sym("tb"), sym("bb"), sym("lb"), sym("sp"), sym("bs"), [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]])
            )
        ]
    )

# Short-span (< 16 B) overlapping word/byte equality checks for pointers `a`/`b` and length symbol `n`.
# local
def xa_air_rt_w1d_short_eq(n):
    return xa_air_rt_pal_ffi_sub(
        [
            [
                sym("if"),
                [sym(">="), sym("__n__"), 8],
                [
                    sym("ret"),
                    [
                        sym("select"),
                        [
                            sym("=="),
                            [
                                sym("or"),
                                [sym("xor"), [sym("load"), sym("i64"), sym("a"), 0], [sym("load"), sym("i64"), sym("b"), 0]],
                                [
                                    sym("xor"),
                                    [sym("load"), sym("i64"), sym("a"), [sym("-"), sym("__n__"), 8]],
                                    [sym("load"), sym("i64"), sym("b"), [sym("-"), sym("__n__"), 8]]
                                ]
                            ],
                            0
                        ],
                        [sym("true")],
                        [None]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym(">="), sym("__n__"), 4],
                [
                    sym("ret"),
                    [
                        sym("select"),
                        [
                            sym("=="),
                            [
                                sym("or"),
                                [
                                    sym("xor"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("a"), 0]],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("b"), 0]]
                                ],
                                [
                                    sym("xor"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("a"), [sym("-"), sym("__n__"), 4]]],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("b"), [sym("-"), sym("__n__"), 4]]]
                                ]
                            ],
                            0
                        ],
                        [sym("true")],
                        [None]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym(">="), sym("__n__"), 2],
                [
                    sym("ret"),
                    [
                        sym("select"),
                        [
                            sym("=="),
                            [
                                sym("or"),
                                [
                                    sym("xor"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("a"), 0]],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("b"), 0]]
                                ],
                                [
                                    sym("xor"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("a"), [sym("-"), sym("__n__"), 2]]],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("b"), [sym("-"), sym("__n__"), 2]]]
                                ]
                            ],
                            0
                        ],
                        [sym("true")],
                        [None]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("__n__"), 1],
                [
                    sym("ret"),
                    [
                        sym("select"),
                        [
                            sym("=="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("a"), 0]],
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("b"), 0]]
                        ],
                        [sym("true")],
                        [None]
                    ]
                ]
            ],
            [sym("ret"), [sym("true")]]
        ],
        [cons(sym("__n__"), n)]
    )

# x86-64 >= 16 B equality forms (16..32B SSE2, >= 64B AVX2 tailcall, prefix-first 32B SSE2 loop).
# local
def xa_air_rt_w1d_eq_x64_16():
    return [
        [
            sym("if"),
            [sym("<="), sym("n"), 32],
            [
                sym("ret"),
                [
                    sym("select"),
                    [
                        sym("=="),
                        [
                            sym("and"),
                            [
                                sym("vmask"),
                                [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), 0],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), 0]
                                ]
                            ],
                            [
                                sym("vmask"),
                                [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), [sym("-"), sym("n"), 16]],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), [sym("-"), sym("n"), 16]]
                                ]
                            ]
                        ],
                        65535
                    ],
                    [sym("true")],
                    [None]
                ]
            ]
        ],
        [
            sym("if"),
            [
                sym("and"),
                [sym(">="), sym("n"), 64],
                [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                    0
                ]
            ],
            [sym("tailcall"), "rt_w1x_eq_bytes_avx_val", sym("a"), sym("b"), sym("n")]
        ],
        [
            sym("let"),
            [
                [sym("a0"), sym("ptr"), sym("a")],
                [sym("b0"), sym("ptr"), sym("b")],
                [sym("k"), sym("i64"), [sym("shr"), [sym("-"), sym("n"), 1], 5]]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("and"),
                        [
                            sym("vmask"),
                            [
                                sym("veq"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), [sym("-"), sym("n"), 32]],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), [sym("-"), sym("n"), 32]]
                            ]
                        ],
                        [
                            sym("vmask"),
                            [
                                sym("veq"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), [sym("-"), sym("n"), 16]],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), [sym("-"), sym("n"), 16]]
                            ]
                        ]
                    ],
                    65535
                ],
                [sym("ret"), [None]]
            ],
            [
                sym("while"),
                [sym(">"), sym("k"), 0],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("vmask"),
                                [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), 0],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), 0]
                                ]
                            ],
                            [
                                sym("vmask"),
                                [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), 16],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), 16]
                                ]
                            ]
                        ],
                        65535
                    ],
                    [sym("ret"), [None]]
                ],
                [sym("set!"), sym("a"), [sym("ptr+"), sym("a"), 32]],
                [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), 32]],
                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
            ],
            [sym("ret"), [sym("true")]]
        ]
    ]

# AArch64 NEON 16..32B return form and 32B/iter loop form for `a`/`b` and length `n`.
# local
def xa_air_rt_w1d_eq_a64_parts():
    return cons(
        [
            sym("ret"),
            [
                sym("select"),
                [
                    sym("=="),
                    [
                        sym("vred"),
                        sym("max"),
                        [
                            sym("vadd"),
                            [
                                sym("veq"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), 0],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), 0]
                            ],
                            [
                                sym("veq"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), [sym("-"), sym("n"), 16]],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), [sym("-"), sym("n"), 16]]
                            ]
                        ]
                    ],
                    -2
                ],
                [sym("true")],
                [None]
            ]
        ],
        [
            sym("let"),
            [
                [sym("a0"), sym("ptr"), sym("a")],
                [sym("b0"), sym("ptr"), sym("b")],
                [sym("k"), sym("i64"), [sym("shr"), [sym("-"), sym("n"), 1], 5]]
            ],
            [
                sym("if"),
                [
                    sym("!="),
                    [
                        sym("vred"),
                        sym("max"),
                        [
                            sym("vadd"),
                            [
                                sym("veq"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), [sym("-"), sym("n"), 32]],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), [sym("-"), sym("n"), 32]]
                            ],
                            [
                                sym("veq"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), [sym("-"), sym("n"), 16]],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), [sym("-"), sym("n"), 16]]
                            ]
                        ]
                    ],
                    -2
                ],
                [sym("ret"), [None]]
            ],
            [
                sym("while"),
                [sym(">"), sym("k"), 0],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("vred"),
                            sym("max"),
                            [
                                sym("vadd"),
                                [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), 0],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), 0]
                                ],
                                [
                                    sym("veq"),
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("a"), 16],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("b"), 16]
                                ]
                            ]
                        ],
                        -2
                    ],
                    [sym("ret"), [None]]
                ],
                [sym("set!"), sym("a"), [sym("ptr+"), sym("a"), 32]],
                [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), 32]],
                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
            ],
            [sym("ret"), [sym("true")]]
        ]
    )

# Part 3 of the Group C slice/string routine bundle (`rt_str_range_eq` .. `rt_str_range_to_sym`).
# local
def xa_air_rt_w1d_slice_part_03():
    return xa_air_rt_pal_ffi_sub(
        [
            [
                sym("routine"),
                "rt_str_range_eq",
                [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")], [sym("other"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [
                        [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
                        [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("!="), [sym("and"), sym("wj"), 7], 0]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                            [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3]],
                            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                            [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7]],
                            [sym("ba"), sym("i64"), 0],
                            [sym("slen"), sym("i64"), 0]
                        ],
                        sym("__dec_s__"),
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("si"), 0],
                                [sym(">"), sym("si"), sym("sj")],
                                [sym(">"), sym("sj"), sym("slen")]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("wo"), sym("i64"), [sym("val->i64"), sym("other")]],
                                [sym("to"), sym("i64"), [sym("and"), sym("wo"), 7]],
                                [sym("bb"), sym("i64"), 0],
                                [sym("lb"), sym("i64"), 0]
                            ],
                            sym("__dec_o__"),
                            [
                                sym("let"),
                                [[sym("rlen"), sym("i64"), [sym("-"), sym("sj"), sym("si")]]],
                                [sym("if"), [sym("!="), sym("rlen"), sym("lb")], [sym("ret"), [None]]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("rlen"), 6]]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("pa"), sym("i64"), [sym("+"), sym("ba"), sym("si")]]],
                                    [sym("if"), [sym("=="), sym("pa"), sym("bb")], [sym("ret"), [sym("true")]]],
                                    [sym("if"), [sym("<"), sym("rlen"), 16], sym("__short_eq__")],
                                    [
                                        sym("ret"),
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("call"), "rt_w1d_eq_bytes_raw", sym("pa"), sym("rlen"), sym("bb"), sym("lb")], 0],
                                            [sym("true")],
                                            [None]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_str_range_to_str",
                [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [
                        [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
                        [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("!="), [sym("and"), sym("wj"), 7], 0]],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                            [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3]],
                            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                            [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7]],
                            [sym("slen"), sym("i64"), 0],
                            [sym("is_slice"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("ts"), 2],
                            [
                                sym("set!"),
                                sym("slen"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("ts"), 5],
                                    [
                                        sym("=="),
                                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 0], 248],
                                        200
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("set!"),
                                        sym("slen"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 24]
                                    ],
                                    [sym("set!"), sym("is_slice"), 1]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("si"), 0],
                                [sym(">"), sym("si"), sym("sj")],
                                [sym(">"), sym("sj"), sym("slen")]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let"),
                            [[sym("rlen"), sym("i64"), [sym("-"), sym("sj"), sym("si")]]],
                            [sym("if"), [sym("=="), sym("rlen"), 0], [sym("ret"), [sym("data"), "rt_d_empty"]]],
                            [
                                sym("let*"),
                                [
                                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("rlen")]],
                                    [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]],
                                    [sym("src"), sym("i64"), 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("is_slice"), 0],
                                    [
                                        sym("set!"),
                                        sym("src"),
                                        [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], [sym("+"), 16, sym("si")]]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 5]]],
                                            [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8]],
                                            [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("src"),
                                            [
                                                sym("+"),
                                                [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2], [sym("+"), 16, sym("off")]],
                                                sym("si")
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), sym("oo"), 16]],
                                    [sym("i64->ptr"), sym("src")],
                                    sym("rlen")
                                ],
                                [sym("ret"), sym("out")]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_w1d_str_range_to_sym_long",
                [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [[sym("tmp"), sym("val"), [sym("call"), "rt_str_range_to_str", sym("s"), sym("i"), sym("j")]]],
                    [sym("tailcall"), "rt_b_string_to_symbol", sym("tmp")]
                ]
            ],
            [
                sym("routine"),
                "rt_str_range_to_sym",
                [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [
                        [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
                        [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("!="), [sym("and"), sym("wi"), 7], 0], [sym("!="), [sym("and"), sym("wj"), 7], 0]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                            [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3]],
                            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                            [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("ts"), 2],
                            [
                                sym("let"),
                                [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]]],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), sym("si"), 0],
                                        [sym(">"), sym("si"), sym("sj")],
                                        [sym(">"), sym("sj"), sym("slen")]
                                    ],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                [
                                    sym("let"),
                                    [[sym("rlen"), sym("i64"), [sym("-"), sym("sj"), sym("si")]]],
                                    [
                                        sym("if"),
                                        [sym("<="), sym("rlen"), 512],
                                        [
                                            sym("tailcall"),
                                            "rt_intern_buf_ptr",
                                            [sym("+"), [sym("+"), sym("ws"), 14], sym("si")],
                                            sym("rlen")
                                        ],
                                        [sym("tailcall"), "rt_w1d_str_range_to_sym_long", sym("s"), sym("i"), sym("j")]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("ts"), 5],
                                [
                                    sym("=="),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 0], 248],
                                    200
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]]],
                                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), sym("si"), 0],
                                        [sym(">"), sym("si"), sym("sj")],
                                        [sym(">"), sym("sj"), sym("slen")]
                                    ],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                [
                                    sym("let"),
                                    [[sym("rlen"), sym("i64"), [sym("-"), sym("sj"), sym("si")]]],
                                    [
                                        sym("if"),
                                        [sym("<="), sym("rlen"), 512],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8]],
                                                [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16]]
                                            ],
                                            [
                                                sym("tailcall"),
                                                "rt_intern_buf_ptr",
                                                [
                                                    sym("+"),
                                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2], [sym("+"), 16, sym("off")]],
                                                    sym("si")
                                                ],
                                                sym("rlen")
                                            ]
                                        ],
                                        [sym("tailcall"), "rt_w1d_str_range_to_sym_long", sym("s"), sym("i"), sym("j")]
                                    ]
                                ]
                            ]
                        ],
                        [sym("tailcall"), "rt_w1d_err_not_str_val"]
                    ]
                ]
            ]
        ],
        [
            cons(
                sym("__dec_s__"),
                xa_air_rt_w1d_str_or_slice(sym("ws"), sym("ts"), sym("ba"), sym("slen"), sym("sp"), sym("bstr"), [sym("tailcall"), "rt_w1d_err_not_str_val"])
            ),
            cons(
                sym("__dec_o__"),
                xa_air_rt_w1d_str_or_slice(sym("wo"), sym("to"), sym("bb"), sym("lb"), sym("sp2"), sym("bstr2"), [sym("tailcall"), "rt_w1d_err_not_str_val"])
            ),
            cons(
                sym("__short_eq__"),
                cons(
                    sym("let"),
                    cons(
                        [
                            [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
                            [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bb")]]
                        ],
                        xa_air_rt_w1d_short_eq(sym("rlen"))
                    )
                )
            )
        ]
    )

# Part 4a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
# `rt_b_string_eq_at`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
# local
def xa_air_rt_w1d_slice_part_04a():
    a64 = xa_air_rt_w1d_eq_a64_parts()
    return xa_air_rt_pal_ffi_sub(
        [
            [
                sym("routine"),
                "rt_b_string_eq_at",
                [[sym("s"), sym("val")], [sym("idx"), sym("val")], [sym("sub"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [
                        [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                        [sym("wsub"), sym("i64"), [sym("val->i64"), sym("sub")]],
                        [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [
                                sym("!="),
                                [
                                    sym("and"),
                                    [sym("or"), [sym("or"), [sym("xor"), sym("ws"), 2], [sym("xor"), sym("wsub"), 2]], sym("wi")],
                                    7
                                ],
                                0
                            ],
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                        ],
                        [sym("tailcall"), "rt_w1d_string_eq_at_full", sym("s"), sym("idx"), sym("sub")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]],
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsub")], 6]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("slen"), sym("n")],
                                [sym("u>"), sym("i"), [sym("-"), sym("slen"), sym("n")]]
                            ],
                            [sym("ret"), [None]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("a"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), [sym("+"), sym("i"), 14]]]],
                                [sym("b"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wsub"), 14]]]
                            ],
                            [sym("if"), [sym("<"), sym("n"), 16], sym("__short_eq__")],
                            [sym("impl"), sym("__x64__"), sym("__a64__")],
                            [
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_val",
                                [sym("+"), sym("ws"), [sym("+"), sym("i"), 14]],
                                sym("n"),
                                [sym("+"), sym("wsub"), 14],
                                sym("n")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            cons(sym("__short_eq__"), cons(sym("progn"), xa_air_rt_w1d_short_eq(sym("n")))),
            cons(sym("__x64__"), cons(sym("x86-64"), xa_air_rt_w1d_eq_x64_16())),
            cons(sym("__a64__"), [sym("aarch64"), [sym("if"), [sym("<="), sym("n"), 32], head(a64)], tail(a64)])
        ]
    )

# Part 4b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
# `rt_w1d_eq_bytes_val`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
# local
def xa_air_rt_w1d_slice_part_04b():
    a64 = xa_air_rt_w1d_eq_a64_parts()
    short = cons(
        sym("let"),
        cons(
            [
                [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
                [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("pb")]]
            ],
            xa_air_rt_w1d_short_eq(sym("n"))
        )
    )
    return xa_air_rt_pal_ffi_sub(
        [
            [
                sym("routine"),
                "rt_w1d_eq_bytes_val",
                [[sym("pa"), sym("i64")], [sym("n"), sym("i64")], [sym("pb"), sym("i64")], [sym("lb"), sym("i64")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("impl"),
                    [
                        sym("x86-64"),
                        [sym("if"), [sym("!="), sym("n"), sym("lb")], [sym("ret"), [None]]],
                        [sym("if"), [sym("=="), sym("pa"), sym("pb")], [sym("ret"), [sym("true")]]],
                        [sym("if"), [sym(">="), sym("n"), 16], sym("__x64_let__")],
                        sym("__short_eq__")
                    ],
                    [
                        sym("aarch64"),
                        [sym("if"), [sym("!="), sym("n"), sym("lb")], [sym("ret"), [None]]],
                        [sym("if"), [sym("=="), sym("pa"), sym("pb")], [sym("ret"), [sym("true")]]],
                        [
                            sym("if"),
                            [sym(">="), sym("n"), 16],
                            [
                                sym("let"),
                                [
                                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
                                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("pb")]]
                                ],
                                [sym("if"), [sym(">="), sym("n"), 32], sym("__a64_32__")],
                                sym("__a64_16__")
                            ]
                        ],
                        sym("__short_eq__")
                    ],
                    [
                        sym("portable"),
                        [
                            sym("ret"),
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_w1d_eq_bytes_raw", sym("pa"), sym("n"), sym("pb"), sym("lb")], 0],
                                [sym("true")],
                                [None]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            cons(sym("__short_eq__"), short),
            cons(
                sym("__x64_let__"),
                cons(
                    sym("let"),
                    cons(
                        [
                            [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
                            [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("pb")]]
                        ],
                        xa_air_rt_w1d_eq_x64_16()
                    )
                )
            ),
            cons(sym("__a64_32__"), tail(a64)),
            cons(sym("__a64_16__"), head(a64))
        ]
    )

# Part 5 of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
# `rt_w1d_string_eq_at_full` .. `rt_w1d_sfind_verify_resume` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_slice_part_05():
    return [
        [
            sym("routine"),
            "rt_w1d_string_eq_at_full",
            [[sym("s"), sym("val")], [sym("idx"), sym("val")], [sym("sub"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wsub"), sym("i64"), [sym("val->i64"), sym("sub")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("ws"), 7], 2],
                        [sym("!="), [sym("and"), sym("wsub"), 7], 2]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("ti"), sym("i64"), [sym("and"), sym("wi"), 7]]],
                    [sym("if"), [sym("=="), sym("ti"), 6], [sym("ret"), [None]]],
                    [
                        sym("if"),
                        [sym("!="), sym("ti"), 0],
                        [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]],
                        [
                            sym("sublen"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wsub"), 2]], 8]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("i"), 0], [sym(">"), [sym("+"), sym("i"), sym("sublen")], sym("slen")]],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("sublen"), 6]]]
                    ],
                    [
                        sym("ret"),
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [
                                    sym("call"),
                                    "rt_w1d_eq_bytes_raw",
                                    [sym("+"), [sym("+"), [sym("-"), sym("ws"), 2], 16], sym("i")],
                                    sym("sublen"),
                                    [sym("+"), [sym("-"), sym("wsub"), 2], 16],
                                    sym("sublen")
                                ],
                                0
                            ],
                            [sym("true")],
                            [None]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_string_find_sb",
            [[sym("hay"), sym("val")], [sym("needle"), sym("val")], [sym("start"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hay")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("needle")]],
                    [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 6]],
                    [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wn")], 6]],
                    [sym("si"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("start")], 3]]
                ],
                [sym("if"), [sym("<"), sym("si"), 0], [sym("set!"), sym("si"), 0]],
                [
                    sym("if"),
                    [sym("=="), sym("nlen"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w1d_sb_charge", 1],
                        [
                            sym("ret"),
                            [
                                sym("if"),
                                [sym(">"), sym("si"), sym("hlen")],
                                [sym("i64->val"), -8],
                                [sym("fix-word"), [sym("shl"), sym("si"), 3]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("lim"), sym("i64"), [sym("-"), sym("hlen"), sym("nlen")]]],
                    [
                        sym("if"),
                        [sym(">"), sym("si"), sym("lim")],
                        [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1], [sym("ret"), [sym("i64->val"), -8]]]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("c0"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wn")], 14]]
                            ],
                            [sym("pos"), sym("i64"), sym("si")]
                        ],
                        [sym("call-void"), "rt_w1d_sb_charge", 1],
                        [
                            sym("while"),
                            [sym("<="), sym("pos"), sym("lim")],
                            [
                                sym("let"),
                                [[sym("hp1"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hay")], 14]]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp1"), sym("pos")]], sym("c0")],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]],
                                        [sym("if"), [sym("=="), [sym("and"), sym("pos"), 63], 0], [sym("call-void"), "rt_w1d_sb_charge", 1]]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("k"), sym("i64"), 1], [sym("ok"), sym("i64"), 1]],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), sym("nlen")],
                                            [sym("if"), [sym("=="), [sym("and"), sym("k"), 63], 0], [sym("call-void"), "rt_w1d_sb_charge", 1]],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("hp2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hay")], 14]]],
                                                    [sym("np2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("needle")], 14]]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("!="),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp2"), [sym("+"), sym("pos"), sym("k")]]],
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np2"), sym("k")]]
                                                    ],
                                                    [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                                ]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [sym("if"), [sym("!="), sym("ok"), 0], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]],
                                        [sym("call-void"), "rt_w1d_sb_charge", 1],
                                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("i64->val"), -8]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sfind_tail",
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
                    [sym("li"), sym("i64"), [sym("-"), sym("nlen"), 1]],
                    [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0]]],
                    [
                        sym("clast"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), sym("li")]]
                    ],
                    [sym("pos"), sym("i64"), sym("si")]
                ],
                [
                    sym("while"),
                    [sym("<="), sym("pos"), sym("lim")],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), sym("pos")]], sym("c0")],
                            [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("pos"), sym("li")]]],
                                sym("clast")
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("if"), [sym("=="), sym("li"), 1], [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]],
                            [
                                sym("tailcall"),
                                "rt_w1d_sfind_verify_resume",
                                sym("hp"),
                                sym("np"),
                                sym("pos"),
                                sym("lim"),
                                [sym("+"), sym("li"), 1],
                                1,
                                1
                            ]
                        ]
                    ],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                ],
                [sym("ret"), [sym("i64->val"), -8]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sfind_verify_resume",
            [
                [sym("hp"), sym("ptr")],
                [sym("np"), sym("ptr")],
                [sym("pos"), sym("i64")],
                [sym("lim"), sym("i64")],
                [sym("nlen"), sym("i64")],
                [sym("m_in"), sym("i64")],
                [sym("step"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("last_idx"), sym("i64"), [sym("-"), sym("nlen"), 1]], [sym("mm"), sym("i64"), sym("m_in")]],
                [
                    sym("while"),
                    [sym("!="), sym("mm"), 0],
                    [
                        sym("let"),
                        [
                            [sym("cand"), sym("ptr"), [sym("ptr+"), sym("hp"), [sym("+"), sym("pos"), [sym("ctz"), sym("mm")]]]],
                            [sym("j"), sym("i64"), 1]
                        ],
                        [
                            sym("while"),
                            [
                                sym("and"),
                                [sym("<="), [sym("+"), sym("j"), 8], sym("last_idx")],
                                [
                                    sym("=="),
                                    [sym("load"), sym("i64"), sym("cand"), sym("j")],
                                    [sym("load"), sym("i64"), sym("np"), sym("j")]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("<="), [sym("+"), sym("j"), 4], sym("last_idx")],
                                [
                                    sym("=="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("cand"), sym("j")]],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("np"), sym("j")]]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 4]]
                        ],
                        [
                            sym("while"),
                            [
                                sym("and"),
                                [sym("<"), sym("j"), sym("last_idx")],
                                [
                                    sym("=="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("cand"), sym("j")]],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), sym("j")]]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("j"), sym("last_idx")],
                            [
                                sym("ret"),
                                [
                                    sym("fix-word"),
                                    [sym("shl"), [sym("-"), [sym("ptr->i64"), sym("cand")], [sym("ptr->i64"), sym("hp")]], 3]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("mm"), [sym("and"), sym("mm"), [sym("-"), sym("mm"), 1]]]
                ],
                [
                    sym("let"),
                    [[sym("nxt"), sym("i64"), [sym("+"), sym("pos"), sym("step")]]],
                    [sym("if"), [sym(">"), sym("nxt"), sym("lim")], [sym("ret"), [sym("i64->val"), -8]]],
                    [
                        sym("let"),
                        [[sym("span"), sym("i64"), [sym("-"), sym("lim"), sym("nxt")]]],
                        [
                            sym("impl"),
                            [
                                sym("x86-64"),
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">="), sym("span"), 31],
                                        [
                                            sym("!="),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                            0
                                        ]
                                    ],
                                    [sym("tailcall"), "rt_w1d_sfind_avx2", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("span"), 15],
                                    [sym("tailcall"), "rt_w1d_sfind_sse2", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("span"), 7],
                                    [sym("tailcall"), "rt_w1d_sfind_tail8", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                                ],
                                [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                            ],
                            [
                                sym("aarch64"),
                                [
                                    sym("if"),
                                    [sym(">="), sym("span"), 15],
                                    [sym("tailcall"), "rt_w1d_sfind_neon", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("span"), 7],
                                    [sym("tailcall"), "rt_w1d_sfind_tail8", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                                ],
                                [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                            ],
                            [
                                sym("portable"),
                                [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 6a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
# `rt_w1d_sfind_sse2` (moved `rt_w1d_sfind_tail8` to xa-air-rt-w1d-poly-part-20 to keep shard LOC < 3000).
# local
def xa_air_rt_w1d_slice_part_06a():
    return [
        [
            sym("routine"),
            "rt_w1d_sfind_sse2",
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
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("if"),
                        [sym("<"), [sym("-"), sym("lim"), sym("si")], 15],
                        [
                            sym("if"),
                            [sym(">="), [sym("-"), sym("lim"), sym("si")], 7],
                            [sym("tailcall"), "rt_w1d_sfind_tail8", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")],
                            [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("cur0"), sym("ptr"), [sym("ptr+"), sym("hp"), sym("si")]],
                            [sym("cur1"), sym("ptr"), [sym("ptr+"), sym("cur0"), [sym("-"), sym("nlen"), 1]]],
                            [sym("end16"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("hp")], [sym("-"), sym("lim"), 15]]],
                            [
                                sym("vc0"),
                                [sym("vec"), sym("i8"), 16],
                                [
                                    sym("vbcast"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0]]
                                ]
                            ],
                            [
                                sym("vcl"),
                                [sym("vec"), sym("i8"), 16],
                                [
                                    sym("vbcast"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), [sym("-"), sym("nlen"), 1]]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("u<="), [sym("+"), [sym("ptr->i64"), sym("cur0")], 16], sym("end16")],
                            [
                                sym("let"),
                                [[sym("end32"), sym("i64"), [sym("-"), sym("end16"), 16]]],
                                [
                                    sym("while"),
                                    [sym("u<="), [sym("ptr->i64"), sym("cur0")], sym("end32")],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("m0"),
                                                sym("i64"),
                                                [
                                                    sym("and"),
                                                    [
                                                        sym("vmask"),
                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur0"), 0], sym("vc0")]
                                                    ],
                                                    [
                                                        sym("vmask"),
                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur1"), 0], sym("vcl")]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("m1"),
                                                sym("i64"),
                                                [
                                                    sym("and"),
                                                    [
                                                        sym("vmask"),
                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur0"), 16], sym("vc0")]
                                                    ],
                                                    [
                                                        sym("vmask"),
                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur1"), 16], sym("vcl")]
                                                    ]
                                                ]
                                            ],
                                            [sym("m"), sym("i64"), [sym("or"), sym("m0"), [sym("shl"), sym("m1"), 16]]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("m"), 0],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]],
                                                    [
                                                        sym("nl"),
                                                        sym("i64"),
                                                        [sym("+"), [sym("-"), [sym("ptr->i64"), sym("cur1")], [sym("ptr->i64"), sym("cur0")]], 1]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("nl"), 2],
                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3]]]
                                                ],
                                                [
                                                    sym("tailcall"),
                                                    "rt_w1d_sfind_verify_resume",
                                                    sym("hp"),
                                                    sym("np"),
                                                    sym("pos"),
                                                    [sym("+"), [sym("-"), sym("end32"), [sym("ptr->i64"), sym("hp")]], 31],
                                                    sym("nl"),
                                                    sym("m"),
                                                    32
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("cur0"), [sym("ptr+"), sym("cur0"), 32]],
                                    [sym("set!"), sym("cur1"), [sym("ptr+"), sym("cur1"), 32]]
                                ],
                                [sym("set!"), sym("end16"), [sym("+"), sym("end32"), 16]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("u<="), [sym("ptr->i64"), sym("cur0")], sym("end16")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("vmask"),
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur0"), 0], sym("vc0")]
                                            ],
                                            [
                                                sym("vmask"),
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur1"), 0], sym("vcl")]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("m"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]],
                                            [
                                                sym("nl"),
                                                sym("i64"),
                                                [sym("+"), [sym("-"), [sym("ptr->i64"), sym("cur1")], [sym("ptr->i64"), sym("cur0")]], 1]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("nl"), 2],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3]]]
                                        ],
                                        [
                                            sym("tailcall"),
                                            "rt_w1d_sfind_verify_resume",
                                            sym("hp"),
                                            sym("np"),
                                            sym("pos"),
                                            [sym("+"), [sym("-"), sym("end16"), [sym("ptr->i64"), sym("hp")]], 15],
                                            sym("nl"),
                                            sym("m"),
                                            16
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("cur0"), [sym("ptr+"), sym("cur0"), 16]],
                                [sym("set!"), sym("cur1"), [sym("ptr+"), sym("cur1"), 16]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]],
                                [sym("last"), sym("i64"), [sym("-"), sym("end16"), [sym("ptr->i64"), sym("hp")]]]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("pos"), [sym("+"), sym("last"), 15]],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("nl"),
                                            sym("i64"),
                                            [sym("+"), [sym("-"), [sym("ptr->i64"), sym("cur1")], [sym("ptr->i64"), sym("cur0")]], 1]
                                        ],
                                        [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                        [
                                            sym("m"),
                                            sym("i64"),
                                            [
                                                sym("and"),
                                                [
                                                    sym("and"),
                                                    [
                                                        sym("vmask"),
                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hp"), sym("last")], sym("vc0")]
                                                    ],
                                                    [
                                                        sym("vmask"),
                                                        [
                                                            sym("veq"),
                                                            [
                                                                sym("vload"),
                                                                [sym("vec"), sym("i8"), 16],
                                                                sym("hp"),
                                                                [sym("+"), sym("last"), [sym("-"), sym("nl"), 1]]
                                                            ],
                                                            sym("vcl")
                                                        ]
                                                    ]
                                                ],
                                                [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("m"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym("=="), sym("nl"), 2],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3]]]
                                            ],
                                            [
                                                sym("tailcall"),
                                                "rt_w1d_sfind_verify_resume",
                                                sym("hp"),
                                                sym("np"),
                                                sym("last"),
                                                [sym("+"), sym("last"), 15],
                                                sym("nl"),
                                                sym("m"),
                                                16
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), -8]]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                ]
            ]
        ]
    ]

# Part 6b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
# `rt_w1d_sfind_avx2` .. `rt_w1d_sfind_swar` (3 routines), verbatim in template order.
# local
def xa_air_rt_w1d_slice_part_06b():
    return [
        [
            sym("routine"),
            "rt_w1d_sfind_avx2",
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
                sym("impl"),
                [
                    sym("x86-64"),
                    [
                        sym("let*"),
                        [
                            [sym("cur0"), sym("ptr"), [sym("ptr+"), sym("hp"), sym("si")]],
                            [sym("cur1"), sym("ptr"), [sym("ptr+"), sym("cur0"), [sym("-"), sym("nlen"), 1]]],
                            [sym("end32"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("hp")], [sym("-"), sym("lim"), 31]]],
                            [
                                sym("vc0"),
                                [sym("vec"), sym("i8"), 32],
                                [
                                    sym("vbcast"),
                                    [sym("vec"), sym("i8"), 32],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0]]
                                ]
                            ],
                            [
                                sym("vcl"),
                                [sym("vec"), sym("i8"), 32],
                                [
                                    sym("vbcast"),
                                    [sym("vec"), sym("i8"), 32],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), [sym("-"), sym("nlen"), 1]]]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("u<="), [sym("ptr->i64"), sym("cur0")], sym("end32")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [
                                                sym("vmask"),
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur0"), 0], sym("vc0")]
                                            ],
                                            [
                                                sym("vmask"),
                                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("cur1"), 0], sym("vcl")]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("m"), 0],
                                    [
                                        sym("progn"),
                                        [sym("vzeroupper")],
                                        [
                                            sym("let"),
                                            [
                                                [sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]],
                                                [
                                                    sym("nl"),
                                                    sym("i64"),
                                                    [sym("+"), [sym("-"), [sym("ptr->i64"), sym("cur1")], [sym("ptr->i64"), sym("cur0")]], 1]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("nl"), 2],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3]]]
                                            ],
                                            [
                                                sym("tailcall"),
                                                "rt_w1d_sfind_verify_resume",
                                                sym("hp"),
                                                sym("np"),
                                                sym("pos"),
                                                [sym("+"), [sym("-"), sym("end32"), [sym("ptr->i64"), sym("hp")]], 31],
                                                sym("nl"),
                                                sym("m"),
                                                32
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("cur0"), [sym("ptr+"), sym("cur0"), 32]],
                            [sym("set!"), sym("cur1"), [sym("ptr+"), sym("cur1"), 32]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]],
                                [sym("last"), sym("i64"), [sym("-"), sym("end32"), [sym("ptr->i64"), sym("hp")]]]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("pos"), [sym("+"), sym("last"), 31]],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("nl"),
                                            sym("i64"),
                                            [sym("+"), [sym("-"), [sym("ptr->i64"), sym("cur1")], [sym("ptr->i64"), sym("cur0")]], 1]
                                        ],
                                        [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                        [
                                            sym("m"),
                                            sym("i64"),
                                            [
                                                sym("and"),
                                                [
                                                    sym("and"),
                                                    [
                                                        sym("vmask"),
                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32], sym("hp"), sym("last")], sym("vc0")]
                                                    ],
                                                    [
                                                        sym("vmask"),
                                                        [
                                                            sym("veq"),
                                                            [
                                                                sym("vload"),
                                                                [sym("vec"), sym("i8"), 32],
                                                                sym("hp"),
                                                                [sym("+"), sym("last"), [sym("-"), sym("nl"), 1]]
                                                            ],
                                                            sym("vcl")
                                                        ]
                                                    ]
                                                ],
                                                [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("m"), 0],
                                        [
                                            sym("progn"),
                                            [sym("vzeroupper")],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("nl"), 2],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3]]]
                                            ],
                                            [
                                                sym("tailcall"),
                                                "rt_w1d_sfind_verify_resume",
                                                sym("hp"),
                                                sym("np"),
                                                sym("last"),
                                                [sym("+"), sym("last"), 31],
                                                sym("nl"),
                                                sym("m"),
                                                32
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("vzeroupper")],
                            [sym("ret"), [sym("i64->val"), -8]]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sfind_neon",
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
                sym("impl"),
                [
                    sym("aarch64"),
                    [
                        sym("if"),
                        [sym("<"), [sym("-"), sym("lim"), sym("si")], 15],
                        [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("cur0"), sym("ptr"), [sym("ptr+"), sym("hp"), sym("si")]],
                            [sym("cur1"), sym("ptr"), [sym("ptr+"), sym("cur0"), [sym("-"), sym("nlen"), 1]]],
                            [sym("end0"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("hp")], [sym("-"), sym("lim"), 15]]],
                            [
                                sym("vc0"),
                                [sym("vec"), sym("i8"), 16],
                                [
                                    sym("vbcast"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0]]
                                ]
                            ],
                            [
                                sym("vcl"),
                                [sym("vec"), sym("i8"), 16],
                                [
                                    sym("vbcast"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), [sym("-"), sym("nlen"), 1]]]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("u<="), [sym("ptr->i64"), sym("cur0")], sym("end0")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("e0"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur0"), 0], sym("vc0")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("vred"), sym("min"), sym("e0")], 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("m"),
                                                sym("i64"),
                                                [
                                                    sym("and"),
                                                    [sym("vmask"), sym("e0")],
                                                    [
                                                        sym("vmask"),
                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cur1"), 0], sym("vcl")]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("m"), 0],
                                            [
                                                sym("let"),
                                                [[sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("nlen"), 2],
                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3]]]
                                                ],
                                                [
                                                    sym("tailcall"),
                                                    "rt_w1d_sfind_verify_resume",
                                                    sym("hp"),
                                                    sym("np"),
                                                    sym("pos"),
                                                    sym("lim"),
                                                    sym("nlen"),
                                                    sym("m"),
                                                    16
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("cur0"), [sym("ptr+"), sym("cur0"), 16]],
                            [sym("set!"), sym("cur1"), [sym("ptr+"), sym("cur1"), 16]]
                        ],
                        [
                            sym("let"),
                            [[sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]]],
                            [sym("if"), [sym(">"), sym("pos"), sym("lim")], [sym("ret"), [sym("i64->val"), -8]]],
                            [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("pos"), sym("lim"), sym("nlen")]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sfind_swar",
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
                    [sym("last_idx"), sym("i64"), [sym("-"), sym("nlen"), 1]],
                    [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0]]],
                    [
                        sym("clast"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), sym("last_idx")]]
                    ],
                    [sym("ones"), sym("i64"), 72340172838076673],
                    [sym("highs"), sym("i64"), -9187201950435737472],
                    [sym("pat0"), sym("i64"), [sym("*"), sym("c0"), sym("ones")]],
                    [sym("patl"), sym("i64"), [sym("*"), sym("clast"), sym("ones")]],
                    [sym("swar_lim"), sym("i64"), [sym("-"), sym("lim"), 7]],
                    [sym("pos"), sym("i64"), sym("si")]
                ],
                [
                    sym("while"),
                    [sym("<="), sym("pos"), sym("swar_lim")],
                    [
                        sym("let*"),
                        [
                            [sym("x0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("hp"), sym("pos")], sym("pat0")]],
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
                                sym("let*"),
                                [
                                    [
                                        sym("x1"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("load"), sym("i64"), sym("hp"), [sym("+"), sym("pos"), sym("last_idx")]],
                                            sym("patl")
                                        ]
                                    ],
                                    [
                                        sym("hz"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            sym("hz0"),
                                            [
                                                sym("and"),
                                                [sym("and"), [sym("-"), sym("x1"), sym("ones")], [sym("xor"), sym("x1"), -1]],
                                                sym("highs")
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("!="), sym("hz"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("off"), sym("i64"), [sym("shr"), [sym("ctz"), sym("hz")], 3]],
                                            [sym("cand"), sym("i64"), [sym("+"), sym("pos"), sym("off")]]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), sym("cand")]], sym("c0")],
                                                [
                                                    sym("=="),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("cand"), sym("last_idx")]]
                                                    ],
                                                    sym("clast")
                                                ]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("ok"), sym("i64"), 1], [sym("k"), sym("i64"), 1]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("nlen"), 2],
                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cand"), 3]]]
                                                ],
                                                [
                                                    sym("while"),
                                                    [sym("<="), [sym("+"), sym("k"), 8], sym("last_idx")],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("!="),
                                                            [sym("load"), sym("i64"), sym("hp"), [sym("+"), sym("cand"), sym("k")]],
                                                            [sym("load"), sym("i64"), sym("np"), sym("k")]
                                                        ],
                                                        [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                                    ],
                                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("ok"), 0],
                                                    [
                                                        sym("while"),
                                                        [sym("<"), sym("k"), sym("last_idx")],
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("!="),
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("cand"), sym("k")]]],
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), sym("k")]]
                                                            ],
                                                            [sym("progn"), [sym("set!"), sym("ok"), 0], [sym("break")]]
                                                        ],
                                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("ok"), 0],
                                                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cand"), 3]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("hz"), [sym("and"), sym("hz"), [sym("-"), sym("hz"), 1]]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 8]]
                ],
                [sym("if"), [sym(">"), sym("pos"), sym("lim")], [sym("ret"), [sym("i64->val"), -8]]],
                [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("pos"), sym("lim"), sym("nlen")]
            ]
        ]
    ]

# Part 7a of the Group C slice/string routine bundle: `rt_w1d_string_find_dispatch`.
# local
def xa_air_rt_w1d_slice_part_07a():
    return [
        [
            sym("routine"),
            "rt_w1d_string_find_dispatch",
            [
                [sym("wh"), sym("i64")],
                [sym("wn"), sym("i64")],
                [sym("si"), sym("i64")],
                [sym("nlen"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 6]],
                    [sym("lim"), sym("i64"), [sym("-"), sym("hlen"), sym("nlen")]]
                ],
                [sym("if"), [sym(">"), sym("si"), sym("lim")], [sym("ret"), [sym("i64->val"), -8]]],
                [
                    sym("let"),
                    [
                        [sym("hp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wh"), 14]]],
                        [sym("np"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wn"), 14]]],
                        [sym("span"), sym("i64"), [sym("-"), sym("lim"), sym("si")]]
                    ],
                    [
                        sym("impl"),
                        [
                            sym("x86-64"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">="), sym("span"), 31],
                                    [
                                        sym("!="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ]
                                ],
                                [sym("tailcall"), "rt_w1d_sfind_avx2", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("span"), 15],
                                [sym("tailcall"), "rt_w1d_sfind_sse2", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("lim"), 15],
                                [
                                    sym("let*"),
                                    [
                                        [sym("last0"), sym("i64"), [sym("-"), sym("lim"), 15]],
                                        [
                                            sym("vc0"),
                                            [sym("vec"), sym("i8"), 16],
                                            [
                                                sym("vbcast"),
                                                [sym("vec"), sym("i8"), 16],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0]]
                                            ]
                                        ],
                                        [
                                            sym("vcl"),
                                            [sym("vec"), sym("i8"), 16],
                                            [
                                                sym("vbcast"),
                                                [sym("vec"), sym("i8"), 16],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), [sym("-"), sym("nlen"), 1]]]
                                            ]
                                        ],
                                        [
                                            sym("m"),
                                            sym("i64"),
                                            [
                                                sym("shr"),
                                                [
                                                    sym("and"),
                                                    [
                                                        sym("vmask"),
                                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hp"), sym("last0")], sym("vc0")]
                                                    ],
                                                    [
                                                        sym("vmask"),
                                                        [
                                                            sym("veq"),
                                                            [
                                                                sym("vload"),
                                                                [sym("vec"), sym("i8"), 16],
                                                                sym("hp"),
                                                                [sym("+"), sym("last0"), [sym("-"), sym("nlen"), 1]]
                                                            ],
                                                            sym("vcl")
                                                        ]
                                                    ]
                                                ],
                                                [sym("-"), sym("si"), sym("last0")]
                                            ]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("m"), 0], [sym("ret"), [sym("i64->val"), -8]]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("nlen"), 2],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("si"), [sym("ctz"), sym("m")]], 3]]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<="), sym("nlen"), 16],
                                        [
                                            sym("progn"),
                                            [
                                                sym("while"),
                                                [sym("!="), sym("m"), 0],
                                                [
                                                    sym("let"),
                                                    [[sym("cand"), sym("ptr"), [sym("ptr+"), sym("hp"), [sym("+"), sym("si"), [sym("ctz"), sym("m")]]]]],
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("nlen"), 3],
                                                            [
                                                                sym("=="),
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("cand"), 1]],
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 1]]
                                                            ],
                                                            [
                                                                sym("if"),
                                                                [sym("<="), sym("nlen"), 7],
                                                                [
                                                                    sym("and"),
                                                                    [
                                                                        sym("=="),
                                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("cand"), 0]],
                                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("np"), 0]]
                                                                    ],
                                                                    [
                                                                        sym("=="),
                                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("cand"), [sym("-"), sym("nlen"), 4]]],
                                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("np"), [sym("-"), sym("nlen"), 4]]]
                                                                    ]
                                                                ],
                                                                [
                                                                    sym("and"),
                                                                    [sym("=="), [sym("load"), sym("i64"), sym("cand"), 0], [sym("load"), sym("i64"), sym("np"), 0]],
                                                                    [
                                                                        sym("=="),
                                                                        [sym("load"), sym("i64"), sym("cand"), [sym("-"), sym("nlen"), 8]],
                                                                        [sym("load"), sym("i64"), sym("np"), [sym("-"), sym("nlen"), 8]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        [
                                                            sym("ret"),
                                                            [
                                                                sym("fix-word"),
                                                                [sym("shl"), [sym("-"), [sym("ptr->i64"), sym("cand")], [sym("ptr->i64"), sym("hp")]], 3]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1]]]
                                            ],
                                            [sym("ret"), [sym("i64->val"), -8]]
                                        ]
                                    ],
                                    [
                                        sym("tailcall"),
                                        "rt_w1d_sfind_verify_resume",
                                        sym("hp"),
                                        sym("np"),
                                        sym("si"),
                                        sym("lim"),
                                        sym("nlen"),
                                        sym("m"),
                                        16
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("span"), 7],
                                [sym("tailcall"), "rt_w1d_sfind_tail8", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                            ],
                            [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                        ],
                        [
                            sym("aarch64"),
                            [
                                sym("if"),
                                [sym(">="), sym("span"), 15],
                                [sym("tailcall"), "rt_w1d_sfind_neon", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("span"), 7],
                                [sym("tailcall"), "rt_w1d_sfind_tail8", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                            ],
                            [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                        ],
                        [
                            sym("portable"),
                            [sym("tailcall"), "rt_w1d_sfind_swar", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 7b of the Group C slice/string routine bundle: `rt_b_string_find`.
# local
def xa_air_rt_w1d_slice_part_07b():
    return [
        [
            sym("routine"),
            "rt_b_string_find",
            [[sym("hay"), sym("val")], [sym("needle"), sym("val")], [sym("start"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hay")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("needle")]],
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("start")]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [sym("or"), [sym("or"), [sym("xor"), sym("wh"), 2], [sym("xor"), sym("wn"), 2]], sym("ws")],
                            7
                        ],
                        0
                    ],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("or"), [sym("!="), [sym("and"), sym("wh"), 7], 2], [sym("!="), [sym("and"), sym("wn"), 7], 2]],
                            [sym("tailcall"), "rt_w1d_err_not_str_val"]
                        ],
                        [sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("tailcall"),
                        "rt_w1d_string_find_sb",
                        [sym("i64->val"), sym("wh")],
                        [sym("i64->val"), sym("wn")],
                        [sym("i64->val"), sym("ws")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("si"), sym("i64"), [sym("sar"), sym("ws"), 3]],
                        [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wn")], 6]]
                    ],
                    [sym("if"), [sym("<"), sym("si"), 0], [sym("set!"), sym("si"), 0]],
                    [
                        sym("if"),
                        [sym("=="), sym("nlen"), 1],
                        [
                            sym("let"),
                            [[sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 6]]],
                            [sym("if"), [sym(">="), sym("si"), sym("hlen")], [sym("ret"), [sym("i64->val"), -8]]],
                            [
                                sym("let"),
                                [
                                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wh"), 14]]],
                                    [
                                        sym("target"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wn")], 14]]
                                    ]
                                ],
                                [
                                    sym("impl"),
                                    [
                                        sym("x86-64"),
                                        [
                                            sym("if"),
                                            [sym(">="), sym("hlen"), 16],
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
                                                        [sym(">="), [sym("-"), sym("hlen"), sym("si")], 64],
                                                        [
                                                            sym("!="),
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                                            0
                                                        ]
                                                    ],
                                                    [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("si"), sym("hlen"), sym("target")]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("<="), [sym("+"), sym("si"), 16], sym("hlen")],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("m0"),
                                                                sym("i64"),
                                                                [
                                                                    sym("vmask"),
                                                                    [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("si")], sym("vt")]
                                                                ]
                                                            ]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("!="), sym("m0"), 0],
                                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("si"), [sym("ctz"), sym("m0")]], 3]]]
                                                        ],
                                                        [
                                                            sym("let"),
                                                            [
                                                                [sym("p"), sym("i64"), [sym("+"), sym("si"), 16]],
                                                                [sym("cap"), sym("i64"), [sym("+"), sym("si"), 272]]
                                                            ],
                                                            [sym("if"), [sym(">"), sym("cap"), sym("hlen")], [sym("set!"), sym("cap"), sym("hlen")]],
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
                                                            [sym("if"), [sym("=="), sym("p"), sym("hlen")], [sym("ret"), [sym("i64->val"), -8]]],
                                                            [
                                                                sym("if"),
                                                                [sym("<"), [sym("-"), sym("hlen"), sym("p")], 16],
                                                                [
                                                                    sym("let*"),
                                                                    [
                                                                        [sym("last"), sym("i64"), [sym("-"), sym("hlen"), 16]],
                                                                        [
                                                                            sym("mt"),
                                                                            sym("i64"),
                                                                            [
                                                                                sym("shr"),
                                                                                [
                                                                                    sym("vmask"),
                                                                                    [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")], sym("vt")]
                                                                                ],
                                                                                [sym("-"), sym("p"), sym("last")]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    [
                                                                        sym("ret"),
                                                                        [
                                                                            sym("if"),
                                                                            [sym("!="), sym("mt"), 0],
                                                                            [sym("fix-word"), [sym("shl"), [sym("+"), sym("p"), [sym("ctz"), sym("mt")]], 3]],
                                                                            [sym("i64->val"), -8]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p"), sym("hlen"), sym("target")]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [sym("last"), sym("i64"), [sym("-"), sym("hlen"), 16]],
                                                        [
                                                            sym("mt"),
                                                            sym("i64"),
                                                            [
                                                                sym("shr"),
                                                                [
                                                                    sym("vmask"),
                                                                    [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")], sym("vt")]
                                                                ],
                                                                [sym("-"), sym("si"), sym("last")]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("ret"),
                                                        [
                                                            sym("if"),
                                                            [sym("!="), sym("mt"), 0],
                                                            [sym("fix-word"), [sym("shl"), [sym("+"), sym("si"), [sym("ctz"), sym("mt")]], 3]],
                                                            [sym("i64->val"), -8]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">="), [sym("-"), sym("hlen"), sym("si")], 8],
                                            [sym("tailcall"), "rt_w1x_find_byte_sse", sym("sp"), sym("si"), sym("hlen"), sym("target")]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("si"), sym("hlen")],
                                            [
                                                sym("if"),
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("si")]],
                                                    sym("target")
                                                ],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("si"), 3]]]
                                            ],
                                            [sym("set!"), sym("si"), [sym("+"), sym("si"), 1]]
                                        ],
                                        [sym("ret"), [sym("i64->val"), -8]]
                                    ],
                                    [
                                        sym("portable"),
                                        [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("si"), sym("hlen"), sym("target")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("nlen"), 0],
                        [
                            sym("ret"),
                            [
                                sym("if"),
                                [sym(">"), sym("si"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 6]],
                                [sym("i64->val"), -8],
                                [sym("fix-word"), [sym("shl"), sym("si"), 3]]
                            ]
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_string_find_dispatch", sym("wh"), sym("wn"), sym("si"), sym("nlen")]
                ]
            ]
        ]
    ]

# Returns Wave 1 Data zero-copy string slice routines (slice, ref, eq, conversions)
# along with range-based string equality, search, and join utilities.
def xa_air_rt_w1d_slice_routines():
    return xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_slice_part_01(),
            xa_air_rt_w1d_slice_part_02(),
            xa_air_rt_w1d_slice_part_03(),
            xa_air_rt_w1d_slice_part_04a(),
            xa_air_rt_w1d_slice_part_04b(),
            xa_air_rt_w1d_slice_part_05(),
            xa_air_rt_w1d_slice_part_06a(),
            xa_air_rt_w1d_slice_part_06b(),
            xa_air_rt_w1d_slice_part_07a(),
            xa_air_rt_w1d_slice_part_07b()
        ]
    )

# Part 1 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
# `rt_w1d_sha256_block` .. `rt_w1d_sha_final` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_crypto_part_01():
    return [
        [
            sym("routine"),
            "rt_w1d_sha256_block",
            [[sym("st"), sym("ptr")], [sym("blk"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0], 0],
                [sym("tailcall"), "rt_sha256_blocks_shani", sym("st"), sym("blk"), 1],
                [sym("tailcall"), "rt_w1d_sha256_blocks_scalar", sym("st"), sym("blk"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sha_init",
            [[sym("st"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("memcpy"), sym("st"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]]], 32],
            [sym("store"), sym("i64"), sym("st"), 32, 0]
        ],
        [
            sym("routine"),
            "rt_w1d_sha_update",
            [[sym("st"), sym("ptr")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tot0"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32]],
                    [sym("fill"), sym("i64"), [sym("and"), sym("tot0"), 63]],
                    [sym("pos"), sym("i64"), 0],
                    [sym("sbuf"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("st")], 40]]
                ],
                [sym("store"), sym("i64"), sym("st"), 32, [sym("+"), sym("tot0"), sym("n")]],
                [
                    sym("if"),
                    [sym("and"), [sym(">"), sym("fill"), 0], [sym(">="), [sym("+"), sym("fill"), sym("n")], 64]],
                    [
                        sym("let"),
                        [[sym("need"), sym("i64"), [sym("-"), 64, sym("fill")]]],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("sbuf"), sym("fill")]],
                            [sym("i64->ptr"), sym("buf")],
                            sym("need")
                        ],
                        [sym("call-void"), "rt_w1d_sha256_block", sym("st"), sym("sbuf")],
                        [sym("set!"), sym("pos"), sym("need")],
                        [sym("set!"), sym("fill"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("n"), sym("pos")],
                    [
                        sym("let"),
                        [[sym("rem_b"), sym("i64"), [sym("shr"), [sym("-"), sym("n"), sym("pos")], 6]]],
                        [
                            sym("if"),
                            [sym(">"), sym("rem_b"), 0],
                            [
                                sym("let"),
                                [[sym("end_p"), sym("i64"), [sym("+"), sym("pos"), [sym("shl"), sym("rem_b"), 6]]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0], 0],
                                    [
                                        sym("call-void"),
                                        "rt_sha256_blocks_shani",
                                        sym("st"),
                                        [sym("+"), sym("buf"), sym("pos")],
                                        sym("rem_b")
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_sha256_blocks_scalar",
                                        sym("st"),
                                        [sym("+"), sym("buf"), sym("pos")],
                                        sym("rem_b")
                                    ]
                                ],
                                [sym("set!"), sym("pos"), sym("end_p")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("pos")]]],
                    [
                        sym("if"),
                        [sym(">"), sym("rem"), 0],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("sbuf"), sym("fill")]],
                            [sym("i64->ptr"), [sym("+"), sym("buf"), sym("pos")]],
                            sym("rem")
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sha_final",
            [[sym("st"), sym("ptr")], [sym("out32"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tot"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32]],
                    [sym("fill"), sym("i64"), [sym("and"), sym("tot"), 63]],
                    [sym("sbuf"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("st")], 40]],
                    [sym("sptr"), sym("ptr"), [sym("i64->ptr"), sym("sbuf")]]
                ],
                [sym("store"), sym("i8"), sym("sptr"), sym("fill"), [sym("trunc"), sym("i8"), 128]],
                [sym("set!"), sym("fill"), [sym("+"), sym("fill"), 1]],
                [
                    sym("if"),
                    [sym(">"), sym("fill"), 56],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("<"), sym("fill"), 64],
                            [
                                sym("memset"),
                                [sym("i64->ptr"), [sym("+"), sym("sbuf"), sym("fill")]],
                                [sym("trunc"), sym("i8"), 0],
                                [sym("-"), 64, sym("fill")]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_sha256_block", sym("st"), sym("sbuf")],
                        [sym("set!"), sym("fill"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("fill"), 56],
                    [
                        sym("memset"),
                        [sym("i64->ptr"), [sym("+"), sym("sbuf"), sym("fill")]],
                        [sym("trunc"), sym("i8"), 0],
                        [sym("-"), 56, sym("fill")]
                    ]
                ],
                [sym("store"), sym("i64"), sym("sptr"), 56, [sym("bswap64"), [sym("shl"), sym("tot"), 3]]],
                [sym("call-void"), "rt_w1d_sha256_block", sym("st"), sym("sbuf")],
                [
                    sym("let"),
                    [[sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out32")]]],
                    [sym("store"), sym("i32"), sym("op"), 0, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 0]]],
                    [sym("store"), sym("i32"), sym("op"), 4, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 4]]],
                    [sym("store"), sym("i32"), sym("op"), 8, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 8]]],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        12,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 12]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        16,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 16]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        20,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 20]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        24,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 24]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        28,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 28]]
                    ]
                ]
            ]
        ]
    ]

# Part 2 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
# `rt_sha256_raw` .. `rt_b_sha256` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_crypto_part_02():
    return [
        [
            sym("routine"),
            "rt_sha256_raw",
            [[sym("msg_ptr"), sym("i64")], [sym("mlen"), sym("i64")], [sym("out32_ptr"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("scratch"), sym("ptr"), [sym("alloca"), 96]],
                    [sym("st"), sym("ptr"), sym("scratch")],
                    [sym("blk"), sym("ptr"), [sym("ptr+"), sym("scratch"), 32]],
                    [sym("h0p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]]]],
                    [
                        sym("shani"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ],
                    [sym("pos"), sym("i64"), 0]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("st"),
                    0,
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("h0p"), 0]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("st"),
                    16,
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("h0p"), 16]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("mlen"), 64],
                    [
                        sym("let"),
                        [[sym("nblks"), sym("i64"), [sym("shr"), sym("mlen"), 6]]],
                        [
                            sym("if"),
                            [sym("!="), sym("shani"), 0],
                            [sym("call-void"), "rt_sha256_blocks_shani", sym("st"), sym("msg_ptr"), sym("nblks")],
                            [sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("st"), sym("msg_ptr"), sym("nblks")]
                        ],
                        [sym("set!"), sym("pos"), [sym("shl"), sym("nblks"), 6]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("rem"), sym("i64"), [sym("-"), sym("mlen"), sym("pos")]],
                        [sym("mptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("msg_ptr"), sym("pos")]]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<="), [sym("+"), sym("i"), 8], sym("rem")],
                        [sym("store"), sym("i64"), sym("blk"), sym("i"), [sym("load"), sym("i64"), sym("mptr"), sym("i")]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("rem"), 56],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("blk"), 56, 0],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("rem")],
                                [sym("store"), sym("i8"), sym("blk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [sym("store"), sym("i8"), sym("blk"), sym("rem"), [sym("trunc"), sym("i8"), 128]],
                            [
                                sym("if"),
                                [sym("!="), sym("shani"), 0],
                                [sym("call-void"), "rt_sha256_blocks_shani", sym("st"), [sym("ptr->i64"), sym("blk")], 1],
                                [sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("st"), [sym("ptr->i64"), sym("blk")], 1]
                            ],
                            [sym("store"), sym("i64"), sym("blk"), 0, 0],
                            [sym("store"), sym("i64"), sym("blk"), 8, 0],
                            [sym("store"), sym("i64"), sym("blk"), 16, 0],
                            [sym("store"), sym("i64"), sym("blk"), 24, 0],
                            [sym("store"), sym("i64"), sym("blk"), 32, 0],
                            [sym("store"), sym("i64"), sym("blk"), 40, 0],
                            [sym("store"), sym("i64"), sym("blk"), 48, 0]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("let"),
                                [[sym("z"), sym("i64"), sym("i")]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("z"), 56],
                                    [sym("store"), sym("i64"), sym("blk"), sym("z"), 0],
                                    [sym("set!"), sym("z"), [sym("+"), sym("z"), 8]]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("rem")],
                                [sym("store"), sym("i8"), sym("blk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [sym("store"), sym("i8"), sym("blk"), sym("rem"), [sym("trunc"), sym("i8"), 128]]
                        ]
                    ],
                    [sym("store"), sym("i64"), sym("blk"), 56, [sym("bswap64"), [sym("shl"), sym("mlen"), 3]]],
                    [
                        sym("if"),
                        [sym("!="), sym("shani"), 0],
                        [sym("call-void"), "rt_sha256_blocks_shani", sym("st"), [sym("ptr->i64"), sym("blk")], 1],
                        [sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("st"), [sym("ptr->i64"), sym("blk")], 1]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out32_ptr")]]],
                    [sym("store"), sym("i32"), sym("op"), 0, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 0]]],
                    [sym("store"), sym("i32"), sym("op"), 4, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 4]]],
                    [sym("store"), sym("i32"), sym("op"), 8, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 8]]],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        12,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 12]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        16,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 16]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        20,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 20]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        24,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 24]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        28,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 28]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("base"), sym("i64"), [sym("ptr->i64"), sym("scratch")]], [sym("wi"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("wi"), 96],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("wi")]], 0, 0],
                        [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 8]]
                    ]
                ],
                [sym("fence")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_sha256",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("let"),
                        [
                            [
                                sym("slen0"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("slen0"), 6]]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("hp0"), sym("i64"), [sym("hp-get")]],
                        [sym("lim"), sym("i64"), [sym("hl-get")]],
                        [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 56]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                            [sym("u>="), sym("nxt"), sym("hp0")],
                            [sym("u<="), sym("nxt"), sym("lim")]
                        ],
                        [
                            sym("progn"),
                            [sym("hp-set"), sym("nxt")],
                            [
                                sym("let*"),
                                [
                                    [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]],
                                    [sym("os"), sym("i64"), [sym("-"), sym("ws"), 2]],
                                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8]]
                                ],
                                [sym("store"), sym("i64"), sym("op"), 0, 14352],
                                [sym("store"), sym("i64"), sym("op"), 8, 32],
                                [sym("store"), sym("i64"), sym("op"), 48, 0],
                                [
                                    sym("call-void"),
                                    "rt_sha256_raw",
                                    [sym("+"), sym("os"), 16],
                                    sym("slen"),
                                    [sym("+"), sym("hp0"), 16]
                                ],
                                [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp0"), 2]]]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 32]],
                            [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8]],
                            [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                        ],
                        [
                            sym("call-void"),
                            "rt_sha256_raw",
                            [sym("+"), sym("os"), 16],
                            sym("slen"),
                            [sym("+"), sym("oo"), 16]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Piece 1 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
# nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
# local
def xa_air_rt_w1d_hmac_sha256_raw_piece_1():
    return [
        sym("let*"),
        [
            [sym("scratch"), sym("ptr"), [sym("alloca"), 288]],
            [
                sym("shani"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("klen"), 32],
            [
                sym("let*"),
                [
                    [sym("kptr"), sym("ptr"), [sym("i64->ptr"), sym("kp")]],
                    [sym("k0"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 0]],
                    [sym("k1"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 8]],
                    [sym("k2"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 16]],
                    [sym("k3"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 24]],
                    [sym("hcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_hmac_consts"]]]],
                    [
                        sym("ip16"),
                        [sym("vec"), sym("i8"), 16],
                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 0]
                    ],
                    [
                        sym("op16"),
                        [sym("vec"), sym("i8"), 16],
                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 16]
                    ]
                ],
                [sym("store"), sym("i64"), sym("scratch"), 32, [sym("xor"), sym("k0"), 3906369333256140342]],
                [sym("store"), sym("i64"), sym("scratch"), 40, [sym("xor"), sym("k1"), 3906369333256140342]],
                [sym("store"), sym("i64"), sym("scratch"), 48, [sym("xor"), sym("k2"), 3906369333256140342]],
                [sym("store"), sym("i64"), sym("scratch"), 56, [sym("xor"), sym("k3"), 3906369333256140342]],
                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 64, sym("ip16")],
                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 80, sym("ip16")],
                [sym("store"), sym("i64"), sym("scratch"), 160, [sym("xor"), sym("k0"), 6655295901103053916]],
                [sym("store"), sym("i64"), sym("scratch"), 168, [sym("xor"), sym("k1"), 6655295901103053916]],
                [sym("store"), sym("i64"), sym("scratch"), 176, [sym("xor"), sym("k2"), 6655295901103053916]],
                [sym("store"), sym("i64"), sym("scratch"), 184, [sym("xor"), sym("k3"), 6655295901103053916]],
                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 192, sym("op16")],
                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 208, sym("op16")]
            ],
            [
                sym("if"),
                [sym(">"), sym("klen"), 64],
                [
                    sym("progn"),
                    [
                        sym("call-void"),
                        "rt_sha256_raw",
                        sym("kp"),
                        sym("klen"),
                        [sym("+"), [sym("ptr->i64"), sym("scratch")], 32]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("k0"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 32]],
                            [sym("k1"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 40]],
                            [sym("k2"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 48]],
                            [sym("k3"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 56]],
                            [sym("hcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_hmac_consts"]]]]
                        ],
                        [sym("store"), sym("i64"), sym("scratch"), 32, [sym("xor"), sym("k0"), 3906369333256140342]],
                        [sym("store"), sym("i64"), sym("scratch"), 40, [sym("xor"), sym("k1"), 3906369333256140342]],
                        [sym("store"), sym("i64"), sym("scratch"), 48, [sym("xor"), sym("k2"), 3906369333256140342]],
                        [sym("store"), sym("i64"), sym("scratch"), 56, [sym("xor"), sym("k3"), 3906369333256140342]],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ip16"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 0]
                                ],
                                [
                                    sym("op16"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 16]
                                ]
                            ],
                            [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 64, sym("ip16")],
                            [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 80, sym("ip16")],
                            [sym("store"), sym("i64"), sym("scratch"), 160, [sym("xor"), sym("k0"), 6655295901103053916]],
                            [sym("store"), sym("i64"), sym("scratch"), 168, [sym("xor"), sym("k1"), 6655295901103053916]],
                            [sym("store"), sym("i64"), sym("scratch"), 176, [sym("xor"), sym("k2"), 6655295901103053916]],
                            [sym("store"), sym("i64"), sym("scratch"), 184, [sym("xor"), sym("k3"), 6655295901103053916]],
                            [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 192, sym("op16")],
                            [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 208, sym("op16")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("kptr"), sym("ptr"), [sym("i64->ptr"), sym("kp")]],
                        [sym("ipad"), sym("ptr"), [sym("ptr+"), sym("scratch"), 32]],
                        [sym("opad"), sym("ptr"), [sym("ptr+"), sym("scratch"), 160]],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<="), [sym("+"), sym("i"), 8], sym("klen")],
                        [sym("store"), sym("i64"), sym("ipad"), sym("i"), [sym("load"), sym("i64"), sym("kptr"), sym("i")]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                    ],
                    [
                        sym("let"),
                        [[sym("z"), sym("i64"), sym("i")]],
                        [
                            sym("while"),
                            [sym("<"), sym("z"), 64],
                            [sym("store"), sym("i64"), sym("ipad"), sym("z"), 0],
                            [sym("set!"), sym("z"), [sym("+"), sym("z"), 8]]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("klen")],
                        [sym("store"), sym("i8"), sym("ipad"), sym("i"), [sym("load"), sym("i8"), sym("kptr"), sym("i")]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("let"),
                        [[sym("j"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), 8],
                            [
                                sym("let"),
                                [[sym("kw"), sym("i64"), [sym("loadx"), sym("i64"), sym("ipad"), sym("j"), 8, 0]]],
                                [
                                    sym("storex"),
                                    sym("i64"),
                                    sym("ipad"),
                                    sym("j"),
                                    8,
                                    0,
                                    [sym("xor"), sym("kw"), 3906369333256140342]
                                ],
                                [
                                    sym("storex"),
                                    sym("i64"),
                                    sym("opad"),
                                    sym("j"),
                                    8,
                                    0,
                                    [sym("xor"), sym("kw"), 6655295901103053916]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("let"),
            [[sym("h0p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]]]]],
            [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16],
                sym("scratch"),
                0,
                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("h0p"), 0]
            ],
            [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16],
                sym("scratch"),
                16,
                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("h0p"), 16]
            ]
        ]
    ]

# Piece 2 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
# nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
# local
def xa_air_rt_w1d_hmac_sha256_raw_piece_2():
    return [
        [
            sym("if"),
            [sym("<"), sym("mlen"), 56],
            [
                sym("let"),
                [
                    [sym("mptr"), sym("ptr"), [sym("i64->ptr"), sym("mp")]],
                    [sym("mblk"), sym("ptr"), [sym("ptr+"), sym("scratch"), 96]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("i"), 8], sym("mlen")],
                    [sym("store"), sym("i64"), sym("mblk"), sym("i"), [sym("load"), sym("i64"), sym("mptr"), sym("i")]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [
                    sym("let"),
                    [[sym("z"), sym("i64"), sym("i")]],
                    [
                        sym("while"),
                        [sym("<"), sym("z"), 56],
                        [sym("store"), sym("i64"), sym("mblk"), sym("z"), 0],
                        [sym("set!"), sym("z"), [sym("+"), sym("z"), 8]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("mlen")],
                    [sym("store"), sym("i8"), sym("mblk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("store"), sym("i8"), sym("mblk"), sym("mlen"), [sym("trunc"), sym("i8"), 128]],
                [
                    sym("store"),
                    sym("i64"),
                    sym("scratch"),
                    152,
                    [sym("bswap64"), [sym("shl"), [sym("+"), 64, sym("mlen")], 3]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("shani"), 0],
                    [
                        sym("call-void"),
                        "rt_sha256_blocks_shani",
                        sym("scratch"),
                        [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                        2
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_sha256_blocks_scalar",
                        sym("scratch"),
                        [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                        2
                    ]
                ]
            ],
            [
                sym("progn"),
                [
                    sym("if"),
                    [sym("!="), sym("shani"), 0],
                    [
                        sym("call-void"),
                        "rt_sha256_blocks_shani",
                        sym("scratch"),
                        [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                        1
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_sha256_blocks_scalar",
                        sym("scratch"),
                        [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                        1
                    ]
                ],
                [
                    sym("let"),
                    [[sym("pos"), sym("i64"), 0]],
                    [
                        sym("if"),
                        [sym(">="), sym("mlen"), 64],
                        [
                            sym("let"),
                            [[sym("nblks"), sym("i64"), [sym("shr"), sym("mlen"), 6]]],
                            [
                                sym("if"),
                                [sym("!="), sym("shani"), 0],
                                [sym("call-void"), "rt_sha256_blocks_shani", sym("scratch"), sym("mp"), sym("nblks")],
                                [sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("scratch"), sym("mp"), sym("nblks")]
                            ],
                            [sym("set!"), sym("pos"), [sym("shl"), sym("nblks"), 6]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("rem"), sym("i64"), [sym("-"), sym("mlen"), sym("pos")]],
                            [sym("mptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("mp"), sym("pos")]]],
                            [sym("mblk"), sym("ptr"), [sym("ptr+"), sym("scratch"), 96]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("i"), 8], sym("rem")],
                            [sym("store"), sym("i64"), sym("mblk"), sym("i"), [sym("load"), sym("i64"), sym("mptr"), sym("i")]],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("rem"), 56],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), sym("mblk"), 56, 0],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("rem")],
                                    [sym("store"), sym("i8"), sym("mblk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [sym("store"), sym("i8"), sym("mblk"), sym("rem"), [sym("trunc"), sym("i8"), 128]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("shani"), 0],
                                    [
                                        sym("call-void"),
                                        "rt_sha256_blocks_shani",
                                        sym("scratch"),
                                        [sym("+"), [sym("ptr->i64"), sym("scratch")], 96],
                                        1
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_sha256_blocks_scalar",
                                        sym("scratch"),
                                        [sym("+"), [sym("ptr->i64"), sym("scratch")], 96],
                                        1
                                    ]
                                ],
                                [sym("store"), sym("i64"), sym("mblk"), 0, 0],
                                [sym("store"), sym("i64"), sym("mblk"), 8, 0],
                                [sym("store"), sym("i64"), sym("mblk"), 16, 0],
                                [sym("store"), sym("i64"), sym("mblk"), 24, 0],
                                [sym("store"), sym("i64"), sym("mblk"), 32, 0],
                                [sym("store"), sym("i64"), sym("mblk"), 40, 0],
                                [sym("store"), sym("i64"), sym("mblk"), 48, 0]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("let"),
                                    [[sym("z"), sym("i64"), sym("i")]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("z"), 56],
                                        [sym("store"), sym("i64"), sym("mblk"), sym("z"), 0],
                                        [sym("set!"), sym("z"), [sym("+"), sym("z"), 8]]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("rem")],
                                    [sym("store"), sym("i8"), sym("mblk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [sym("store"), sym("i8"), sym("mblk"), sym("rem"), [sym("trunc"), sym("i8"), 128]]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("mblk"),
                            56,
                            [sym("bswap64"), [sym("shl"), [sym("+"), 64, sym("mlen")], 3]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("shani"), 0],
                            [
                                sym("call-void"),
                                "rt_sha256_blocks_shani",
                                sym("scratch"),
                                [sym("+"), [sym("ptr->i64"), sym("scratch")], 96],
                                1
                            ],
                            [
                                sym("call-void"),
                                "rt_w1d_sha256_blocks_scalar",
                                sym("scratch"),
                                [sym("+"), [sym("ptr->i64"), sym("scratch")], 96],
                                1
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("store"),
            sym("i32"),
            sym("scratch"),
            224,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 0]]
        ],
        [
            sym("store"),
            sym("i32"),
            sym("scratch"),
            228,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 4]]
        ],
        [
            sym("store"),
            sym("i32"),
            sym("scratch"),
            232,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 8]]
        ],
        [
            sym("store"),
            sym("i32"),
            sym("scratch"),
            236,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 12]]
        ],
        [
            sym("store"),
            sym("i32"),
            sym("scratch"),
            240,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 16]]
        ],
        [
            sym("store"),
            sym("i32"),
            sym("scratch"),
            244,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 20]]
        ],
        [
            sym("store"),
            sym("i32"),
            sym("scratch"),
            248,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 24]]
        ],
        [
            sym("store"),
            sym("i32"),
            sym("scratch"),
            252,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 28]]
        ],
        [
            sym("let"),
            [
                [sym("hcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_hmac_consts"]]]],
                [sym("h0p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]]]]
            ],
            [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16],
                sym("scratch"),
                256,
                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 32]
            ],
            [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16],
                sym("scratch"),
                272,
                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 48]
            ],
            [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16],
                sym("scratch"),
                0,
                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("h0p"), 0]
            ],
            [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16],
                sym("scratch"),
                16,
                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("h0p"), 16]
            ]
        ],
        [
            sym("if"),
            [sym("!="), sym("shani"), 0],
            [
                sym("call-void"),
                "rt_sha256_blocks_shani",
                sym("scratch"),
                [sym("+"), [sym("ptr->i64"), sym("scratch")], 160],
                2
            ],
            [
                sym("call-void"),
                "rt_w1d_sha256_blocks_scalar",
                sym("scratch"),
                [sym("+"), [sym("ptr->i64"), sym("scratch")], 160],
                2
            ]
        ],
        [
            sym("let"),
            [[sym("op"), sym("ptr"), [sym("i64->ptr"), sym("outp")]]],
            [
                sym("store"),
                sym("i32"),
                sym("op"),
                0,
                [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 0]]
            ],
            [
                sym("store"),
                sym("i32"),
                sym("op"),
                4,
                [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 4]]
            ],
            [
                sym("store"),
                sym("i32"),
                sym("op"),
                8,
                [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 8]]
            ],
            [
                sym("store"),
                sym("i32"),
                sym("op"),
                12,
                [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 12]]
            ],
            [
                sym("store"),
                sym("i32"),
                sym("op"),
                16,
                [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 16]]
            ],
            [
                sym("store"),
                sym("i32"),
                sym("op"),
                20,
                [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 20]]
            ],
            [
                sym("store"),
                sym("i32"),
                sym("op"),
                24,
                [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 24]]
            ],
            [
                sym("store"),
                sym("i32"),
                sym("op"),
                28,
                [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 28]]
            ]
        ],
        [
            sym("let"),
            [[sym("base"), sym("i64"), [sym("ptr->i64"), sym("scratch")]], [sym("wi"), sym("i64"), 0]],
            [
                sym("while"),
                [sym("<"), sym("wi"), 288],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("wi")]], 0, 0],
                [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 8]]
            ]
        ],
        [sym("fence")]
    ]

# Rebuilds the oversized `rt_hmac_sha256_raw` routine form from inline quoted heads and same-shard
# pieces so no helper exceeds the function size cap; the result is `equal` to the original.
# local
def xa_air_rt_w1d_hmac_sha256_raw_form():
    return xa_air_rt_w1d_concat(
        [
            [
                sym("routine"),
                "rt_hmac_sha256_raw",
                [
                    [sym("kp"), sym("i64")],
                    [sym("klen"), sym("i64")],
                    [sym("mp"), sym("i64")],
                    [sym("mlen"), sym("i64")],
                    [sym("outp"), sym("i64")]
                ],
                sym("->"),
                None,
                [sym("attrs"), sym("noguard")]
            ],
            [xa_air_rt_w1d_concat([xa_air_rt_w1d_hmac_sha256_raw_piece_1(), xa_air_rt_w1d_hmac_sha256_raw_piece_2()])]
        ]
    )

# Part 3 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
# `rt_b_hmac_sha256`, verbatim in template order.
# local
def xa_air_rt_w1d_crypto_part_03():
    return [
        [
            sym("routine"),
            "rt_b_hmac_sha256",
            [[sym("key"), sym("val")], [sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wk"), 7], 2], [sym("!="), [sym("and"), sym("wm"), 7], 2]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("let*"),
                        [
                            [
                                sym("klen0"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8]
                            ],
                            [
                                sym("mlen0"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2]], 8]
                            ],
                            [sym("kcost"), sym("i64"), [sym("if"), [sym(">"), sym("klen0"), 64], sym("klen0"), 0]]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 2, [sym("shr"), [sym("+"), sym("kcost"), sym("mlen0")], 6]]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("hp0"), sym("i64"), [sym("hp-get")]],
                        [sym("lim"), sym("i64"), [sym("hl-get")]],
                        [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 56]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                            [sym("u>="), sym("nxt"), sym("hp0")],
                            [sym("u<="), sym("nxt"), sym("lim")]
                        ],
                        [
                            sym("progn"),
                            [sym("hp-set"), sym("nxt")],
                            [
                                sym("let*"),
                                [
                                    [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]],
                                    [sym("ok"), sym("i64"), [sym("-"), sym("wk"), 2]],
                                    [sym("klen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ok")], 8]],
                                    [sym("om"), sym("i64"), [sym("-"), sym("wm"), 2]],
                                    [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om")], 8]]
                                ],
                                [sym("store"), sym("i64"), sym("op"), 0, 14352],
                                [sym("store"), sym("i64"), sym("op"), 8, 32],
                                [sym("store"), sym("i64"), sym("op"), 48, 0],
                                [
                                    sym("call-void"),
                                    "rt_hmac_sha256_raw",
                                    [sym("+"), sym("ok"), 16],
                                    sym("klen"),
                                    [sym("+"), sym("om"), 16],
                                    sym("mlen"),
                                    [sym("+"), sym("hp0"), 16]
                                ],
                                [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp0"), 2]]]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 32]],
                            [sym("ok"), sym("i64"), [sym("-"), [sym("val->i64"), sym("key")], 2]],
                            [sym("klen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ok")], 8]],
                            [sym("om"), sym("i64"), [sym("-"), [sym("val->i64"), sym("msg")], 2]],
                            [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om")], 8]],
                            [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                        ],
                        [
                            sym("call-void"),
                            "rt_hmac_sha256_raw",
                            [sym("+"), sym("ok"), 16],
                            sym("klen"),
                            [sym("+"), sym("om"), 16],
                            sym("mlen"),
                            [sym("+"), sym("oo"), 16]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Returns Wave 1 Data streaming SHA-256 (init, block compression, update, final) and HMAC-SHA256 routines.
def xa_air_rt_w1d_crypto_routines():
    return cons(
        xa_air_rt_w1d_sha256_block_routine(),
        xa_air_rt_w1d_concat(
            [
                xa_air_rt_w1d_crypto_part_01(),
                xa_air_rt_w1d_crypto_part_02(),
                [xa_air_rt_w1d_hmac_sha256_raw_form()],
                xa_air_rt_w1d_crypto_part_03()
            ]
        )
    )

# Boxed `vec-make`, `list-to-vec`, and family-polymorphic `vecx` routines: inline nursery bump fills and
# checked GC-safe paths keeping old-to-young and cross-arena write barriers for boxed vectors.
def xa_air_rt_w1d_vec_make_routines():
    return xa_append_fast(
        xa_air_rt_w1d_vecx_routines(),
        xa_append_fast(
            xa_air_rt_w1d_list_to_vec_routines(),
            [
                [
                    sym("routine"),
                    "rt_w1d_vec_make_slow",
                    [[sym("n"), sym("i64")], [sym("init"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 6], 1]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("n"), 3]]],
                            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                            [sym("wi"), sym("i64"), [sym("val->i64"), sym("init")]],
                            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16]]],
                            [sym("k"), sym("i64"), sym("n")]
                        ],
                        [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 104]],
                        [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("res"),
                                    sym("val"),
                                    [
                                        sym("call"),
                                        "rt_w1x_fill64",
                                        sym("dp"),
                                        sym("n"),
                                        sym("wi"),
                                        [sym("i64->val"), [sym("or"), sym("p"), 5]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym(">"), sym("n"), 0],
                                    [sym("u<"), [sym("-"), [sym("and"), sym("wi"), 7], 1], 6],
                                    [
                                        sym("or"),
                                        [sym("!="), [sym("tc-load"), sym("arena-depth")], 0],
                                        [sym("u>="), [sym("-"), sym("p"), sym("ns")], [sym("-"), sym("ne"), sym("ns")]]
                                    ]
                                ],
                                [sym("call-void"), "rt_rem_slot", [sym("+"), sym("p"), 16], sym("wi")]
                            ],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_vec_make",
                    [[sym("n_v"), sym("val")], [sym("init"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [
                        sym("let"),
                        [[sym("wn"), sym("i64"), [sym("val->i64"), sym("n_v")]]],
                        [sym("if"), [sym("!="), [sym("and"), sym("wn"), 7], 0], [sym("tailcall"), "rt_w1d_err_not_num_val"]],
                        [
                            sym("let"),
                            [[sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3]]],
                            [sym("if"), [sym("u>"), sym("n"), 33554432], [sym("tailcall"), "rt_w1d_err_vsz_val", 33554432]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                    [sym("!="), [sym("tc-load"), sym("arena-depth")], 0]
                                ],
                                [sym("tailcall"), "rt_w1d_vec_make_slow", sym("n"), sym("init")]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("n"), 3]]],
                                    [sym("cur"), sym("i64"), [sym("hp-get")]],
                                    [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]],
                                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u<"), sym("nxt"), sym("cur")],
                                        [sym("u>"), sym("nxt"), [sym("hl-get")]],
                                        [
                                            sym("u>="),
                                            [sym("-"), sym("cur"), sym("ns")],
                                            [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
                                        ]
                                    ],
                                    [sym("tailcall"), "rt_w1d_vec_make_slow", sym("n"), sym("init")]
                                ],
                                [sym("hp-set"), sym("nxt")],
                                [
                                    sym("let"),
                                    [
                                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16]]],
                                        [sym("wi"), sym("i64"), [sym("val->i64"), sym("init")]]
                                    ],
                                    [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 104]],
                                    [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("n"), 24],
                                        [
                                            sym("tailcall"),
                                            "rt_w1x_fill64",
                                            sym("dp"),
                                            sym("n"),
                                            sym("wi"),
                                            [sym("i64->val"), [sym("or"), sym("cur"), 5]]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("k"), sym("i64"), sym("n")]],
                                        [
                                            sym("while"),
                                            [sym(">="), sym("k"), 8],
                                            [sym("store"), sym("i64"), sym("dp"), 0, sym("wi")],
                                            [sym("store"), sym("i64"), sym("dp"), 8, sym("wi")],
                                            [sym("store"), sym("i64"), sym("dp"), 16, sym("wi")],
                                            [sym("store"), sym("i64"), sym("dp"), 24, sym("wi")],
                                            [sym("store"), sym("i64"), sym("dp"), 32, sym("wi")],
                                            [sym("store"), sym("i64"), sym("dp"), 40, sym("wi")],
                                            [sym("store"), sym("i64"), sym("dp"), 48, sym("wi")],
                                            [sym("store"), sym("i64"), sym("dp"), 56, sym("wi")],
                                            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64]],
                                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 8]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">="), sym("k"), 4],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), sym("dp"), 0, sym("wi")],
                                                [sym("store"), sym("i64"), sym("dp"), 8, sym("wi")],
                                                [sym("store"), sym("i64"), sym("dp"), 16, sym("wi")],
                                                [sym("store"), sym("i64"), sym("dp"), 24, sym("wi")],
                                                [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32]],
                                                [sym("set!"), sym("k"), [sym("-"), sym("k"), 4]]
                                            ]
                                        ],
                                        [
                                            sym("while"),
                                            [sym(">"), sym("k"), 0],
                                            [sym("store"), sym("i64"), sym("dp"), 0, sym("wi")],
                                            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8]],
                                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                                        ]
                                    ],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        )
    )

# Windows x64 one-row gather-dot loop of rt_w1d_f32_dots (src/xa_air_rt_w1_data_bytes.aln, kept here for that file's
# size cap): Win64 allocates only xmm0..xmm5, so the x86-64 arm's eight 8-lane accumulators spill and a spilled
# 256-bit value has no lowering. Each row keeps its own two accumulators (the same 16 canonical lanes, f64 reduction
# xa-air-rt-w1d-f32-red-x64 and unfused tail), so every result is bit-identical to the x86-64 arm.
def xa_air_rt_w1d_f32_dots_win():
    return [
        sym("windows"),
        [
            sym("let"),
            [
                [
                    sym("has"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                ],
                [sym("rb4"), sym("i64"), [sym("shl"), sym("rs"), 2]],
                [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16]],
                [sym("i"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("=="), sym("has"), 0],
                [
                    sym("progn"),
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("cnt")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("r"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("idp"), 0],
                                        [sym("+"), sym("start"), sym("i")],
                                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]]
                                    ]
                                ]
                            ],
                            [
                                sym("storex"),
                                sym("f64"),
                                [sym("i64->ptr"), sym("op")],
                                sym("i"),
                                8,
                                0,
                                [
                                    sym("call"),
                                    "rt_w1d_f32_dot32_sc",
                                    sym("qp"),
                                    [sym("+"), sym("fp"), [sym("*"), sym("r"), sym("rb4")]],
                                    sym("dim")
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret")]
                ]
            ],
            [
                sym("while"),
                [sym("<"), sym("i"), sym("cnt")],
                [
                    sym("let*"),
                    [
                        [
                            sym("r0"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("idp"), 0],
                                [sym("+"), sym("start"), sym("i")],
                                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]]
                            ]
                        ],
                        [sym("pa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("r0"), sym("rb4")]]]],
                        [sym("pq"), sym("ptr"), [sym("i64->ptr"), sym("qp")]],
                        [sym("a0"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("a1"), [sym("vec"), sym("f32"), 8], [sym("vzero"), [sym("vec"), sym("f32"), 8]]],
                        [sym("k"), sym("i64"), 0],
                        [sym("da"), sym("f64"), [sym("f"), 0.0]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("lim16")],
                        [
                            sym("set!"),
                            sym("a0"),
                            [
                                sym("vfma"),
                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                sym("a0")
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("a1"),
                            [
                                sym("vfma"),
                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 32],
                                sym("a1")
                            ]
                        ],
                        [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 64]],
                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 16]]
                    ],
                    [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("k"), 8], sym("dim")],
                        [
                            sym("progn"),
                            [
                                sym("set!"),
                                sym("a0"),
                                [
                                    sym("vfma"),
                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                    [sym("vload"), [sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                    sym("a0")
                                ]
                            ],
                            [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 32]],
                            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32]],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ]
                    ],
                    xa_air_rt_w1d_f32_red_x64(sym("a0"), sym("a1"), sym("da")),
                    [sym("vzeroupper")],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("dim")],
                        [
                            sym("set!"),
                            sym("da"),
                            [
                                sym("fadd"),
                                sym("da"),
                                [
                                    sym("fmul"),
                                    [sym("f32->f64"), [sym("load"), sym("f32"), sym("pq"), 0]],
                                    [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 4]],
                        [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4]],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], sym("i"), 8, 0, sym("da")],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ],
            [sym("ret")]
        ]
    ]

# Argument checks and the stepwise heap walk of f32-beam-search.
# local
def xa_air_rt_w1d_beam_search_a():
    return [
        [
            sym("routine"),
            "rt_w1d_beam_search_chk",
            [
                [sym("s"), sym("val")],
                [sym("b_v"), sym("val")],
                [sym("q"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("g"), sym("val")],
                [sym("gb_v"), sym("val")],
                [sym("gs_v"), sym("val")],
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
                    [sym("wg"), sym("i64"), [sym("val->i64"), sym("g")]],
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
                        [sym("!="), [sym("and"), sym("wg"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], -5], 248], 184]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("wg")], [sym("ret"), -1]]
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
                                    [sym("val->i64"), sym("gb_v")],
                                    [sym("or"), [sym("val->i64"), sym("gs_v")], [sym("val->i64"), sym("sl_v")]]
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
                        [sym("gb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("gb_v")], 3]],
                        [sym("gs"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("gs_v")], 3]],
                        [sym("sl"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("sl_v")], 3]],
                        [
                            sym("ns"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 3]
                        ],
                        [sym("nf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], 3]],
                        [sym("ng"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], 3]],
                        [sym("nk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], 3]],
                        [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 11]]],
                        [
                            sym("bend"),
                            sym("i64"),
                            [
                                sym("+"),
                                [sym("+"), sym("b"), 4],
                                [
                                    sym("shl"),
                                    [
                                        sym("+"),
                                        [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]],
                                        [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 16]]
                                    ],
                                    1
                                ]
                            ]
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
                            [sym("<"), sym("gb"), 0],
                            [sym(">"), sym("gb"), sym("ng")],
                            [sym("<"), sym("gs"), 1],
                            [sym(">"), sym("gs"), sym("ng")],
                            [sym("<="), sym("sl"), sym("bend")],
                            [sym(">"), sym("sl"), sym("ns")]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), -1]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("nrow"), sym("i64"), [sym("udiv"), sym("nf"), sym("rs")]],
                            [sym("xs"), sym("i64"), [sym("shl"), [sym("-"), sym("ns"), sym("sl")], 1]],
                            [sym("x1"), sym("i64"), [sym("select"), [sym("<"), sym("xs"), sym("nrow")], sym("xs"), sym("nrow")]]
                        ],
                        [
                            sym("ret"),
                            [
                                sym("select"),
                                [sym("and"), [sym(">"), sym("nk"), 0], [sym("<"), sym("nk"), sym("x1")]],
                                sym("nk"),
                                sym("x1")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_beam_search_run",
            [
                [sym("ws"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("wq"), sym("i64")],
                [sym("wf"), sym("i64")],
                [sym("rs"), sym("i64")],
                [sym("wg"), sym("i64")],
                [sym("gb"), sym("i64")],
                [sym("gs"), sym("i64")],
                [sym("wk"), sym("i64")],
                [sym("sl"), sym("i64")],
                [sym("xmax"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let*"),
                [
                    [sym("sa"), sym("i64"), [sym("+"), sym("ws"), 11]],
                    [sym("ga"), sym("i64"), [sym("+"), sym("wg"), 11]],
                    [sym("ng"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], 3]],
                    [
                        sym("umax"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym(">"), sym("ng"), sym("gb")],
                            [sym("udiv"), [sym("-"), [sym("-"), sym("ng"), sym("gb")], 1], sym("gs")],
                            -1
                        ]
                    ],
                    [
                        sym("k"),
                        sym("i64"),
                        [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8, 0]]
                    ],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("go"), sym("i64"), 1]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], 3], 0],
                        [
                            sym("=="),
                            [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8, 8]],
                            0
                        ],
                        [sym(">="), sym("k"), 1],
                        [
                            sym(">="),
                            [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8, 16]],
                            sym("k")
                        ],
                        [sym("<"), sym("k"), 2147483648]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_beam_pool_run",
                        sym("ws"),
                        sym("b"),
                        sym("wq"),
                        sym("wf"),
                        sym("rs"),
                        sym("wg"),
                        sym("gb"),
                        sym("gs"),
                        sym("umax"),
                        sym("sl"),
                        sym("xmax")
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("go"), 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("uf"),
                                sym("f64"),
                                [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], [sym("-"), sym("b"), 1], 8, 0]
                            ],
                            [sym("u"), sym("i64"), [sym("f64->i64"), sym("uf")]]
                        ],
                        [
                            sym("if"),
                            [sym("f<"), sym("uf"), [sym("f"), 0.0]],
                            [sym("set!"), sym("go"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("!="), [sym("f64->bits"), [sym("i64->f64"), sym("u")]], [sym("f64->bits"), sym("uf")]],
                                        [sym(">"), sym("u"), sym("umax")]
                                    ],
                                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("base"), sym("i64"), [sym("+"), sym("gb"), [sym("*"), sym("u"), sym("gs")]]],
                                        [
                                            sym("cnt"),
                                            sym("i64"),
                                            [
                                                sym("sext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("ga")], sym("base"), 4, 0]
                                            ]
                                        ],
                                        [sym("i"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("<"), sym("cnt"), 0],
                                            [sym(">"), sym("cnt"), 512],
                                            [sym(">"), [sym("+"), [sym("+"), sym("base"), 1], sym("cnt")], sym("ng")]
                                        ],
                                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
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
                                                        [
                                                            sym("loadx"),
                                                            sym("i32"),
                                                            [sym("i64->ptr"), sym("ga")],
                                                            [sym("+"), [sym("+"), sym("base"), 1], sym("i")],
                                                            4,
                                                            0
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("or"), [sym("<"), sym("x"), 0], [sym(">="), sym("x"), sym("xmax")]],
                                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                                            ]
                                        ],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sb"), 2],
                                        [
                                            sym("call-void"),
                                            "rt_w1d_sb_charge",
                                            [sym("+"), 1, [sym("*"), sym("cnt"), [sym("+"), sym("rs"), 1]]]
                                        ]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_beam_step_run",
                                        sym("ws"),
                                        sym("b"),
                                        sym("wq"),
                                        sym("wf"),
                                        sym("rs"),
                                        sym("wg"),
                                        [sym("+"), sym("base"), 1],
                                        sym("cnt"),
                                        sym("wk"),
                                        sym("sl")
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), 1]
            ]
        ]
    ]

# The pool walk of f32-beam-search and its builtin forms.
# local
def xa_air_rt_w1d_beam_search_b():
    return [
        [
            sym("routine"),
            "rt_w1d_pool_stamp",
            [
                [sym("vp"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("st"), sym("i64")],
                [sym("g32"), sym("i64")],
                [sym("idp"), sym("i64")],
                [sym("xmax"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("v"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
                    [sym("ip"), sym("ptr"), [sym("i64->ptr"), sym("idp")]],
                    [sym("w"), sym("i64"), 0],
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
                                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("v"), sym("i"), 4, 0]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("x"), 0], [sym(">="), sym("x"), sym("xmax")]],
                            [sym("ret"), -1]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nw"),
                                    sym("i64"),
                                    [
                                        sym("select"),
                                        [
                                            sym("!="),
                                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("x"), 4, 0]],
                                            sym("g32")
                                        ],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            [sym("storex"), sym("i32"), sym("sp"), sym("x"), 4, 0, [sym("trunc"), sym("i32"), sym("g32")]],
                            [sym("storex"), sym("i32"), sym("ip"), sym("w"), 4, 0, [sym("trunc"), sym("i32"), sym("x")]],
                            [sym("set!"), sym("w"), [sym("+"), sym("w"), sym("nw")]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("w")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_pool_merge",
            [
                [sym("h"), sym("i64")],
                [sym("k"), sym("i64")],
                [sym("rn"), sym("i64")],
                [sym("cur"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("idp"), sym("i64")],
                [sym("w"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("h")]],
                    [sym("n"), sym("i64"), sym("rn")],
                    [sym("c"), sym("i64"), sym("cur")],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("w")],
                    [
                        sym("let"),
                        [[sym("key"), sym("f64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("bp")], sym("i"), 8, 0]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("n"), sym("k")],
                                [sym("f<"), sym("key"), [sym("loadx"), sym("f64"), sym("hp"), [sym("-"), sym("n"), 1], 16, 0]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("j"),
                                        sym("i64"),
                                        [sym("select"), [sym("<"), sym("n"), sym("k")], sym("n"), [sym("-"), sym("n"), 1]]
                                    ],
                                    [sym("q"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("h"), [sym("shl"), sym("j"), 4]]]],
                                    [sym("go"), sym("i64"), 1]
                                ],
                                [
                                    sym("while"),
                                    [sym("and"), [sym("!="), sym("go"), 0], [sym(">"), sym("j"), 0]],
                                    [
                                        sym("let"),
                                        [[sym("pk"), sym("f64"), [sym("load"), sym("f64"), sym("q"), -16]]],
                                        [
                                            sym("if"),
                                            [sym("f>"), sym("pk"), sym("key")],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("f64"), sym("q"), 0, sym("pk")],
                                                [sym("store"), sym("i64"), sym("q"), 8, [sym("load"), sym("i64"), sym("q"), -8]],
                                                [sym("set!"), sym("q"), [sym("ptr+"), sym("q"), -16]],
                                                [sym("set!"), sym("j"), [sym("-"), sym("j"), 1]]
                                            ],
                                            [sym("set!"), sym("go"), 0]
                                        ]
                                    ]
                                ],
                                [sym("store"), sym("f64"), sym("q"), 0, sym("key")],
                                [
                                    sym("store"),
                                    sym("f64"),
                                    sym("q"),
                                    8,
                                    [
                                        sym("i64->f64"),
                                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]]
                                    ]
                                ],
                                [sym("if"), [sym("<"), sym("n"), sym("k")], [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]],
                                [sym("if"), [sym("<"), sym("j"), sym("c")], [sym("set!"), sym("c"), sym("j")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), [sym("or"), [sym("shl"), sym("n"), 32], sym("c")]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_beam_pool_run",
            [
                [sym("ws"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("wq"), sym("i64")],
                [sym("wf"), sym("i64")],
                [sym("rs"), sym("i64")],
                [sym("wg"), sym("i64")],
                [sym("gb"), sym("i64")],
                [sym("gs"), sym("i64")],
                [sym("umax"), sym("i64")],
                [sym("sl"), sym("i64")],
                [sym("xmax"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let*"),
                [
                    [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096]]],
                    [sym("ids"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2048]]],
                    [sym("sa"), sym("i64"), [sym("+"), sym("ws"), 11]],
                    [sym("ga"), sym("i64"), [sym("+"), sym("wg"), 11]],
                    [sym("st"), sym("i64"), [sym("+"), sym("sa"), [sym("shl"), sym("sl"), 3]]],
                    [
                        sym("g32"),
                        sym("i64"),
                        [
                            sym("sext"),
                            sym("i64"),
                            [
                                sym("trunc"),
                                sym("i32"),
                                [
                                    sym("f64->i64"),
                                    [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], [sym("-"), sym("sl"), 1], 8, 0]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("k"),
                        sym("i64"),
                        [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8, 0]]
                    ],
                    [sym("ra"), sym("i64"), [sym("+"), sym("sa"), [sym("shl"), [sym("+"), sym("b"), 4], 3]]],
                    [sym("ng"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], 3]],
                    [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("rn"), sym("i64"), 0],
                    [sym("cur"), sym("i64"), 0],
                    [sym("j"), sym("i64"), 0],
                    [
                        sym("uf"),
                        sym("f64"),
                        [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], [sym("-"), sym("b"), 1], 8, 0]
                    ],
                    [sym("go"), sym("i64"), 1]
                ],
                [sym("call-void"), "rt_w1d_beam_sort_run", sym("ws"), sym("b"), sym("k")],
                [
                    sym("set!"),
                    sym("rn"),
                    [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8, 24]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("rn"), 0], [sym(">"), sym("rn"), sym("k")]],
                    [sym("set!"), sym("rn"), sym("k")]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("rn")],
                    [
                        sym("storex"),
                        sym("f64"),
                        [sym("i64->ptr"), sym("ra")],
                        sym("j"),
                        16,
                        8,
                        [
                            sym("fsub"),
                            [sym("f"), -1.0],
                            [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("ra")], sym("j"), 16, 8]
                        ]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [sym("set!"), sym("cur"), sym("rn")],
                [sym("if"), [sym("f<"), sym("uf"), [sym("f"), 0.0]], [sym("set!"), sym("go"), 0]],
                [
                    sym("while"),
                    [sym("!="), sym("go"), 0],
                    [
                        sym("let"),
                        [[sym("u"), sym("i64"), [sym("f64->i64"), sym("uf")]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), [sym("f64->bits"), [sym("i64->f64"), sym("u")]], [sym("f64->bits"), sym("uf")]],
                                [sym(">"), sym("u"), sym("umax")]
                            ],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("base"), sym("i64"), [sym("+"), sym("gb"), [sym("*"), sym("u"), sym("gs")]]],
                                [
                                    sym("cnt"),
                                    sym("i64"),
                                    [
                                        sym("sext"),
                                        sym("i64"),
                                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("ga")], sym("base"), 4, 0]
                                    ]
                                ],
                                [sym("w"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("cnt"), 0],
                                    [sym(">"), sym("cnt"), 512],
                                    [sym(">"), [sym("+"), [sym("+"), sym("base"), 1], sym("cnt")], sym("ng")]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("sb"), 2],
                                [
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    [sym("+"), 1, [sym("*"), sym("cnt"), [sym("+"), sym("rs"), 1]]]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("w"),
                                [
                                    sym("call"),
                                    "rt_w1d_pool_stamp",
                                    [sym("+"), sym("ga"), [sym("shl"), [sym("+"), sym("base"), 1], 2]],
                                    sym("cnt"),
                                    sym("st"),
                                    sym("g32"),
                                    sym("ids"),
                                    sym("xmax")
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("w"), 0],
                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("w"), 0],
                                [
                                    sym("let"),
                                    [[sym("r"), sym("i64"), 0]],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_f32_dots",
                                        [sym("+"), sym("wq"), 11],
                                        [sym("+"), sym("wf"), 11],
                                        sym("rs"),
                                        sym("rs"),
                                        sym("ids"),
                                        0,
                                        sym("w"),
                                        sym("buf")
                                    ],
                                    [
                                        sym("set!"),
                                        sym("r"),
                                        [
                                            sym("call"),
                                            "rt_w1d_pool_merge",
                                            sym("ra"),
                                            sym("k"),
                                            sym("rn"),
                                            sym("cur"),
                                            sym("buf"),
                                            sym("ids"),
                                            sym("w")
                                        ]
                                    ],
                                    [sym("set!"), sym("rn"), [sym("shr"), sym("r"), 32]],
                                    [sym("set!"), sym("cur"), [sym("and"), sym("r"), 4294967295]]
                                ]
                            ],
                            [
                                sym("while"),
                                [
                                    sym("and"),
                                    [sym("<"), sym("cur"), sym("rn")],
                                    [
                                        sym("f<"),
                                        [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("ra")], sym("cur"), 16, 8],
                                        [sym("f"), 0.0]
                                    ]
                                ],
                                [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym(">="), sym("cur"), sym("rn")],
                                [sym("set!"), sym("go"), 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("set!"),
                                        sym("uf"),
                                        [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("ra")], sym("cur"), 16, 8]
                                    ],
                                    [
                                        sym("storex"),
                                        sym("f64"),
                                        [sym("i64->ptr"), sym("ra")],
                                        sym("cur"),
                                        16,
                                        8,
                                        [sym("fsub"), [sym("f"), -1.0], sym("uf")]
                                    ],
                                    [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("set!"), sym("j"), 0],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("rn")],
                    [
                        sym("storex"),
                        sym("f64"),
                        [sym("i64->ptr"), sym("ra")],
                        sym("j"),
                        16,
                        8,
                        [
                            sym("fsub"),
                            [sym("f"), -1.0],
                            [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("ra")], sym("j"), 16, 8]
                        ]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [sym("call-void"), "rt_w1d_pairs_reverse", sym("ra"), sym("rn")],
                [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8, 8, [sym("f"), 0.0]],
                [
                    sym("storex"),
                    sym("f64"),
                    [sym("i64->ptr"), sym("sa")],
                    sym("b"),
                    8,
                    24,
                    [sym("i64->f64"), sym("rn")]
                ],
                [
                    sym("storex"),
                    sym("f64"),
                    [sym("i64->ptr"), sym("sa")],
                    [sym("-"), sym("b"), 1],
                    8,
                    0,
                    [sym("f"), -1.0]
                ],
                [sym("ret"), 1]
            ]
        ],
        sym("__beam_b__"),
        sym("__beam_fbip__")
    ]

# Builds the copying and in-place FBIP entry routines for `f32-beam-search`.
# local
def xa_air_rt_w1d_beam_entries():
    params = [
        [sym("s"), sym("val")],
        [sym("b_v"), sym("val")],
        [sym("q"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("g"), sym("val")],
        [sym("gb_v"), sym("val")],
        [sym("gs_v"), sym("val")],
        [sym("skip"), sym("val")],
        [sym("sl_v"), sym("val")]
    ]
    run_call = [
        sym("call"),
        "rt_w1d_beam_search_run",
        [sym("val->i64"), sym("__target__")],
        [sym("sar"), [sym("val->i64"), sym("b_v")], 3],
        [sym("val->i64"), sym("q")],
        [sym("val->i64"), sym("fl")],
        [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
        [sym("val->i64"), sym("g")],
        [sym("sar"), [sym("val->i64"), sym("gb_v")], 3],
        [sym("sar"), [sym("val->i64"), sym("gs_v")], 3],
        [sym("val->i64"), sym("skip")],
        [sym("sar"), [sym("val->i64"), sym("sl_v")], 3],
        sym("lim")
    ]
    return cons(
        xa_air_rt_pal_ffi_sub(
            [
                sym("routine"),
                "rt_b_f32_beam_search",
                sym("__params__"),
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
                                "rt_w1d_beam_search_chk",
                                sym("s"),
                                sym("b_v"),
                                sym("q"),
                                sym("fl"),
                                sym("rs_v"),
                                sym("g"),
                                sym("gb_v"),
                                sym("gs_v"),
                                sym("skip"),
                                sym("sl_v")
                            ]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("lim"), 0], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                        [sym("if"), [sym("=="), sym("__run__"), 0], [sym("ret"), [None]]],
                        [sym("ret"), sym("c")]
                    ]
                ]
            ],
            [
                cons(sym("__params__"), params),
                cons(sym("__run__"), xa_air_rt_pal_ffi_sub(run_call, [cons(sym("__target__"), sym("c"))]))
            ]
        ),
        xa_air_rt_pal_ffi_sub(
            [
                sym("routine"),
                "rt_fbip_f32_beam_search",
                sym("__params__"),
                sym("->"),
                [sym("val")],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                    [
                        sym("tailcall"),
                        "rt_b_f32_beam_search",
                        sym("s"),
                        sym("b_v"),
                        sym("q"),
                        sym("fl"),
                        sym("rs_v"),
                        sym("g"),
                        sym("gb_v"),
                        sym("gs_v"),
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
                                "rt_w1d_beam_search_chk",
                                sym("s"),
                                sym("b_v"),
                                sym("q"),
                                sym("fl"),
                                sym("rs_v"),
                                sym("g"),
                                sym("gb_v"),
                                sym("gs_v"),
                                sym("skip"),
                                sym("sl_v")
                            ]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("lim"), 0], [sym("ret"), [None]]],
                    [sym("if"), [sym("=="), sym("__run__"), 0], [sym("ret"), [None]]],
                    [sym("ret"), sym("s")]
                ]
            ],
            [
                cons(sym("__params__"), params),
                cons(sym("__run__"), xa_air_rt_pal_ffi_sub(run_call, [cons(sym("__target__"), sym("s"))]))
            ]
        )
    )

# Returns the f32-beam-search routines (argument checks, heap and pool walks, builtin forms).
def xa_air_rt_w1d_beam_search_routines():
    ents = xa_air_rt_w1d_beam_entries()
    return xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_beam_search_a(),
            xa_air_rt_pal_ffi_sub(
                xa_air_rt_w1d_beam_search_b(),
                [cons(sym("__beam_b__"), head(ents)), cons(sym("__beam_fbip__"), tail(ents))]
            )
        ]
    )

# Argument checks and kernels of the code row scans.
# local
def xa_air_rt_w1d_code_scan_a():
    return [
        [
            sym("routine"),
            "rt_w1d_code_rows_chk",
            [
                [sym("c"), sym("val")],
                [sym("w_v"), sym("val")],
                [sym("st_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("out"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("c")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("out")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wc"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wc")], -5], 248], 248]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_u8v", sym("wc")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wo"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wo")], -5], 248], 56]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f64v", sym("wo")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("val->i64"), sym("w_v")],
                                [sym("or"), [sym("val->i64"), sym("st_v")], [sym("val->i64"), sym("cnt_v")]]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [
                        [sym("w"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("w_v")], 3]],
                        [sym("st"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("st_v")], 3]],
                        [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3]],
                        [sym("nc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wc")], 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("w"), 0],
                            [sym("<"), sym("st"), 0],
                            [sym("<"), sym("cnt"), 0],
                            [sym(">"), sym("cnt"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wo")], 3]],
                            [
                                sym("and"),
                                [sym(">"), sym("w"), 0],
                                [
                                    sym("or"),
                                    [sym(">"), sym("st"), sym("nc")],
                                    [sym(">"), [sym("+"), sym("st"), sym("cnt")], [sym("udiv"), sym("nc"), sym("w")]]
                                ]
                            ]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 1, [sym("+"), sym("cnt"), [sym("shr"), [sym("*"), sym("cnt"), sym("w")], 3]]]
                        ]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ham_chk",
            [
                [sym("q"), sym("val")],
                [sym("c"), sym("val")],
                [sym("nb_v"), sym("val")],
                [sym("st_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("out"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [[sym("wq"), sym("i64"), [sym("val->i64"), sym("q")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wq"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], -5], 248], 248]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_u8v", sym("wq")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("call"), "rt_w1d_code_rows_chk", sym("c"), sym("nb_v"), sym("st_v"), sym("cnt_v"), sym("out")],
                        0
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym(">"),
                        [sym("sar"), [sym("val->i64"), sym("nb_v")], 3],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], 3]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_adc_chk",
            [
                [sym("c"), sym("val")],
                [sym("m_v"), sym("val")],
                [sym("lut"), sym("val")],
                [sym("st_v"), sym("val")],
                [sym("cnt_v"), sym("val")],
                [sym("out"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [[sym("wl"), sym("i64"), [sym("val->i64"), sym("lut")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wl"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wl")], -5], 248], 56]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f64v", sym("wl")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("call"), "rt_w1d_code_rows_chk", sym("c"), sym("m_v"), sym("st_v"), sym("cnt_v"), sym("out")],
                        0
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym(">"),
                        [sym("sar"), [sym("val->i64"), sym("m_v")], 3],
                        [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wl")], 3], 8]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ham_run",
            [
                [sym("qp"), sym("i64")],
                [sym("cp"), sym("i64")],
                [sym("nb"), sym("i64")],
                [sym("st"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]],
                    [sym("lim"), sym("i64"), [sym("and"), sym("nb"), -8]],
                    [sym("rp"), sym("i64"), [sym("+"), sym("cp"), [sym("*"), sym("st"), sym("nb")]]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                        sym("let"),
                        [[sym("j"), sym("i64"), 0], [sym("d"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), sym("lim")],
                            [
                                sym("set!"),
                                sym("d"),
                                [
                                    sym("+"),
                                    sym("d"),
                                    [
                                        sym("popcnt"),
                                        [
                                            sym("xor"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("qp"), sym("j")]], 0],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("rp"), sym("j")]], 0]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), sym("nb")],
                            [
                                sym("set!"),
                                sym("d"),
                                [
                                    sym("+"),
                                    sym("d"),
                                    [
                                        sym("popcnt"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("qp"), sym("j")]], 0]
                                            ],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("rp"), sym("j")]], 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ],
                        [sym("storex"), sym("f64"), sym("o"), sym("i"), 8, 0, [sym("i64->f64"), sym("d")]]
                    ],
                    [sym("set!"), sym("rp"), [sym("+"), sym("rp"), sym("nb")]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_adc_run",
            [
                [sym("cp"), sym("i64")],
                [sym("m"), sym("i64")],
                [sym("lp"), sym("i64")],
                [sym("st"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]],
                    [sym("l"), sym("ptr"), [sym("i64->ptr"), sym("lp")]],
                    [sym("rp"), sym("i64"), [sym("+"), sym("cp"), [sym("*"), sym("st"), sym("m")]]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                        sym("let"),
                        [
                            [sym("r"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
                            [sym("j"), sym("i64"), 0],
                            [sym("s0"), sym("f64"), [sym("f"), 0.0]],
                            [sym("s1"), sym("f64"), [sym("f"), 0.0]],
                            [sym("s2"), sym("f64"), [sym("f"), 0.0]],
                            [sym("s3"), sym("f64"), [sym("f"), 0.0]]
                        ],
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("j"), 4], sym("m")],
                            [
                                sym("set!"),
                                sym("s0"),
                                [
                                    sym("fadd"),
                                    sym("s0"),
                                    [
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        [
                                            sym("+"),
                                            [sym("shl"), sym("j"), 8],
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), sym("j"), 1, 0]]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("s1"),
                                [
                                    sym("fadd"),
                                    sym("s1"),
                                    [
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        [
                                            sym("+"),
                                            [sym("shl"), [sym("+"), sym("j"), 1], 8],
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), [sym("+"), sym("j"), 1], 1, 0]]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("s2"),
                                [
                                    sym("fadd"),
                                    sym("s2"),
                                    [
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        [
                                            sym("+"),
                                            [sym("shl"), [sym("+"), sym("j"), 2], 8],
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), [sym("+"), sym("j"), 2], 1, 0]]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("s3"),
                                [
                                    sym("fadd"),
                                    sym("s3"),
                                    [
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        [
                                            sym("+"),
                                            [sym("shl"), [sym("+"), sym("j"), 3], 8],
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), [sym("+"), sym("j"), 3], 1, 0]]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 4]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("j"), sym("m")],
                            [
                                sym("set!"),
                                sym("s0"),
                                [
                                    sym("fadd"),
                                    sym("s0"),
                                    [
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        [
                                            sym("+"),
                                            [sym("shl"), sym("j"), 8],
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), sym("j"), 1, 0]]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), [sym("+"), sym("j"), 1], sym("m")],
                            [
                                sym("set!"),
                                sym("s1"),
                                [
                                    sym("fadd"),
                                    sym("s1"),
                                    [
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        [
                                            sym("+"),
                                            [sym("shl"), [sym("+"), sym("j"), 1], 8],
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), [sym("+"), sym("j"), 1], 1, 0]]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), [sym("+"), sym("j"), 2], sym("m")],
                            [
                                sym("set!"),
                                sym("s2"),
                                [
                                    sym("fadd"),
                                    sym("s2"),
                                    [
                                        sym("loadx"),
                                        sym("f64"),
                                        sym("l"),
                                        [
                                            sym("+"),
                                            [sym("shl"), [sym("+"), sym("j"), 2], 8],
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), [sym("+"), sym("j"), 2], 1, 0]]
                                        ],
                                        8,
                                        0
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("storex"),
                            sym("f64"),
                            sym("o"),
                            sym("i"),
                            8,
                            0,
                            [sym("fadd"), [sym("fadd"), sym("s0"), sym("s1")], [sym("fadd"), sym("s2"), sym("s3")]]
                        ]
                    ],
                    [sym("set!"), sym("rp"), [sym("+"), sym("rp"), sym("m")]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret")]
            ]
        ]
    ]

# Public code row scan builtins: copying (rt_b_*) and in-place FBIP (rt_fbip_*, unique out) forms.
# local
def xa_air_rt_w1d_code_scan_b():
    return xa_air_rt_w1d_concat(
        xa_air_rt_sub_rows(
            [
                [
                    sym("routine"),
                    sym("__bnm__"),
                    [
                        [sym("__a1__"), sym("val")],
                        [sym("__a2__"), sym("val")],
                        [sym("__a3__"), sym("val")],
                        [sym("st_v"), sym("val")],
                        [sym("cnt_v"), sym("val")],
                        [sym("out"), sym("val")]
                    ],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                sym("__chk__"),
                                sym("__a1__"),
                                sym("__a2__"),
                                sym("__a3__"),
                                sym("st_v"),
                                sym("cnt_v"),
                                sym("out")
                            ],
                            0
                        ],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("let"),
                        [[sym("o"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("out")]]],
                        [
                            sym("call-void"),
                            sym("__run__"),
                            sym("__r1__"),
                            sym("__r2__"),
                            sym("__r3__"),
                            [sym("sar"), [sym("val->i64"), sym("st_v")], 3],
                            [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                            [sym("+"), [sym("val->i64"), sym("o")], 11]
                        ],
                        [sym("ret"), sym("o")]
                    ]
                ],
                [
                    sym("routine"),
                    sym("__fnm__"),
                    [
                        [sym("__a1__"), sym("val")],
                        [sym("__a2__"), sym("val")],
                        [sym("__a3__"), sym("val")],
                        [sym("st_v"), sym("val")],
                        [sym("cnt_v"), sym("val")],
                        [sym("out"), sym("val")]
                    ],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("if"),
                        sym("__guard__"),
                        [
                            sym("tailcall"),
                            sym("__bnm__"),
                            sym("__a1__"),
                            sym("__a2__"),
                            sym("__a3__"),
                            sym("st_v"),
                            sym("cnt_v"),
                            sym("out")
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                sym("__chk__"),
                                sym("__a1__"),
                                sym("__a2__"),
                                sym("__a3__"),
                                sym("st_v"),
                                sym("cnt_v"),
                                sym("out")
                            ],
                            0
                        ],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("call-void"),
                        sym("__run__"),
                        sym("__r1__"),
                        sym("__r2__"),
                        sym("__r3__"),
                        [sym("sar"), [sym("val->i64"), sym("st_v")], 3],
                        [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3],
                        [sym("+"), [sym("val->i64"), sym("out")], 11]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ],
            [
                sym("__bnm__"),
                sym("__fnm__"),
                sym("__a1__"),
                sym("__a2__"),
                sym("__a3__"),
                sym("__chk__"),
                sym("__run__"),
                sym("__r1__"),
                sym("__r2__"),
                sym("__r3__"),
                sym("__guard__")
            ],
            [
                [
                    sym("routine"),
                    "rt_b_u8_vec_hamming_rows",
                    "rt_fbip_u8_vec_hamming_rows",
                    sym("q"),
                    sym("c"),
                    sym("nb_v"),
                    "rt_w1d_ham_chk",
                    "rt_w1d_ham_run",
                    [sym("+"), [sym("val->i64"), sym("q")], 11],
                    [sym("+"), [sym("val->i64"), sym("c")], 11],
                    [sym("sar"), [sym("val->i64"), sym("nb_v")], 3],
                    [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0]
                ],
                [
                    sym("routine"),
                    "rt_b_u8_vec_adc_rows",
                    "rt_fbip_u8_vec_adc_rows",
                    sym("c"),
                    sym("m_v"),
                    sym("lut"),
                    "rt_w1d_adc_chk",
                    "rt_w1d_adc_run",
                    [sym("+"), [sym("val->i64"), sym("c")], 11],
                    [sym("sar"), [sym("val->i64"), sym("m_v")], 3],
                    [sym("+"), [sym("val->i64"), sym("lut")], 11],
                    [
                        sym("or"),
                        [sym("=="), [sym("val->i64"), sym("out")], [sym("val->i64"), sym("lut")]],
                        [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0]
                    ]
                ]
            ],
            None
        )
    )

# Returns the compact-code row scan routines (u8-vec-hamming-rows, u8-vec-adc-rows).
def xa_air_rt_w1d_code_scan_routines():
    return xa_air_rt_w1d_concat([xa_air_rt_w1d_code_scan_a(), xa_air_rt_w1d_code_scan_b()])

# Rectangle geometry, overlap-safe move and row-copy kernels shared by the 2D byte copies.
# local
def xa_air_rt_w1d_u8_2d_a():
    return [
        [
            sym("routine"),
            "rt_w1d_span2d_ok",
            [
                [sym("len"), sym("i64")],
                [sym("off"), sym("i64")],
                [sym("st"), sym("i64")],
                [sym("w"), sym("i64")],
                [sym("rows"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("rem"), sym("i64"), [sym("-"), sym("len"), sym("off")]]],
                [sym("if"), [sym("u>"), sym("w"), sym("rem")], [sym("ret"), 0]],
                [sym("if"), [sym("or"), [sym("=="), sym("rows"), 1], [sym("=="), sym("st"), 0]], [sym("ret"), 1]],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [sym("u<="), [sym("-"), sym("rows"), 1], [sym("udiv"), [sym("-"), sym("rem"), sym("w")], sym("st")]],
                        1,
                        0
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_mul_sat62",
            [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("or"), [sym("=="), sym("a"), 0], [sym("=="), sym("b"), 0]], [sym("ret"), 0]],
            [
                sym("if"),
                [sym("u>"), sym("a"), [sym("udiv"), 4611686018427387904, sym("b")]],
                [sym("ret"), 4611686018427387904]
            ],
            [sym("ret"), [sym("*"), sym("a"), sym("b")]]
        ],
        [
            sym("routine"),
            "rt_w1d_u8_move",
            [[sym("d"), sym("i64")], [sym("s"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("or"), [sym("=="), sym("d"), sym("s")], [sym("=="), sym("n"), 0]], [sym("ret")]],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("u<="), [sym("+"), sym("s"), sym("n")], sym("d")],
                    [sym("u<="), [sym("+"), sym("d"), sym("n")], sym("s")]
                ],
                [
                    sym("progn"),
                    [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("n")],
                    [sym("ret")]
                ]
            ],
            [
                sym("if"),
                [sym("u<"), sym("d"), sym("s")],
                [
                    sym("let"),
                    [[sym("gap"), sym("i64"), [sym("-"), sym("s"), sym("d")]], [sym("i"), sym("i64"), 0]],
                    [
                        sym("if"),
                        [sym("u>="), sym("gap"), 64],
                        [
                            sym("while"),
                            [sym("u<"), sym("i"), sym("n")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("k"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("u<"), sym("gap"), [sym("-"), sym("n"), sym("i")]],
                                            sym("gap"),
                                            [sym("-"), sym("n"), sym("i")]
                                        ]
                                    ]
                                ],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), sym("d"), sym("i")]],
                                    [sym("i64->ptr"), [sym("+"), sym("s"), sym("i")]],
                                    sym("k")
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("k")]]
                            ]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("while"),
                                [sym("u<="), [sym("+"), sym("i"), 8], sym("n")],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("d"), sym("i")]],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("i")]], 0]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                            ],
                            [
                                sym("while"),
                                [sym("u<"), sym("i"), sym("n")],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), [sym("+"), sym("d"), sym("i")]],
                                    0,
                                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("i")]], 0]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("gap"), sym("i64"), [sym("-"), sym("d"), sym("s")]], [sym("j"), sym("i64"), sym("n")]],
                    [
                        sym("if"),
                        [sym("u>="), sym("gap"), 64],
                        [
                            sym("while"),
                            [sym("u>"), sym("j"), 0],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), [sym("if"), [sym("u<"), sym("gap"), sym("j")], sym("gap"), sym("j")]]],
                                [sym("set!"), sym("j"), [sym("-"), sym("j"), sym("k")]],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("+"), sym("d"), sym("j")]],
                                    [sym("i64->ptr"), [sym("+"), sym("s"), sym("j")]],
                                    sym("k")
                                ]
                            ]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("while"),
                                [sym("u>="), sym("j"), 8],
                                [sym("set!"), sym("j"), [sym("-"), sym("j"), 8]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("d"), sym("j")]],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("j")]], 0]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("u>"), sym("j"), 0],
                                [sym("set!"), sym("j"), [sym("-"), sym("j"), 1]],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), [sym("+"), sym("d"), sym("j")]],
                                    0,
                                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("j")]], 0]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1d_blit2d_rows",
            [
                [sym("dp"), sym("i64")],
                [sym("dst"), sym("i64")],
                [sym("sp"), sym("i64")],
                [sym("sst"), sym("i64")],
                [sym("w"), sym("i64")],
                [sym("rows"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("dst"), 0],
                [
                    sym("let"),
                    [[sym("s1"), sym("i64"), [sym("+"), sym("sp"), [sym("*"), [sym("-"), sym("rows"), 1], sym("sst")]]]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u>="), sym("w"), 32],
                            [
                                sym("!="),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                0
                            ]
                        ],
                        [sym("tailcall"), "rt_w1f_u8_copy_avx", sym("dp"), sym("s1"), sym("w")]
                    ],
                    [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("s1")], sym("w")],
                    [sym("ret")]
                ]
            ],
            [
                sym("let"),
                [[sym("k"), sym("i64"), [sym("if"), [sym("u<"), sym("dst"), sym("w")], sym("dst"), sym("w")]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("u>="), sym("k"), 32],
                        [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                            0
                        ]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1f_blit2d_rows_avx",
                        sym("dp"),
                        sym("dst"),
                        sym("sp"),
                        sym("sst"),
                        sym("w"),
                        sym("rows")
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("r"), sym("i64"), sym("rows")],
                        [sym("d"), sym("i64"), sym("dp")],
                        [sym("s"), sym("i64"), sym("sp")]
                    ],
                    [
                        sym("while"),
                        [sym(">"), sym("r"), 1],
                        [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("k")],
                        [sym("set!"), sym("d"), [sym("+"), sym("d"), sym("dst")]],
                        [sym("set!"), sym("s"), [sym("+"), sym("s"), sym("sst")]],
                        [sym("set!"), sym("r"), [sym("-"), sym("r"), 1]]
                    ],
                    [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("w")]
                ]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1d_blit2d_self",
            [
                [sym("d"), sym("val")],
                [sym("doff"), sym("i64")],
                [sym("soff"), sym("i64")],
                [sym("st"), sym("i64")],
                [sym("w"), sym("i64")],
                [sym("rows"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u<="), sym("st"), sym("w")],
                [
                    sym("call-void"),
                    "rt_w1d_u8_move",
                    [sym("+"), [sym("val->i64"), sym("d")], [sym("+"), 11, sym("doff")]],
                    [sym("+"), [sym("val->i64"), sym("d")], [sym("+"), 11, sym("soff")]],
                    [sym("+"), [sym("*"), [sym("-"), sym("rows"), 1], sym("st")], sym("w")]
                ],
                [
                    sym("if"),
                    [sym("u<"), sym("doff"), sym("soff")],
                    [
                        sym("let"),
                        [[sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("rows")],
                            [
                                sym("call-void"),
                                "rt_w1d_u8_move",
                                [
                                    sym("+"),
                                    [sym("val->i64"), sym("d")],
                                    [sym("+"), 11, [sym("+"), sym("doff"), [sym("*"), sym("i"), sym("st")]]]
                                ],
                                [
                                    sym("+"),
                                    [sym("val->i64"), sym("d")],
                                    [sym("+"), 11, [sym("+"), sym("soff"), [sym("*"), sym("i"), sym("st")]]]
                                ],
                                sym("w")
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("i"), sym("i64"), sym("rows")]],
                        [
                            sym("while"),
                            [sym(">"), sym("i"), 0],
                            [sym("set!"), sym("i"), [sym("-"), sym("i"), 1]],
                            [
                                sym("call-void"),
                                "rt_w1d_u8_move",
                                [
                                    sym("+"),
                                    [sym("val->i64"), sym("d")],
                                    [sym("+"), 11, [sym("+"), sym("doff"), [sym("*"), sym("i"), sym("st")]]]
                                ],
                                [
                                    sym("+"),
                                    [sym("val->i64"), sym("d")],
                                    [sym("+"), 11, [sym("+"), sym("soff"), [sym("*"), sym("i"), sym("st")]]]
                                ],
                                sym("w")
                            ]
                        ]
                    ]
                ]
            ],
            [sym("ret"), sym("d")]
        ]
    ]

# Checked entries of the 2D byte copies: copying (rt_b_*) and in-place FBIP (rt_fbip_*, affine destination) forms.
# local
def xa_air_rt_w1d_u8_2d_b():
    cp_tmpl = [
        sym("let"),
        [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("__len__"), 23], -8]]],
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
                        sym("shr"),
                        [sym("+"), sym("total"), [sym("call"), "rt_w1d_mul_sat62", sym("r"), sym("__wid__")]],
                        6
                    ]
                ]
            ]
        ],
        [sym("set!"), sym("obj"), [sym("call"), "rt_alloc", sym("total")]],
        [
            sym("let"),
            [[sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("__vec__")], 5]]],
            [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("obj"), 8]],
                [sym("i64->ptr"), [sym("+"), sym("src"), 8]],
                [sym("-"), sym("total"), 8]
            ],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("obj")],
                0,
                [sym("or"), [sym("shl"), sym("total"), 8], 248]
            ]
        ]
    ]
    copy_wrap = xa_air_rt_sub_rows(
        [
            sym("routine"),
            sym("__nm__"),
            [
                [sym("v"), sym("val")],
                [sym("off"), sym("val")],
                [sym("st"), sym("val")],
                [sym("rows"), sym("val")],
                [sym("s"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_u8_copy_str_2d",
                sym("v"),
                sym("off"),
                sym("st"),
                sym("rows"),
                sym("s"),
                sym("__af__")
            ]
        ],
        [sym("__nm__"), sym("__af__")],
        [[sym("routine"), "rt_b_u8_vec_copy_str_2d", 0], [sym("routine"), "rt_fbip_u8_vec_copy_str_2d", 1]],
        None
    )
    blit_wrap = xa_air_rt_sub_rows(
        [
            sym("routine"),
            sym("__nm__"),
            [
                [sym("d"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("dst"), sym("val")],
                [sym("s"), sym("val")],
                [sym("soff"), sym("val")],
                [sym("sst"), sym("val")],
                [sym("w"), sym("val")],
                [sym("rows"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_u8_blit_2d",
                sym("__af__"),
                sym("d"),
                sym("doff"),
                sym("dst"),
                sym("s"),
                sym("soff"),
                sym("sst"),
                sym("w"),
                sym("rows")
            ]
        ],
        [sym("__nm__"), sym("__af__")],
        [[sym("routine"), "rt_b_u8_vec_blit_2d", 0], [sym("routine"), "rt_fbip_u8_vec_blit_2d", 1]],
        None
    )
    core = xa_air_rt_pal_ffi_sub(
        [
            [
                sym("routine"),
                "rt_w1d_u8_copy_str_2d",
                [
                    [sym("v"), sym("val")],
                    [sym("off"), sym("val")],
                    [sym("st_v"), sym("val")],
                    [sym("rows_v"), sym("val")],
                    [sym("s"), sym("val")],
                    [sym("affine"), sym("i64")]
                ],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [[sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("vw"), 7], 5],
                        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("vw")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vw")], -5], 248], 248],
                        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("vw")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("val->i64"), sym("s")], 7], 2],
                        [sym("tailcall"), "rt_w1d_err_not_str_val"]
                    ],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("off")],
                                    [sym("or"), [sym("val->i64"), sym("st_v")], [sym("val->i64"), sym("rows_v")]]
                                ],
                                7
                            ],
                            0
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("i"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off")], 3]],
                            [sym("st"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("st_v")], 3]],
                            [sym("r"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rows_v")], 3]],
                            [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vw")], 3]],
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 6]],
                            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                            [sym("obj"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("st"), 0], [sym("<"), sym("r"), 0], [sym("u>"), sym("i"), sym("len")]],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [sym("if"), [sym("or"), [sym("=="), sym("r"), 0], [sym("=="), sym("n"), 0]], [sym("ret"), sym("v")]],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("call"), "rt_w1d_span2d_ok", sym("len"), sym("i"), sym("st"), sym("n"), sym("r")],
                                0
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("affine"), 0],
                                [sym("!="), sym("sb"), 2],
                                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("v")], 5]], 1]
                            ],
                            [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                            sym("__cp_str__")
                        ],
                        [
                            sym("let"),
                            [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("obj"), 5]]]],
                            [
                                sym("call-void"),
                                "rt_w1d_blit2d_rows",
                                [sym("+"), [sym("val->i64"), sym("res")], [sym("+"), 11, sym("i")]],
                                sym("st"),
                                [sym("+"), [sym("val->i64"), sym("s")], 14],
                                0,
                                sym("n"),
                                sym("r")
                            ],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_w1d_u8_blit_2d",
                [
                    [sym("affine"), sym("i64")],
                    [sym("d"), sym("val")],
                    [sym("doff_v"), sym("val")],
                    [sym("dst_v"), sym("val")],
                    [sym("s"), sym("val")],
                    [sym("soff_v"), sym("val")],
                    [sym("sst_v"), sym("val")],
                    [sym("w_v"), sym("val")],
                    [sym("rows_v"), sym("val")]
                ],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [
                        [sym("dw"), sym("i64"), [sym("val->i64"), sym("d")]],
                        [sym("sw"), sym("i64"), [sym("val->i64"), sym("s")]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("dw"), 7], 5],
                        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248],
                        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("sw"), 7], 5],
                        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248],
                        [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                    ],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("or"), [sym("val->i64"), sym("doff_v")], [sym("val->i64"), sym("dst_v")]],
                                    [
                                        sym("or"),
                                        [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("sst_v")]],
                                        [sym("or"), [sym("val->i64"), sym("w_v")], [sym("val->i64"), sym("rows_v")]]
                                    ]
                                ],
                                7
                            ],
                            0
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3]],
                            [sym("dst"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("dst_v")], 3]],
                            [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3]],
                            [sym("sst"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("sst_v")], 3]],
                            [sym("w"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("w_v")], 3]],
                            [sym("r"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rows_v")], 3]],
                            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]],
                            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                            [sym("same"), sym("i64"), [sym("if"), [sym("=="), sym("dw"), sym("sw")], 1, 0]],
                            [sym("reuse"), sym("i64"), 0],
                            [sym("obj"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("dst"), 0],
                                [sym("<"), sym("sst"), 0],
                                [sym("<"), sym("w"), 0],
                                [sym("<"), sym("r"), 0],
                                [sym("u>"), sym("doff"), sym("dlen")],
                                [sym("u>"), sym("soff"), sym("slen")]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [sym("if"), [sym("or"), [sym("=="), sym("r"), 0], [sym("=="), sym("w"), 0]], [sym("ret"), sym("d")]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [
                                    sym("=="),
                                    [sym("call"), "rt_w1d_span2d_ok", sym("dlen"), sym("doff"), sym("dst"), sym("w"), sym("r")],
                                    0
                                ],
                                [
                                    sym("=="),
                                    [sym("call"), "rt_w1d_span2d_ok", sym("slen"), sym("soff"), sym("sst"), sym("w"), sym("r")],
                                    0
                                ]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), sym("same"), 1],
                                [sym("=="), sym("doff"), sym("soff")],
                                [sym("=="), sym("dst"), sym("sst")]
                            ],
                            [sym("ret"), sym("d")]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("affine"), 0],
                                [sym("!="), sym("sb"), 2],
                                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("d")], 5]], 1]
                            ],
                            [sym("set!"), sym("reuse"), 1]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("reuse"), 1], [sym("=="), sym("same"), 1]],
                            [
                                sym("if"),
                                [sym("=="), sym("dst"), sym("sst")],
                                [
                                    sym("tailcall"),
                                    "rt_w1d_blit2d_self",
                                    sym("d"),
                                    sym("doff"),
                                    sym("soff"),
                                    sym("dst"),
                                    sym("w"),
                                    sym("r")
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [
                                            sym("u<"),
                                            sym("soff"),
                                            [sym("+"), [sym("+"), sym("doff"), [sym("*"), [sym("-"), sym("r"), 1], sym("dst")]], sym("w")]
                                        ],
                                        [
                                            sym("u<"),
                                            sym("doff"),
                                            [sym("+"), [sym("+"), sym("soff"), [sym("*"), [sym("-"), sym("r"), 1], sym("sst")]], sym("w")]
                                        ]
                                    ],
                                    [sym("set!"), sym("reuse"), 0]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("reuse"), 1],
                            [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("d")], 5]],
                            sym("__cp_blit__")
                        ],
                        [
                            sym("let"),
                            [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("obj"), 5]]]],
                            [
                                sym("call-void"),
                                "rt_w1d_blit2d_rows",
                                [sym("+"), [sym("val->i64"), sym("res")], [sym("+"), 11, sym("doff")]],
                                sym("dst"),
                                [sym("+"), [sym("val->i64"), sym("s")], [sym("+"), 11, sym("soff")]],
                                sym("sst"),
                                sym("w"),
                                sym("r")
                            ],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ]
        ],
        [
            cons(
                sym("__cp_str__"),
                xa_air_rt_pal_ffi_sub(
                    cp_tmpl,
                    [cons(sym("__len__"), sym("len")), cons(sym("__wid__"), sym("n")), cons(sym("__vec__"), sym("v"))]
                )
            ),
            cons(
                sym("__cp_blit__"),
                xa_air_rt_pal_ffi_sub(
                    cp_tmpl,
                    [cons(sym("__len__"), sym("dlen")), cons(sym("__wid__"), sym("w")), cons(sym("__vec__"), sym("d"))]
                )
            )
        ]
    )
    return xa_air_rt_w1d_concat([[head(core)], copy_wrap, tail(core), blit_wrap])

# Returns the 2D byte copy routines (u8-vec-copy-str-2d, u8-vec-blit-2d).
def xa_air_rt_w1d_u8_2d_routines():
    return xa_air_rt_w1d_concat([xa_air_rt_w1d_u8_2d_a(), xa_air_rt_w1d_u8_2d_b()])

# Diversity-pruning neighbor selection (the HNSW/NSG/Vamana heuristic) and its builtin forms.
def xa_air_rt_w1d_rng():
    return [
        [
            sym("routine"),
            "rt_w1d_rng_chk",
            [
                [sym("g"), sym("val")],
                [sym("ob_v"), sym("val")],
                [sym("mt_v"), sym("val")],
                [sym("s"), sym("val")],
                [sym("b_v"), sym("val")],
                [sym("qadd"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("dim_v"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("mc_v"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("wg"), sym("i64"), [sym("val->i64"), sym("g")]],
                    [sym("wq"), sym("i64"), [sym("val->i64"), sym("qadd")]],
                    [sym("wf"), sym("i64"), [sym("val->i64"), sym("fl")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wg"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], -5], 248], 184]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("wg")], [sym("ret"), 0]]
                ],
                [sym("if"), [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("b_v")], 0], [sym("ret"), 0]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wq"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], -5], 248], 216]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f64", sym("wq")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wf"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], -5], 248], 88]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wf")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("val->i64"), sym("ob_v")],
                                [
                                    sym("or"),
                                    [sym("val->i64"), sym("mt_v")],
                                    [
                                        sym("or"),
                                        [sym("val->i64"), sym("dim_v")],
                                        [sym("or"), [sym("val->i64"), sym("rs_v")], [sym("val->i64"), sym("mc_v")]]
                                    ]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [
                        [sym("ob"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("ob_v")], 3]],
                        [sym("mt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("mt_v")], 3]],
                        [sym("dim"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("dim_v")], 3]],
                        [sym("rs"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rs_v")], 3]],
                        [sym("mc"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("mc_v")], 3]],
                        [sym("ng"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("ob"), 0],
                            [sym("<"), sym("mt"), 0],
                            [sym(">"), sym("mt"), 512],
                            [sym(">"), sym("ob"), sym("ng")],
                            [sym(">="), [sym("+"), sym("ob"), sym("mt")], sym("ng")],
                            [sym("<"), sym("dim"), 0],
                            [sym("<="), sym("rs"), sym("dim")],
                            [sym(">"), sym("rs"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], 3]],
                            [sym("<"), sym("mc"), 0],
                            [sym(">"), sym("mc"), 2]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [
                                sym("+"),
                                1,
                                [
                                    sym("*"),
                                    [
                                        sym("f64->i64"),
                                        [
                                            sym("load"),
                                            sym("f64"),
                                            [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 11]],
                                            [sym("shl"), [sym("sar"), [sym("val->i64"), sym("b_v")], 3], 3]
                                        ]
                                    ],
                                    [sym("*"), [sym("+"), sym("mt"), 1], [sym("+"), sym("dim"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_rng_keep",
            [
                [sym("bp"), sym("i64")],
                [sym("np"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("cx"), sym("f64")],
                [sym("wgt"), sym("f64")],
                [sym("dq"), sym("f64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [sym("nb"), sym("ptr"), [sym("i64->ptr"), sym("np")]],
                    [sym("j"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("n")],
                    [
                        sym("let*"),
                        [
                            [sym("nv"), sym("f64"), [sym("load"), sym("f64"), sym("nb"), 0]],
                            [sym("dv"), sym("f64"), [sym("load"), sym("f64"), sym("b"), 0]],
                            [sym("t1"), sym("f64"), [sym("fadd"), sym("cx"), sym("nv")]],
                            [sym("t2"), sym("f64"), [sym("fmul"), sym("wgt"), sym("dv")]],
                            [sym("d"), sym("f64"), [sym("fsub"), sym("t1"), sym("t2")]]
                        ],
                        [sym("if"), [sym("f<"), sym("d"), sym("dq")], [sym("ret"), 0]]
                    ],
                    [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), 8]],
                    [sym("set!"), sym("nb"), [sym("ptr+"), sym("nb"), 8]],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_rng_run",
            [
                [sym("wg"), sym("i64")],
                [sym("ob"), sym("i64")],
                [sym("mt"), sym("i64")],
                [sym("ws"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("qadd"), sym("f64")],
                [sym("wf"), sym("i64")],
                [sym("dim"), sym("i64")],
                [sym("rs"), sym("i64")],
                [sym("mc"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let*"),
                [
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11]]],
                    [sym("k"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]]],
                    [
                        sym("rp"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("ws"), 11], [sym("shl"), [sym("+"), sym("b"), 4], 3]]]
                    ],
                    [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wg"), 11]]],
                    [sym("fp"), sym("i64"), [sym("+"), sym("wf"), 11]],
                    [sym("nf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], 3]],
                    [sym("mx0"), sym("i64"), [sym("udiv"), [sym("-"), sym("nf"), [sym("+"), sym("dim"), 1]], sym("rs")]],
                    [sym("maxx"), sym("i64"), [sym("if"), [sym(">"), sym("mx0"), 2147483647], 2147483647, sym("mx0")]],
                    [sym("rb4"), sym("i64"), [sym("shl"), sym("rs"), 2]],
                    [sym("wgt"), sym("f64"), [sym("if"), [sym("=="), sym("mc"), 0], [sym("f"), 2.0], [sym("f"), 1.0]]],
                    [sym("buf"), sym("ptr"), [sym("alloca"), 4096]],
                    [sym("nbuf"), sym("ptr"), [sym("alloca"), 4096]],
                    [sym("nsel"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("and"), [sym("<"), sym("i"), sym("k")], [sym("<"), sym("nsel"), sym("mt")]],
                    [
                        sym("let"),
                        [[sym("key"), sym("f64"), [sym("loadx"), sym("f64"), sym("rp"), sym("i"), 16, 0]]],
                        [
                            sym("if"),
                            [sym("f<"), sym("key"), [sym("f"), 1.0e+299]],
                            [
                                sym("let*"),
                                [
                                    [sym("xf"), sym("f64"), [sym("loadx"), sym("f64"), sym("rp"), sym("i"), 16, 8]],
                                    [sym("x"), sym("i64"), [sym("f64->i64"), sym("xf")]],
                                    [sym("dq"), sym("f64"), [sym("fadd"), sym("key"), sym("qadd")]],
                                    [sym("keep"), sym("i64"), 1]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("!="), [sym("f64->bits"), [sym("i64->f64"), sym("x")]], [sym("f64->bits"), sym("xf")]],
                                        [sym("<"), sym("x"), 0],
                                        [sym(">"), sym("x"), sym("maxx")]
                                    ],
                                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("nx"),
                                            sym("f64"),
                                            [
                                                sym("f32->f64"),
                                                [
                                                    sym("load"),
                                                    sym("f32"),
                                                    [
                                                        sym("i64->ptr"),
                                                        [sym("+"), sym("fp"), [sym("+"), [sym("*"), sym("x"), sym("rb4")], [sym("shl"), sym("dim"), 2]]]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("nsel"), 0],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("cx"),
                                                    sym("f64"),
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("mc"), 0],
                                                        sym("nx"),
                                                        [sym("if"), [sym("=="), sym("mc"), 1], [sym("f"), 1.0], [sym("f"), 0.0]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("call-void"),
                                                "rt_w1d_f32_dots",
                                                [sym("+"), sym("fp"), [sym("*"), sym("x"), sym("rb4")]],
                                                sym("fp"),
                                                sym("dim"),
                                                sym("rs"),
                                                [sym("+"), [sym("ptr->i64"), sym("gp")], [sym("shl"), [sym("+"), sym("ob"), 1], 2]],
                                                0,
                                                sym("nsel"),
                                                [sym("ptr->i64"), sym("buf")]
                                            ],
                                            [
                                                sym("set!"),
                                                sym("keep"),
                                                [
                                                    sym("call"),
                                                    "rt_w1d_rng_keep",
                                                    [sym("ptr->i64"), sym("buf")],
                                                    [sym("ptr->i64"), sym("nbuf")],
                                                    sym("nsel"),
                                                    sym("cx"),
                                                    sym("wgt"),
                                                    sym("dq")
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("keep"), 0],
                                        [sym("storex"), sym("f64"), sym("nbuf"), sym("nsel"), 8, 0, sym("nx")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("keep"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("storex"),
                                            sym("i32"),
                                            sym("gp"),
                                            [sym("+"), [sym("+"), sym("ob"), 1], sym("nsel")],
                                            4,
                                            0,
                                            [sym("trunc"), sym("i32"), sym("x")]
                                        ],
                                        [sym("set!"), sym("nsel"), [sym("+"), sym("nsel"), 1]]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [sym("set!"), sym("i"), sym("k")]
                        ]
                    ]
                ],
                [sym("storex"), sym("i32"), sym("gp"), sym("ob"), 4, 0, [sym("trunc"), sym("i32"), sym("nsel")]],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f32_vec_rng_select",
            [
                [sym("g"), sym("val")],
                [sym("ob_v"), sym("val")],
                [sym("mt_v"), sym("val")],
                [sym("s"), sym("val")],
                [sym("b_v"), sym("val")],
                [sym("qadd"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("dim_v"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("mc_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("=="),
                    [
                        sym("call"),
                        "rt_w1d_rng_chk",
                        sym("g"),
                        sym("ob_v"),
                        sym("mt_v"),
                        sym("s"),
                        sym("b_v"),
                        sym("qadd"),
                        sym("fl"),
                        sym("dim_v"),
                        sym("rs_v"),
                        sym("mc_v")
                    ],
                    0
                ],
                [sym("ret"), [None]]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("totb"),
                        sym("i64"),
                        [
                            sym("shr"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("g")], 5]], 0],
                            8
                        ]
                    ],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                    [sym("c"), sym("i64"), [sym("or"), sym("p"), 5]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), sym("p")],
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("g")], 5]],
                    sym("totb")
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("p")],
                    0,
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0], -5]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_w1d_rng_run",
                            sym("c"),
                            [sym("sar"), [sym("val->i64"), sym("ob_v")], 3],
                            [sym("sar"), [sym("val->i64"), sym("mt_v")], 3],
                            [sym("val->i64"), sym("s")],
                            [sym("sar"), [sym("val->i64"), sym("b_v")], 3],
                            [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("val->i64"), sym("qadd")]], 3],
                            [sym("val->i64"), sym("fl")],
                            [sym("sar"), [sym("val->i64"), sym("dim_v")], 3],
                            [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
                            [sym("sar"), [sym("val->i64"), sym("mc_v")], 3]
                        ],
                        0
                    ],
                    [sym("ret"), [None]]
                ],
                [sym("ret"), [sym("i64->val"), sym("c")]]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f32_vec_rng_select",
            [
                [sym("g"), sym("val")],
                [sym("ob_v"), sym("val")],
                [sym("mt_v"), sym("val")],
                [sym("s"), sym("val")],
                [sym("b_v"), sym("val")],
                [sym("qadd"), sym("val")],
                [sym("fl"), sym("val")],
                [sym("dim_v"), sym("val")],
                [sym("rs_v"), sym("val")],
                [sym("mc_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("wg"), sym("i64"), [sym("val->i64"), sym("g")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("!="), [sym("and"), sym("wg"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], -5], 248], 184],
                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("wg"), 5]], 0]
                    ],
                    [
                        sym("tailcall"),
                        "rt_b_f32_vec_rng_select",
                        sym("g"),
                        sym("ob_v"),
                        sym("mt_v"),
                        sym("s"),
                        sym("b_v"),
                        sym("qadd"),
                        sym("fl"),
                        sym("dim_v"),
                        sym("rs_v"),
                        sym("mc_v")
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_w1d_rng_chk",
                            sym("g"),
                            sym("ob_v"),
                            sym("mt_v"),
                            sym("s"),
                            sym("b_v"),
                            sym("qadd"),
                            sym("fl"),
                            sym("dim_v"),
                            sym("rs_v"),
                            sym("mc_v")
                        ],
                        0
                    ],
                    [sym("ret"), [None]]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_w1d_rng_run",
                            sym("wg"),
                            [sym("sar"), [sym("val->i64"), sym("ob_v")], 3],
                            [sym("sar"), [sym("val->i64"), sym("mt_v")], 3],
                            [sym("val->i64"), sym("s")],
                            [sym("sar"), [sym("val->i64"), sym("b_v")], 3],
                            [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("val->i64"), sym("qadd")]], 3],
                            [sym("val->i64"), sym("fl")],
                            [sym("sar"), [sym("val->i64"), sym("dim_v")], 3],
                            [sym("sar"), [sym("val->i64"), sym("rs_v")], 3],
                            [sym("sar"), [sym("val->i64"), sym("mc_v")], 3]
                        ],
                        0
                    ],
                    [sym("ret"), [None]]
                ],
                [sym("ret"), sym("g")]
            ]
        ]
    ]

# `rt_fbip_strbuf_to_str`, which AIR lowering selects for the `strbuf-to-str` of a uniquely owned builder that is dead
# after the call (xa-air-sbf-fn turns every other site back into the copying `rt_b_strbuf_to_str`).
def xa_air_rt_w1d_strbuf_freeze_routines():
    return [
        [
            sym("routine"),
            "rt_w1d_fbip_strbuf_to_str_old",
            [[sym("sb"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]],
                    [sym("mode"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("w")]],
                    [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("p"), -5]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3]],
                    [sym("wa"), sym("i64"), [sym("and"), sym("n"), -8]],
                    [sym("obj"), sym("i64"), [sym("-"), sym("w"), 5]],
                    [sym("end"), sym("i64"), [sym("+"), sym("obj"), [sym("shr"), sym("hdr"), 8]]],
                    [sym("send"), sym("i64"), [sym("+"), sym("obj"), [sym("+"), sym("wa"), 32]]],
                    [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("or"), [sym("=="), sym("mode"), 0], [sym("=="), sym("mode"), 3]],
                        [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-start")]],
                        [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                    ],
                    [
                        sym("let"),
                        [[sym("old_ok"), sym("i64"), 0]],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("ab"), 0], [sym("=="), [sym("tc-load"), sym("arena-depth")], 0]],
                            [sym("set!"), sym("old_ok"), 1],
                            [
                                sym("let"),
                                [[sym("ep"), sym("i64"), [sym("tc-load"), sym("arena-epoch")]]],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("ep"), 0],
                                        [
                                            sym("u>="),
                                            [sym("-"), sym("end"), sym("obj")],
                                            [sym("+"), [sym("load"), sym("i64"), sym("p"), 11], 33]
                                        ],
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("end"), 8]], 0], sym("ep")]
                                    ],
                                    [sym("set!"), sym("old_ok"), 1]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("old_ok"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("tail"), sym("i64"), [sym("-"), sym("end"), sym("send")]],
                                    [
                                        sym("at_ob"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), sym("end"), [sym("tc-load"), sym("old-bump")]],
                                                [
                                                    sym("or"),
                                                    [sym("!="), [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1], 0],
                                                    [sym("=="), [sym("tc-load"), sym("non-main")], 2]
                                                ]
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
                                        [sym("=="), sym("at_ob"), 0],
                                        [sym("u>"), sym("tail"), 4096],
                                        [sym("u<"), sym("n"), sym("tail")]
                                    ],
                                    [sym("tailcall"), "rt_b_strbuf_to_str", sym("sb")]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("p"),
                                    [sym("+"), sym("wa"), 19],
                                    [
                                        sym("and"),
                                        [sym("load"), sym("i64"), sym("p"), [sym("+"), sym("wa"), 19]],
                                        [sym("-"), [sym("shl"), 1, [sym("shl"), [sym("and"), sym("n"), 7], 3]], 1]
                                    ]
                                ],
                                [sym("store"), sym("i64"), sym("p"), 11, sym("n")],
                                [sym("store"), sym("i64"), sym("p"), 3, [sym("or"), [sym("shl"), [sym("+"), sym("wa"), 24], 8], 16]],
                                [sym("store"), sym("i64"), sym("p"), -5, 2064],
                                [
                                    sym("if"),
                                    [sym("!="), sym("at_ob"), 0],
                                    [sym("tc-store"), sym("old-bump"), sym("send")],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("tail"), 0],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("send")],
                                            0,
                                            [sym("or"), [sym("shl"), sym("tail"), 8], 16]
                                        ]
                                    ]
                                ],
                                [sym("ret"), [sym("i64->val"), [sym("+"), sym("w"), 5]]]
                            ]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_b_strbuf_to_str", sym("sb")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_strbuf_to_str",
            [[sym("sb"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                    ],
                    [sym("tailcall"), "rt_b_strbuf_to_str", [sym("i64->val"), sym("w")]]
                ],
                [
                    sym("let"),
                    [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("hdr"), 248], 208],
                        [sym("tailcall"), "rt_b_strbuf_to_str", [sym("i64->val"), sym("w")]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3]],
                            [sym("wa"), sym("i64"), [sym("and"), sym("n"), -8]],
                            [sym("end"), sym("i64"), [sym("+"), [sym("-"), sym("w"), 5], [sym("shr"), sym("hdr"), 8]]],
                            [sym("send"), sym("i64"), [sym("+"), [sym("+"), sym("w"), 27], sym("wa")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("n"), 0], [sym("u>"), sym("send"), sym("end")]],
                            [sym("tailcall"), "rt_b_strbuf_to_str", [sym("i64->val"), sym("w")]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                                [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                                [sym("lo"), sym("i64"), [sym("select"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("u<"), [sym("-"), sym("w"), 5], sym("lo")],
                                    [sym("u>="), [sym("-"), sym("w"), 5], [sym("tc-load"), sym("nursery-end")]]
                                ],
                                [sym("tailcall"), "rt_w1d_fbip_strbuf_to_str_old", [sym("i64->val"), sym("w")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("end"), [sym("hp-get")]],
                            [sym("hp-set"), sym("send")],
                            [
                                sym("let"),
                                [[sym("tail"), sym("i64"), [sym("-"), sym("end"), sym("send")]]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("u>"), sym("tail"), 4096], [sym("u<"), sym("n"), sym("tail")]],
                                    [sym("tailcall"), "rt_b_strbuf_to_str", [sym("i64->val"), sym("w")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("tail"), 0],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("send")],
                                        0,
                                        [sym("or"), [sym("shl"), sym("tail"), 8], 16]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("w")],
                            3,
                            [sym("or"), [sym("shl"), [sym("+"), sym("wa"), 24], 8], 16]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 11, sym("n")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], -5, 2064],
                        [
                            sym("let"),
                            [
                                [sym("rem"), sym("i64"), [sym("and"), sym("n"), 7]],
                                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("send")]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("rem"), 0],
                                [sym("store"), sym("i64"), sym("sp"), -8, 0],
                                [
                                    sym("if"),
                                    [sym("<="), sym("rem"), 4],
                                    [
                                        sym("progn"),
                                        [
                                            sym("store"),
                                            sym("i32"),
                                            [sym("ptr+"), sym("sp"), [sym("-"), sym("rem"), 8]],
                                            0,
                                            [sym("trunc"), sym("i32"), 0]
                                        ],
                                        [sym("store"), sym("i32"), sym("sp"), -4, [sym("trunc"), sym("i32"), 0]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<="), sym("rem"), 6],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store"),
                                                sym("i16"),
                                                [sym("ptr+"), sym("sp"), [sym("-"), sym("rem"), 8]],
                                                0,
                                                [sym("trunc"), sym("i16"), 0]
                                            ],
                                            [sym("store"), sym("i16"), sym("sp"), -2, [sym("trunc"), sym("i16"), 0]]
                                        ],
                                        [sym("store"), sym("i8"), sym("sp"), -1, [sym("trunc"), sym("i8"), 0]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("+"), sym("w"), 5]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_alloc_slow",
            [[sym("cap"), sym("i64")], [sym("n"), sym("i64")], [sym("size"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_w1s_pfree_large_alloc", sym("size")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("size"), 8], 208]],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                [sym("store"), sym("i64"), sym("pp"), 16, sym("cap")],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("memset"),
                        [sym("ptr+"), sym("pp"), 24],
                        [sym("trunc"), sym("i8"), 0],
                        [sym("-"), sym("size"), 24]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_alloc_arena",
            [[sym("cap"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("tailcall"),
                    "rt_w1d_strbuf_alloc_slow",
                    sym("cap"),
                    sym("n"),
                    [sym("and"), [sym("+"), sym("cap"), 32], -8]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("size"), sym("i64"), [sym("and"), [sym("+"), sym("cap"), 40], -8]],
                    [sym("ep"), sym("i64"), [sym("tc-load"), sym("arena-epoch")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ep"), 0],
                    [
                        sym("let"),
                        [[sym("gen"), sym("i64"), [sym("tc-load"), sym("arena-epoch-gen")]]],
                        [
                            sym("if"),
                            [sym("<="), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("gen")]], 0],
                            [sym("tailcall"), "rt_w1d_strbuf_alloc_arena_slow", sym("cap"), sym("n"), sym("size")]
                        ],
                        [sym("set!"), sym("ep"), [sym("+"), sym("gen"), 1]],
                        [sym("tc-store"), sym("arena-epoch-gen"), sym("ep")],
                        [sym("tc-store"), sym("arena-epoch"), sym("ep")]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("cur"), sym("i64"), [sym("hp-get")]],
                        [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("size")]]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("nxt"), sym("cur")], [sym("u<="), sym("nxt"), [sym("hl-get")]]],
                        [
                            sym("let"),
                            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                            [sym("hp-set"), sym("nxt")],
                            [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("size"), 8], 208]],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                            [sym("store"), sym("i64"), sym("pp"), 16, sym("cap")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("nxt"), 8]], 0, sym("ep")],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_strbuf_alloc_arena_slow", sym("cap"), sym("n"), sym("size")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_strbuf_alloc_arena_slow",
            [[sym("cap"), sym("i64")], [sym("n"), sym("i64")], [sym("size"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ep"), sym("i64"), [sym("tc-load"), sym("arena-epoch")]]],
                [
                    sym("if"),
                    [sym("=="), sym("ep"), 0],
                    [
                        sym("let"),
                        [[sym("gen"), sym("i64"), [sym("tc-load"), sym("arena-epoch-gen")]]],
                        [
                            sym("if"),
                            [sym("<="), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("gen")]], 0],
                            [
                                sym("set!"),
                                sym("gen"),
                                [
                                    sym("+"),
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_arena_epoch_gen"]], 0, 4294967296],
                                    4294967296
                                ]
                            ]
                        ],
                        [sym("set!"), sym("ep"), [sym("+"), sym("gen"), 1]],
                        [sym("tc-store"), sym("arena-epoch-gen"), sym("ep")],
                        [sym("tc-store"), sym("arena-epoch"), sym("ep")]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("size")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("size"), 8], 208]],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                [sym("store"), sym("i64"), sym("pp"), 16, sym("cap")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("size"), 8]]],
                    0,
                    [sym("tc-load"), sym("arena-epoch")]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ]
    ]

# Single-pass proper-list to fresh boxed vector routines backing direct `(apply vec xs)` lowering: frameless nursery
# bump fast path plus checked slow path for sandbox-2, arenas, and full-nursery/old-space allocations.
# local
def xa_air_rt_w1d_list_to_vec_routines():
    return [
        [
            sym("routine"),
            "rt_w1d_list_to_vec_slow_n",
            [[sym("xs"), sym("val")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("n"), 3]]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                    [sym("vec"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5]]],
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 104]],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("tc-load"), sym("arena-depth")], 0],
                        [sym("u<"), [sym("-"), sym("p"), sym("ns")], [sym("-"), sym("ne"), sym("ns")]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16]]],
                            [sym("c"), sym("i64"), [sym("val->i64"), sym("xs")]],
                            [sym("k"), sym("i64"), sym("n")]
                        ],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [sym("store"), sym("i64"), sym("dp"), 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 7]],
                            [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 15]],
                            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("cur"), sym("val"), sym("xs")], [sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("n")],
                            [
                                sym("call-void"),
                                "rt_rem_slot",
                                [sym("+"), [sym("+"), sym("p"), 16], [sym("shl"), sym("i"), 3]],
                                [
                                    sym("val->i64"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 8]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("cur"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                [sym("ret"), sym("vec")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_list_to_vec_slow",
            [[sym("xs"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("cur"), sym("val"), sym("xs")],
                    [sym("n"), sym("i64"), 0],
                    [sym("sb2"), sym("b1"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2]]
                ],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7], 1],
                    [sym("if"), sym("sb2"), [sym("call-void"), "rt_w1d_sb_charge", 1]],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]],
                    [
                        sym("set!"),
                        sym("cur"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1]], 16]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), sym("sb2"), [sym("=="), sym("n"), 0]],
                    [sym("call-void"), "rt_w1d_sb_charge", 1]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("val->i64"), sym("cur")], 7],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_aplist"], [sym("val->i64"), sym("cur")]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("u>"), sym("n"), 33554432],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                ],
                [sym("tailcall"), "rt_w1d_list_to_vec_slow_n", sym("xs"), sym("n")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_list_to_vec",
            [[sym("xs"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("!="), [sym("tc-load"), sym("arena-depth")], 0]
                ],
                [sym("tailcall"), "rt_w1d_list_to_vec_slow", sym("xs")]
            ],
            [
                sym("let"),
                [[sym("c"), sym("i64"), [sym("val->i64"), sym("xs")]], [sym("n"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("=="), [sym("and"), sym("c"), 7], 1],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]],
                    [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 15]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("c"), 7],
                    [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_aplist"], sym("c")]
                ],
                [sym("if"), [sym("u>"), sym("n"), 33554432], [sym("tailcall"), "rt_prim_oob_val"]],
                [
                    sym("let*"),
                    [
                        [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("n"), 3]]],
                        [sym("cur"), sym("i64"), [sym("hp-get")]],
                        [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]],
                        [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u<"), sym("nxt"), sym("cur")],
                            [sym("u>"), sym("nxt"), [sym("hl-get")]],
                            [
                                sym("u>="),
                                [sym("-"), sym("cur"), sym("ns")],
                                [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
                            ]
                        ],
                        [sym("tailcall"), "rt_w1d_list_to_vec_slow_n", sym("xs"), sym("n")]
                    ],
                    [sym("hp-set"), sym("nxt")],
                    [
                        sym("let"),
                        [
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16]]],
                            [sym("src"), sym("i64"), [sym("val->i64"), sym("xs")]],
                            [sym("k"), sym("i64"), [sym("shr"), sym("n"), 2]]
                        ],
                        [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 104]],
                        [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("s1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 15]],
                                    [sym("s2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s1")], 15]],
                                    [sym("s3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s2")], 15]]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("dp"),
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 7]
                                ],
                                [sym("store"), sym("i64"), sym("dp"), 8, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s1")], 7]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("dp"),
                                    16,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s2")], 7]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("dp"),
                                    24,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s3")], 7]
                                ],
                                [sym("set!"), sym("src"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s3")], 15]],
                                [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32]],
                                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                            ]
                        ],
                        [sym("set!"), sym("k"), [sym("and"), sym("n"), 3]],
                        [
                            sym("while"),
                            [sym(">"), sym("k"), 0],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("dp"),
                                0,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 7]
                            ],
                            [sym("set!"), sym("src"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 15]],
                            [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8]],
                            [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
                    ]
                ]
            ]
        ]
    ]

# Emits the boxed write-barrier check and return tail shared by `vecx` append, push, and sub.
# local
def xa_air_rt_w1d_vecx_wb_ret(cnd):
    return xa_air_rt_pal_ffi_sub(
        [
            sym("let"),
            [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]],
            [
                sym("if"),
                sym("__cnd__"),
                [
                    sym("let"),
                    [
                        [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                        [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("tc-load"), sym("arena-depth")], 0],
                            [sym("u>="), [sym("-"), sym("p"), sym("ns")], [sym("-"), sym("ne"), sym("ns")]]
                        ],
                        [sym("call-void"), "rt_w1d_vecx_wb_slots", sym("res"), sym("n")]
                    ]
                ]
            ],
            [sym("ret"), sym("res")]
        ],
        [cons(sym("__cnd__"), cnd)]
    )

# Emits the single-segment 3-way memcpy / `rt_w1d_vecx_fin` copy dispatch for `vec-push` and `vec-sub`.
# local
def xa_air_rt_w1d_vecx_copy1(src, nb):
    return xa_air_rt_pal_ffi_sub(
        [
            sym("if"),
            [sym("u<"), [sym("-"), sym("__nb__"), 1], 255],
            [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("p"), 16]],
                [sym("i64->ptr"), sym("__src__")],
                sym("__nb__")
            ],
            [
                sym("if"),
                [sym("u<"), [sym("-"), sym("__nb__"), 256], 192],
                [
                    sym("tailcall"),
                    "rt_w1d_vecx_fin",
                    [sym("i64->val"), [sym("or"), sym("p"), 5]],
                    sym("__src__"),
                    sym("__nb__"),
                    0,
                    0
                ],
                [
                    sym("if"),
                    [sym(">"), sym("__nb__"), 0],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("p"), 16]],
                        [sym("i64->ptr"), sym("__src__")],
                        sym("__nb__")
                    ]
                ]
            ]
        ],
        [cons(sym("__src__"), src), cons(sym("__nb__"), nb)]
    )

# Part 1 of the family-polymorphic vector bundle: family classification, boxed write-barrier sweep, and `vec-append`.
# local
def xa_air_rt_w1d_vecx_part_01():
    return xa_air_rt_pal_ffi_sub(
        [
            [
                sym("routine"),
                "rt_w1d_vecx_fam",
                [[sym("v"), sym("val")]],
                sym("->"),
                [sym("i64"), sym("i64"), sym("i64")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0, 0, 0]]
                    ],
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
                            [sym("or"), [sym("=="), sym("sub"), 104], [sym("=="), sym("sub"), 136], [sym("=="), sym("sub"), 56]],
                            [sym("ret"), sym("sub"), 3, 33554432]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("sub"), 88], [sym("=="), sym("sub"), 184]],
                            [sym("ret"), sym("sub"), 2, 134217724]
                        ],
                        [sym("if"), [sym("=="), sym("sub"), 248], [sym("ret"), sym("sub"), 0, 268435456]],
                        [sym("call-void"), "rt_err_type"],
                        [sym("ret"), 0, 0, 0]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_w1d_vecx_wb_slots",
                [[sym("res"), sym("val")], [sym("n"), sym("i64")]],
                sym("->"),
                None,
                [
                    sym("let*"),
                    [
                        [sym("p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("res")], 5]],
                        [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
                    ],
                    [sym("if"), [sym("=="), [sym("tc-load"), sym("arena-depth")], 0], [sym("ret")]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [
                                sym("u<"),
                                [sym("-"), sym("p"), sym("ns")],
                                [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
                            ],
                            [sym("u>="), sym("p"), [sym("tc-load"), sym("arena-base")]],
                            [sym("u<="), [sym("+"), [sym("+"), sym("p"), 16], [sym("shl"), sym("n"), 3]], [sym("hp-get")]]
                        ],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("n")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("slot"),
                                    sym("i64"),
                                    [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("res")], 5], 16], [sym("shl"), sym("i"), 3]]
                                ],
                                [sym("vw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]]
                            ],
                            [
                                sym("if"),
                                [sym("u<"), [sym("-"), [sym("and"), sym("vw"), 7], 1], 6],
                                [sym("call-void"), "rt_rem_slot", sym("slot"), sym("vw")]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_w1d_vecx_fin",
                [
                    [sym("res"), sym("val")],
                    [sym("s1"), sym("i64")],
                    [sym("n1"), sym("i64")],
                    [sym("s2"), sym("i64")],
                    [sym("n2"), sym("i64")]
                ],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [
                        [sym("dd"), sym("i64"), [sym("+"), [sym("val->i64"), sym("res")], 11]],
                        [sym("ss"), sym("i64"), sym("s1")],
                        [sym("nb"), sym("i64"), sym("n1")],
                        [sym("seg"), sym("i64"), 2]
                    ],
                    [
                        sym("while"),
                        [sym(">"), sym("seg"), 0],
                        [
                            sym("if"),
                            [sym("u<"), [sym("-"), sym("nb"), 256], 192],
                            [
                                sym("let"),
                                [
                                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dd")]],
                                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("ss")]],
                                    [sym("k"), sym("i64"), [sym("shr"), sym("nb"), 5]]
                                ],
                                [
                                    sym("while"),
                                    [sym(">"), sym("k"), 0],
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
                                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32]],
                                    [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 32]],
                                    [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("nb"), 16], 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            0,
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 0]
                                        ],
                                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 16]],
                                        [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 16]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("nb"), 8], 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), sym("dp"), 0, [sym("load"), sym("i64"), sym("sp"), 0]],
                                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8]],
                                        [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 8]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("nb"), 4], 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i32"), sym("dp"), 0, [sym("load"), sym("i32"), sym("sp"), 0]],
                                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 4]],
                                        [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 4]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("nb"), 2], 0],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i16"), sym("dp"), 0, [sym("load"), sym("i16"), sym("sp"), 0]],
                                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 2]],
                                        [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 2]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("and"), sym("nb"), 1], 0],
                                    [sym("store"), sym("i8"), sym("dp"), 0, [sym("load"), sym("i8"), sym("sp"), 0]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("nb"), 0],
                                [sym("memcpy"), [sym("i64->ptr"), sym("dd")], [sym("i64->ptr"), sym("ss")], sym("nb")]
                            ]
                        ],
                        [sym("set!"), sym("dd"), [sym("+"), sym("dd"), sym("nb")]],
                        [sym("set!"), sym("ss"), sym("s2")],
                        [sym("set!"), sym("nb"), sym("n2")],
                        [sym("set!"), sym("seg"), [sym("-"), sym("seg"), 1]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("res")], 5]],
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8]],
                        [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0], 248], 104],
                            [sym(">"), sym("n"), 0],
                            [
                                sym("or"),
                                [sym("!="), [sym("tc-load"), sym("arena-depth")], 0],
                                [
                                    sym("u>="),
                                    [sym("-"), sym("p"), sym("ns")],
                                    [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_vecx_wb_slots", sym("res"), sym("n")]
                    ]
                ],
                [sym("ret"), sym("res")]
            ],
            [
                sym("routine"),
                "rt_b_vecx_append",
                [[sym("a"), sym("val")], [sym("b"), sym("val")]],
                sym("->"),
                [sym("val")],
                [
                    sym("let-mv"),
                    [[sym("sub"), sym("i64")], [sym("sh"), sym("i64")], [sym("mx"), sym("i64")]],
                    [sym("call"), "rt_w1d_vecx_fam", sym("a")],
                    [
                        sym("let"),
                        [[sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("wb"), 7], 5],
                            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("sub_b"),
                                    sym("i64"),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5]], 0], 248]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("sub_b"), sym("sub")],
                                [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("na"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5]], 8]
                                ],
                                [sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5]], 8]],
                                [sym("n"), sym("i64"), [sym("+"), sym("na"), sym("nb")]]
                            ],
                            [
                                sym("if"),
                                [sym("u>"), sym("n"), sym("mx")],
                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 6], 1]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("totb"),
                                        sym("i64"),
                                        [sym("and"), [sym("+"), [sym("+"), 16, [sym("shl"), sym("n"), sym("sh")]], 7], -8]
                                    ],
                                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                                    [sym("oa"), sym("i64"), [sym("-"), [sym("val->i64"), sym("a")], 5]],
                                    [sym("ob"), sym("i64"), [sym("-"), [sym("val->i64"), sym("b")], 5]],
                                    [sym("ba"), sym("i64"), [sym("shl"), sym("na"), sym("sh")]],
                                    [sym("bb"), sym("i64"), [sym("shl"), sym("nb"), sym("sh")]]
                                ],
                                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], sym("sub")]],
                                [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("sub"), 104], [sym(">"), sym("n"), 0]],
                                    [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8], 0]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("u<"), [sym("-"), sym("ba"), 256], 192],
                                        [sym("u<"), [sym("-"), sym("bb"), 256], 192]
                                    ],
                                    [
                                        sym("tailcall"),
                                        "rt_w1d_vecx_fin",
                                        [sym("i64->val"), [sym("or"), sym("p"), 5]],
                                        [sym("+"), sym("oa"), 16],
                                        sym("ba"),
                                        [sym("+"), sym("ob"), 16],
                                        sym("bb")
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym(">"), sym("ba"), 0],
                                            [
                                                sym("memcpy"),
                                                [sym("i64->ptr"), [sym("+"), sym("p"), 16]],
                                                [sym("i64->ptr"), [sym("+"), sym("oa"), 16]],
                                                sym("ba")
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">"), sym("bb"), 0],
                                            [
                                                sym("memcpy"),
                                                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("p"), 16], sym("ba")]],
                                                [sym("i64->ptr"), [sym("+"), sym("ob"), 16]],
                                                sym("bb")
                                            ]
                                        ]
                                    ]
                                ],
                                sym("__wb_ret__")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            cons(
                sym("__wb_ret__"),
                xa_air_rt_w1d_vecx_wb_ret([sym("and"), [sym("=="), sym("sub"), 104], [sym(">"), sym("n"), 0]])
            )
        ]
    )

# Part 2 of the family-polymorphic vector bundle: `vec-push` with exact family element conversion and barriers.
# local
def xa_air_rt_w1d_vecx_part_02():
    return xa_air_rt_pal_ffi_sub(
        [
            [
                sym("routine"),
                "rt_b_vecx_push",
                [[sym("v"), sym("val")], [sym("x"), sym("val")]],
                sym("->"),
                [sym("val")],
                [
                    sym("let-mv"),
                    [[sym("sub"), sym("i64")], [sym("sh"), sym("i64")], [sym("mx"), sym("i64")]],
                    [sym("call"), "rt_w1d_vecx_fam", sym("v")],
                    [
                        sym("let"),
                        [[sym("lane"), sym("i64"), 0]],
                        [
                            sym("if"),
                            [sym("=="), sym("sub"), 136],
                            [sym("set!"), sym("lane"), [sym("call"), "rt_w1d_val_to_i64", sym("x")]],
                            [
                                sym("if"),
                                [sym("=="), sym("sub"), 56],
                                [sym("set!"), sym("lane"), [sym("f64->bits"), [sym("call"), "rt_w1d_val_to_f64", sym("x")]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sub"), 88],
                                    [
                                        sym("set!"),
                                        sym("lane"),
                                        [sym("zext"), sym("i64"), [sym("call"), "rt_w1d_val_to_f32_bits", sym("x")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sub"), 184],
                                        [sym("set!"), sym("lane"), [sym("call"), "rt_w1d_val_to_i32", sym("x")]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("sub"), 248],
                                            [sym("set!"), sym("lane"), [sym("call"), "rt_w1d_val_to_u8", sym("x")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("nv"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]], 8]
                                ],
                                [sym("n"), sym("i64"), [sym("+"), sym("nv"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("u>"), sym("n"), sym("mx")],
                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 6], 1]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("totb"),
                                        sym("i64"),
                                        [sym("and"), [sym("+"), [sym("+"), 16, [sym("shl"), sym("n"), sym("sh")]], 7], -8]
                                    ],
                                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                                    [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                    [sym("bv"), sym("i64"), [sym("shl"), sym("nv"), sym("sh")]]
                                ],
                                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], sym("sub")]],
                                [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                                [
                                    sym("if"),
                                    [sym("!="), sym("sub"), 104],
                                    [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8], 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sub"), 104],
                                    [sym("storex"), sym("val"), sym("pp"), sym("nv"), 8, 16, sym("x")],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sh"), 3],
                                        [sym("storex"), sym("i64"), sym("pp"), sym("nv"), 8, 16, sym("lane")],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("sh"), 2],
                                            [sym("storex"), sym("i32"), sym("pp"), sym("nv"), 4, 16, [sym("trunc"), sym("i32"), sym("lane")]],
                                            [sym("storex"), sym("i8"), sym("pp"), sym("nv"), 1, 16, [sym("trunc"), sym("i8"), sym("lane")]]
                                        ]
                                    ]
                                ],
                                sym("__cp1__"),
                                sym("__wb_ret__")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            cons(sym("__cp1__"), xa_air_rt_w1d_vecx_copy1([sym("+"), sym("ov"), 16], sym("bv"))),
            cons(sym("__wb_ret__"), xa_air_rt_w1d_vecx_wb_ret([sym("=="), sym("sub"), 104]))
        ]
    )

# Part 3 of the family-polymorphic vector bundle: `vec-sub` and thin tail-calling `vec-take`, `vec-drop`, `vec-tail`.
# local
def xa_air_rt_w1d_vecx_part_03():
    return xa_append_fast(
        xa_air_rt_pal_ffi_sub(
            [
                [
                    sym("routine"),
                    "rt_b_vecx_sub",
                    [[sym("v"), sym("val")], [sym("lo_v"), sym("val")], [sym("hi_v"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [
                        sym("let-mv"),
                        [[sym("sub"), sym("i64")], [sym("sh"), sym("i64")], [sym("mx"), sym("i64")]],
                        [sym("call"), "rt_w1d_vecx_fam", sym("v")],
                        [
                            sym("let"),
                            [
                                [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]],
                                [sym("whi"), sym("i64"), [sym("val->i64"), sym("hi_v")]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), [sym("and"), sym("wlo"), 7], 0],
                                    [sym("!="), [sym("and"), sym("whi"), 7], 0]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("lo"), sym("i64"), [sym("sar"), sym("wlo"), 3]],
                                    [sym("hi"), sym("i64"), [sym("sar"), sym("whi"), 3]],
                                    [
                                        sym("nv"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]], 8]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("or"),
                                        [sym("<"), sym("lo"), 0],
                                        [sym(">"), sym("lo"), sym("hi")],
                                        [sym(">"), sym("hi"), sym("nv")]
                                    ],
                                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("n"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]]],
                                    [
                                        sym("if"),
                                        [sym("u>"), sym("n"), sym("mx")],
                                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 6], 1]]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("totb"),
                                                sym("i64"),
                                                [sym("and"), [sym("+"), [sym("+"), 16, [sym("shl"), sym("n"), sym("sh")]], 7], -8]
                                            ],
                                            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                                            [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                                            [sym("nb"), sym("i64"), [sym("shl"), sym("n"), sym("sh")]]
                                        ],
                                        [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], sym("sub")]],
                                        [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("!="), sym("sub"), 104], [sym(">"), sym("n"), 0]],
                                            [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8], 0]
                                        ],
                                        sym("__cp1__"),
                                        sym("__wb_ret__")
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("routine"),
                    "rt_b_vecx_take",
                    [[sym("v"), sym("val")], [sym("k"), sym("val")]],
                    sym("->"),
                    [sym("val")],
                    [sym("attrs"), sym("noguard")],
                    [sym("tailcall"), "rt_b_vecx_sub", sym("v"), [sym("fix-word"), 0], sym("k")]
                ]
            ],
            [
                cons(
                    sym("__cp1__"),
                    xa_air_rt_w1d_vecx_copy1([sym("+"), [sym("+"), sym("ov"), 16], [sym("shl"), sym("lo"), sym("sh")]], sym("nb"))
                ),
                cons(
                    sym("__wb_ret__"),
                    xa_air_rt_w1d_vecx_wb_ret([sym("and"), [sym("=="), sym("sub"), 104], [sym(">"), sym("n"), 0]])
                )
            ]
        ),
        xa_air_rt_sub_rows(
            [
                sym("routine"),
                sym("__nm__"),
                sym("__params__"),
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]],
                    [sym("if"), [sym("!="), [sym("and"), sym("wv"), 7], 5], [sym("tailcall"), "rt_err_type_val"]],
                    [
                        sym("let"),
                        [
                            [
                                sym("sub"),
                                sym("i64"),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5]], 0], 248]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("sub"), 104],
                                [sym("=="), sym("sub"), 136],
                                [sym("=="), sym("sub"), 56],
                                [sym("=="), sym("sub"), 88],
                                [sym("=="), sym("sub"), 184],
                                [sym("=="), sym("sub"), 248]
                            ],
                            [
                                sym("tailcall"),
                                "rt_b_vecx_sub",
                                sym("v"),
                                sym("__lo__"),
                                [
                                    sym("fix-word"),
                                    [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5]], 8], 3]
                                ]
                            ],
                            [sym("tailcall"), "rt_err_type_val"]
                        ]
                    ]
                ]
            ],
            [sym("__nm__"), sym("__params__"), sym("__lo__")],
            [
                ["rt_b_vecx_drop", [[sym("v"), sym("val")], [sym("k"), sym("val")]], sym("k")],
                ["rt_b_vecx_tail", [[sym("v"), sym("val")]], [sym("fix-word"), 8]]
            ],
            None
        )
    )

# Assembles the Wave-T21 Pillar C family-polymorphic vector routines merged via xa-air-rt-w1d-vec-make-routines.
# local
def xa_air_rt_w1d_vecx_routines():
    __th_1 = xa_air_rt_w1d_vecx_part_03()
    __th_2 = xa_append_fast(xa_air_rt_w1d_vecx_part_02(), __th_1)
    return xa_append_fast(xa_air_rt_w1d_vecx_part_01(), __th_2)

# Splat rows of the vector classifier (34, 1, 39, 2 and 62 at 32-byte strides): the SSE2 and NEON kernels read the
# first 16 bytes of a row and the AVX2 kernel all 32.
def xa_air_rt_w1d_html_data():
    return [[sym("data"), "rt_d_simd_html", "raw", xa_air_rt_w1d_splats32_rev([62, 2, 39, 1, 34], None)]]

# Emits the vector HTML special-byte classifier expression for vector variable `v`.
# local
def xa_air_rt_w1d_html_cls(v):
    return xa_air_rt_pal_ffi_sub(
        [
            sym("vor"),
            [sym("veq"), sym("__v__"), sym("k34")],
            [
                sym("vor"),
                [sym("veq"), [sym("vor"), sym("__v__"), sym("k1")], sym("k39")],
                [sym("veq"), [sym("vor"), sym("__v__"), sym("k2")], sym("k62")]
            ]
        ],
        [cons(sym("__v__"), v)]
    )

# Emits the 6 `let*` bindings loading the HTML splat table rows at vector width `w` (16 or 32).
# local
def xa_air_rt_w1d_html_splats(w):
    return xa_air_rt_pal_ffi_sub(
        [
            [sym("tb"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_html"]]]],
            [
                sym("k34"),
                [sym("vec"), sym("i8"), sym("__w__")],
                [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 0]
            ],
            [
                sym("k1"),
                [sym("vec"), sym("i8"), sym("__w__")],
                [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 32]
            ],
            [
                sym("k39"),
                [sym("vec"), sym("i8"), sym("__w__")],
                [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 64]
            ],
            [
                sym("k2"),
                [sym("vec"), sym("i8"), sym("__w__")],
                [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 96]
            ],
            [
                sym("k62"),
                [sym("vec"), sym("i8"), sym("__w__")],
                [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 128]
            ]
        ],
        [cons(sym("__w__"), w)]
    )

# Emits the 8-byte SWAR HTML special-byte test `let*` block for word expression `wexpr` and trailing forms `tail`.
# local
def xa_air_rt_w1d_html_swar(wexpr, tail_2):
    return cons(
        sym("let*"),
        cons(
            xa_air_rt_pal_ffi_sub(
                [
                    [sym("w"), sym("i64"), sym("__wexpr__")],
                    [sym("x1"), sym("i64"), [sym("xor"), sym("w"), 2459565876494606882]],
                    [sym("x2"), sym("i64"), [sym("xor"), [sym("or"), sym("w"), sym("ones")], 2821266740684990247]],
                    [
                        sym("x3"),
                        sym("i64"),
                        [sym("xor"), [sym("or"), sym("w"), 144680345676153346], 4485090715960753726]
                    ],
                    [
                        sym("hz"),
                        sym("i64"),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("and"), [sym("-"), sym("x1"), sym("ones")], [sym("xor"), sym("x1"), -1]],
                                [
                                    sym("or"),
                                    [sym("and"), [sym("-"), sym("x2"), sym("ones")], [sym("xor"), sym("x2"), -1]],
                                    [sym("and"), [sym("-"), sym("x3"), sym("ones")], [sym("xor"), sym("x3"), -1]]
                                ]
                            ],
                            sym("highs")
                        ]
                    ]
                ],
                [cons(sym("__wexpr__"), wexpr)]
            ),
            cons(
                [
                    sym("if"),
                    [sym("!="), sym("hz"), 0],
                    [
                        sym("ret"),
                        [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("shr"), [sym("ctz"), sym("hz")], 3]], 3]]
                    ]
                ],
                tail_2
            )
        )
    )

# Entry, full checks and the SWAR word scan of bytes-find-html-special.
# local
def xa_air_rt_w1d_html_scan_a():
    return xa_air_rt_pal_ffi_sub(
        [
            [
                sym("routine"),
                "rt_b_bytes_find_html_special",
                [[sym("s"), sym("val")], [sym("start"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [
                        [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                        [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), [sym("or"), [sym("+"), sym("ws"), 6], sym("wstart")], 7], 0],
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1d_html_special_full",
                            [sym("i64->val"), sym("ws")],
                            [sym("i64->val"), sym("wstart")]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        [
                            sym("if"),
                            [sym("u>="), sym("pos"), sym("slen")],
                            [
                                sym("if"),
                                [sym("<"), sym("pos"), 0],
                                [
                                    sym("tailcall"),
                                    "rt_w1d_html_special_full",
                                    [sym("i64->val"), sym("ws")],
                                    [sym("i64->val"), sym("wstart")]
                                ],
                                [sym("ret"), [sym("i64->val"), -8]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14]]]],
                            [
                                sym("if"),
                                [sym(">"), [sym("+"), sym("pos"), 16], sym("slen")],
                                [sym("tailcall"), "rt_w1d_html_special_words", sym("sp"), sym("pos"), sym("slen")]
                            ],
                            [
                                sym("impl"),
                                [
                                    sym("x86-64"),
                                    [
                                        sym("let*"),
                                        sym("__splats16_entry__"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("m"), 0],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3]]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">"), [sym("+"), sym("p2"), 16], sym("slen")],
                                            [
                                                sym("progn"),
                                                [sym("if"), [sym(">="), sym("p2"), sym("slen")], [sym("ret"), [sym("i64->val"), -8]]],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                                        [
                                                            sym("w"),
                                                            [sym("vec"), sym("i8"), 16],
                                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")]
                                                        ],
                                                        [sym("m2"), sym("i64"), [sym("vmask"), sym("__clsw__")]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), sym("m2"), 0],
                                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m2")]], 3]]]
                                                    ],
                                                    [sym("ret"), [sym("i64->val"), -8]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym(">="), [sym("-"), sym("slen"), sym("p2")], 64],
                                                [
                                                    sym("!="),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                                    0
                                                ]
                                            ],
                                            [sym("tailcall"), "rt_w1x_html_special_avx", sym("sp"), sym("p2"), sym("slen")]
                                        ],
                                        [sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("p2"), sym("slen")]
                                    ]
                                ],
                                [sym("aarch64"), [sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("pos"), sym("slen")]],
                                [
                                    sym("portable"),
                                    [sym("tailcall"), "rt_w1d_html_special_words", sym("sp"), sym("pos"), sym("slen")]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_w1d_html_special_full",
                [[sym("s"), sym("val")], [sym("start"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [
                        [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                        [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("ws"), 7], 2],
                        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("wstart"), 7], 0],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        [sym("if"), [sym("<"), sym("pos"), 0], [sym("set!"), sym("pos"), 0]],
                        [
                            sym("if"),
                            [sym(">="), sym("pos"), sym("slen")],
                            [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1], [sym("ret"), [sym("i64->val"), -8]]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("tailcall"),
                                "rt_b_bytes_find_html_special",
                                [sym("i64->val"), sym("ws")],
                                [sym("i64->val"), [sym("shl"), sym("pos"), 3]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14]]],
                                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                                [sym("f"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328]], 0]],
                                [sym("p0"), sym("i64"), sym("pos")],
                                [sym("lim"), sym("i64"), sym("slen")]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("f"), 0],
                                [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1], [sym("ret"), [sym("i64->val"), -8]]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("<="), sym("f"), 1048576],
                                    [sym("<"), [sym("+"), sym("p0"), [sym("shl"), sym("f"), 6]], sym("slen")]
                                ],
                                [sym("set!"), sym("lim"), [sym("+"), sym("p0"), [sym("shl"), sym("f"), 6]]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("pos"), sym("lim")],
                                [
                                    sym("let"),
                                    [[sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("u<"), sym("b"), 64],
                                            [sym("!="), [sym("and"), [sym("shr"), 5764608364847824896, sym("b")], 1], 0]
                                        ],
                                        [
                                            sym("progn"),
                                            [
                                                sym("call-void"),
                                                "rt_w1d_sb_charge",
                                                [sym("+"), 1, [sym("shr"), [sym("-"), sym("pos"), sym("p0")], 6]]
                                            ],
                                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("lim"), sym("slen")],
                                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("f"), 1]],
                                [
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    [sym("+"), 1, [sym("shr"), [sym("-"), sym("slen"), sym("p0")], 6]]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), -8]]
                        ]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_w1d_html_special_words",
                [[sym("sp"), sym("ptr")], [sym("pos"), sym("i64")], [sym("slen"), sym("i64")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("ones"), sym("i64"), 72340172838076673], [sym("highs"), sym("i64"), -9187201950435737472]],
                    [
                        sym("while"),
                        [sym("<="), [sym("+"), sym("pos"), 8], sym("slen")],
                        sym("__swar1__"),
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 8]]
                    ],
                    [sym("if"), [sym(">="), sym("pos"), sym("slen")], [sym("ret"), [sym("i64->val"), -8]]],
                    [sym("if"), [sym(">="), sym("slen"), 8], sym("__swar2__")],
                    [
                        sym("while"),
                        [sym("<"), sym("pos"), sym("slen")],
                        [
                            sym("let"),
                            [[sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("u<"), sym("b"), 64],
                                    [sym("!="), [sym("and"), [sym("shr"), 5764608364847824896, sym("b")], 1], 0]
                                ],
                                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3]]]
                            ]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1]]
                    ],
                    [sym("ret"), [sym("i64->val"), -8]]
                ]
            ]
        ],
        [
            cons(
                sym("__splats16_entry__"),
                xa_append_fast(
                    xa_air_rt_w1d_html_splats(16),
                    [
                        [
                            sym("v"),
                            [sym("vec"), sym("i8"), 16],
                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                        ],
                        [sym("m"), sym("i64"), [sym("vmask"), xa_air_rt_w1d_html_cls(sym("v"))]],
                        [sym("p2"), sym("i64"), [sym("+"), sym("pos"), 16]]
                    ]
                )
            ),
            cons(sym("__clsw__"), xa_air_rt_w1d_html_cls(sym("w"))),
            cons(
                sym("__swar1__"),
                xa_air_rt_w1d_html_swar([sym("load"), sym("i64"), sym("sp"), sym("pos")], None)
            ),
            cons(
                sym("__swar2__"),
                xa_air_rt_w1d_html_swar([
                    sym("shr"),
                    [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("slen"), 8]],
                    [sym("shl"), [sym("-"), [sym("+"), sym("pos"), 8], sym("slen")], 3]
                ], [[sym("ret"), [sym("i64->val"), -8]]])
            )
        ]
    )

# Emits the x86-64 vector scan `let*` body for `rt_w1x_html_special_sse` (w=16) and `rt_w1x_html_special_avx` (w=32).
# local
def xa_air_rt_w1d_html_x64_body(w, w2, vz):
    hit_pos = (
        [
            sym("progn"),
            [sym("vzeroupper")],
            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3]]]
        ]
        if al_truthy(vz)
        else [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3]]]
    )
    hit_last = (
        [
            sym("progn"),
            [sym("vzeroupper")],
            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3]]]
        ]
        if al_truthy(vz)
        else [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3]]]
    )
    return cons(
        sym("let*"),
        cons(
            xa_air_rt_w1d_html_splats(w),
            xa_append_fast(
                xa_air_rt_pal_ffi_sub(
                    [
                        [
                            sym("while"),
                            [sym("<="), [sym("+"), sym("pos"), sym("__w2__")], sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("v0"),
                                        [sym("vec"), sym("i8"), sym("__w__")],
                                        [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("sp"), sym("pos")]
                                    ],
                                    [
                                        sym("v1"),
                                        [sym("vec"), sym("i8"), sym("__w__")],
                                        [
                                            sym("vload"),
                                            [sym("vec"), sym("i8"), sym("__w__")],
                                            sym("sp"),
                                            [sym("+"), sym("pos"), sym("__w__")]
                                        ]
                                    ],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [sym("vmask"), sym("__c0__")],
                                            [sym("shl"), [sym("vmask"), sym("__c1__")], sym("__w__")]
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("!="), sym("m"), 0], sym("__hpos__")]
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("__w2__")]]
                        ],
                        [
                            sym("if"),
                            [sym("<="), [sym("+"), sym("pos"), sym("__w__")], sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("v"),
                                        [sym("vec"), sym("i8"), sym("__w__")],
                                        [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("sp"), sym("pos")]
                                    ],
                                    [sym("m"), sym("i64"), [sym("vmask"), sym("__cv__")]]
                                ],
                                [sym("if"), [sym("!="), sym("m"), 0], sym("__hpos__")],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("__w__")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), sym("slen")],
                            [
                                sym("let*"),
                                [
                                    [sym("last"), sym("i64"), [sym("-"), sym("slen"), sym("__w__")]],
                                    [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                    [
                                        sym("v"),
                                        [sym("vec"), sym("i8"), sym("__w__")],
                                        [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("sp"), sym("last")]
                                    ],
                                    [
                                        sym("m"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [sym("vmask"), sym("__cv__")],
                                            [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("!="), sym("m"), 0], sym("__hlast__")]
                            ]
                        ]
                    ],
                    [
                        cons(sym("__w__"), w),
                        cons(sym("__w2__"), w2),
                        cons(sym("__c0__"), xa_air_rt_w1d_html_cls(sym("v0"))),
                        cons(sym("__c1__"), xa_air_rt_w1d_html_cls(sym("v1"))),
                        cons(sym("__cv__"), xa_air_rt_w1d_html_cls(sym("v"))),
                        cons(sym("__hpos__"), hit_pos),
                        cons(sym("__hlast__"), hit_last)
                    ]
                ),
                (
                    [[sym("vzeroupper")], [sym("ret"), [sym("i64->val"), -8]]]
                    if al_truthy(vz)
                    else [[sym("ret"), [sym("i64->val"), -8]]]
                )
            )
        )
    )

# The 16-byte and AVX2 vector kernels of bytes-find-html-special.
# local
def xa_air_rt_w1d_html_scan_b():
    return xa_air_rt_pal_ffi_sub(
        [
            [
                sym("routine"),
                "rt_w1x_html_special_sse",
                [[sym("sp"), sym("ptr")], [sym("pos"), sym("i64")], [sym("slen"), sym("i64")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("impl"),
                    [sym("x86-64"), sym("__sse_x64__")],
                    [
                        sym("aarch64"),
                        [
                            sym("let*"),
                            sym("__splats16__"),
                            [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("pos"), 32], sym("slen")],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("v0"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                        ],
                                        [
                                            sym("v1"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("+"), sym("pos"), 16]]
                                        ],
                                        [sym("e0"), [sym("vec"), sym("i8"), 16], sym("__c0__")],
                                        [sym("e1"), [sym("vec"), sym("i8"), 16], sym("__c1__")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("vred"), sym("min"), [sym("vor"), sym("e0"), sym("e1")]], 0],
                                        [
                                            sym("let"),
                                            [[sym("m0"), sym("i64"), [sym("vmask"), sym("e0")]]],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("m0"), 0],
                                                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m0")]], 3]]]
                                            ],
                                            [
                                                sym("ret"),
                                                [
                                                    sym("fix-word"),
                                                    [sym("shl"), [sym("+"), [sym("+"), sym("pos"), 16], [sym("ctz"), [sym("vmask"), sym("e1")]]], 3]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 32]]
                            ],
                            [
                                sym("if"),
                                [sym("<="), [sym("+"), sym("pos"), 16], sym("slen")],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("v"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                        ],
                                        [sym("e"), [sym("vec"), sym("i8"), 16], sym("__cv__")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("vred"), sym("min"), sym("e")], 0],
                                        [
                                            sym("ret"),
                                            [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), [sym("vmask"), sym("e")]]], 3]]
                                        ]
                                    ],
                                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("pos"), sym("slen")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16]],
                                        [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                                        [
                                            sym("v"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("last")]
                                        ],
                                        [
                                            sym("m"),
                                            sym("i64"),
                                            [
                                                sym("and"),
                                                [sym("vmask"), sym("__cv__")],
                                                [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("m"), 0],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3]]]
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), -8]]
                        ]
                    ],
                    [
                        sym("portable"),
                        [sym("tailcall"), "rt_w1d_html_special_words", sym("sp"), sym("pos"), sym("slen")]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_w1x_html_special_avx",
                [[sym("sp"), sym("ptr")], [sym("pos"), sym("i64")], [sym("slen"), sym("i64")]],
                sym("->"),
                [sym("val")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("impl"),
                    [sym("x86-64"), sym("__avx_x64__")],
                    [sym("windows"), [sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("pos"), sym("slen")]],
                    [sym("portable"), [sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("pos"), sym("slen")]]
                ]
            ]
        ],
        [
            cons(sym("__sse_x64__"), xa_air_rt_w1d_html_x64_body(16, 32, None)),
            cons(sym("__avx_x64__"), xa_air_rt_w1d_html_x64_body(32, 64, 1)),
            cons(sym("__splats16__"), xa_air_rt_w1d_html_splats(16)),
            cons(sym("__c0__"), xa_air_rt_w1d_html_cls(sym("v0"))),
            cons(sym("__c1__"), xa_air_rt_w1d_html_cls(sym("v1"))),
            cons(sym("__cv__"), xa_air_rt_w1d_html_cls(sym("v")))
        ]
    )

# Returns the bytes-find-html-special routines (entry, full checks, SWAR word scan, 16-byte and AVX2 kernels).
def xa_air_rt_w1d_html_scan_routines():
    return xa_air_rt_w1d_concat([xa_air_rt_w1d_html_scan_a(), xa_air_rt_w1d_html_scan_b()])

