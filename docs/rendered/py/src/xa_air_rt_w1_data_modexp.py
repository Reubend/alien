# [Alien pure view (python) | 16 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Static modexp data: lazy CPUID flag word (8 B) and parameter validation error message.
def xa_air_rt_w1d_modexp_data():
    return [
        [sym("data"), "rt_d_modexp_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
        [
            sym("data"),
            "rt_d_modexp_bad",
            "string",
            "bytes-modexp-ct: invalid modulus (odd >= 3, 1..512 bytes) or input length (> 512 bytes)\n"
        ]
    ]

# Portable fallback stubs for targets without the x86-64 BMI2+ADX+AVX2 Montgomery leaves.
def xa_air_rt_w1d_modexp_nonx64_stubs():
    return [
        [
            sym("routine"),
            "rt_modexp_hw_probe",
            [[sym("dummy"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 1]
        ],
        [
            sym("routine"),
            "rt_mont_mul_hw",
            [
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("tp"), sym("i64")],
                [sym("nl"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_mont_sqr_hw",
            [
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("tp"), sym("i64")],
                [sym("nl"), sym("i64")],
                [sym("cnt"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_mont_gather_hw",
            [
                [sym("dp"), sym("i64")],
                [sym("tblp"), sym("i64")],
                [sym("idx"), sym("i64")],
                [sym("nl"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_mont_rmodn_hw",
            [[sym("dp"), sym("i64")], [sym("mp"), sym("i64")], [sym("tp"), sym("i64")], [sym("nl"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_p384_mont_mul_hw",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_p384_mont_sq_hw",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_p384_add_hw",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_p384_sub_hw",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_p384_lookup_hw",
            [[sym("dp"), sym("i64")], [sym("tp"), sym("i64")], [sym("k"), sym("i64")], [sym("e"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), 0]
        ]
    ]

# Lazy HW dispatch probe, portable 64-bit CIOS Montgomery multiply, and mul/sqr dispatch wrappers.
# local
def xa_air_rt_w1d_modexp_mul_routines():
    return [
        [
            sym("routine"),
            "rt_w1d_modexp_hw_flags",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("fp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_modexp_hw_flags"]]]],
                    [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), 0]]
                ],
                [sym("if"), [sym("!="), sym("f"), 0], [sym("ret"), sym("f")]],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("call"), "rt_modexp_hw_probe", 0]]],
                    [sym("store"), sym("i64"), sym("fp"), 0, sym("v")],
                    [sym("ret"), sym("v")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_modexp_mont_mul_sw",
            [
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("tp"), sym("i64")],
                [sym("nl"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [sym("n"), sym("ptr"), [sym("i64->ptr"), sym("mp")]],
                    [True, sym("ptr"), [sym("i64->ptr"), sym("tp")]],
                    [sym("n0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tp")], 1040]],
                    [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3]],
                    [sym("z"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<="), sym("z"), sym("nb")],
                    [sym("store"), sym("i64"), True, sym("z"), 0],
                    [sym("set!"), sym("z"), [sym("+"), sym("z"), 8]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("nb")],
                    [
                        sym("let"),
                        [
                            [sym("bi"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("i")]],
                            [sym("c"), sym("i64"), 0],
                            [sym("j"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), sym("nb")],
                            [
                                sym("let*"),
                                [
                                    [sym("aj"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("j")]],
                                    [sym("lo"), sym("i64"), [sym("*"), sym("aj"), sym("bi")]],
                                    [sym("hi"), sym("i64"), [sym("umulh"), sym("aj"), sym("bi")]],
                                    [sym("tj"), sym("i64"), [sym("load"), sym("i64"), True, sym("j")]],
                                    [sym("s1"), sym("i64"), [sym("+"), sym("tj"), sym("lo")]],
                                    [sym("c1"), sym("i64"), [sym("select"), [sym("u<"), sym("s1"), sym("tj")], 1, 0]],
                                    [sym("s2"), sym("i64"), [sym("+"), sym("s1"), sym("c")]],
                                    [sym("c2"), sym("i64"), [sym("select"), [sym("u<"), sym("s2"), sym("s1")], 1, 0]]
                                ],
                                [sym("store"), sym("i64"), True, sym("j"), sym("s2")],
                                [sym("set!"), sym("c"), [sym("+"), sym("hi"), [sym("+"), sym("c1"), sym("c2")]]]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("tn"), sym("i64"), [sym("load"), sym("i64"), True, sym("nb")]],
                                [sym("s3"), sym("i64"), [sym("+"), sym("tn"), sym("c")]]
                            ],
                            [sym("store"), sym("i64"), True, sym("nb"), sym("s3")],
                            [
                                sym("store"),
                                sym("i64"),
                                True,
                                [sym("+"), sym("nb"), 8],
                                [sym("select"), [sym("u<"), sym("s3"), sym("tn")], 1, 0]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("m"), sym("i64"), [sym("*"), [sym("load"), sym("i64"), True, 0], sym("n0")]],
                            [sym("n0w"), sym("i64"), [sym("load"), sym("i64"), sym("n"), 0]],
                            [sym("lo0"), sym("i64"), [sym("*"), sym("m"), sym("n0w")]],
                            [sym("hi0"), sym("i64"), [sym("umulh"), sym("m"), sym("n0w")]],
                            [sym("s0"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), True, 0], sym("lo0")]],
                            [
                                sym("c"),
                                sym("i64"),
                                [sym("+"), sym("hi0"), [sym("select"), [sym("u<"), sym("s0"), sym("lo0")], 1, 0]]
                            ],
                            [sym("j"), sym("i64"), 8]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), sym("nb")],
                            [
                                sym("let*"),
                                [
                                    [sym("nj"), sym("i64"), [sym("load"), sym("i64"), sym("n"), sym("j")]],
                                    [sym("lo"), sym("i64"), [sym("*"), sym("m"), sym("nj")]],
                                    [sym("hi"), sym("i64"), [sym("umulh"), sym("m"), sym("nj")]],
                                    [sym("tj"), sym("i64"), [sym("load"), sym("i64"), True, sym("j")]],
                                    [sym("s1"), sym("i64"), [sym("+"), sym("tj"), sym("lo")]],
                                    [sym("c1"), sym("i64"), [sym("select"), [sym("u<"), sym("s1"), sym("tj")], 1, 0]],
                                    [sym("s2"), sym("i64"), [sym("+"), sym("s1"), sym("c")]],
                                    [sym("c2"), sym("i64"), [sym("select"), [sym("u<"), sym("s2"), sym("s1")], 1, 0]]
                                ],
                                [sym("store"), sym("i64"), True, [sym("-"), sym("j"), 8], sym("s2")],
                                [sym("set!"), sym("c"), [sym("+"), sym("hi"), [sym("+"), sym("c1"), sym("c2")]]]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("tn"), sym("i64"), [sym("load"), sym("i64"), True, sym("nb")]],
                                [sym("s3"), sym("i64"), [sym("+"), sym("tn"), sym("c")]],
                                [sym("c3"), sym("i64"), [sym("select"), [sym("u<"), sym("s3"), sym("tn")], 1, 0]]
                            ],
                            [sym("store"), sym("i64"), True, [sym("-"), sym("nb"), 8], sym("s3")],
                            [
                                sym("store"),
                                sym("i64"),
                                True,
                                sym("nb"),
                                [sym("+"), [sym("load"), sym("i64"), True, [sym("+"), sym("nb"), 8]], sym("c3")]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [
                    sym("let"),
                    [[sym("bor"), sym("i64"), 0], [sym("j"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), sym("nb")],
                        [
                            sym("let*"),
                            [
                                [sym("tj"), sym("i64"), [sym("load"), sym("i64"), True, sym("j")]],
                                [sym("nj"), sym("i64"), [sym("load"), sym("i64"), sym("n"), sym("j")]],
                                [sym("d1"), sym("i64"), [sym("-"), sym("tj"), sym("nj")]],
                                [sym("b1"), sym("i64"), [sym("select"), [sym("u<"), sym("tj"), sym("nj")], 1, 0]],
                                [sym("d2"), sym("i64"), [sym("-"), sym("d1"), sym("bor")]],
                                [sym("b2"), sym("i64"), [sym("select"), [sym("u<"), sym("d1"), sym("bor")], 1, 0]]
                            ],
                            [sym("store"), sym("i64"), sym("d"), sym("j"), sym("d2")],
                            [sym("set!"), sym("bor"), [sym("or"), sym("b1"), sym("b2")]]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("keep"),
                                sym("i64"),
                                [
                                    sym("-"),
                                    0,
                                    [sym("select"), [sym("u<"), [sym("load"), sym("i64"), True, sym("nb")], sym("bor")], 1, 0]
                                ]
                            ],
                            [sym("k"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("nb")],
                            [
                                sym("let"),
                                [
                                    [sym("tv"), sym("i64"), [sym("load"), sym("i64"), True, sym("k")]],
                                    [sym("dv"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("k")]]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("d"),
                                    sym("k"),
                                    [sym("xor"), sym("dv"), [sym("and"), sym("keep"), [sym("xor"), sym("tv"), sym("dv")]]]
                                ]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_modexp_mont_mul",
            [
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("sb"), sym("i64")],
                [sym("nl"), sym("i64")],
                [sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("hw"), 2], 0],
                [
                    sym("call-void"),
                    "rt_mont_mul_hw",
                    sym("dp"),
                    sym("ap"),
                    sym("bp"),
                    sym("sb"),
                    [sym("+"), sym("sb"), 3072],
                    sym("nl")
                ],
                [
                    sym("call-void"),
                    "rt_w1d_modexp_mont_mul_sw",
                    sym("dp"),
                    sym("ap"),
                    sym("bp"),
                    sym("sb"),
                    [sym("+"), sym("sb"), 3072],
                    sym("nl")
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_modexp_mont_sqr_n",
            [
                [sym("dp"), sym("i64")],
                [sym("sb"), sym("i64")],
                [sym("nl"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("hw"), 2], 0],
                [
                    sym("call-void"),
                    "rt_mont_sqr_hw",
                    sym("dp"),
                    sym("dp"),
                    sym("sb"),
                    [sym("+"), sym("sb"), 3072],
                    sym("nl"),
                    sym("cnt")
                ],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("cnt")],
                        [
                            sym("call-void"),
                            "rt_w1d_modexp_mont_mul_sw",
                            sym("dp"),
                            sym("dp"),
                            sym("dp"),
                            sym("sb"),
                            [sym("+"), sym("sb"), 3072],
                            sym("nl")
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ]
    ]

# Constant-time limb arithmetic helpers: fused 2-pass modular doubling and modular addition.
# local
def xa_air_rt_w1d_modexp_arith_routines():
    return [
        [
            sym("routine"),
            "rt_w1d_modexp_dbl_mod",
            [
                [sym("dp"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("tmp_p"), sym("i64")],
                [sym("nl"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("n"), sym("ptr"), [sym("i64->ptr"), sym("mp")]],
                    [sym("u"), sym("ptr"), [sym("i64->ptr"), sym("tmp_p")]],
                    [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3]],
                    [sym("carry"), sym("i64"), 0],
                    [sym("bor"), sym("i64"), 0],
                    [sym("j"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("nb")],
                    [
                        sym("let*"),
                        [
                            [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("j")]],
                            [sym("y"), sym("i64"), [sym("or"), [sym("shl"), sym("x"), 1], sym("carry")]],
                            [sym("nj"), sym("i64"), [sym("load"), sym("i64"), sym("n"), sym("j")]],
                            [sym("d1"), sym("i64"), [sym("-"), sym("y"), sym("nj")]],
                            [sym("b1"), sym("i64"), [sym("select"), [sym("u<"), sym("y"), sym("nj")], 1, 0]],
                            [sym("d2"), sym("i64"), [sym("-"), sym("d1"), sym("bor")]],
                            [sym("b2"), sym("i64"), [sym("select"), [sym("u<"), sym("d1"), sym("bor")], 1, 0]]
                        ],
                        [sym("set!"), sym("carry"), [sym("shr"), sym("x"), 63]],
                        [sym("store"), sym("i64"), sym("d"), sym("j"), sym("y")],
                        [sym("store"), sym("i64"), sym("u"), sym("j"), sym("d2")],
                        [sym("set!"), sym("bor"), [sym("or"), sym("b1"), sym("b2")]]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("keep"),
                            sym("i64"),
                            [sym("-"), 0, [sym("select"), [sym("u<"), sym("carry"), sym("bor")], 1, 0]]
                        ],
                        [sym("k"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("nb")],
                        [
                            sym("let"),
                            [
                                [sym("xv"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("k")]],
                                [sym("uv"), sym("i64"), [sym("load"), sym("i64"), sym("u"), sym("k")]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                sym("k"),
                                [sym("xor"), sym("uv"), [sym("and"), sym("keep"), [sym("xor"), sym("xv"), sym("uv")]]]
                            ]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_modexp_add_mod",
            [
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("tmp_p"), sym("i64")],
                [sym("nl"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [sym("n"), sym("ptr"), [sym("i64->ptr"), sym("mp")]],
                    [sym("u"), sym("ptr"), [sym("i64->ptr"), sym("tmp_p")]],
                    [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3]],
                    [sym("carry"), sym("i64"), 0],
                    [sym("bor"), sym("i64"), 0],
                    [sym("j"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("nb")],
                    [
                        sym("let*"),
                        [
                            [sym("aj"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("j")]],
                            [sym("bj"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("j")]],
                            [sym("s1"), sym("i64"), [sym("+"), sym("aj"), sym("bj")]],
                            [sym("c1"), sym("i64"), [sym("select"), [sym("u<"), sym("s1"), sym("aj")], 1, 0]],
                            [sym("s2"), sym("i64"), [sym("+"), sym("s1"), sym("carry")]],
                            [sym("c2"), sym("i64"), [sym("select"), [sym("u<"), sym("s2"), sym("s1")], 1, 0]],
                            [sym("nj"), sym("i64"), [sym("load"), sym("i64"), sym("n"), sym("j")]],
                            [sym("d1"), sym("i64"), [sym("-"), sym("s2"), sym("nj")]],
                            [sym("b1"), sym("i64"), [sym("select"), [sym("u<"), sym("s2"), sym("nj")], 1, 0]],
                            [sym("d2"), sym("i64"), [sym("-"), sym("d1"), sym("bor")]],
                            [sym("b2"), sym("i64"), [sym("select"), [sym("u<"), sym("d1"), sym("bor")], 1, 0]]
                        ],
                        [sym("store"), sym("i64"), sym("d"), sym("j"), sym("s2")],
                        [sym("store"), sym("i64"), sym("u"), sym("j"), sym("d2")],
                        [sym("set!"), sym("carry"), [sym("or"), sym("c1"), sym("c2")]],
                        [sym("set!"), sym("bor"), [sym("or"), sym("b1"), sym("b2")]]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("keep"),
                            sym("i64"),
                            [sym("-"), 0, [sym("select"), [sym("u<"), sym("carry"), sym("bor")], 1, 0]]
                        ],
                        [sym("k"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("nb")],
                        [
                            sym("let"),
                            [
                                [sym("sv"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("k")]],
                                [sym("uv"), sym("i64"), [sym("load"), sym("i64"), sym("u"), sym("k")]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                sym("k"),
                                [sym("xor"), sym("uv"), [sym("and"), sym("keep"), [sym("xor"), sym("sv"), sym("uv")]]]
                            ]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                    ]
                ]
            ]
        ]
    ]

# Big-endian byte pack/unpack and constant-time masked 16-entry table gather (AVX2 + portable).
# local
def xa_air_rt_w1d_modexp_io_routines():
    return [
        [
            sym("routine"),
            "rt_w1d_modexp_unpack_be",
            [
                [sym("dp"), sym("i64")],
                [sym("sp"), sym("i64")],
                [sym("blen"), sym("i64")],
                [sym("nl"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("s"), sym("ptr"), [sym("i64->ptr"), sym("sp")]],
                    [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3]],
                    [sym("j"), sym("i64"), 0],
                    [sym("k"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("nb")],
                    [sym("store"), sym("i64"), sym("d"), sym("j"), 0],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("k"), sym("blen")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("bv"),
                                sym("i64"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i8"), sym("s"), [sym("-"), [sym("-"), sym("blen"), 1], sym("k")]]
                                ]
                            ],
                            [sym("off"), sym("i64"), [sym("shl"), [sym("shr"), sym("k"), 3], 3]],
                            [sym("sh"), sym("i64"), [sym("shl"), [sym("and"), sym("k"), 7], 3]]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("d"),
                            sym("off"),
                            [sym("or"), [sym("load"), sym("i64"), sym("d"), sym("off")], [sym("shl"), sym("bv"), sym("sh")]]
                        ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_modexp_pack_be",
            [[sym("op"), sym("i64")], [sym("sp"), sym("i64")], [sym("mlen"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]],
                    [sym("s"), sym("ptr"), [sym("i64->ptr"), sym("sp")]],
                    [sym("k"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("k"), sym("mlen")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("w"),
                                sym("i64"),
                                [sym("load"), sym("i64"), sym("s"), [sym("shl"), [sym("shr"), sym("k"), 3], 3]]
                            ],
                            [
                                sym("bv"),
                                sym("i64"),
                                [sym("and"), [sym("shr"), sym("w"), [sym("shl"), [sym("and"), sym("k"), 7], 3]], 255]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("o"),
                            [sym("-"), [sym("-"), sym("mlen"), 1], sym("k")],
                            [sym("trunc"), sym("i8"), sym("bv")]
                        ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_modexp_ct_gather",
            [
                [sym("dp"), sym("i64")],
                [sym("tblp"), sym("i64")],
                [sym("idx"), sym("i64")],
                [sym("nl"), sym("i64")],
                [sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("hw"), 2], 0],
                [sym("call-void"), "rt_mont_gather_hw", sym("dp"), sym("tblp"), sym("idx"), sym("nl")],
                [
                    sym("let"),
                    [
                        [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                        [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3]],
                        [sym("j"), sym("i64"), 0],
                        [sym("k"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), sym("nb")],
                        [sym("store"), sym("i64"), sym("d"), sym("j"), 0],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), 16],
                        [
                            sym("let*"),
                            [
                                [sym("diff"), sym("i64"), [sym("xor"), sym("k"), sym("idx")]],
                                [sym("nz"), sym("i64"), [sym("shr"), [sym("or"), sym("diff"), [sym("-"), 0, sym("diff")]], 63]],
                                [sym("mask"), sym("i64"), [sym("-"), sym("nz"), 1]],
                                [sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tblp"), [sym("*"), sym("k"), sym("nb")]]]],
                                [sym("o"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("o"), sym("nb")],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("d"),
                                    sym("o"),
                                    [
                                        sym("or"),
                                        [sym("load"), sym("i64"), sym("d"), sym("o")],
                                        [sym("and"), [sym("load"), sym("i64"), sym("ep"), sym("o")], sym("mask")]
                                    ]
                                ],
                                [sym("set!"), sym("o"), [sym("+"), sym("o"), 8]]
                            ]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ]
                ]
            ]
        ]
    ]

# Montgomery setup (`R mod N`, `R^2 mod N`), Horner base reduction, and 4-bit window step.
# local
def xa_air_rt_w1d_modexp_prep_routines():
    return [
        [
            sym("routine"),
            "rt_w1d_modexp_setup_r2",
            [[sym("sb"), sym("i64")], [sym("nl"), sym("i64")], [sym("hw"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("omp"), sym("i64"), [sym("+"), sym("sb"), 1024]],
                    [sym("r2p"), sym("i64"), [sym("+"), sym("sb"), 512]],
                    [sym("winp"), sym("i64"), [sym("+"), sym("sb"), 2560]],
                    [sym("tmpp"), sym("i64"), [sym("+"), sym("sb"), 2048]],
                    [sym("om"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sb"), 1024]]],
                    [sym("nb"), sym("i64"), [sym("shl"), sym("nl"), 3]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("hw"), 2], 0],
                    [sym("call-void"), "rt_mont_rmodn_hw", sym("omp"), sym("sb"), sym("tmpp"), sym("nl")],
                    [
                        sym("let"),
                        [
                            [sym("j"), sym("i64"), 0],
                            [sym("bits"), sym("i64"), [sym("shl"), sym("nl"), 6]],
                            [sym("b"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), sym("nb")],
                            [sym("store"), sym("i64"), sym("om"), sym("j"), 0],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                        ],
                        [sym("store"), sym("i64"), sym("om"), 0, 1],
                        [
                            sym("while"),
                            [sym("<"), sym("b"), sym("bits")],
                            [sym("call-void"), "rt_w1d_modexp_dbl_mod", sym("omp"), sym("sb"), sym("tmpp"), sym("nl")],
                            [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                        ]
                    ]
                ],
                [sym("memcpy"), [sym("i64->ptr"), sym("winp")], sym("om"), sym("nb")],
                [sym("call-void"), "rt_w1d_modexp_dbl_mod", sym("winp"), sym("sb"), sym("tmpp"), sym("nl")],
                [sym("call-void"), "rt_w1d_modexp_mont_sqr_n", sym("winp"), sym("sb"), sym("nl"), 6, sym("hw")],
                [sym("memcpy"), [sym("i64->ptr"), sym("r2p")], sym("om"), sym("nb")],
                [
                    sym("let"),
                    [[sym("e"), sym("i64"), sym("nl")]],
                    [
                        sym("while"),
                        [sym(">"), sym("e"), 0],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("e"), 1], 0],
                            [
                                sym("call-void"),
                                "rt_w1d_modexp_mont_mul",
                                sym("r2p"),
                                sym("r2p"),
                                sym("winp"),
                                sym("sb"),
                                sym("nl"),
                                sym("hw")
                            ]
                        ],
                        [sym("set!"), sym("e"), [sym("shr"), sym("e"), 1]],
                        [
                            sym("if"),
                            [sym(">"), sym("e"), 0],
                            [sym("call-void"), "rt_w1d_modexp_mont_sqr_n", sym("winp"), sym("sb"), sym("nl"), 1, sym("hw")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_modexp_reduce_base",
            [
                [sym("sb"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("blen"), sym("i64")],
                [sym("nl"), sym("i64")],
                [sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("accp"), sym("i64"), [sym("+"), sym("sb"), 1536]],
                    [sym("r2p"), sym("i64"), [sym("+"), sym("sb"), 512]],
                    [sym("tmpp"), sym("i64"), [sym("+"), sym("sb"), 2048]],
                    [sym("winp"), sym("i64"), [sym("+"), sym("sb"), 2560]],
                    [sym("ap"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sb"), 1536]]],
                    [sym("cbytes"), sym("i64"), [sym("shl"), sym("nl"), 3]],
                    [sym("j"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("cbytes")],
                    [sym("store"), sym("i64"), sym("ap"), sym("j"), 0],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("blen"), 0],
                    [
                        sym("let"),
                        [[sym("first"), sym("i64"), sym("blen")]],
                        [
                            sym("while"),
                            [sym(">"), sym("first"), sym("cbytes")],
                            [sym("set!"), sym("first"), [sym("-"), sym("first"), sym("cbytes")]]
                        ],
                        [sym("call-void"), "rt_w1d_modexp_unpack_be", sym("winp"), sym("bp"), sym("first"), sym("nl")],
                        [
                            sym("call-void"),
                            "rt_w1d_modexp_mont_mul",
                            sym("accp"),
                            sym("winp"),
                            sym("r2p"),
                            sym("sb"),
                            sym("nl"),
                            sym("hw")
                        ],
                        [
                            sym("let"),
                            [[sym("pos"), sym("i64"), sym("first")]],
                            [
                                sym("while"),
                                [sym("<"), sym("pos"), sym("blen")],
                                [
                                    sym("call-void"),
                                    "rt_w1d_modexp_mont_mul",
                                    sym("tmpp"),
                                    sym("accp"),
                                    sym("r2p"),
                                    sym("sb"),
                                    sym("nl"),
                                    sym("hw")
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1d_modexp_unpack_be",
                                    sym("winp"),
                                    [sym("+"), sym("bp"), sym("pos")],
                                    sym("cbytes"),
                                    sym("nl")
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1d_modexp_mont_mul",
                                    sym("accp"),
                                    sym("winp"),
                                    sym("r2p"),
                                    sym("sb"),
                                    sym("nl"),
                                    sym("hw")
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1d_modexp_add_mod",
                                    sym("accp"),
                                    sym("tmpp"),
                                    sym("accp"),
                                    sym("sb"),
                                    sym("winp"),
                                    sym("nl")
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("cbytes")]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_modexp_step4",
            [
                [sym("sb"), sym("i64")],
                [sym("nib"), sym("i64")],
                [sym("nl"), sym("i64")],
                [sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("accp"), sym("i64"), [sym("+"), sym("sb"), 1536]],
                    [sym("winp"), sym("i64"), [sym("+"), sym("sb"), 2560]],
                    [sym("tblp"), sym("i64"), [sym("+"), sym("sb"), 4128]]
                ],
                [sym("call-void"), "rt_w1d_modexp_mont_sqr_n", sym("accp"), sym("sb"), sym("nl"), 4, sym("hw")],
                [
                    sym("call-void"),
                    "rt_w1d_modexp_ct_gather",
                    sym("winp"),
                    sym("tblp"),
                    sym("nib"),
                    sym("nl"),
                    sym("hw")
                ],
                [
                    sym("call-void"),
                    "rt_w1d_modexp_mont_mul",
                    sym("accp"),
                    sym("accp"),
                    sym("winp"),
                    sym("sb"),
                    sym("nl"),
                    sym("hw")
                ]
            ]
        ]
    ]

# Exponentiation driver and `bytes-modexp-ct` builtin entrypoint.
# local
def xa_air_rt_w1d_modexp_entry_routines():
    return [
        [
            sym("routine"),
            "rt_w1d_modexp_raw",
            [[sym("ob"), sym("i64")], [sym("oe"), sym("i64")], [sym("om"), sym("i64")], [sym("oo"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("blen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob")], 8]],
                    [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oe")], 8]],
                    [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om")], 8]],
                    [sym("nl"), sym("i64"), [sym("shr"), [sym("+"), sym("mlen"), 7], 3]],
                    [sym("stride"), sym("i64"), [sym("shl"), sym("nl"), 3]],
                    [sym("hw"), sym("i64"), [sym("call"), "rt_w1d_modexp_hw_flags"]],
                    [sym("scr"), sym("ptr"), [sym("alloca"), 12800]],
                    [sym("sb"), sym("i64"), [sym("ptr->i64"), sym("scr")]],
                    [sym("omp"), sym("i64"), [sym("+"), sym("sb"), 1024]],
                    [sym("accp"), sym("i64"), [sym("+"), sym("sb"), 1536]],
                    [sym("tmpp"), sym("i64"), [sym("+"), sym("sb"), 2048]],
                    [sym("winp"), sym("i64"), [sym("+"), sym("sb"), 2560]],
                    [sym("tblp"), sym("i64"), [sym("+"), sym("sb"), 4128]]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_modexp_unpack_be",
                    sym("sb"),
                    [sym("+"), sym("om"), 16],
                    sym("mlen"),
                    sym("nl")
                ],
                [
                    sym("let*"),
                    [
                        [sym("w0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0]],
                        [sym("inv"), sym("i64"), 1]
                    ],
                    [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2, [sym("*"), sym("w0"), sym("inv")]]]],
                    [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2, [sym("*"), sym("w0"), sym("inv")]]]],
                    [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2, [sym("*"), sym("w0"), sym("inv")]]]],
                    [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2, [sym("*"), sym("w0"), sym("inv")]]]],
                    [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2, [sym("*"), sym("w0"), sym("inv")]]]],
                    [sym("set!"), sym("inv"), [sym("*"), sym("inv"), [sym("-"), 2, [sym("*"), sym("w0"), sym("inv")]]]],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("sb"), 3072]],
                        1040,
                        [sym("-"), 0, sym("inv")]
                    ]
                ],
                [sym("call-void"), "rt_w1d_modexp_setup_r2", sym("sb"), sym("nl"), sym("hw")],
                [
                    sym("call-void"),
                    "rt_w1d_modexp_reduce_base",
                    sym("sb"),
                    [sym("+"), sym("ob"), 16],
                    sym("blen"),
                    sym("nl"),
                    sym("hw")
                ],
                [sym("memcpy"), [sym("i64->ptr"), sym("tblp")], [sym("i64->ptr"), sym("omp")], sym("stride")],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("tblp"), sym("stride")]],
                    [sym("i64->ptr"), sym("accp")],
                    sym("stride")
                ],
                [
                    sym("let"),
                    [[sym("k"), sym("i64"), 2]],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), 16],
                        [
                            sym("call-void"),
                            "rt_w1d_modexp_mont_mul",
                            [sym("+"), sym("tblp"), [sym("*"), sym("k"), sym("stride")]],
                            [sym("+"), sym("tblp"), [sym("*"), [sym("-"), sym("k"), 1], sym("stride")]],
                            [sym("+"), sym("tblp"), sym("stride")],
                            sym("sb"),
                            sym("nl"),
                            sym("hw")
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("elen"), 0],
                    [sym("memcpy"), [sym("i64->ptr"), sym("accp")], [sym("i64->ptr"), sym("omp")], sym("stride")],
                    [
                        sym("let*"),
                        [
                            [sym("es"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("oe"), 16]]],
                            [sym("b0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("es"), 0]]],
                            [sym("i"), sym("i64"), 1]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_modexp_ct_gather",
                            sym("accp"),
                            sym("tblp"),
                            [sym("shr"), sym("b0"), 4],
                            sym("nl"),
                            sym("hw")
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_modexp_step4",
                            sym("sb"),
                            [sym("and"), sym("b0"), 15],
                            sym("nl"),
                            sym("hw")
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("elen")],
                            [
                                sym("let"),
                                [[sym("eb"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("es"), sym("i")]]]],
                                [
                                    sym("call-void"),
                                    "rt_w1d_modexp_step4",
                                    sym("sb"),
                                    [sym("shr"), sym("eb"), 4],
                                    sym("nl"),
                                    sym("hw")
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1d_modexp_step4",
                                    sym("sb"),
                                    [sym("and"), sym("eb"), 15],
                                    sym("nl"),
                                    sym("hw")
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("j"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), sym("stride")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("winp")], sym("j"), 0],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("winp")], 0, 1],
                [
                    sym("call-void"),
                    "rt_w1d_modexp_mont_mul",
                    sym("tmpp"),
                    sym("accp"),
                    sym("winp"),
                    sym("sb"),
                    sym("nl"),
                    sym("hw")
                ],
                [sym("call-void"), "rt_w1d_modexp_pack_be", [sym("+"), sym("oo"), 16], sym("tmpp"), sym("mlen")],
                [
                    sym("call-void"),
                    "rt_w1d_aead_zero_buf",
                    sym("scr"),
                    [sym("+"), 4128, [sym("shl"), sym("stride"), 4]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_modexp_scrub_stack",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noinline")],
            [
                sym("let"),
                [[sym("buf"), sym("ptr"), [sym("alloca"), 14336]]],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 14336]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_modexp_ct",
            [[sym("base"), sym("val")], [sym("exp"), sym("val")], [sym("mod"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("base")]],
                    [sym("we"), sym("i64"), [sym("val->i64"), sym("exp")]],
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("mod")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wb"), 7], 2],
                        [sym("!="), [sym("and"), sym("we"), 7], 2],
                        [sym("!="), [sym("and"), sym("wm"), 7], 2]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [
                        [sym("blen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2]], 8]],
                        [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("we"), 2]], 8]],
                        [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), [sym("-"), sym("mlen"), 1], 511],
                            [sym("u>"), sym("blen"), 512],
                            [sym("u>"), sym("elen"), 512]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_modexp_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("mp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("-"), sym("wm"), 2], 16]]],
                            [
                                sym("last"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("mp0"), [sym("-"), sym("mlen"), 1]]]
                            ],
                            [sym("hi_or"), sym("i64"), 0],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), [sym("-"), sym("mlen"), 1]],
                            [
                                sym("set!"),
                                sym("hi_or"),
                                [sym("or"), sym("hi_or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("mp0"), sym("i")]]]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("bad"),
                                    sym("i64"),
                                    [
                                        sym("or"),
                                        [sym("xor"), [sym("and"), sym("last"), 1], 1],
                                        [
                                            sym("and"),
                                            [sym("select"), [sym("=="), sym("hi_or"), 0], 1, 0],
                                            [sym("select"), [sym("<"), sym("last"), 3], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("bad"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_modexp_bad"]],
                                    [sym("ret"), [None]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("let*"),
                            [
                                [sym("nl"), sym("i64"), [sym("shr"), [sym("+"), sym("mlen"), 7], 3]],
                                [sym("nl2"), sym("i64"), [sym("*"), sym("nl"), sym("nl")]]
                            ],
                            [
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                [
                                    sym("+"),
                                    [sym("+"), 1, [sym("shl"), sym("nl2"), 2]],
                                    [sym("shr"), [sym("*"), sym("nl2"), [sym("+"), [sym("shl"), sym("elen"), 3], 48]], 2]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("mlen")]],
                            [sym("ob"), sym("i64"), [sym("-"), [sym("val->i64"), sym("base")], 2]],
                            [sym("oe"), sym("i64"), [sym("-"), [sym("val->i64"), sym("exp")], 2]],
                            [sym("om"), sym("i64"), [sym("-"), [sym("val->i64"), sym("mod")], 2]],
                            [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                        ],
                        [sym("call-void"), "rt_w1d_modexp_raw", sym("ob"), sym("oe"), sym("om"), sym("oo")],
                        [sym("call-void"), "rt_w1d_modexp_scrub_stack"],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Portable 6x64-bit P-384 field arithmetic (part 1): prime words, csub, add, and sub.
# local
def xa_air_rt_w1d_p384_sw_lo():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_p384_pw",
            [[sym("i"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("select"),
                    [sym("=="), sym("i"), 0],
                    4294967295,
                    [
                        sym("select"),
                        [sym("=="), sym("i"), 1],
                        -4294967296,
                        [sym("select"), [sym("=="), sym("i"), 2], -2, -1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_csub",
            [[sym("dp"), sym("i64")], [sym("sp"), sym("i64")], [sym("top"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("s"), sym("ptr"), [sym("i64->ptr"), sym("sp")]],
                    [sym("u"), sym("ptr"), [sym("alloca"), 48]],
                    [sym("w"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 6],
                    [
                        sym("let*"),
                        [
                            [sym("o"), sym("i64"), [sym("shl"), sym("i"), 3]],
                            [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("s"), sym("o")]],
                            [sym("pj"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_pw", sym("i")]],
                            [sym("y"), sym("i64"), [sym("-"), sym("x"), sym("pj")]]
                        ],
                        [sym("store"), sym("i64"), sym("u"), sym("o"), [sym("-"), sym("y"), sym("w")]],
                        [
                            sym("set!"),
                            sym("w"),
                            [
                                sym("+"),
                                [sym("select"), [sym("u<"), sym("x"), sym("pj")], 1, 0],
                                [sym("select"), [sym("u<"), sym("y"), sym("w")], 1, 0]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("let"),
                    [
                        [sym("keep"), sym("i64"), [sym("-"), 0, [sym("select"), [sym("u<"), sym("top"), sym("w")], 1, 0]]],
                        [sym("j"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), 48],
                        [
                            sym("let"),
                            [
                                [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("s"), sym("j")]],
                                [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("u"), sym("j")]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                sym("j"),
                                [sym("xor"), sym("y"), [sym("and"), sym("keep"), [sym("xor"), sym("x"), sym("y")]]]
                            ],
                            [sym("store"), sym("i64"), sym("u"), sym("j"), 0]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_add_sw",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [sym("u"), sym("ptr"), [sym("alloca"), 48]],
                    [sym("c"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 48],
                    [
                        sym("let*"),
                        [
                            [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("i")]],
                            [sym("s"), sym("i64"), [sym("+"), sym("x"), [sym("load"), sym("i64"), sym("b"), sym("i")]]],
                            [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
                        ],
                        [sym("store"), sym("i64"), sym("u"), sym("i"), sym("s2")],
                        [
                            sym("set!"),
                            sym("c"),
                            [
                                sym("+"),
                                [sym("select"), [sym("u<"), sym("s"), sym("x")], 1, 0],
                                [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1, 0]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [sym("call-void"), "rt_w1d_ecc_p384_csub", sym("dp"), [sym("ptr->i64"), sym("u")], sym("c")],
                [sym("memset"), sym("u"), 0, 48]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_sub_sw",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [sym("u"), sym("ptr"), [sym("alloca"), 48]],
                    [sym("w"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 48],
                    [
                        sym("let*"),
                        [
                            [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("i")]],
                            [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("i")]],
                            [sym("z"), sym("i64"), [sym("-"), sym("x"), sym("y")]]
                        ],
                        [sym("store"), sym("i64"), sym("u"), sym("i"), [sym("-"), sym("z"), sym("w")]],
                        [
                            sym("set!"),
                            sym("w"),
                            [
                                sym("+"),
                                [sym("select"), [sym("u<"), sym("x"), sym("y")], 1, 0],
                                [sym("select"), [sym("u<"), sym("z"), sym("w")], 1, 0]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [
                    sym("let"),
                    [
                        [sym("m"), sym("i64"), [sym("-"), 0, sym("w")]],
                        [sym("c"), sym("i64"), 0],
                        [sym("j"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), 6],
                        [
                            sym("let*"),
                            [
                                [sym("o"), sym("i64"), [sym("shl"), sym("j"), 3]],
                                [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("u"), sym("o")]],
                                [
                                    sym("s"),
                                    sym("i64"),
                                    [sym("+"), sym("x"), [sym("and"), sym("m"), [sym("call"), "rt_w1d_ecc_p384_pw", sym("j")]]]
                                ],
                                [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
                            ],
                            [sym("store"), sym("i64"), sym("d"), sym("o"), sym("s2")],
                            [sym("store"), sym("i64"), sym("u"), sym("o"), 0],
                            [
                                sym("set!"),
                                sym("c"),
                                [
                                    sym("+"),
                                    [sym("select"), [sym("u<"), sym("s"), sym("x")], 1, 0],
                                    [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1, 0]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                    ]
                ]
            ]
        ]
    ]

# Portable 6x64-bit P-384 CIOS Montgomery multiply/square (multiply-free sparse reduction) and HW/SW dispatch.
# local
def xa_air_rt_w1d_p384_sw_hi():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_p384_mul_sw",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("tp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [True, sym("ptr"), [sym("i64->ptr"), sym("tp")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("memset"), True, 0, 64],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 48],
                    [
                        sym("let"),
                        [
                            [sym("bi"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("i")]],
                            [sym("c"), sym("i64"), 0],
                            [sym("j"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), 48],
                            [
                                sym("let*"),
                                [
                                    [sym("aj"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("j")]],
                                    [sym("lo"), sym("i64"), [sym("*"), sym("aj"), sym("bi")]],
                                    [sym("hi"), sym("i64"), [sym("umulh"), sym("aj"), sym("bi")]],
                                    [sym("tj"), sym("i64"), [sym("load"), sym("i64"), True, sym("j")]],
                                    [sym("s1"), sym("i64"), [sym("+"), sym("tj"), sym("lo")]],
                                    [sym("s2"), sym("i64"), [sym("+"), sym("s1"), sym("c")]]
                                ],
                                [sym("store"), sym("i64"), True, sym("j"), sym("s2")],
                                [
                                    sym("set!"),
                                    sym("c"),
                                    [
                                        sym("+"),
                                        sym("hi"),
                                        [
                                            sym("+"),
                                            [sym("select"), [sym("u<"), sym("s1"), sym("tj")], 1, 0],
                                            [sym("select"), [sym("u<"), sym("s2"), sym("s1")], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("t6"), sym("i64"), [sym("load"), sym("i64"), True, 48]],
                                [sym("s6"), sym("i64"), [sym("+"), sym("t6"), sym("c")]]
                            ],
                            [sym("store"), sym("i64"), True, 48, sym("s6")],
                            [sym("store"), sym("i64"), True, 56, [sym("select"), [sym("u<"), sym("s6"), sym("t6")], 1, 0]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("t0"), sym("i64"), [sym("load"), sym("i64"), True, 0]],
                            [sym("lv"), sym("i64"), [sym("shl"), sym("t0"), 32]],
                            [sym("m"), sym("i64"), [sym("+"), sym("t0"), sym("lv")]],
                            [sym("cf"), sym("i64"), [sym("select"), [sym("u<"), sym("m"), sym("t0")], 1, 0]],
                            [sym("hv"), sym("i64"), [sym("shr"), sym("m"), 32]],
                            [sym("c0"), sym("i64"), [sym("+"), sym("hv"), sym("cf")]],
                            [sym("v1"), sym("i64"), [sym("load"), sym("i64"), True, 8]],
                            [sym("r1"), sym("i64"), [sym("+"), sym("v1"), sym("c0")]],
                            [sym("c"), sym("i64"), [sym("select"), [sym("u<"), sym("r1"), sym("v1")], 1, 0]],
                            [sym("k"), sym("i64"), 16]
                        ],
                        [sym("store"), sym("i64"), True, 8, sym("r1")],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), 48],
                            [
                                sym("let*"),
                                [
                                    [sym("vk"), sym("i64"), [sym("load"), sym("i64"), True, sym("k")]],
                                    [sym("rk"), sym("i64"), [sym("+"), sym("vk"), sym("c")]]
                                ],
                                [sym("store"), sym("i64"), True, sym("k"), sym("rk")],
                                [sym("set!"), sym("c"), [sym("select"), [sym("u<"), sym("rk"), sym("vk")], 1, 0]]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("v6"), sym("i64"), [sym("load"), sym("i64"), True, 48]],
                                [sym("r6a"), sym("i64"), [sym("+"), sym("v6"), sym("m")]],
                                [sym("c6a"), sym("i64"), [sym("select"), [sym("u<"), sym("r6a"), sym("v6")], 1, 0]],
                                [sym("r6b"), sym("i64"), [sym("+"), sym("r6a"), sym("c")]],
                                [sym("c6b"), sym("i64"), [sym("select"), [sym("u<"), sym("r6b"), sym("r6a")], 1, 0]]
                            ],
                            [sym("store"), sym("i64"), True, 48, sym("r6b")],
                            [
                                sym("store"),
                                sym("i64"),
                                True,
                                56,
                                [sym("+"), [sym("load"), sym("i64"), True, 56], [sym("+"), sym("c6a"), sym("c6b")]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("mh"), sym("i64"), [sym("+"), sym("m"), sym("hv")]],
                                [sym("mh_hi"), sym("i64"), [sym("select"), [sym("u<"), sym("mh"), sym("m")], 1, 0]],
                                [sym("u1"), sym("i64"), [sym("load"), sym("i64"), True, 8]],
                                [sym("bor"), sym("i64"), [sym("select"), [sym("u<"), sym("u1"), sym("lv")], 1, 0]],
                                [sym("u2"), sym("i64"), [sym("load"), sym("i64"), True, 16]],
                                [sym("d2a"), sym("i64"), [sym("-"), sym("u2"), sym("mh")]],
                                [sym("b2a"), sym("i64"), [sym("select"), [sym("u<"), sym("u2"), sym("mh")], 1, 0]],
                                [sym("d2b"), sym("i64"), [sym("-"), sym("d2a"), sym("bor")]],
                                [sym("b2b"), sym("i64"), [sym("select"), [sym("u<"), sym("d2a"), sym("bor")], 1, 0]],
                                [sym("q"), sym("i64"), 24]
                            ],
                            [sym("store"), sym("i64"), True, 0, [sym("-"), sym("u1"), sym("lv")]],
                            [sym("store"), sym("i64"), True, 8, sym("d2b")],
                            [sym("set!"), sym("bor"), [sym("+"), sym("mh_hi"), [sym("+"), sym("b2a"), sym("b2b")]]],
                            [
                                sym("while"),
                                [sym("<"), sym("q"), 56],
                                [
                                    sym("let"),
                                    [[sym("uq"), sym("i64"), [sym("load"), sym("i64"), True, sym("q")]]],
                                    [sym("store"), sym("i64"), True, [sym("-"), sym("q"), 8], [sym("-"), sym("uq"), sym("bor")]],
                                    [sym("set!"), sym("bor"), [sym("select"), [sym("u<"), sym("uq"), sym("bor")], 1, 0]]
                                ],
                                [sym("set!"), sym("q"), [sym("+"), sym("q"), 8]]
                            ],
                            [sym("store"), sym("i64"), True, 48, [sym("-"), [sym("load"), sym("i64"), True, 56], sym("bor")]],
                            [sym("store"), sym("i64"), True, 56, 0]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_ecc_p384_csub",
                    sym("dp"),
                    sym("tp"),
                    [sym("load"), sym("i64"), True, 48]
                ],
                [sym("memset"), True, 0, 64]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_sqr_sw",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")], [sym("tp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("src"), sym("i64"), sym("ap")], [sym("k"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("k"), sym("n")],
                    [sym("call-void"), "rt_w1d_ecc_p384_mul_sw", sym("dp"), sym("src"), sym("src"), sym("tp")],
                    [sym("set!"), sym("src"), sym("dp")],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_mul",
            [
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("hw"), sym("i64")],
                [sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), sym("hw"), 0],
                [sym("call-void"), "rt_p384_mont_mul_hw", sym("dp"), sym("ap"), sym("bp")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul_sw", sym("dp"), sym("ap"), sym("bp"), sym("tp")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_sqr",
            [
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("hw"), sym("i64")],
                [sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), sym("hw"), 0],
                [sym("call-void"), "rt_p384_mont_sq_hw", sym("dp"), sym("ap"), sym("n")],
                [sym("call-void"), "rt_w1d_ecc_p384_sqr_sw", sym("dp"), sym("ap"), sym("n"), sym("tp")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_add",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("hw"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), sym("hw"), 0],
                [sym("call-void"), "rt_p384_add_hw", sym("dp"), sym("ap"), sym("bp")],
                [sym("call-void"), "rt_w1d_ecc_p384_add_sw", sym("dp"), sym("ap"), sym("bp")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_sub",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("hw"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), sym("hw"), 0],
                [sym("call-void"), "rt_p384_sub_hw", sym("dp"), sym("ap"), sym("bp")],
                [sym("call-void"), "rt_w1d_ecc_p384_sub_sw", sym("dp"), sym("ap"), sym("bp")]
            ]
        ]
    ]

# P-384 8x48 <-> 6x64 lane codec, branch-free zero mask, and signed 5-bit Booth window extractor.
# local
def xa_air_rt_w1d_p384_codec():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_p384_pack",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("m"), sym("i64"), 281474976710655],
                    [sym("l0"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 0], sym("m")]],
                    [sym("l1"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 8], sym("m")]],
                    [sym("l2"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 16], sym("m")]],
                    [sym("l3"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 24], sym("m")]],
                    [sym("l4"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 32], sym("m")]],
                    [sym("l5"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 40], sym("m")]],
                    [sym("l6"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 48], sym("m")]],
                    [sym("l7"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("a"), 56], sym("m")]]
                ],
                [sym("store"), sym("i64"), sym("d"), 0, [sym("or"), sym("l0"), [sym("shl"), sym("l1"), 48]]],
                [
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    8,
                    [sym("or"), [sym("shr"), sym("l1"), 16], [sym("shl"), sym("l2"), 32]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    16,
                    [sym("or"), [sym("shr"), sym("l2"), 32], [sym("shl"), sym("l3"), 16]]
                ],
                [sym("store"), sym("i64"), sym("d"), 24, [sym("or"), sym("l4"), [sym("shl"), sym("l5"), 48]]],
                [
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    32,
                    [sym("or"), [sym("shr"), sym("l5"), 16], [sym("shl"), sym("l6"), 32]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    40,
                    [sym("or"), [sym("shr"), sym("l6"), 32], [sym("shl"), sym("l7"), 16]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_unpack",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("m"), sym("i64"), 281474976710655],
                    [sym("w0"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 0]],
                    [sym("w1"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 8]],
                    [sym("w2"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 16]],
                    [sym("w3"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 24]],
                    [sym("w4"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 32]],
                    [sym("w5"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 40]]
                ],
                [sym("store"), sym("i64"), sym("d"), 0, [sym("and"), sym("w0"), sym("m")]],
                [
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    8,
                    [sym("and"), [sym("or"), [sym("shr"), sym("w0"), 48], [sym("shl"), sym("w1"), 16]], sym("m")]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    16,
                    [sym("and"), [sym("or"), [sym("shr"), sym("w1"), 32], [sym("shl"), sym("w2"), 32]], sym("m")]
                ],
                [sym("store"), sym("i64"), sym("d"), 24, [sym("shr"), sym("w2"), 16]],
                [sym("store"), sym("i64"), sym("d"), 32, [sym("and"), sym("w3"), sym("m")]],
                [
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    40,
                    [sym("and"), [sym("or"), [sym("shr"), sym("w3"), 48], [sym("shl"), sym("w4"), 16]], sym("m")]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    48,
                    [sym("and"), [sym("or"), [sym("shr"), sym("w4"), 32], [sym("shl"), sym("w5"), 32]], sym("m")]
                ],
                [sym("store"), sym("i64"), sym("d"), 56, [sym("shr"), sym("w5"), 16]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_zero_mask",
            [[sym("ap"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [
                        sym("v"),
                        sym("i64"),
                        [
                            sym("or"),
                            [sym("or"), [sym("load"), sym("i64"), sym("a"), 0], [sym("load"), sym("i64"), sym("a"), 8]],
                            [
                                sym("or"),
                                [sym("or"), [sym("load"), sym("i64"), sym("a"), 16], [sym("load"), sym("i64"), sym("a"), 24]],
                                [sym("or"), [sym("load"), sym("i64"), sym("a"), 32], [sym("load"), sym("i64"), sym("a"), 40]]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), [sym("-"), [sym("shr"), [sym("or"), sym("v"), [sym("-"), 0, sym("v")]], 63], 1]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_booth",
            [[sym("kp"), sym("i64")], [sym("win"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("k"), sym("ptr"), [sym("i64->ptr"), sym("kp")]]],
                [
                    sym("if"),
                    [sym("=="), sym("win"), 0],
                    [sym("ret"), [sym("and"), [sym("shl"), [sym("load"), sym("i64"), sym("k"), 0], 1], 63]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("win"), 76],
                    [sym("ret"), [sym("and"), [sym("shr"), [sym("load"), sym("i64"), sym("k"), 40], 59], 31]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("pos"), sym("i64"), [sym("-"), [sym("*"), 5, sym("win")], 1]],
                        [sym("wi"), sym("i64"), [sym("shr"), sym("pos"), 6]],
                        [sym("sh"), sym("i64"), [sym("and"), sym("pos"), 63]],
                        [
                            sym("lo"),
                            sym("i64"),
                            [sym("shr"), [sym("load"), sym("i64"), sym("k"), [sym("shl"), sym("wi"), 3]], sym("sh")]
                        ],
                        [
                            sym("hi"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("and"), [sym(">"), sym("sh"), 58], [sym("<"), sym("wi"), 5]],
                                [
                                    sym("shl"),
                                    [sym("load"), sym("i64"), sym("k"), [sym("shl"), [sym("+"), sym("wi"), 1], 3]],
                                    [sym("-"), 64, sym("sh")]
                                ],
                                0
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("and"), [sym("or"), sym("lo"), sym("hi")], 63]]
                ]
            ]
        ]
    ]

# P-384 Jacobian a = -3 point doubling (3M + 5S, complete on O) and Jacobian addition (11M + 5S).
# local
def xa_air_rt_w1d_p384_pt_ops():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_p384_dbl",
            [
                [sym("pp"), sym("i64")],
                [sym("cnt"), sym("i64")],
                [sym("hw"), sym("i64")],
                [sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 336]],
                    [sym("t0"), sym("i64"), [sym("ptr->i64"), sym("st")]],
                    [sym("t1"), sym("i64"), [sym("+"), sym("t0"), 48]],
                    [sym("t2"), sym("i64"), [sym("+"), sym("t0"), 96]],
                    [sym("t3"), sym("i64"), [sym("+"), sym("t0"), 144]],
                    [sym("t4"), sym("i64"), [sym("+"), sym("t0"), 192]],
                    [sym("t5"), sym("i64"), [sym("+"), sym("t0"), 240]],
                    [sym("t6"), sym("i64"), [sym("+"), sym("t0"), 288]],
                    [sym("px"), sym("i64"), sym("pp")],
                    [sym("py"), sym("i64"), [sym("+"), sym("pp"), 48]],
                    [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 96]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t0"), sym("pz"), 1, sym("hw"), sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t1"), sym("py"), 1, sym("hw"), sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("t2"), sym("px"), sym("t1"), sym("hw"), sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("t4"), sym("px"), sym("t0"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t5"), sym("px"), sym("t0"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("t3"), sym("t4"), sym("t5"), sym("hw"), sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("t3"), sym("t3"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t3"), sym("t4"), sym("t3"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("py"), sym("pz"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t4"), sym("t4"), 1, sym("hw"), sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("t4"), sym("t4"), sym("t1"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("pz"), sym("t4"), sym("t0"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("t2"), sym("t2"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("t4"), sym("t4"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t5"), sym("t4"), sym("t4"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t6"), sym("t3"), 1, sym("hw"), sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("px"), sym("t6"), sym("t5"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("t4"), sym("t4"), sym("px"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("t4"), sym("t3"), sym("t4"), sym("hw"), sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t6"), sym("t1"), 1, sym("hw"), sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t6"), sym("t6"), sym("t6"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t6"), sym("t6"), sym("t6"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_add", sym("t6"), sym("t6"), sym("t6"), sym("hw")],
                    [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("py"), sym("t4"), sym("t6"), sym("hw")],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 336]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_jadd",
            [
                [sym("pp"), sym("i64")],
                [sym("qp"), sym("i64")],
                [sym("neg"), sym("i64")],
                [sym("hw"), sym("i64")],
                [sym("tp"), sym("i64")],
                [sym("dbl_fb"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 912]],
                    [sym("z1z1"), sym("i64"), [sym("ptr->i64"), sym("st")]],
                    [sym("z2z2"), sym("i64"), [sym("+"), sym("z1z1"), 48]],
                    [sym("u1"), sym("i64"), [sym("+"), sym("z1z1"), 96]],
                    [sym("u2"), sym("i64"), [sym("+"), sym("z1z1"), 144]],
                    [sym("s1"), sym("i64"), [sym("+"), sym("z1z1"), 192]],
                    [sym("s2"), sym("i64"), [sym("+"), sym("z1z1"), 240]],
                    [sym("hh"), sym("i64"), [sym("+"), sym("z1z1"), 288]],
                    [sym("ii"), sym("i64"), [sym("+"), sym("z1z1"), 336]],
                    [sym("jj"), sym("i64"), [sym("+"), sym("z1z1"), 384]],
                    [sym("rr"), sym("i64"), [sym("+"), sym("z1z1"), 432]],
                    [sym("vv"), sym("i64"), [sym("+"), sym("z1z1"), 480]],
                    [sym("qy"), sym("i64"), [sym("+"), sym("z1z1"), 528]],
                    [sym("rx"), sym("i64"), [sym("+"), sym("z1z1"), 576]],
                    [sym("ry"), sym("i64"), [sym("+"), sym("z1z1"), 624]],
                    [sym("rz"), sym("i64"), [sym("+"), sym("z1z1"), 672]],
                    [sym("z0"), sym("i64"), [sym("+"), sym("z1z1"), 720]],
                    [sym("dt"), sym("i64"), [sym("+"), sym("z1z1"), 768]],
                    [sym("px"), sym("i64"), sym("pp")],
                    [sym("py"), sym("i64"), [sym("+"), sym("pp"), 48]],
                    [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 96]],
                    [sym("qx"), sym("i64"), sym("qp")],
                    [sym("qy0"), sym("i64"), [sym("+"), sym("qp"), 48]],
                    [sym("qz"), sym("i64"), [sym("+"), sym("qp"), 96]],
                    [sym("nm"), sym("i64"), [sym("-"), 0, [sym("and"), sym("neg"), 1]]],
                    [sym("z1z"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("pz")]],
                    [sym("z2z"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("qz")]]
                ],
                [sym("memset"), [sym("i64->ptr"), sym("z0")], 0, 48],
                [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("u1"), sym("z0"), sym("qy0"), sym("hw")],
                [sym("memcpy"), [sym("i64->ptr"), sym("qy")], [sym("i64->ptr"), sym("qy0")], 48],
                [sym("call-void"), "rt_w1d_ecc_cmov", sym("qy"), sym("u1"), 6, sym("nm")],
                [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("z1z1"), sym("pz"), 1, sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("z2z2"), sym("qz"), 1, sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("u1"), sym("px"), sym("z2z2"), sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("u2"), sym("qx"), sym("z1z1"), sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("s1"), sym("qz"), sym("z2z2"), sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("s1"), sym("py"), sym("s1"), sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("s2"), sym("pz"), sym("z1z1"), sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("s2"), sym("qy"), sym("s2"), sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("hh"), sym("u2"), sym("u1"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rr"), sym("s2"), sym("s1"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_add", sym("rr"), sym("rr"), sym("rr"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_add", sym("ii"), sym("hh"), sym("hh"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("ii"), sym("ii"), 1, sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("jj"), sym("hh"), sym("ii"), sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("vv"), sym("u1"), sym("ii"), sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("rx"), sym("rr"), 1, sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rx"), sym("rx"), sym("jj"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rx"), sym("rx"), sym("vv"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rx"), sym("rx"), sym("vv"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("ry"), sym("vv"), sym("rx"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("ry"), sym("rr"), sym("ry"), sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("u1"), sym("s1"), sym("jj"), sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_add", sym("u1"), sym("u1"), sym("u1"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("ry"), sym("ry"), sym("u1"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_add", sym("rz"), sym("pz"), sym("qz"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("rz"), sym("rz"), 1, sym("hw"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rz"), sym("rz"), sym("z1z1"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rz"), sym("rz"), sym("z2z2"), sym("hw")],
                [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("rz"), sym("rz"), sym("hh"), sym("hw"), sym("tp")],
                [
                    sym("if"),
                    [sym("!="), sym("dbl_fb"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("hz"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("hh")]],
                            [sym("rzm"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("rr")]],
                            [
                                sym("dm"),
                                sym("i64"),
                                [
                                    sym("and"),
                                    [sym("and"), sym("hz"), sym("rzm")],
                                    [sym("and"), [sym("xor"), sym("z1z"), -1], [sym("xor"), sym("z2z"), -1]]
                                ]
                            ]
                        ],
                        [sym("memcpy"), [sym("i64->ptr"), sym("dt")], [sym("i64->ptr"), sym("pp")], 144],
                        [sym("call-void"), "rt_w1d_ecc_p384_dbl", sym("dt"), 1, sym("hw"), sym("tp")],
                        [sym("call-void"), "rt_w1d_ecc_cmov", sym("rx"), sym("dt"), 18, sym("dm")]
                    ]
                ],
                [sym("call-void"), "rt_w1d_ecc_cmov", sym("rx"), sym("qx"), 6, sym("z1z")],
                [sym("call-void"), "rt_w1d_ecc_cmov", sym("ry"), sym("qy"), 6, sym("z1z")],
                [sym("call-void"), "rt_w1d_ecc_cmov", sym("rz"), sym("qz"), 6, sym("z1z")],
                [sym("call-void"), "rt_w1d_ecc_cmov", sym("rx"), sym("pp"), 18, sym("z2z")],
                [sym("memcpy"), [sym("i64->ptr"), sym("pp")], [sym("i64->ptr"), sym("rx")], 144],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 912]
            ]
        ]
    ]

# P-384 constant-time signed 5-bit Booth scalar multiplication, VM ops 17..25 dispatcher, fuel surcharge, and stack scrub.
# local
def xa_air_rt_w1d_p384_mulp_ops():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_p384_mulp",
            [[sym("dp"), sym("i64")], [sym("kp"), sym("i64")], [sym("bp"), sym("i64")], [sym("hw"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 2656]],
                    [sym("tbl"), sym("i64"), [sym("ptr->i64"), sym("st")]],
                    [sym("qpt"), sym("i64"), [sym("+"), sym("tbl"), 2304]],
                    [sym("acc"), sym("i64"), [sym("+"), sym("tbl"), 2448]],
                    [sym("tp"), sym("i64"), [sym("+"), sym("tbl"), 2592]],
                    [sym("m"), sym("i64"), 1],
                    [sym("win"), sym("i64"), 76]
                ],
                [sym("memcpy"), [sym("i64->ptr"), sym("tbl")], [sym("i64->ptr"), sym("bp")], 96],
                [
                    sym("let"),
                    [[sym("z1p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), 96]]]],
                    [sym("store"), sym("i64"), sym("z1p"), 0, -4294967295],
                    [sym("store"), sym("i64"), sym("z1p"), 8, 4294967295],
                    [sym("store"), sym("i64"), sym("z1p"), 16, 1],
                    [sym("store"), sym("i64"), sym("z1p"), 24, 0],
                    [sym("store"), sym("i64"), sym("z1p"), 32, 0],
                    [sym("store"), sym("i64"), sym("z1p"), 40, 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("m"), 16],
                    [
                        sym("let"),
                        [[sym("dst"), sym("i64"), [sym("+"), sym("tbl"), [sym("*"), sym("m"), 144]]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("m"), 1], 0],
                            [
                                sym("progn"),
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("dst")],
                                    [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("*"), [sym("shr"), sym("m"), 1], 144]]],
                                    144
                                ],
                                [sym("call-void"), "rt_w1d_ecc_p384_dbl", sym("dst"), 1, sym("hw"), sym("tp")]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("dst")],
                                    [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("*"), [sym("-"), sym("m"), 1], 144]]],
                                    144
                                ],
                                [sym("call-void"), "rt_w1d_ecc_p384_jadd", sym("dst"), sym("tbl"), 0, sym("hw"), sym("tp"), 0]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("m"), [sym("+"), sym("m"), 1]]
                ],
                [sym("memset"), [sym("i64->ptr"), sym("acc")], 0, 144],
                [
                    sym("while"),
                    [sym(">="), sym("win"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("w6"), sym("i64"), [sym("call"), "rt_w1d_ecc_p384_booth", sym("kp"), sym("win")]],
                            [sym("sign"), sym("i64"), [sym("and"), [sym("shr"), sym("w6"), 5], 1]],
                            [sym("sm"), sym("i64"), [sym("-"), 0, sym("sign")]],
                            [sym("wabs"), sym("i64"), [sym("xor"), sym("w6"), [sym("and"), sym("sm"), 63]]],
                            [sym("mag"), sym("i64"), [sym("shr"), [sym("+"), sym("wabs"), 1], 1]],
                            [sym("idx"), sym("i64"), [sym("-"), sym("mag"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("<"), sym("win"), 76],
                            [sym("call-void"), "rt_w1d_ecc_p384_dbl", sym("acc"), 5, sym("hw"), sym("tp")]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("hw"), 0],
                            [sym("call-void"), "rt_p384_lookup_hw", sym("qpt"), sym("tbl"), sym("idx"), 16],
                            [sym("call-void"), "rt_w1d_ecc_lookup", sym("qpt"), sym("tbl"), 18, 16, sym("idx")]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_ecc_p384_jadd",
                            sym("acc"),
                            sym("qpt"),
                            sym("sign"),
                            sym("hw"),
                            sym("tp"),
                            [sym("select"), [sym("=="), sym("win"), 0], 1, 0]
                        ]
                    ],
                    [sym("set!"), sym("win"), [sym("-"), sym("win"), 1]]
                ],
                [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("acc")], 144],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 2656]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_op",
            [
                [sym("w"), sym("i64")],
                [sym("sb"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("hw"), sym("i64")],
                [sym("tp"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("op"), sym("i64"), [sym("and"), sym("w"), 31]],
                    [sym("f"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 5], 1]],
                    [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6], 8191]],
                    [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19], 65535]],
                    [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35], 8191]],
                    [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]]],
                    [sym("ap"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3]]],
                    [sym("bp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]]]
                ],
                [sym("if"), [sym("!="), sym("f"), 0], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 17],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u<="), [sym("+"), sym("d"), 6], sym("n")],
                            [sym("u<="), [sym("+"), sym("a"), 6], sym("n")],
                            [sym("u<="), [sym("+"), sym("b"), 6], sym("n")]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_ecc_p384_mul", sym("dp"), sym("ap"), sym("bp"), sym("hw"), sym("tp")],
                            [sym("ret"), 1]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 18],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u<="), [sym("+"), sym("d"), 6], sym("n")],
                            [sym("u<="), [sym("+"), sym("a"), 6], sym("n")],
                            [sym("!="), sym("b"), 0]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("dp"), sym("ap"), sym("b"), sym("hw"), sym("tp")],
                            [sym("ret"), 1]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 19],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u<="), [sym("+"), sym("d"), 6], sym("n")],
                            [sym("u<="), [sym("+"), sym("a"), 6], sym("n")],
                            [sym("u<="), [sym("+"), sym("b"), 6], sym("n")]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_ecc_p384_add", sym("dp"), sym("ap"), sym("bp"), sym("hw")],
                            [sym("ret"), 1]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 20],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u<="), [sym("+"), sym("d"), 6], sym("n")],
                            [sym("u<="), [sym("+"), sym("a"), 6], sym("n")],
                            [sym("u<="), [sym("+"), sym("b"), 6], sym("n")]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_ecc_p384_sub", sym("dp"), sym("ap"), sym("bp"), sym("hw")],
                            [sym("ret"), 1]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 21],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u<="), [sym("+"), sym("d"), 6], sym("n")],
                            [sym("u<="), [sym("+"), sym("a"), 8], sym("n")]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_w1d_ecc_p384_pack", sym("dp"), sym("ap")], [sym("ret"), 1]],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 22],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u<="), [sym("+"), sym("d"), 8], sym("n")],
                            [sym("u<="), [sym("+"), sym("a"), 6], sym("n")]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_w1d_ecc_p384_unpack", sym("dp"), sym("ap")], [sym("ret"), 1]],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 23],
                    [
                        sym("let*"),
                        [
                            [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48], 255]],
                            [
                                sym("cn"),
                                sym("i64"),
                                [sym("*"), 6, [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0], 1, 0]]]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<="), [sym("+"), sym("d"), sym("cn")], sym("n")],
                                [sym("u<="), [sym("+"), sym("a"), sym("cn")], sym("n")],
                                [sym("u<"), sym("b"), sym("n")]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_w1d_ecc_cmov",
                                    sym("dp"),
                                    sym("ap"),
                                    sym("cn"),
                                    [sym("-"), 0, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0], 1]]
                                ],
                                [sym("ret"), 1]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 24],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u<="), [sym("+"), sym("d"), 18], sym("n")],
                            [sym("u<="), [sym("+"), sym("a"), 6], sym("n")],
                            [sym("u<="), [sym("+"), sym("b"), 12], sym("n")]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_ecc_p384_mulp", sym("dp"), sym("ap"), sym("bp"), sym("hw")],
                            [sym("ret"), 1]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 25],
                    [
                        sym("if"),
                        [sym("and"), [sym("u<"), sym("d"), sym("n")], [sym("u<="), [sym("+"), sym("a"), 6], sym("n")]],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("dp")],
                                0,
                                [sym("and"), [sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("ap")], 1]
                            ],
                            [sym("ret"), 1]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p384_fuel",
            [[sym("w"), sym("i64")], [sym("op"), sym("i64")], [sym("c"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("op"), 17], [sym("ret"), 8]],
            [
                sym("if"),
                [sym("=="), sym("op"), 18],
                [sym("ret"), [sym("*"), [sym("and"), [sym("shr"), sym("w"), 35], 8191], 10]]
            ],
            [sym("if"), [sym("and"), [sym("u>="), sym("op"), 19], [sym("u<="), sym("op"), 22]], [sym("ret"), 2]],
            [sym("if"), [sym("=="), sym("op"), 23], [sym("ret"), [sym("*"), sym("c"), 6]]],
            [sym("if"), [sym("=="), sym("op"), 24], [sym("ret"), 81920]],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_scrub_stack",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noinline")],
            [
                sym("let"),
                [[sym("buf"), sym("ptr"), [sym("alloca"), 7168]]],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 7168]
            ]
        ]
    ]

# Field VM non-arithmetic op dispatcher (ops 4..25, including op 16 comb/vmul and P-384 ops 17..25).
# local
def xa_air_rt_w1d_ecc_dispatch():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_op",
            [
                [sym("w"), sym("i64")],
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("tp"), sym("i64")],
                [sym("sb"), sym("i64")],
                [sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("op"), sym("i64"), [sym("and"), sym("w"), 31]],
                    [sym("f"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 5], 1]],
                    [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48], 255]],
                    [sym("c"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0], 1, 0]]],
                    [sym("cn"), sym("i64"), [sym("shl"), sym("c"), 2]],
                    [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 4],
                    [
                        sym("call-void"),
                        "rt_w1d_ecc_cswap",
                        sym("ap"),
                        sym("bp"),
                        sym("cn"),
                        [sym("-"), 0, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], 0], 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 5],
                    [
                        sym("call-void"),
                        "rt_w1d_ecc_cmov",
                        sym("dp"),
                        sym("ap"),
                        sym("cn"),
                        [sym("-"), 0, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0], 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 10],
                    [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("ap"), sym("cn"), -1]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 6],
                    [sym("call-void"), "rt_w1d_ecc_pack", sym("dp"), sym("ap"), sym("f"), sym("tp")]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 7],
                    [sym("call-void"), "rt_w1d_ecc_unpack", sym("dp"), sym("ap"), sym("f"), sym("tp")]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 8],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("dp")],
                        [sym("i64->ptr"), sym("ap")],
                        [sym("shl"), sym("c"), 5]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 9],
                    [
                        sym("let"),
                        [[sym("k"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("hw"), 0],
                                [sym("or"), [sym("=="), sym("c"), 2], [sym("=="), sym("c"), 3]]
                            ],
                            [sym("call-void"), "rt_ecc_lookup_hw", sym("dp"), sym("ap"), sym("c"), sym("e"), sym("k")],
                            [sym("call-void"), "rt_w1d_ecc_lookup", sym("dp"), sym("ap"), sym("cn"), sym("e"), sym("k")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 11],
                    [
                        sym("let"),
                        [
                            [
                                sym("m"),
                                sym("i64"),
                                [sym("-"), 0, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0], 1]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("hw"), 0],
                            [
                                sym("if"),
                                [sym("=="), sym("f"), 0],
                                [sym("call-void"), "rt_fe25519_sub_hw", sym("tp"), [sym("+"), sym("tp"), 64], sym("ap")],
                                [sym("call-void"), "rt_p256_sub_hw", sym("tp"), [sym("+"), sym("tp"), 64], sym("ap")]
                            ],
                            [sym("call-void"), "rt_w1d_ecc_sub", sym("tp"), [sym("+"), sym("tp"), 64], sym("ap"), sym("f")]
                        ],
                        [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("ap"), 4, -1],
                        [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("tp"), 4, sym("m")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_slow",
            [[sym("w"), sym("i64")], [sym("cx"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("cx")]],
                    [sym("sb"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 0]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 8]],
                    [sym("cb"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 16]],
                    [sym("cl"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 24]],
                    [sym("hw"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 128]],
                    [sym("op"), sym("i64"), [sym("and"), sym("w"), 31]],
                    [sym("f"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 5], 1]],
                    [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6], 8191]],
                    [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19], 65535]],
                    [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35], 8191]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 12],
                    [
                        sym("let"),
                        [[sym("dn"), sym("i64"), [sym("select"), [sym("=="), sym("f"), 0], 16, 12]]],
                        [
                            sym("if"),
                            [sym("and"), [sym("u<="), [sym("+"), sym("d"), sym("dn")], sym("n")], [sym("!="), sym("b"), 0]],
                            [
                                sym("let"),
                                [
                                    [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]]],
                                    [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("f"), 0],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hw"), 0],
                                        [sym("call-void"), "rt_fe25519_ed_dbl_hw", sym("dp"), sym("b"), sym("e")],
                                        [sym("call-void"), "rt_w1d_ecc_ed_dbl_sw", sym("dp"), sym("b"), sym("e")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hw"), 0],
                                        [sym("call-void"), "rt_p256_dbl_hw", sym("dp"), sym("b")],
                                        [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("dp"), sym("b")]
                                    ]
                                ],
                                [sym("ret"), 1]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 13],
                    [
                        sym("let*"),
                        [
                            [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56]],
                            [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48], 255]],
                            [sym("dn"), sym("i64"), [sym("select"), [sym("=="), sym("f"), 0], 16, 12]],
                            [
                                sym("an"),
                                sym("i64"),
                                [
                                    sym("select"),
                                    [sym("=="), sym("f"), 0],
                                    [sym("select"), [sym("!="), [sym("and"), sym("e"), 2], 0], 16, 12],
                                    8
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<="), [sym("+"), sym("d"), sym("dn")], sym("n")],
                                [sym("u<="), [sym("+"), sym("a"), sym("an")], sym("n")],
                                [sym("or"), [sym("u>="), sym("b"), 8190], [sym("u<"), sym("b"), sym("n")]],
                                [sym("or"), [sym("=="), sym("f"), 0], [sym("u<"), sym("c0"), sym("n")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]]],
                                    [sym("ap"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3]]],
                                    [
                                        sym("neg"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("b"), 8191],
                                            0,
                                            [
                                                sym("if"),
                                                [sym("=="), sym("b"), 8190],
                                                1,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]]], 0]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("f"), 0],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hw"), 0],
                                        [sym("call-void"), "rt_fe25519_ed_add_hw", sym("dp"), sym("ap"), sym("neg"), sym("e")],
                                        [sym("call-void"), "rt_w1d_ecc_ed_add_sw", sym("dp"), sym("ap"), sym("neg"), sym("e")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("rp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("c0"), 3]]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("hw"), 0],
                                            [sym("call-void"), "rt_p256_madd_hw", sym("dp"), sym("ap"), sym("neg"), sym("rp")],
                                            [sym("call-void"), "rt_w1d_ecc_p256_madd_sw", sym("dp"), sym("ap"), sym("neg"), sym("rp")]
                                        ]
                                    ]
                                ],
                                [sym("ret"), 1]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("op"), 9], [sym("!="), sym("hw"), 0]],
                    [
                        sym("let*"),
                        [
                            [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48], 255]],
                            [sym("c1"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0], 1, 0]]],
                            [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("or"), [sym("=="), sym("c1"), 2], [sym("=="), sym("c1"), 3]],
                                [sym("u<="), [sym("+"), sym("d"), [sym("shl"), sym("c1"), 2]], sym("n")],
                                [sym("u<"), sym("b"), sym("n")],
                                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), [sym("*"), sym("c1"), sym("e")]], 5], sym("cl")]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_ecc_lookup_hw",
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5]],
                                    sym("c1"),
                                    sym("e"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]]], 0]
                                ],
                                [sym("ret"), 1]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 14],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u<="), [sym("+"), sym("d"), 5], sym("n")],
                            [sym("u<="), [sym("+"), sym("a"), 5], sym("n")]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), sym("f"), 1],
                                [
                                    sym("call-void"),
                                    "rt_w1d_ecc_inv_n",
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3]]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1d_ecc_inv_n_pub",
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3]]
                                ]
                            ],
                            [sym("ret"), 1]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 15],
                    [
                        sym("if"),
                        [sym("=="), sym("f"), 1],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<="), 256, sym("n")],
                                [sym("u<="), [sym("+"), sym("d"), 5], sym("n")],
                                [sym("u<="), [sym("+"), sym("b"), 5], sym("n")],
                                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 128], 5], sym("cl")]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_w1d_ecc_p256_straus",
                                    sym("sb"),
                                    [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]],
                                    sym("hw")
                                ],
                                [sym("ret"), 1]
                            ],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<="), 310, sym("n")],
                                [sym("u<="), [sym("+"), sym("d"), 256], sym("n")],
                                [sym("u<="), [sym("+"), sym("b"), 256], sym("n")],
                                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 96], 5], sym("cl")]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_w1d_ecc_ed_straus",
                                    sym("sb"),
                                    [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]],
                                    sym("hw")
                                ],
                                [sym("ret"), 1]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 16],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("f"), 1],
                            [sym("u<="), 220, sym("n")],
                            [sym("u<="), [sym("+"), sym("d"), 5], sym("n")]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("shr"), sym("w"), 56], 0],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_w1d_ecc_p256_vmul",
                                    sym("sb"),
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    sym("hw")
                                ],
                                [sym("ret"), 1]
                            ],
                            [
                                sym("if"),
                                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 1024], 5], sym("cl")],
                                [
                                    sym("progn"),
                                    [
                                        sym("call-void"),
                                        "rt_w1d_ecc_p256_comb",
                                        sym("sb"),
                                        [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5]],
                                        [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                        sym("hw")
                                    ],
                                    [sym("ret"), 1]
                                ],
                                [sym("ret"), 0]
                            ]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("u>="), sym("op"), 17], [sym("u<="), sym("op"), 25]],
                    [
                        sym("ret"),
                        [
                            sym("call"),
                            "rt_w1d_ecc_p384_op",
                            sym("w"),
                            sym("sb"),
                            sym("n"),
                            sym("hw"),
                            [sym("+"), sym("cx"), 32]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("code"),
                            sym("i64"),
                            [sym("select"), [sym("or"), [sym("=="), sym("op"), 8], [sym("=="), sym("op"), 9]], 1, 0]
                        ],
                        [sym("ok"), sym("i64"), [sym("call"), "rt_w1d_ecc_ok", sym("w"), sym("n"), sym("cl")]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("ok"), 0],
                        [
                            sym("call-void"),
                            "rt_w1d_ecc_op",
                            sym("w"),
                            [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                            [
                                sym("select"),
                                [sym("=="), sym("code"), 1],
                                [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5]],
                                [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3]]
                            ],
                            [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]],
                            [sym("+"), sym("cx"), 32],
                            sym("sb"),
                            sym("hw")
                        ]
                    ],
                    [sym("ret"), sym("ok")]
                ]
            ]
        ]
    ]

# Field VM main interpreter loop, output lane sanitizer, and argument validator.
# local
def xa_air_rt_w1d_ecc_vm_run():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_run",
            [
                [sym("sb"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("cb"), sym("i64")],
                [sym("cl"), sym("i64")],
                [sym("lo"), sym("i64")],
                [sym("hi"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cx"), sym("ptr"), [sym("alloca"), 136]],
                    [sym("tp"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("cx")], 32]],
                    [sym("n4"), sym("i64"), [sym("-"), sym("n"), 4]],
                    [sym("pc"), sym("i64"), sym("lo")],
                    [sym("ok"), sym("i64"), 1],
                    [sym("hw"), sym("i64"), [sym("and"), [sym("call"), "rt_w1d_ecc_hw_flags"], 2]]
                ],
                [sym("memset"), [sym("i64->ptr"), [sym("+"), sym("tp"), 64]], 0, 32],
                [sym("store"), sym("i64"), sym("cx"), 0, sym("sb")],
                [sym("store"), sym("i64"), sym("cx"), 8, sym("n")],
                [sym("store"), sym("i64"), sym("cx"), 16, sym("cb")],
                [sym("store"), sym("i64"), sym("cx"), 24, sym("cl")],
                [sym("store"), sym("i64"), sym("cx"), 128, sym("hw")],
                [
                    sym("while"),
                    [sym("and"), [sym("<"), sym("pc"), sym("hi")], [sym("!="), sym("ok"), 0]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("w"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cb")], [sym("shl"), sym("pc"), 3]]
                            ],
                            [sym("op"), sym("i64"), [sym("and"), sym("w"), 63]],
                            [sym("k"), sym("i64"), [sym("and"), sym("w"), 31]],
                            [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6], 8191]],
                            [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19], 65535]],
                            [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35], 8191]]
                        ],
                        [
                            sym("if"),
                            [sym("u<"), sym("k"), 4],
                            [
                                sym("if"),
                                [sym(">="), sym("n4"), 0],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("u<="), sym("d"), sym("n4")],
                                        [
                                            sym("and"),
                                            [sym("u<="), sym("a"), sym("n4")],
                                            [sym("if"), [sym("=="), sym("k"), 1], [sym("!="), sym("b"), 0], [sym("u<="), sym("b"), sym("n4")]]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]]],
                                            [sym("ap"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3]]],
                                            [sym("bp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]]],
                                            [sym("f"), sym("i64"), [sym("shr"), sym("op"), 5]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("k"), 0],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("hw"), 0],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("f"), 0],
                                                    [sym("call-void"), "rt_fe25519_mul_hw", sym("dp"), sym("ap"), sym("bp")],
                                                    [sym("call-void"), "rt_p256_mont_mul_hw", sym("dp"), sym("ap"), sym("bp")]
                                                ],
                                                [sym("call-void"), "rt_w1d_ecc_mul", sym("dp"), sym("ap"), sym("bp"), sym("f"), sym("tp")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("k"), 1],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("hw"), 0],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("f"), 0],
                                                        [sym("call-void"), "rt_fe25519_sq_hw", sym("dp"), sym("ap"), sym("b")],
                                                        [sym("call-void"), "rt_p256_mont_sq_hw", sym("dp"), sym("ap"), sym("b")]
                                                    ],
                                                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("dp"), sym("ap"), sym("b"), sym("f"), sym("tp")]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("hw"), 0],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("k"), 2],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("f"), 0],
                                                            [sym("call-void"), "rt_fe25519_add_hw", sym("dp"), sym("ap"), sym("bp")],
                                                            [sym("call-void"), "rt_p256_add_hw", sym("dp"), sym("ap"), sym("bp")]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("f"), 0],
                                                            [sym("call-void"), "rt_fe25519_sub_hw", sym("dp"), sym("ap"), sym("bp")],
                                                            [sym("call-void"), "rt_p256_sub_hw", sym("dp"), sym("ap"), sym("bp")]
                                                        ]
                                                    ],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("k"), 2],
                                                            [sym("call-void"), "rt_w1d_ecc_add", sym("tp"), sym("ap"), sym("bp"), sym("f")],
                                                            [sym("call-void"), "rt_w1d_ecc_sub", sym("tp"), sym("ap"), sym("bp"), sym("f")]
                                                        ],
                                                        [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("tp")], 32]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("ok"), 0]
                                ],
                                [sym("set!"), sym("ok"), 0]
                            ],
                            [sym("set!"), sym("ok"), [sym("call"), "rt_w1d_ecc_slow", sym("w"), [sym("ptr->i64"), sym("cx")]]]
                        ],
                        [sym("set!"), sym("pc"), [sym("+"), sym("pc"), 1]]
                    ]
                ],
                [sym("memset"), [sym("i64->ptr"), sym("tp")], 0, 64],
                [sym("ret"), sym("ok")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_san",
            [[sym("sb"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("sb")]], [sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let"),
                        [[sym("o"), sym("i64"), [sym("shl"), sym("i"), 3]]],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            sym("o"),
                            [sym("and"), [sym("load"), sym("i64"), sym("p"), sym("o")], 4503599627370495]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_chk",
            [
                [sym("st"), sym("val")],
                [sym("code"), sym("val")],
                [sym("lo"), sym("val")],
                [sym("hi"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("st")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("code")]],
                    [sym("wl"), sym("i64"), [sym("val->i64"), sym("lo")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hi")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("ws"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5], 248], 136]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("ws")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wc"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("or"), [sym("and"), sym("wl"), 7], [sym("and"), sym("wh"), 7]], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("u_lo"), sym("i64"), [sym("sar"), sym("wl"), 3]],
                        [sym("u_hi"), sym("i64"), [sym("sar"), sym("wh"), 3]],
                        [sym("r_hi"), sym("i64"), [sym("and"), sym("u_hi"), 4095]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("u_lo"), 0],
                            [sym("<"), sym("u_hi"), 0],
                            [sym(">="), sym("u_hi"), 8192],
                            [sym(">"), sym("u_lo"), sym("r_hi")],
                            [
                                sym("u>"),
                                sym("r_hi"),
                                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2]], 8], 3]
                            ]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_ecc_bad"]], [sym("ret"), 0]]
                    ]
                ],
                [sym("ret"), 1]
            ]
        ]
    ]

# Field VM execution driver, sandbox fuel precharge, and `i64-vec-ecc` copying/FBIP entrypoints.
# local
def xa_air_rt_w1d_ecc_vm_entry():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_exec",
            [
                [sym("ws"), sym("i64")],
                [sym("code"), sym("val")],
                [sym("lo"), sym("val")],
                [sym("hi"), sym("val")]
            ],
            sym("->"),
            None,
            [
                sym("let*"),
                [
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("code")]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3]],
                    [sym("u_lo"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("lo")], 3]],
                    [sym("u_hi"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("hi")], 3]],
                    [sym("r_hi"), sym("i64"), [sym("and"), sym("u_hi"), 4095]]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("u_lo"), sym("r_hi")],
                    [
                        sym("let"),
                        [
                            [
                                sym("ok"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_w1d_ecc_run",
                                    [sym("+"), sym("ws"), 11],
                                    sym("n"),
                                    [sym("+"), sym("wc"), 14],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2]], 8],
                                    sym("u_lo"),
                                    sym("r_hi")
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_ecc_scrub_stack"],
                        [
                            sym("if"),
                            [sym("=="), sym("ok"), 0],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_ecc_bad"]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("u_hi"), 4096], 0],
                    [sym("call-void"), "rt_w1d_ecc_san", [sym("+"), sym("ws"), 11], sym("n")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_fuel",
            [
                [sym("code"), sym("val")],
                [sym("lo"), sym("val")],
                [sym("hi"), sym("val")],
                [sym("n"), sym("i64")]
            ],
            sym("->"),
            None,
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("code")], 14]]],
                    [sym("pc"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("lo")], 3]],
                    [sym("flags"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("hi")], 3]],
                    [sym("end"), sym("i64"), [sym("and"), sym("flags"), 4095]],
                    [
                        sym("cost"),
                        sym("i64"),
                        [
                            sym("+"),
                            1,
                            [
                                sym("select"),
                                [sym("=="), [sym("and"), sym("flags"), 4096], 0],
                                sym("n"),
                                [sym("shl"), sym("n"), 1]
                            ]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("pc"), sym("end")],
                    [
                        sym("let*"),
                        [
                            [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("pc"), 3]]],
                            [sym("op"), sym("i64"), [sym("and"), sym("w"), 31]],
                            [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48], 255]],
                            [sym("c"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0], 1, 0]]]
                        ],
                        [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 4]],
                        [
                            sym("if"),
                            [sym("=="), sym("op"), 1],
                            [
                                sym("set!"),
                                sym("cost"),
                                [sym("+"), sym("cost"), [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 35], 8191], 2]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("op"), 12],
                            [
                                sym("set!"),
                                sym("cost"),
                                [sym("+"), sym("cost"), [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 35], 8191], 6]]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("op"), 13], [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 64]]],
                        [sym("if"), [sym("=="), sym("op"), 14], [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 128]]],
                        [sym("if"), [sym("=="), sym("op"), 15], [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 24576]]],
                        [
                            sym("if"),
                            [sym("=="), sym("op"), 16],
                            [
                                sym("set!"),
                                sym("cost"),
                                [sym("+"), sym("cost"), [sym("select"), [sym("=="), [sym("shr"), sym("w"), 56], 0], 16384, 24576]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("u>="), sym("op"), 17], [sym("u<="), sym("op"), 25]],
                            [
                                sym("set!"),
                                sym("cost"),
                                [sym("+"), sym("cost"), [sym("call"), "rt_w1d_ecc_p384_fuel", sym("w"), sym("op"), sym("c")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("op"), 4],
                                [
                                    sym("or"),
                                    [sym("=="), sym("op"), 5],
                                    [
                                        sym("or"),
                                        [sym("=="), sym("op"), 8],
                                        [sym("or"), [sym("=="), sym("op"), 9], [sym("=="), sym("op"), 10]]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("cost"),
                                [
                                    sym("+"),
                                    sym("cost"),
                                    [
                                        sym("shl"),
                                        [
                                            sym("*"),
                                            sym("c"),
                                            [sym("select"), [sym("=="), sym("op"), 9], [sym("+"), 1, [sym("shr"), sym("w"), 56]], 1]
                                        ],
                                        2
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("pc"), [sym("+"), sym("pc"), 1]]
                ],
                [sym("call-void"), "rt_w1d_sb_charge", sym("cost")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_i64_vec_ecc",
            [
                [sym("st"), sym("val")],
                [sym("code"), sym("val")],
                [sym("lo"), sym("val")],
                [sym("hi"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_ecc_chk", sym("st"), sym("code"), sym("lo"), sym("hi")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("call-void"),
                    "rt_w1d_ecc_fuel",
                    sym("code"),
                    sym("lo"),
                    sym("hi"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("st")]], 3]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("cnt"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("st")]], 3]
                    ],
                    [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("cnt"), 3]]],
                    [sym("pc"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), sym("pc")],
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 5]],
                    sym("totb")
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("pc")],
                    0,
                    [
                        sym("and"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 5]], 0],
                        -5
                    ]
                ],
                [sym("call-void"), "rt_w1d_ecc_exec", [sym("+"), sym("pc"), 5], sym("code"), sym("lo"), sym("hi")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("pc"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_i64_vec_ecc",
            [
                [sym("st"), sym("val")],
                [sym("code"), sym("val")],
                [sym("lo"), sym("val")],
                [sym("hi"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), [sym("sar"), [sym("val->i64"), sym("hi")], 3], 4096], 0],
                    [sym("=="), [sym("call"), "rt_w1d_i64v_inplace", sym("st")], 0]
                ],
                [sym("tailcall"), "rt_b_i64_vec_ecc", sym("st"), sym("code"), sym("lo"), sym("hi")]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_ecc_chk", sym("st"), sym("code"), sym("lo"), sym("hi")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("call-void"),
                "rt_w1d_ecc_exec",
                [sym("val->i64"), sym("st")],
                sym("code"),
                sym("lo"),
                sym("hi")
            ],
            [sym("ret"), sym("st")]
        ]
    ]

# Complete modexp, P-384, and ECC VM dispatch/entry routine list merged into `xa-air-rt-w1d-routines`.
def xa_air_rt_w1d_modexp_routines():
    return xa_append_fast(
        xa_air_rt_w1d_modexp_mul_routines(),
        xa_append_fast(
            xa_air_rt_w1d_modexp_arith_routines(),
            xa_append_fast(
                xa_air_rt_w1d_modexp_io_routines(),
                xa_append_fast(
                    xa_air_rt_w1d_modexp_prep_routines(),
                    xa_append_fast(
                        xa_air_rt_w1d_modexp_entry_routines(),
                        xa_append_fast(
                            xa_air_rt_w1d_p384_sw_lo(),
                            xa_append_fast(
                                xa_air_rt_w1d_p384_sw_hi(),
                                xa_append_fast(
                                    xa_air_rt_w1d_p384_codec(),
                                    xa_append_fast(
                                        xa_air_rt_w1d_p384_pt_ops(),
                                        xa_append_fast(
                                            xa_air_rt_w1d_p384_mulp_ops(),
                                            xa_append_fast(
                                                xa_air_rt_w1d_ecc_dispatch(),
                                                xa_append_fast(xa_air_rt_w1d_ecc_vm_run(), xa_air_rt_w1d_ecc_vm_entry())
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

