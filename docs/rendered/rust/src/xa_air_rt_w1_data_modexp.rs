// [Alien pure view (rust) | 16 fns, 0 structs | 0 effectful]

/// Static modexp data: lazy CPUID flag word (8 B) and parameter validation error message.
pub fn xa_air_rt_w1d_modexp_data() -> Val {
    vec![
        vec![sym("data"), "rt_d_modexp_hw_flags", "raw", vec![0, 0, 0, 0, 0, 0, 0, 0]],
        vec![
            sym("data"),
            "rt_d_modexp_bad",
            "string",
            "bytes-modexp-ct: invalid modulus (odd >= 3, 1..512 bytes) or input length (> 512 bytes)\n"
        ]
    ]
}

/// Portable fallback stubs for targets without the x86-64 BMI2+ADX+AVX2 Montgomery leaves.
pub fn xa_air_rt_w1d_modexp_nonx64_stubs() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_modexp_hw_probe",
            vec![vec![sym("dummy"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 1]
        ],
        vec![
            sym("routine"),
            "rt_mont_mul_hw",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("tp"), sym("i64")],
                vec![sym("nl"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_mont_sqr_hw",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("tp"), sym("i64")],
                vec![sym("nl"), sym("i64")],
                vec![sym("cnt"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_mont_gather_hw",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("tblp"), sym("i64")],
                vec![sym("idx"), sym("i64")],
                vec![sym("nl"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_mont_rmodn_hw",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("tp"), sym("i64")],
                vec![sym("nl"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_p384_mont_mul_hw",
            vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_p384_mont_sq_hw",
            vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_p384_add_hw",
            vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_p384_sub_hw",
            vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_p384_lookup_hw",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("tp"), sym("i64")],
                vec![sym("k"), sym("i64")],
                vec![sym("e"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("ret"), 0]
        ]
    ]
}

/// Lazy HW dispatch probe, portable 64-bit CIOS Montgomery multiply, and mul/sqr dispatch wrappers.
// local
fn xa_air_rt_w1d_modexp_mul_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_modexp_hw_flags",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("fp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_modexp_hw_flags"]]]
                    ],
                    vec![sym("f"), sym("i64"), vec![sym("load"), sym("i64"), sym("fp"), 0]]
                ],
                vec![sym("if"), vec![sym("!="), sym("f"), 0], vec![sym("ret"), sym("f")]],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), sym("i64"), vec![sym("call"), "rt_modexp_hw_probe", 0]]],
                    vec![sym("store"), sym("i64"), sym("fp"), 0, sym("v")],
                    vec![sym("ret"), sym("v")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_modexp_mont_mul_sw",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("tp"), sym("i64")],
                vec![sym("nl"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![sym("n"), sym("ptr"), vec![sym("i64->ptr"), sym("mp")]],
                    vec![true, sym("ptr"), vec![sym("i64->ptr"), sym("tp")]],
                    vec![sym("n0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 1040]],
                    vec![sym("nb"), sym("i64"), vec![sym("shl"), sym("nl"), 3]],
                    vec![sym("z"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), sym("z"), sym("nb")],
                    vec![sym("store"), sym("i64"), true, sym("z"), 0],
                    vec![sym("set!"), sym("z"), vec![sym("+"), sym("z"), 8]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("nb")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("bi"), sym("i64"), vec![sym("load"), sym("i64"), sym("b"), sym("i")]],
                            vec![sym("c"), sym("i64"), 0],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), sym("nb")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("aj"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), sym("j")]],
                                    vec![sym("lo"), sym("i64"), vec![sym("*"), sym("aj"), sym("bi")]],
                                    vec![sym("hi"), sym("i64"), vec![sym("umulh"), sym("aj"), sym("bi")]],
                                    vec![sym("tj"), sym("i64"), vec![sym("load"), sym("i64"), true, sym("j")]],
                                    vec![sym("s1"), sym("i64"), vec![sym("+"), sym("tj"), sym("lo")]],
                                    vec![sym("c1"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("s1"), sym("tj")], 1, 0]],
                                    vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s1"), sym("c")]],
                                    vec![sym("c2"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s1")], 1, 0]]
                                ],
                                vec![sym("store"), sym("i64"), true, sym("j"), sym("s2")],
                                vec![sym("set!"), sym("c"), vec![sym("+"), sym("hi"), vec![sym("+"), sym("c1"), sym("c2")]]]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tn"), sym("i64"), vec![sym("load"), sym("i64"), true, sym("nb")]],
                                vec![sym("s3"), sym("i64"), vec![sym("+"), sym("tn"), sym("c")]]
                            ],
                            vec![sym("store"), sym("i64"), true, sym("nb"), sym("s3")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                true,
                                vec![sym("+"), sym("nb"), 8],
                                vec![sym("select"), vec![sym("u<"), sym("s3"), sym("tn")], 1, 0]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("m"), sym("i64"), vec![sym("*"), vec![sym("load"), sym("i64"), true, 0], sym("n0")]],
                            vec![sym("n0w"), sym("i64"), vec![sym("load"), sym("i64"), sym("n"), 0]],
                            vec![sym("lo0"), sym("i64"), vec![sym("*"), sym("m"), sym("n0w")]],
                            vec![sym("hi0"), sym("i64"), vec![sym("umulh"), sym("m"), sym("n0w")]],
                            vec![sym("s0"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), true, 0], sym("lo0")]],
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![sym("+"), sym("hi0"), vec![sym("select"), vec![sym("u<"), sym("s0"), sym("lo0")], 1, 0]]
                            ],
                            vec![sym("j"), sym("i64"), 8]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), sym("nb")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("nj"), sym("i64"), vec![sym("load"), sym("i64"), sym("n"), sym("j")]],
                                    vec![sym("lo"), sym("i64"), vec![sym("*"), sym("m"), sym("nj")]],
                                    vec![sym("hi"), sym("i64"), vec![sym("umulh"), sym("m"), sym("nj")]],
                                    vec![sym("tj"), sym("i64"), vec![sym("load"), sym("i64"), true, sym("j")]],
                                    vec![sym("s1"), sym("i64"), vec![sym("+"), sym("tj"), sym("lo")]],
                                    vec![sym("c1"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("s1"), sym("tj")], 1, 0]],
                                    vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s1"), sym("c")]],
                                    vec![sym("c2"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s1")], 1, 0]]
                                ],
                                vec![sym("store"), sym("i64"), true, vec![sym("-"), sym("j"), 8], sym("s2")],
                                vec![sym("set!"), sym("c"), vec![sym("+"), sym("hi"), vec![sym("+"), sym("c1"), sym("c2")]]]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tn"), sym("i64"), vec![sym("load"), sym("i64"), true, sym("nb")]],
                                vec![sym("s3"), sym("i64"), vec![sym("+"), sym("tn"), sym("c")]],
                                vec![sym("c3"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("s3"), sym("tn")], 1, 0]]
                            ],
                            vec![sym("store"), sym("i64"), true, vec![sym("-"), sym("nb"), 8], sym("s3")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                true,
                                sym("nb"),
                                vec![sym("+"), vec![sym("load"), sym("i64"), true, vec![sym("+"), sym("nb"), 8]], sym("c3")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("bor"), sym("i64"), 0], vec![sym("j"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), sym("nb")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tj"), sym("i64"), vec![sym("load"), sym("i64"), true, sym("j")]],
                                vec![sym("nj"), sym("i64"), vec![sym("load"), sym("i64"), sym("n"), sym("j")]],
                                vec![sym("d1"), sym("i64"), vec![sym("-"), sym("tj"), sym("nj")]],
                                vec![sym("b1"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("tj"), sym("nj")], 1, 0]],
                                vec![sym("d2"), sym("i64"), vec![sym("-"), sym("d1"), sym("bor")]],
                                vec![sym("b2"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("d1"), sym("bor")], 1, 0]]
                            ],
                            vec![sym("store"), sym("i64"), sym("d"), sym("j"), sym("d2")],
                            vec![sym("set!"), sym("bor"), vec![sym("or"), sym("b1"), sym("b2")]]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("keep"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    0,
                                    vec![
                                        sym("select"),
                                        vec![sym("u<"), vec![sym("load"), sym("i64"), true, sym("nb")], sym("bor")],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            vec![sym("k"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("nb")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("tv"), sym("i64"), vec![sym("load"), sym("i64"), true, sym("k")]],
                                    vec![sym("dv"), sym("i64"), vec![sym("load"), sym("i64"), sym("d"), sym("k")]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("d"),
                                    sym("k"),
                                    vec![sym("xor"), sym("dv"), vec![sym("and"), sym("keep"), vec![sym("xor"), sym("tv"), sym("dv")]]]
                                ]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_modexp_mont_mul",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("sb"), sym("i64")],
                vec![sym("nl"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("hw"), 2], 0],
                vec![
                    sym("call-void"),
                    "rt_mont_mul_hw",
                    sym("dp"),
                    sym("ap"),
                    sym("bp"),
                    sym("sb"),
                    vec![sym("+"), sym("sb"), 3072],
                    sym("nl")
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_modexp_mont_mul_sw",
                    sym("dp"),
                    sym("ap"),
                    sym("bp"),
                    sym("sb"),
                    vec![sym("+"), sym("sb"), 3072],
                    sym("nl")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_modexp_mont_sqr_n",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("sb"), sym("i64")],
                vec![sym("nl"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("hw"), 2], 0],
                vec![
                    sym("call-void"),
                    "rt_mont_sqr_hw",
                    sym("dp"),
                    sym("dp"),
                    sym("sb"),
                    vec![sym("+"), sym("sb"), 3072],
                    sym("nl"),
                    sym("cnt")
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("cnt")],
                        vec![
                            sym("call-void"),
                            "rt_w1d_modexp_mont_mul_sw",
                            sym("dp"),
                            sym("dp"),
                            sym("dp"),
                            sym("sb"),
                            vec![sym("+"), sym("sb"), 3072],
                            sym("nl")
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ]
    ]
}

/// Constant-time limb arithmetic helpers: fused 2-pass modular doubling and modular addition.
// local
fn xa_air_rt_w1d_modexp_arith_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_modexp_dbl_mod",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("tmp_p"), sym("i64")],
                vec![sym("nl"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("n"), sym("ptr"), vec![sym("i64->ptr"), sym("mp")]],
                    vec![sym("u"), sym("ptr"), vec![sym("i64->ptr"), sym("tmp_p")]],
                    vec![sym("nb"), sym("i64"), vec![sym("shl"), sym("nl"), 3]],
                    vec![sym("carry"), sym("i64"), 0],
                    vec![sym("bor"), sym("i64"), 0],
                    vec![sym("j"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("nb")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("d"), sym("j")]],
                            vec![sym("y"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("x"), 1], sym("carry")]],
                            vec![sym("nj"), sym("i64"), vec![sym("load"), sym("i64"), sym("n"), sym("j")]],
                            vec![sym("d1"), sym("i64"), vec![sym("-"), sym("y"), sym("nj")]],
                            vec![sym("b1"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("y"), sym("nj")], 1, 0]],
                            vec![sym("d2"), sym("i64"), vec![sym("-"), sym("d1"), sym("bor")]],
                            vec![sym("b2"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("d1"), sym("bor")], 1, 0]]
                        ],
                        vec![sym("set!"), sym("carry"), vec![sym("shr"), sym("x"), 63]],
                        vec![sym("store"), sym("i64"), sym("d"), sym("j"), sym("y")],
                        vec![sym("store"), sym("i64"), sym("u"), sym("j"), sym("d2")],
                        vec![sym("set!"), sym("bor"), vec![sym("or"), sym("b1"), sym("b2")]]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("keep"),
                            sym("i64"),
                            vec![sym("-"), 0, vec![sym("select"), vec![sym("u<"), sym("carry"), sym("bor")], 1, 0]]
                        ],
                        vec![sym("k"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("nb")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("xv"), sym("i64"), vec![sym("load"), sym("i64"), sym("d"), sym("k")]],
                                vec![sym("uv"), sym("i64"), vec![sym("load"), sym("i64"), sym("u"), sym("k")]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                sym("k"),
                                vec![sym("xor"), sym("uv"), vec![sym("and"), sym("keep"), vec![sym("xor"), sym("xv"), sym("uv")]]]
                            ]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_modexp_add_mod",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("tmp_p"), sym("i64")],
                vec![sym("nl"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![sym("n"), sym("ptr"), vec![sym("i64->ptr"), sym("mp")]],
                    vec![sym("u"), sym("ptr"), vec![sym("i64->ptr"), sym("tmp_p")]],
                    vec![sym("nb"), sym("i64"), vec![sym("shl"), sym("nl"), 3]],
                    vec![sym("carry"), sym("i64"), 0],
                    vec![sym("bor"), sym("i64"), 0],
                    vec![sym("j"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("nb")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("aj"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), sym("j")]],
                            vec![sym("bj"), sym("i64"), vec![sym("load"), sym("i64"), sym("b"), sym("j")]],
                            vec![sym("s1"), sym("i64"), vec![sym("+"), sym("aj"), sym("bj")]],
                            vec![sym("c1"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("s1"), sym("aj")], 1, 0]],
                            vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s1"), sym("carry")]],
                            vec![sym("c2"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s1")], 1, 0]],
                            vec![sym("nj"), sym("i64"), vec![sym("load"), sym("i64"), sym("n"), sym("j")]],
                            vec![sym("d1"), sym("i64"), vec![sym("-"), sym("s2"), sym("nj")]],
                            vec![sym("b1"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("s2"), sym("nj")], 1, 0]],
                            vec![sym("d2"), sym("i64"), vec![sym("-"), sym("d1"), sym("bor")]],
                            vec![sym("b2"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("d1"), sym("bor")], 1, 0]]
                        ],
                        vec![sym("store"), sym("i64"), sym("d"), sym("j"), sym("s2")],
                        vec![sym("store"), sym("i64"), sym("u"), sym("j"), sym("d2")],
                        vec![sym("set!"), sym("carry"), vec![sym("or"), sym("c1"), sym("c2")]],
                        vec![sym("set!"), sym("bor"), vec![sym("or"), sym("b1"), sym("b2")]]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("keep"),
                            sym("i64"),
                            vec![sym("-"), 0, vec![sym("select"), vec![sym("u<"), sym("carry"), sym("bor")], 1, 0]]
                        ],
                        vec![sym("k"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("nb")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("sv"), sym("i64"), vec![sym("load"), sym("i64"), sym("d"), sym("k")]],
                                vec![sym("uv"), sym("i64"), vec![sym("load"), sym("i64"), sym("u"), sym("k")]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                sym("k"),
                                vec![sym("xor"), sym("uv"), vec![sym("and"), sym("keep"), vec![sym("xor"), sym("sv"), sym("uv")]]]
                            ]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                    ]
                ]
            ]
        ]
    ]
}

/// Big-endian byte pack/unpack and constant-time masked 16-entry table gather (AVX2 + portable).
// local
fn xa_air_rt_w1d_modexp_io_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_modexp_unpack_be",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("sp"), sym("i64")],
                vec![sym("blen"), sym("i64")],
                vec![sym("nl"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("s"), sym("ptr"), vec![sym("i64->ptr"), sym("sp")]],
                    vec![sym("nb"), sym("i64"), vec![sym("shl"), sym("nl"), 3]],
                    vec![sym("j"), sym("i64"), 0],
                    vec![sym("k"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("nb")],
                    vec![sym("store"), sym("i64"), sym("d"), sym("j"), 0],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("k"), sym("blen")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("bv"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), sym("s"), vec![sym("-"), vec![sym("-"), sym("blen"), 1], sym("k")]]
                                ]
                            ],
                            vec![sym("off"), sym("i64"), vec![sym("shl"), vec![sym("shr"), sym("k"), 3], 3]],
                            vec![sym("sh"), sym("i64"), vec![sym("shl"), vec![sym("and"), sym("k"), 7], 3]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("d"),
                            sym("off"),
                            vec![
                                sym("or"),
                                vec![sym("load"), sym("i64"), sym("d"), sym("off")],
                                vec![sym("shl"), sym("bv"), sym("sh")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_modexp_pack_be",
            vec![vec![sym("op"), sym("i64")], vec![sym("sp"), sym("i64")], vec![sym("mlen"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("o"), sym("ptr"), vec![sym("i64->ptr"), sym("op")]],
                    vec![sym("s"), sym("ptr"), vec![sym("i64->ptr"), sym("sp")]],
                    vec![sym("k"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("k"), sym("mlen")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("w"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), sym("s"), vec![sym("shl"), vec![sym("shr"), sym("k"), 3], 3]]
                            ],
                            vec![
                                sym("bv"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("shr"), sym("w"), vec![sym("shl"), vec![sym("and"), sym("k"), 7], 3]],
                                    255
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("o"),
                            vec![sym("-"), vec![sym("-"), sym("mlen"), 1], sym("k")],
                            vec![sym("trunc"), sym("i8"), sym("bv")]
                        ]
                    ],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_modexp_ct_gather",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("tblp"), sym("i64")],
                vec![sym("idx"), sym("i64")],
                vec![sym("nl"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("hw"), 2], 0],
                vec![sym("call-void"), "rt_mont_gather_hw", sym("dp"), sym("tblp"), sym("idx"), sym("nl")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                        vec![sym("nb"), sym("i64"), vec![sym("shl"), sym("nl"), 3]],
                        vec![sym("j"), sym("i64"), 0],
                        vec![sym("k"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), sym("nb")],
                        vec![sym("store"), sym("i64"), sym("d"), sym("j"), 0],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), 16],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("diff"), sym("i64"), vec![sym("xor"), sym("k"), sym("idx")]],
                                vec![
                                    sym("nz"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("or"), sym("diff"), vec![sym("-"), 0, sym("diff")]], 63]
                                ],
                                vec![sym("mask"), sym("i64"), vec![sym("-"), sym("nz"), 1]],
                                vec![
                                    sym("ep"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tblp"), vec![sym("*"), sym("k"), sym("nb")]]]
                                ],
                                vec![sym("o"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("o"), sym("nb")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("d"),
                                    sym("o"),
                                    vec![
                                        sym("or"),
                                        vec![sym("load"), sym("i64"), sym("d"), sym("o")],
                                        vec![sym("and"), vec![sym("load"), sym("i64"), sym("ep"), sym("o")], sym("mask")]
                                    ]
                                ],
                                vec![sym("set!"), sym("o"), vec![sym("+"), sym("o"), 8]]
                            ]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ]
                ]
            ]
        ]
    ]
}

/// Montgomery setup (`R mod N`, `R^2 mod N`), Horner base reduction, and 4-bit window step.
// local
fn xa_air_rt_w1d_modexp_prep_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_modexp_setup_r2",
            vec![vec![sym("sb"), sym("i64")], vec![sym("nl"), sym("i64")], vec![sym("hw"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("omp"), sym("i64"), vec![sym("+"), sym("sb"), 1024]],
                    vec![sym("r2p"), sym("i64"), vec![sym("+"), sym("sb"), 512]],
                    vec![sym("winp"), sym("i64"), vec![sym("+"), sym("sb"), 2560]],
                    vec![sym("tmpp"), sym("i64"), vec![sym("+"), sym("sb"), 2048]],
                    vec![sym("om"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 1024]]],
                    vec![sym("nb"), sym("i64"), vec![sym("shl"), sym("nl"), 3]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("hw"), 2], 0],
                    vec![sym("call-void"), "rt_mont_rmodn_hw", sym("omp"), sym("sb"), sym("tmpp"), sym("nl")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("j"), sym("i64"), 0],
                            vec![sym("bits"), sym("i64"), vec![sym("shl"), sym("nl"), 6]],
                            vec![sym("b"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), sym("nb")],
                            vec![sym("store"), sym("i64"), sym("om"), sym("j"), 0],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                        ],
                        vec![sym("store"), sym("i64"), sym("om"), 0, 1],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("b"), sym("bits")],
                            vec![sym("call-void"), "rt_w1d_modexp_dbl_mod", sym("omp"), sym("sb"), sym("tmpp"), sym("nl")],
                            vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                        ]
                    ]
                ],
                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("winp")], sym("om"), sym("nb")],
                vec![sym("call-void"), "rt_w1d_modexp_dbl_mod", sym("winp"), sym("sb"), sym("tmpp"), sym("nl")],
                vec![sym("call-void"), "rt_w1d_modexp_mont_sqr_n", sym("winp"), sym("sb"), sym("nl"), 6, sym("hw")],
                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("r2p")], sym("om"), sym("nb")],
                vec![
                    sym("let"),
                    vec![vec![sym("e"), sym("i64"), sym("nl")]],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("e"), 0],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("e"), 1], 0],
                            vec![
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
                        vec![sym("set!"), sym("e"), vec![sym("shr"), sym("e"), 1]],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("e"), 0],
                            vec![sym("call-void"), "rt_w1d_modexp_mont_sqr_n", sym("winp"), sym("sb"), sym("nl"), 1, sym("hw")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_modexp_reduce_base",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("blen"), sym("i64")],
                vec![sym("nl"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("accp"), sym("i64"), vec![sym("+"), sym("sb"), 1536]],
                    vec![sym("r2p"), sym("i64"), vec![sym("+"), sym("sb"), 512]],
                    vec![sym("tmpp"), sym("i64"), vec![sym("+"), sym("sb"), 2048]],
                    vec![sym("winp"), sym("i64"), vec![sym("+"), sym("sb"), 2560]],
                    vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 1536]]],
                    vec![sym("cbytes"), sym("i64"), vec![sym("shl"), sym("nl"), 3]],
                    vec![sym("j"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("cbytes")],
                    vec![sym("store"), sym("i64"), sym("ap"), sym("j"), 0],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("blen"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("first"), sym("i64"), sym("blen")]],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("first"), sym("cbytes")],
                            vec![sym("set!"), sym("first"), vec![sym("-"), sym("first"), sym("cbytes")]]
                        ],
                        vec![sym("call-void"), "rt_w1d_modexp_unpack_be", sym("winp"), sym("bp"), sym("first"), sym("nl")],
                        vec![
                            sym("call-void"),
                            "rt_w1d_modexp_mont_mul",
                            sym("accp"),
                            sym("winp"),
                            sym("r2p"),
                            sym("sb"),
                            sym("nl"),
                            sym("hw")
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("pos"), sym("i64"), sym("first")]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("pos"), sym("blen")],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_modexp_mont_mul",
                                    sym("tmpp"),
                                    sym("accp"),
                                    sym("r2p"),
                                    sym("sb"),
                                    sym("nl"),
                                    sym("hw")
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_modexp_unpack_be",
                                    sym("winp"),
                                    vec![sym("+"), sym("bp"), sym("pos")],
                                    sym("cbytes"),
                                    sym("nl")
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_modexp_mont_mul",
                                    sym("accp"),
                                    sym("winp"),
                                    sym("r2p"),
                                    sym("sb"),
                                    sym("nl"),
                                    sym("hw")
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_modexp_add_mod",
                                    sym("accp"),
                                    sym("tmpp"),
                                    sym("accp"),
                                    sym("sb"),
                                    sym("winp"),
                                    sym("nl")
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), sym("cbytes")]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_modexp_step4",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("nib"), sym("i64")],
                vec![sym("nl"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("accp"), sym("i64"), vec![sym("+"), sym("sb"), 1536]],
                    vec![sym("winp"), sym("i64"), vec![sym("+"), sym("sb"), 2560]],
                    vec![sym("tblp"), sym("i64"), vec![sym("+"), sym("sb"), 4128]]
                ],
                vec![sym("call-void"), "rt_w1d_modexp_mont_sqr_n", sym("accp"), sym("sb"), sym("nl"), 4, sym("hw")],
                vec![
                    sym("call-void"),
                    "rt_w1d_modexp_ct_gather",
                    sym("winp"),
                    sym("tblp"),
                    sym("nib"),
                    sym("nl"),
                    sym("hw")
                ],
                vec![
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
}

/// Exponentiation driver and `bytes-modexp-ct` builtin entrypoint.
// local
fn xa_air_rt_w1d_modexp_entry_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_modexp_raw",
            vec![
                vec![sym("ob"), sym("i64")],
                vec![sym("oe"), sym("i64")],
                vec![sym("om"), sym("i64")],
                vec![sym("oo"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("blen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob")], 8]],
                    vec![sym("elen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oe")], 8]],
                    vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("om")], 8]],
                    vec![sym("nl"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("mlen"), 7], 3]],
                    vec![sym("stride"), sym("i64"), vec![sym("shl"), sym("nl"), 3]],
                    vec![sym("hw"), sym("i64"), vec![sym("call"), "rt_w1d_modexp_hw_flags"]],
                    vec![sym("scr"), sym("ptr"), vec![sym("alloca"), 12800]],
                    vec![sym("sb"), sym("i64"), vec![sym("ptr->i64"), sym("scr")]],
                    vec![sym("omp"), sym("i64"), vec![sym("+"), sym("sb"), 1024]],
                    vec![sym("accp"), sym("i64"), vec![sym("+"), sym("sb"), 1536]],
                    vec![sym("tmpp"), sym("i64"), vec![sym("+"), sym("sb"), 2048]],
                    vec![sym("winp"), sym("i64"), vec![sym("+"), sym("sb"), 2560]],
                    vec![sym("tblp"), sym("i64"), vec![sym("+"), sym("sb"), 4128]]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_modexp_unpack_be",
                    sym("sb"),
                    vec![sym("+"), sym("om"), 16],
                    sym("mlen"),
                    sym("nl")
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("w0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0]],
                        vec![sym("inv"), sym("i64"), 1]
                    ],
                    vec![
                        sym("set!"),
                        sym("inv"),
                        vec![sym("*"), sym("inv"), vec![sym("-"), 2, vec![sym("*"), sym("w0"), sym("inv")]]]
                    ],
                    vec![
                        sym("set!"),
                        sym("inv"),
                        vec![sym("*"), sym("inv"), vec![sym("-"), 2, vec![sym("*"), sym("w0"), sym("inv")]]]
                    ],
                    vec![
                        sym("set!"),
                        sym("inv"),
                        vec![sym("*"), sym("inv"), vec![sym("-"), 2, vec![sym("*"), sym("w0"), sym("inv")]]]
                    ],
                    vec![
                        sym("set!"),
                        sym("inv"),
                        vec![sym("*"), sym("inv"), vec![sym("-"), 2, vec![sym("*"), sym("w0"), sym("inv")]]]
                    ],
                    vec![
                        sym("set!"),
                        sym("inv"),
                        vec![sym("*"), sym("inv"), vec![sym("-"), 2, vec![sym("*"), sym("w0"), sym("inv")]]]
                    ],
                    vec![
                        sym("set!"),
                        sym("inv"),
                        vec![sym("*"), sym("inv"), vec![sym("-"), 2, vec![sym("*"), sym("w0"), sym("inv")]]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 3072]],
                        1040,
                        vec![sym("-"), 0, sym("inv")]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_modexp_setup_r2", sym("sb"), sym("nl"), sym("hw")],
                vec![
                    sym("call-void"),
                    "rt_w1d_modexp_reduce_base",
                    sym("sb"),
                    vec![sym("+"), sym("ob"), 16],
                    sym("blen"),
                    sym("nl"),
                    sym("hw")
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), sym("tblp")],
                    vec![sym("i64->ptr"), sym("omp")],
                    sym("stride")
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tblp"), sym("stride")]],
                    vec![sym("i64->ptr"), sym("accp")],
                    sym("stride")
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("k"), sym("i64"), 2]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), 16],
                        vec![
                            sym("call-void"),
                            "rt_w1d_modexp_mont_mul",
                            vec![sym("+"), sym("tblp"), vec![sym("*"), sym("k"), sym("stride")]],
                            vec![sym("+"), sym("tblp"), vec![sym("*"), vec![sym("-"), sym("k"), 1], sym("stride")]],
                            vec![sym("+"), sym("tblp"), sym("stride")],
                            sym("sb"),
                            sym("nl"),
                            sym("hw")
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("elen"), 0],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("accp")],
                        vec![sym("i64->ptr"), sym("omp")],
                        sym("stride")
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("es"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("oe"), 16]]],
                            vec![
                                sym("b0"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("es"), 0]]
                            ],
                            vec![sym("i"), sym("i64"), 1]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_modexp_ct_gather",
                            sym("accp"),
                            sym("tblp"),
                            vec![sym("shr"), sym("b0"), 4],
                            sym("nl"),
                            sym("hw")
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_modexp_step4",
                            sym("sb"),
                            vec![sym("and"), sym("b0"), 15],
                            sym("nl"),
                            sym("hw")
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("elen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("eb"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("es"), sym("i")]]
                                    ]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_modexp_step4",
                                    sym("sb"),
                                    vec![sym("shr"), sym("eb"), 4],
                                    sym("nl"),
                                    sym("hw")
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_modexp_step4",
                                    sym("sb"),
                                    vec![sym("and"), sym("eb"), 15],
                                    sym("nl"),
                                    sym("hw")
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("j"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), sym("stride")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("winp")], sym("j"), 0],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("winp")], 0, 1],
                vec![
                    sym("call-void"),
                    "rt_w1d_modexp_mont_mul",
                    sym("tmpp"),
                    sym("accp"),
                    sym("winp"),
                    sym("sb"),
                    sym("nl"),
                    sym("hw")
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_modexp_pack_be",
                    vec![sym("+"), sym("oo"), 16],
                    sym("tmpp"),
                    sym("mlen")
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_aead_zero_buf",
                    sym("scr"),
                    vec![sym("+"), 4128, vec![sym("shl"), sym("stride"), 4]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_modexp_scrub_stack",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noinline")],
            vec![
                sym("let"),
                vec![vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 14336]]],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 14336]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_modexp_ct",
            vec![vec![sym("base"), sym("val")], vec![sym("exp"), sym("val")], vec![sym("mod"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("base")]],
                    vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("exp")]],
                    vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("mod")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wb"), 7], 2],
                        vec![sym("!="), vec![sym("and"), sym("we"), 7], 2],
                        vec![sym("!="), vec![sym("and"), sym("wm"), 7], 2]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("blen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 2]], 8]
                        ],
                        vec![
                            sym("elen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("we"), 2]], 8]
                        ],
                        vec![
                            sym("mlen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wm"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), vec![sym("-"), sym("mlen"), 1], 511],
                            vec![sym("u>"), sym("blen"), 512],
                            vec![sym("u>"), sym("elen"), 512]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_modexp_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("mp0"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), sym("wm"), 2], 16]]
                            ],
                            vec![
                                sym("last"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), sym("mp0"), vec![sym("-"), sym("mlen"), 1]]
                                ]
                            ],
                            vec![sym("hi_or"), sym("i64"), 0],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), vec![sym("-"), sym("mlen"), 1]],
                            vec![
                                sym("set!"),
                                sym("hi_or"),
                                vec![
                                    sym("or"),
                                    sym("hi_or"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("mp0"), sym("i")]]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("bad"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        vec![sym("xor"), vec![sym("and"), sym("last"), 1], 1],
                                        vec![
                                            sym("and"),
                                            vec![sym("select"), vec![sym("=="), sym("hi_or"), 0], 1, 0],
                                            vec![sym("select"), vec![sym("<"), sym("last"), 3], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("bad"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_modexp_bad"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("nl"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("mlen"), 7], 3]],
                                vec![sym("nl2"), sym("i64"), vec![sym("*"), sym("nl"), sym("nl")]]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                vec![
                                    sym("+"),
                                    vec![sym("+"), 1, vec![sym("shl"), sym("nl2"), 2]],
                                    vec![
                                        sym("shr"),
                                        vec![sym("*"), sym("nl2"), vec![sym("+"), vec![sym("shl"), sym("elen"), 3], 48]],
                                        2
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("mlen")]],
                            vec![sym("ob"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("base")], 2]],
                            vec![sym("oe"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("exp")], 2]],
                            vec![sym("om"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("mod")], 2]],
                            vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                        ],
                        vec![sym("call-void"), "rt_w1d_modexp_raw", sym("ob"), sym("oe"), sym("om"), sym("oo")],
                        vec![sym("call-void"), "rt_w1d_modexp_scrub_stack"],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Portable 6x64-bit P-384 field arithmetic (part 1): prime words, csub, add, and sub.
// local
fn xa_air_rt_w1d_p384_sw_lo() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_pw",
            vec![vec![sym("i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("select"),
                    vec![sym("=="), sym("i"), 0],
                    4294967295,
                    vec![
                        sym("select"),
                        vec![sym("=="), sym("i"), 1],
                        -4294967296,
                        vec![sym("select"), vec![sym("=="), sym("i"), 2], -2, -1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_csub",
            vec![vec![sym("dp"), sym("i64")], vec![sym("sp"), sym("i64")], vec![sym("top"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("s"), sym("ptr"), vec![sym("i64->ptr"), sym("sp")]],
                    vec![sym("u"), sym("ptr"), vec![sym("alloca"), 48]],
                    vec![sym("w"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 6],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("o"), sym("i64"), vec![sym("shl"), sym("i"), 3]],
                            vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("s"), sym("o")]],
                            vec![sym("pj"), sym("i64"), vec![sym("call"), "rt_w1d_ecc_p384_pw", sym("i")]],
                            vec![sym("y"), sym("i64"), vec![sym("-"), sym("x"), sym("pj")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("u"), sym("o"), vec![sym("-"), sym("y"), sym("w")]],
                        vec![
                            sym("set!"),
                            sym("w"),
                            vec![
                                sym("+"),
                                vec![sym("select"), vec![sym("u<"), sym("x"), sym("pj")], 1, 0],
                                vec![sym("select"), vec![sym("u<"), sym("y"), sym("w")], 1, 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("keep"),
                            sym("i64"),
                            vec![sym("-"), 0, vec![sym("select"), vec![sym("u<"), sym("top"), sym("w")], 1, 0]]
                        ],
                        vec![sym("j"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), 48],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("s"), sym("j")]],
                                vec![sym("y"), sym("i64"), vec![sym("load"), sym("i64"), sym("u"), sym("j")]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                sym("j"),
                                vec![sym("xor"), sym("y"), vec![sym("and"), sym("keep"), vec![sym("xor"), sym("x"), sym("y")]]]
                            ],
                            vec![sym("store"), sym("i64"), sym("u"), sym("j"), 0]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_add_sw",
            vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![sym("u"), sym("ptr"), vec![sym("alloca"), 48]],
                    vec![sym("c"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 48],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), sym("i")]],
                            vec![
                                sym("s"),
                                sym("i64"),
                                vec![sym("+"), sym("x"), vec![sym("load"), sym("i64"), sym("b"), sym("i")]]
                            ],
                            vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s"), sym("c")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("u"), sym("i"), sym("s2")],
                        vec![
                            sym("set!"),
                            sym("c"),
                            vec![
                                sym("+"),
                                vec![sym("select"), vec![sym("u<"), sym("s"), sym("x")], 1, 0],
                                vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s")], 1, 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![sym("call-void"), "rt_w1d_ecc_p384_csub", sym("dp"), vec![sym("ptr->i64"), sym("u")], sym("c")],
                vec![sym("memset"), sym("u"), 0, 48]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_sub_sw",
            vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![sym("u"), sym("ptr"), vec![sym("alloca"), 48]],
                    vec![sym("w"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 48],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), sym("i")]],
                            vec![sym("y"), sym("i64"), vec![sym("load"), sym("i64"), sym("b"), sym("i")]],
                            vec![sym("z"), sym("i64"), vec![sym("-"), sym("x"), sym("y")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("u"), sym("i"), vec![sym("-"), sym("z"), sym("w")]],
                        vec![
                            sym("set!"),
                            sym("w"),
                            vec![
                                sym("+"),
                                vec![sym("select"), vec![sym("u<"), sym("x"), sym("y")], 1, 0],
                                vec![sym("select"), vec![sym("u<"), sym("z"), sym("w")], 1, 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("m"), sym("i64"), vec![sym("-"), 0, sym("w")]],
                        vec![sym("c"), sym("i64"), 0],
                        vec![sym("j"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), 6],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("o"), sym("i64"), vec![sym("shl"), sym("j"), 3]],
                                vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("u"), sym("o")]],
                                vec![
                                    sym("s"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        sym("x"),
                                        vec![sym("and"), sym("m"), vec![sym("call"), "rt_w1d_ecc_p384_pw", sym("j")]]
                                    ]
                                ],
                                vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s"), sym("c")]]
                            ],
                            vec![sym("store"), sym("i64"), sym("d"), sym("o"), sym("s2")],
                            vec![sym("store"), sym("i64"), sym("u"), sym("o"), 0],
                            vec![
                                sym("set!"),
                                sym("c"),
                                vec![
                                    sym("+"),
                                    vec![sym("select"), vec![sym("u<"), sym("s"), sym("x")], 1, 0],
                                    vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s")], 1, 0]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                    ]
                ]
            ]
        ]
    ]
}

/// Portable 6x64-bit P-384 CIOS Montgomery multiply/square (multiply-free sparse reduction) and HW/SW dispatch.
// local
fn xa_air_rt_w1d_p384_sw_hi() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_mul_sw",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![true, sym("ptr"), vec![sym("i64->ptr"), sym("tp")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![sym("memset"), true, 0, 64],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 48],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("bi"), sym("i64"), vec![sym("load"), sym("i64"), sym("b"), sym("i")]],
                            vec![sym("c"), sym("i64"), 0],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), 48],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("aj"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), sym("j")]],
                                    vec![sym("lo"), sym("i64"), vec![sym("*"), sym("aj"), sym("bi")]],
                                    vec![sym("hi"), sym("i64"), vec![sym("umulh"), sym("aj"), sym("bi")]],
                                    vec![sym("tj"), sym("i64"), vec![sym("load"), sym("i64"), true, sym("j")]],
                                    vec![sym("s1"), sym("i64"), vec![sym("+"), sym("tj"), sym("lo")]],
                                    vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s1"), sym("c")]]
                                ],
                                vec![sym("store"), sym("i64"), true, sym("j"), sym("s2")],
                                vec![
                                    sym("set!"),
                                    sym("c"),
                                    vec![
                                        sym("+"),
                                        sym("hi"),
                                        vec![
                                            sym("+"),
                                            vec![sym("select"), vec![sym("u<"), sym("s1"), sym("tj")], 1, 0],
                                            vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s1")], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("t6"), sym("i64"), vec![sym("load"), sym("i64"), true, 48]],
                                vec![sym("s6"), sym("i64"), vec![sym("+"), sym("t6"), sym("c")]]
                            ],
                            vec![sym("store"), sym("i64"), true, 48, sym("s6")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                true,
                                56,
                                vec![sym("select"), vec![sym("u<"), sym("s6"), sym("t6")], 1, 0]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("t0"), sym("i64"), vec![sym("load"), sym("i64"), true, 0]],
                            vec![sym("lv"), sym("i64"), vec![sym("shl"), sym("t0"), 32]],
                            vec![sym("m"), sym("i64"), vec![sym("+"), sym("t0"), sym("lv")]],
                            vec![sym("cf"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("m"), sym("t0")], 1, 0]],
                            vec![sym("hv"), sym("i64"), vec![sym("shr"), sym("m"), 32]],
                            vec![sym("c0"), sym("i64"), vec![sym("+"), sym("hv"), sym("cf")]],
                            vec![sym("v1"), sym("i64"), vec![sym("load"), sym("i64"), true, 8]],
                            vec![sym("r1"), sym("i64"), vec![sym("+"), sym("v1"), sym("c0")]],
                            vec![sym("c"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("r1"), sym("v1")], 1, 0]],
                            vec![sym("k"), sym("i64"), 16]
                        ],
                        vec![sym("store"), sym("i64"), true, 8, sym("r1")],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), 48],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("vk"), sym("i64"), vec![sym("load"), sym("i64"), true, sym("k")]],
                                    vec![sym("rk"), sym("i64"), vec![sym("+"), sym("vk"), sym("c")]]
                                ],
                                vec![sym("store"), sym("i64"), true, sym("k"), sym("rk")],
                                vec![sym("set!"), sym("c"), vec![sym("select"), vec![sym("u<"), sym("rk"), sym("vk")], 1, 0]]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("v6"), sym("i64"), vec![sym("load"), sym("i64"), true, 48]],
                                vec![sym("r6a"), sym("i64"), vec![sym("+"), sym("v6"), sym("m")]],
                                vec![sym("c6a"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("r6a"), sym("v6")], 1, 0]],
                                vec![sym("r6b"), sym("i64"), vec![sym("+"), sym("r6a"), sym("c")]],
                                vec![sym("c6b"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("r6b"), sym("r6a")], 1, 0]]
                            ],
                            vec![sym("store"), sym("i64"), true, 48, sym("r6b")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                true,
                                56,
                                vec![sym("+"), vec![sym("load"), sym("i64"), true, 56], vec![sym("+"), sym("c6a"), sym("c6b")]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("mh"), sym("i64"), vec![sym("+"), sym("m"), sym("hv")]],
                                vec![sym("mh_hi"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("mh"), sym("m")], 1, 0]],
                                vec![sym("u1"), sym("i64"), vec![sym("load"), sym("i64"), true, 8]],
                                vec![sym("bor"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("u1"), sym("lv")], 1, 0]],
                                vec![sym("u2"), sym("i64"), vec![sym("load"), sym("i64"), true, 16]],
                                vec![sym("d2a"), sym("i64"), vec![sym("-"), sym("u2"), sym("mh")]],
                                vec![sym("b2a"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("u2"), sym("mh")], 1, 0]],
                                vec![sym("d2b"), sym("i64"), vec![sym("-"), sym("d2a"), sym("bor")]],
                                vec![sym("b2b"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("d2a"), sym("bor")], 1, 0]],
                                vec![sym("q"), sym("i64"), 24]
                            ],
                            vec![sym("store"), sym("i64"), true, 0, vec![sym("-"), sym("u1"), sym("lv")]],
                            vec![sym("store"), sym("i64"), true, 8, sym("d2b")],
                            vec![sym("set!"), sym("bor"), vec![sym("+"), sym("mh_hi"), vec![sym("+"), sym("b2a"), sym("b2b")]]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("q"), 56],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("uq"), sym("i64"), vec![sym("load"), sym("i64"), true, sym("q")]]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        true,
                                        vec![sym("-"), sym("q"), 8],
                                        vec![sym("-"), sym("uq"), sym("bor")]
                                    ],
                                    vec![sym("set!"), sym("bor"), vec![sym("select"), vec![sym("u<"), sym("uq"), sym("bor")], 1, 0]]
                                ],
                                vec![sym("set!"), sym("q"), vec![sym("+"), sym("q"), 8]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                true,
                                48,
                                vec![sym("-"), vec![sym("load"), sym("i64"), true, 56], sym("bor")]
                            ],
                            vec![sym("store"), sym("i64"), true, 56, 0]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_ecc_p384_csub",
                    sym("dp"),
                    sym("tp"),
                    vec![sym("load"), sym("i64"), true, 48]
                ],
                vec![sym("memset"), true, 0, 64]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_sqr_sw",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("src"), sym("i64"), sym("ap")], vec![sym("k"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("k"), sym("n")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_mul_sw", sym("dp"), sym("src"), sym("src"), sym("tp")],
                    vec![sym("set!"), sym("src"), sym("dp")],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_mul",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("hw"), sym("i64")],
                vec![sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), sym("hw"), 0],
                vec![sym("call-void"), "rt_p384_mont_mul_hw", sym("dp"), sym("ap"), sym("bp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_mul_sw", sym("dp"), sym("ap"), sym("bp"), sym("tp")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_sqr",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("hw"), sym("i64")],
                vec![sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), sym("hw"), 0],
                vec![sym("call-void"), "rt_p384_mont_sq_hw", sym("dp"), sym("ap"), sym("n")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sqr_sw", sym("dp"), sym("ap"), sym("n"), sym("tp")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_add",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), sym("hw"), 0],
                vec![sym("call-void"), "rt_p384_add_hw", sym("dp"), sym("ap"), sym("bp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_add_sw", sym("dp"), sym("ap"), sym("bp")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_sub",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), sym("hw"), 0],
                vec![sym("call-void"), "rt_p384_sub_hw", sym("dp"), sym("ap"), sym("bp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sub_sw", sym("dp"), sym("ap"), sym("bp")]
            ]
        ]
    ]
}

/// P-384 8x48 <-> 6x64 lane codec, branch-free zero mask, and signed 5-bit Booth window extractor.
// local
fn xa_air_rt_w1d_p384_codec() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_pack",
            vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("m"), sym("i64"), 281474976710655],
                    vec![sym("l0"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("a"), 0], sym("m")]],
                    vec![sym("l1"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("a"), 8], sym("m")]],
                    vec![sym("l2"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("a"), 16], sym("m")]],
                    vec![sym("l3"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("a"), 24], sym("m")]],
                    vec![sym("l4"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("a"), 32], sym("m")]],
                    vec![sym("l5"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("a"), 40], sym("m")]],
                    vec![sym("l6"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("a"), 48], sym("m")]],
                    vec![sym("l7"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("a"), 56], sym("m")]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    0,
                    vec![sym("or"), sym("l0"), vec![sym("shl"), sym("l1"), 48]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    8,
                    vec![sym("or"), vec![sym("shr"), sym("l1"), 16], vec![sym("shl"), sym("l2"), 32]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    16,
                    vec![sym("or"), vec![sym("shr"), sym("l2"), 32], vec![sym("shl"), sym("l3"), 16]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    24,
                    vec![sym("or"), sym("l4"), vec![sym("shl"), sym("l5"), 48]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    32,
                    vec![sym("or"), vec![sym("shr"), sym("l5"), 16], vec![sym("shl"), sym("l6"), 32]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    40,
                    vec![sym("or"), vec![sym("shr"), sym("l6"), 32], vec![sym("shl"), sym("l7"), 16]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_unpack",
            vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("m"), sym("i64"), 281474976710655],
                    vec![sym("w0"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), 0]],
                    vec![sym("w1"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), 8]],
                    vec![sym("w2"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), 16]],
                    vec![sym("w3"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), 24]],
                    vec![sym("w4"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), 32]],
                    vec![sym("w5"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), 40]]
                ],
                vec![sym("store"), sym("i64"), sym("d"), 0, vec![sym("and"), sym("w0"), sym("m")]],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    8,
                    vec![
                        sym("and"),
                        vec![sym("or"), vec![sym("shr"), sym("w0"), 48], vec![sym("shl"), sym("w1"), 16]],
                        sym("m")
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    16,
                    vec![
                        sym("and"),
                        vec![sym("or"), vec![sym("shr"), sym("w1"), 32], vec![sym("shl"), sym("w2"), 32]],
                        sym("m")
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("d"), 24, vec![sym("shr"), sym("w2"), 16]],
                vec![sym("store"), sym("i64"), sym("d"), 32, vec![sym("and"), sym("w3"), sym("m")]],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    40,
                    vec![
                        sym("and"),
                        vec![sym("or"), vec![sym("shr"), sym("w3"), 48], vec![sym("shl"), sym("w4"), 16]],
                        sym("m")
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    48,
                    vec![
                        sym("and"),
                        vec![sym("or"), vec![sym("shr"), sym("w4"), 32], vec![sym("shl"), sym("w5"), 32]],
                        sym("m")
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("d"), 56, vec![sym("shr"), sym("w5"), 16]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_zero_mask",
            vec![vec![sym("ap"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![
                        sym("v"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            vec![
                                sym("or"),
                                vec![sym("load"), sym("i64"), sym("a"), 0],
                                vec![sym("load"), sym("i64"), sym("a"), 8]
                            ],
                            vec![
                                sym("or"),
                                vec![
                                    sym("or"),
                                    vec![sym("load"), sym("i64"), sym("a"), 16],
                                    vec![sym("load"), sym("i64"), sym("a"), 24]
                                ],
                                vec![
                                    sym("or"),
                                    vec![sym("load"), sym("i64"), sym("a"), 32],
                                    vec![sym("load"), sym("i64"), sym("a"), 40]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![sym("-"), vec![sym("shr"), vec![sym("or"), sym("v"), vec![sym("-"), 0, sym("v")]], 63], 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_booth",
            vec![vec![sym("kp"), sym("i64")], vec![sym("win"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("k"), sym("ptr"), vec![sym("i64->ptr"), sym("kp")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("win"), 0],
                    vec![
                        sym("ret"),
                        vec![sym("and"), vec![sym("shl"), vec![sym("load"), sym("i64"), sym("k"), 0], 1], 63]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("win"), 76],
                    vec![
                        sym("ret"),
                        vec![sym("and"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("k"), 40], 59], 31]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("pos"), sym("i64"), vec![sym("-"), vec![sym("*"), 5, sym("win")], 1]],
                        vec![sym("wi"), sym("i64"), vec![sym("shr"), sym("pos"), 6]],
                        vec![sym("sh"), sym("i64"), vec![sym("and"), sym("pos"), 63]],
                        vec![
                            sym("lo"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("load"), sym("i64"), sym("k"), vec![sym("shl"), sym("wi"), 3]], sym("sh")]
                        ],
                        vec![
                            sym("hi"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">"), sym("sh"), 58], vec![sym("<"), sym("wi"), 5]],
                                vec![
                                    sym("shl"),
                                    vec![sym("load"), sym("i64"), sym("k"), vec![sym("shl"), vec![sym("+"), sym("wi"), 1], 3]],
                                    vec![sym("-"), 64, sym("sh")]
                                ],
                                0
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("and"), vec![sym("or"), sym("lo"), sym("hi")], 63]]
                ]
            ]
        ]
    ]
}

/// P-384 Jacobian a = -3 point doubling (3M + 5S, complete on O) and Jacobian addition (11M + 5S).
// local
fn xa_air_rt_w1d_p384_pt_ops() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_dbl",
            vec![
                vec![sym("pp"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("hw"), sym("i64")],
                vec![sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("alloca"), 336]],
                    vec![sym("t0"), sym("i64"), vec![sym("ptr->i64"), sym("st")]],
                    vec![sym("t1"), sym("i64"), vec![sym("+"), sym("t0"), 48]],
                    vec![sym("t2"), sym("i64"), vec![sym("+"), sym("t0"), 96]],
                    vec![sym("t3"), sym("i64"), vec![sym("+"), sym("t0"), 144]],
                    vec![sym("t4"), sym("i64"), vec![sym("+"), sym("t0"), 192]],
                    vec![sym("t5"), sym("i64"), vec![sym("+"), sym("t0"), 240]],
                    vec![sym("t6"), sym("i64"), vec![sym("+"), sym("t0"), 288]],
                    vec![sym("px"), sym("i64"), sym("pp")],
                    vec![sym("py"), sym("i64"), vec![sym("+"), sym("pp"), 48]],
                    vec![sym("pz"), sym("i64"), vec![sym("+"), sym("pp"), 96]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("cnt")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t0"), sym("pz"), 1, sym("hw"), sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t1"), sym("py"), 1, sym("hw"), sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_mul", sym("t2"), sym("px"), sym("t1"), sym("hw"), sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("t4"), sym("px"), sym("t0"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("t5"), sym("px"), sym("t0"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_mul", sym("t3"), sym("t4"), sym("t5"), sym("hw"), sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("t3"), sym("t3"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("t3"), sym("t4"), sym("t3"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("py"), sym("pz"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t4"), sym("t4"), 1, sym("hw"), sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("t4"), sym("t4"), sym("t1"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("pz"), sym("t4"), sym("t0"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("t2"), sym("t2"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("t4"), sym("t4"), sym("t4"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("t5"), sym("t4"), sym("t4"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t6"), sym("t3"), 1, sym("hw"), sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("px"), sym("t6"), sym("t5"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("t4"), sym("t4"), sym("px"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_mul", sym("t4"), sym("t3"), sym("t4"), sym("hw"), sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("t6"), sym("t1"), 1, sym("hw"), sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("t6"), sym("t6"), sym("t6"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("t6"), sym("t6"), sym("t6"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("t6"), sym("t6"), sym("t6"), sym("hw")],
                    vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("py"), sym("t4"), sym("t6"), sym("hw")],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 336]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_jadd",
            vec![
                vec![sym("pp"), sym("i64")],
                vec![sym("qp"), sym("i64")],
                vec![sym("neg"), sym("i64")],
                vec![sym("hw"), sym("i64")],
                vec![sym("tp"), sym("i64")],
                vec![sym("dbl_fb"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("alloca"), 912]],
                    vec![sym("z1z1"), sym("i64"), vec![sym("ptr->i64"), sym("st")]],
                    vec![sym("z2z2"), sym("i64"), vec![sym("+"), sym("z1z1"), 48]],
                    vec![sym("u1"), sym("i64"), vec![sym("+"), sym("z1z1"), 96]],
                    vec![sym("u2"), sym("i64"), vec![sym("+"), sym("z1z1"), 144]],
                    vec![sym("s1"), sym("i64"), vec![sym("+"), sym("z1z1"), 192]],
                    vec![sym("s2"), sym("i64"), vec![sym("+"), sym("z1z1"), 240]],
                    vec![sym("hh"), sym("i64"), vec![sym("+"), sym("z1z1"), 288]],
                    vec![sym("ii"), sym("i64"), vec![sym("+"), sym("z1z1"), 336]],
                    vec![sym("jj"), sym("i64"), vec![sym("+"), sym("z1z1"), 384]],
                    vec![sym("rr"), sym("i64"), vec![sym("+"), sym("z1z1"), 432]],
                    vec![sym("vv"), sym("i64"), vec![sym("+"), sym("z1z1"), 480]],
                    vec![sym("qy"), sym("i64"), vec![sym("+"), sym("z1z1"), 528]],
                    vec![sym("rx"), sym("i64"), vec![sym("+"), sym("z1z1"), 576]],
                    vec![sym("ry"), sym("i64"), vec![sym("+"), sym("z1z1"), 624]],
                    vec![sym("rz"), sym("i64"), vec![sym("+"), sym("z1z1"), 672]],
                    vec![sym("z0"), sym("i64"), vec![sym("+"), sym("z1z1"), 720]],
                    vec![sym("dt"), sym("i64"), vec![sym("+"), sym("z1z1"), 768]],
                    vec![sym("px"), sym("i64"), sym("pp")],
                    vec![sym("py"), sym("i64"), vec![sym("+"), sym("pp"), 48]],
                    vec![sym("pz"), sym("i64"), vec![sym("+"), sym("pp"), 96]],
                    vec![sym("qx"), sym("i64"), sym("qp")],
                    vec![sym("qy0"), sym("i64"), vec![sym("+"), sym("qp"), 48]],
                    vec![sym("qz"), sym("i64"), vec![sym("+"), sym("qp"), 96]],
                    vec![sym("nm"), sym("i64"), vec![sym("-"), 0, vec![sym("and"), sym("neg"), 1]]],
                    vec![sym("z1z"), sym("i64"), vec![sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("pz")]],
                    vec![sym("z2z"), sym("i64"), vec![sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("qz")]]
                ],
                vec![sym("memset"), vec![sym("i64->ptr"), sym("z0")], 0, 48],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("u1"), sym("z0"), sym("qy0"), sym("hw")],
                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("qy")], vec![sym("i64->ptr"), sym("qy0")], 48],
                vec![sym("call-void"), "rt_w1d_ecc_cmov", sym("qy"), sym("u1"), 6, sym("nm")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("z1z1"), sym("pz"), 1, sym("hw"), sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("z2z2"), sym("qz"), 1, sym("hw"), sym("tp")],
                vec![
                    sym("call-void"),
                    "rt_w1d_ecc_p384_mul",
                    sym("u1"),
                    sym("px"),
                    sym("z2z2"),
                    sym("hw"),
                    sym("tp")
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_ecc_p384_mul",
                    sym("u2"),
                    sym("qx"),
                    sym("z1z1"),
                    sym("hw"),
                    sym("tp")
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_ecc_p384_mul",
                    sym("s1"),
                    sym("qz"),
                    sym("z2z2"),
                    sym("hw"),
                    sym("tp")
                ],
                vec![sym("call-void"), "rt_w1d_ecc_p384_mul", sym("s1"), sym("py"), sym("s1"), sym("hw"), sym("tp")],
                vec![
                    sym("call-void"),
                    "rt_w1d_ecc_p384_mul",
                    sym("s2"),
                    sym("pz"),
                    sym("z1z1"),
                    sym("hw"),
                    sym("tp")
                ],
                vec![sym("call-void"), "rt_w1d_ecc_p384_mul", sym("s2"), sym("qy"), sym("s2"), sym("hw"), sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("hh"), sym("u2"), sym("u1"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rr"), sym("s2"), sym("s1"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("rr"), sym("rr"), sym("rr"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("ii"), sym("hh"), sym("hh"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("ii"), sym("ii"), 1, sym("hw"), sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_mul", sym("jj"), sym("hh"), sym("ii"), sym("hw"), sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_mul", sym("vv"), sym("u1"), sym("ii"), sym("hw"), sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("rx"), sym("rr"), 1, sym("hw"), sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rx"), sym("rx"), sym("jj"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rx"), sym("rx"), sym("vv"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rx"), sym("rx"), sym("vv"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("ry"), sym("vv"), sym("rx"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_mul", sym("ry"), sym("rr"), sym("ry"), sym("hw"), sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_mul", sym("u1"), sym("s1"), sym("jj"), sym("hw"), sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("u1"), sym("u1"), sym("u1"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("ry"), sym("ry"), sym("u1"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("rz"), sym("pz"), sym("qz"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("rz"), sym("rz"), 1, sym("hw"), sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rz"), sym("rz"), sym("z1z1"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("rz"), sym("rz"), sym("z2z2"), sym("hw")],
                vec![sym("call-void"), "rt_w1d_ecc_p384_mul", sym("rz"), sym("rz"), sym("hh"), sym("hw"), sym("tp")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("dbl_fb"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("hz"), sym("i64"), vec![sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("hh")]],
                            vec![sym("rzm"), sym("i64"), vec![sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("rr")]],
                            vec![
                                sym("dm"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("and"), sym("hz"), sym("rzm")],
                                    vec![sym("and"), vec![sym("xor"), sym("z1z"), -1], vec![sym("xor"), sym("z2z"), -1]]
                                ]
                            ]
                        ],
                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dt")], vec![sym("i64->ptr"), sym("pp")], 144],
                        vec![sym("call-void"), "rt_w1d_ecc_p384_dbl", sym("dt"), 1, sym("hw"), sym("tp")],
                        vec![sym("call-void"), "rt_w1d_ecc_cmov", sym("rx"), sym("dt"), 18, sym("dm")]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_ecc_cmov", sym("rx"), sym("qx"), 6, sym("z1z")],
                vec![sym("call-void"), "rt_w1d_ecc_cmov", sym("ry"), sym("qy"), 6, sym("z1z")],
                vec![sym("call-void"), "rt_w1d_ecc_cmov", sym("rz"), sym("qz"), 6, sym("z1z")],
                vec![sym("call-void"), "rt_w1d_ecc_cmov", sym("rx"), sym("pp"), 18, sym("z2z")],
                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("pp")], vec![sym("i64->ptr"), sym("rx")], 144],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 912]
            ]
        ]
    ]
}

/// P-384 constant-time signed 5-bit Booth scalar multiplication, VM ops 17..25 dispatcher, fuel surcharge, and stack scrub.
// local
fn xa_air_rt_w1d_p384_mulp_ops() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_mulp",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("kp"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("alloca"), 2656]],
                    vec![sym("tbl"), sym("i64"), vec![sym("ptr->i64"), sym("st")]],
                    vec![sym("qpt"), sym("i64"), vec![sym("+"), sym("tbl"), 2304]],
                    vec![sym("acc"), sym("i64"), vec![sym("+"), sym("tbl"), 2448]],
                    vec![sym("tp"), sym("i64"), vec![sym("+"), sym("tbl"), 2592]],
                    vec![sym("m"), sym("i64"), 1],
                    vec![sym("win"), sym("i64"), 76]
                ],
                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("tbl")], vec![sym("i64->ptr"), sym("bp")], 96],
                vec![
                    sym("let"),
                    vec![vec![sym("z1p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("tbl"), 96]]]],
                    vec![sym("store"), sym("i64"), sym("z1p"), 0, -4294967295],
                    vec![sym("store"), sym("i64"), sym("z1p"), 8, 4294967295],
                    vec![sym("store"), sym("i64"), sym("z1p"), 16, 1],
                    vec![sym("store"), sym("i64"), sym("z1p"), 24, 0],
                    vec![sym("store"), sym("i64"), sym("z1p"), 32, 0],
                    vec![sym("store"), sym("i64"), sym("z1p"), 40, 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("m"), 16],
                    vec![
                        sym("let"),
                        vec![vec![sym("dst"), sym("i64"), vec![sym("+"), sym("tbl"), vec![sym("*"), sym("m"), 144]]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("m"), 1], 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("dst")],
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), sym("tbl"), vec![sym("*"), vec![sym("shr"), sym("m"), 1], 144]]
                                    ],
                                    144
                                ],
                                vec![sym("call-void"), "rt_w1d_ecc_p384_dbl", sym("dst"), 1, sym("hw"), sym("tp")]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("dst")],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tbl"), vec![sym("*"), vec![sym("-"), sym("m"), 1], 144]]],
                                    144
                                ],
                                vec![sym("call-void"), "rt_w1d_ecc_p384_jadd", sym("dst"), sym("tbl"), 0, sym("hw"), sym("tp"), 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("m"), vec![sym("+"), sym("m"), 1]]
                ],
                vec![sym("memset"), vec![sym("i64->ptr"), sym("acc")], 0, 144],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("win"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("w6"), sym("i64"), vec![sym("call"), "rt_w1d_ecc_p384_booth", sym("kp"), sym("win")]],
                            vec![sym("sign"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w6"), 5], 1]],
                            vec![sym("sm"), sym("i64"), vec![sym("-"), 0, sym("sign")]],
                            vec![sym("wabs"), sym("i64"), vec![sym("xor"), sym("w6"), vec![sym("and"), sym("sm"), 63]]],
                            vec![sym("mag"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("wabs"), 1], 1]],
                            vec![sym("idx"), sym("i64"), vec![sym("-"), sym("mag"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("win"), 76],
                            vec![sym("call-void"), "rt_w1d_ecc_p384_dbl", sym("acc"), 5, sym("hw"), sym("tp")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("hw"), 0],
                            vec![sym("call-void"), "rt_p384_lookup_hw", sym("qpt"), sym("tbl"), sym("idx"), 16],
                            vec![sym("call-void"), "rt_w1d_ecc_lookup", sym("qpt"), sym("tbl"), 18, 16, sym("idx")]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_ecc_p384_jadd",
                            sym("acc"),
                            sym("qpt"),
                            sym("sign"),
                            sym("hw"),
                            sym("tp"),
                            vec![sym("select"), vec![sym("=="), sym("win"), 0], 1, 0]
                        ]
                    ],
                    vec![sym("set!"), sym("win"), vec![sym("-"), sym("win"), 1]]
                ],
                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dp")], vec![sym("i64->ptr"), sym("acc")], 144],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 2656]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_op",
            vec![
                vec![sym("w"), sym("i64")],
                vec![sym("sb"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("hw"), sym("i64")],
                vec![sym("tp"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("op"), sym("i64"), vec![sym("and"), sym("w"), 31]],
                    vec![sym("f"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 5], 1]],
                    vec![sym("d"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 6], 8191]],
                    vec![sym("a"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 19], 65535]],
                    vec![sym("b"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 35], 8191]],
                    vec![sym("dp"), sym("i64"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]]],
                    vec![sym("ap"), sym("i64"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("a"), 3]]],
                    vec![sym("bp"), sym("i64"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("b"), 3]]]
                ],
                vec![sym("if"), vec![sym("!="), sym("f"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 17],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u<="), vec![sym("+"), sym("d"), 6], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("a"), 6], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("b"), 6], sym("n")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_ecc_p384_mul", sym("dp"), sym("ap"), sym("bp"), sym("hw"), sym("tp")],
                            vec![sym("ret"), 1]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 18],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u<="), vec![sym("+"), sym("d"), 6], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("a"), 6], sym("n")],
                            vec![sym("!="), sym("b"), 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_ecc_p384_sqr", sym("dp"), sym("ap"), sym("b"), sym("hw"), sym("tp")],
                            vec![sym("ret"), 1]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 19],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u<="), vec![sym("+"), sym("d"), 6], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("a"), 6], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("b"), 6], sym("n")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_ecc_p384_add", sym("dp"), sym("ap"), sym("bp"), sym("hw")],
                            vec![sym("ret"), 1]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 20],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u<="), vec![sym("+"), sym("d"), 6], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("a"), 6], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("b"), 6], sym("n")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_ecc_p384_sub", sym("dp"), sym("ap"), sym("bp"), sym("hw")],
                            vec![sym("ret"), 1]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 21],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u<="), vec![sym("+"), sym("d"), 6], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("a"), 8], sym("n")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_ecc_p384_pack", sym("dp"), sym("ap")],
                            vec![sym("ret"), 1]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 22],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u<="), vec![sym("+"), sym("d"), 8], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("a"), 6], sym("n")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_ecc_p384_unpack", sym("dp"), sym("ap")],
                            vec![sym("ret"), 1]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 23],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("c0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 48], 255]],
                            vec![
                                sym("cn"),
                                sym("i64"),
                                vec![
                                    sym("*"),
                                    6,
                                    vec![sym("+"), sym("c0"), vec![sym("select"), vec![sym("=="), sym("c0"), 0], 1, 0]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u<="), vec![sym("+"), sym("d"), sym("cn")], sym("n")],
                                vec![sym("u<="), vec![sym("+"), sym("a"), sym("cn")], sym("n")],
                                vec![sym("u<"), sym("b"), sym("n")]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_ecc_cmov",
                                    sym("dp"),
                                    sym("ap"),
                                    sym("cn"),
                                    vec![
                                        sym("-"),
                                        0,
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0], 1]
                                    ]
                                ],
                                vec![sym("ret"), 1]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 24],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u<="), vec![sym("+"), sym("d"), 18], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("a"), 6], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("b"), 12], sym("n")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_ecc_p384_mulp", sym("dp"), sym("ap"), sym("bp"), sym("hw")],
                            vec![sym("ret"), 1]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 25],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u<"), sym("d"), sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("a"), 6], sym("n")]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("dp")],
                                0,
                                vec![sym("and"), vec![sym("call"), "rt_w1d_ecc_p384_zero_mask", sym("ap")], 1]
                            ],
                            vec![sym("ret"), 1]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p384_fuel",
            vec![vec![sym("w"), sym("i64")], vec![sym("op"), sym("i64")], vec![sym("c"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("op"), 17], vec![sym("ret"), 8]],
            vec![
                sym("if"),
                vec![sym("=="), sym("op"), 18],
                vec![sym("ret"), vec![sym("*"), vec![sym("and"), vec![sym("shr"), sym("w"), 35], 8191], 10]]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("u>="), sym("op"), 19], vec![sym("u<="), sym("op"), 22]],
                vec![sym("ret"), 2]
            ],
            vec![sym("if"), vec![sym("=="), sym("op"), 23], vec![sym("ret"), vec![sym("*"), sym("c"), 6]]],
            vec![sym("if"), vec![sym("=="), sym("op"), 24], vec![sym("ret"), 81920]],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_scrub_stack",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noinline")],
            vec![
                sym("let"),
                vec![vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 7168]]],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 7168]
            ]
        ]
    ]
}

/// Field VM non-arithmetic op dispatcher (ops 4..25, including op 16 comb/vmul and P-384 ops 17..25).
// local
fn xa_air_rt_w1d_ecc_dispatch() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_op",
            vec![
                vec![sym("w"), sym("i64")],
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("tp"), sym("i64")],
                vec![sym("sb"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("op"), sym("i64"), vec![sym("and"), sym("w"), 31]],
                    vec![sym("f"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 5], 1]],
                    vec![sym("c0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 48], 255]],
                    vec![
                        sym("c"),
                        sym("i64"),
                        vec![sym("+"), sym("c0"), vec![sym("select"), vec![sym("=="), sym("c0"), 0], 1, 0]]
                    ],
                    vec![sym("cn"), sym("i64"), vec![sym("shl"), sym("c"), 2]],
                    vec![sym("e"), sym("i64"), vec![sym("shr"), sym("w"), 56]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 4],
                    vec![
                        sym("call-void"),
                        "rt_w1d_ecc_cswap",
                        sym("ap"),
                        sym("bp"),
                        sym("cn"),
                        vec![
                            sym("-"),
                            0,
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dp")], 0], 1]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 5],
                    vec![
                        sym("call-void"),
                        "rt_w1d_ecc_cmov",
                        sym("dp"),
                        sym("ap"),
                        sym("cn"),
                        vec![
                            sym("-"),
                            0,
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0], 1]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 10],
                    vec![sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("ap"), sym("cn"), -1]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 6],
                    vec![sym("call-void"), "rt_w1d_ecc_pack", sym("dp"), sym("ap"), sym("f"), sym("tp")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 7],
                    vec![sym("call-void"), "rt_w1d_ecc_unpack", sym("dp"), sym("ap"), sym("f"), sym("tp")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 8],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("dp")],
                        vec![sym("i64->ptr"), sym("ap")],
                        vec![sym("shl"), sym("c"), 5]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 9],
                    vec![
                        sym("let"),
                        vec![vec![sym("k"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("hw"), 0],
                                vec![sym("or"), vec![sym("=="), sym("c"), 2], vec![sym("=="), sym("c"), 3]]
                            ],
                            vec![sym("call-void"), "rt_ecc_lookup_hw", sym("dp"), sym("ap"), sym("c"), sym("e"), sym("k")],
                            vec![sym("call-void"), "rt_w1d_ecc_lookup", sym("dp"), sym("ap"), sym("cn"), sym("e"), sym("k")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 11],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("m"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    0,
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0], 1]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("hw"), 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("f"), 0],
                                vec![sym("call-void"), "rt_fe25519_sub_hw", sym("tp"), vec![sym("+"), sym("tp"), 64], sym("ap")],
                                vec![sym("call-void"), "rt_p256_sub_hw", sym("tp"), vec![sym("+"), sym("tp"), 64], sym("ap")]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1d_ecc_sub",
                                sym("tp"),
                                vec![sym("+"), sym("tp"), 64],
                                sym("ap"),
                                sym("f")
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("ap"), 4, -1],
                        vec![sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("tp"), 4, sym("m")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_slow",
            vec![vec![sym("w"), sym("i64")], vec![sym("cx"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("c"), sym("ptr"), vec![sym("i64->ptr"), sym("cx")]],
                    vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), sym("c"), 0]],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("c"), 8]],
                    vec![sym("cb"), sym("i64"), vec![sym("load"), sym("i64"), sym("c"), 16]],
                    vec![sym("cl"), sym("i64"), vec![sym("load"), sym("i64"), sym("c"), 24]],
                    vec![sym("hw"), sym("i64"), vec![sym("load"), sym("i64"), sym("c"), 128]],
                    vec![sym("op"), sym("i64"), vec![sym("and"), sym("w"), 31]],
                    vec![sym("f"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 5], 1]],
                    vec![sym("d"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 6], 8191]],
                    vec![sym("a"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 19], 65535]],
                    vec![sym("b"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 35], 8191]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 12],
                    vec![
                        sym("let"),
                        vec![vec![sym("dn"), sym("i64"), vec![sym("select"), vec![sym("=="), sym("f"), 0], 16, 12]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u<="), vec![sym("+"), sym("d"), sym("dn")], sym("n")],
                                vec![sym("!="), sym("b"), 0]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("dp"), sym("i64"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]]],
                                    vec![sym("e"), sym("i64"), vec![sym("shr"), sym("w"), 56]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("f"), 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("hw"), 0],
                                        vec![sym("call-void"), "rt_fe25519_ed_dbl_hw", sym("dp"), sym("b"), sym("e")],
                                        vec![sym("call-void"), "rt_w1d_ecc_ed_dbl_sw", sym("dp"), sym("b"), sym("e")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("hw"), 0],
                                        vec![sym("call-void"), "rt_p256_dbl_hw", sym("dp"), sym("b")],
                                        vec![sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("dp"), sym("b")]
                                    ]
                                ],
                                vec![sym("ret"), 1]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 13],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("e"), sym("i64"), vec![sym("shr"), sym("w"), 56]],
                            vec![sym("c0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 48], 255]],
                            vec![sym("dn"), sym("i64"), vec![sym("select"), vec![sym("=="), sym("f"), 0], 16, 12]],
                            vec![
                                sym("an"),
                                sym("i64"),
                                vec![
                                    sym("select"),
                                    vec![sym("=="), sym("f"), 0],
                                    vec![sym("select"), vec![sym("!="), vec![sym("and"), sym("e"), 2], 0], 16, 12],
                                    8
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u<="), vec![sym("+"), sym("d"), sym("dn")], sym("n")],
                                vec![sym("u<="), vec![sym("+"), sym("a"), sym("an")], sym("n")],
                                vec![sym("or"), vec![sym("u>="), sym("b"), 8190], vec![sym("u<"), sym("b"), sym("n")]],
                                vec![sym("or"), vec![sym("=="), sym("f"), 0], vec![sym("u<"), sym("c0"), sym("n")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("dp"), sym("i64"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]]],
                                    vec![sym("ap"), sym("i64"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("a"), 3]]],
                                    vec![
                                        sym("neg"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("b"), 8191],
                                            0,
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("b"), 8190],
                                                1,
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("b"), 3]]],
                                                    0
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("f"), 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("hw"), 0],
                                        vec![sym("call-void"), "rt_fe25519_ed_add_hw", sym("dp"), sym("ap"), sym("neg"), sym("e")],
                                        vec![sym("call-void"), "rt_w1d_ecc_ed_add_sw", sym("dp"), sym("ap"), sym("neg"), sym("e")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("rp"), sym("i64"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("c0"), 3]]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("hw"), 0],
                                            vec![sym("call-void"), "rt_p256_madd_hw", sym("dp"), sym("ap"), sym("neg"), sym("rp")],
                                            vec![sym("call-void"), "rt_w1d_ecc_p256_madd_sw", sym("dp"), sym("ap"), sym("neg"), sym("rp")]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), 1]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("op"), 9], vec![sym("!="), sym("hw"), 0]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("c0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 48], 255]],
                            vec![
                                sym("c1"),
                                sym("i64"),
                                vec![sym("+"), sym("c0"), vec![sym("select"), vec![sym("=="), sym("c0"), 0], 1, 0]]
                            ],
                            vec![sym("e"), sym("i64"), vec![sym("shr"), sym("w"), 56]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("=="), sym("c1"), 2], vec![sym("=="), sym("c1"), 3]],
                                vec![sym("u<="), vec![sym("+"), sym("d"), vec![sym("shl"), sym("c1"), 2]], sym("n")],
                                vec![sym("u<"), sym("b"), sym("n")],
                                vec![
                                    sym("u<="),
                                    vec![sym("shl"), vec![sym("+"), sym("a"), vec![sym("*"), sym("c1"), sym("e")]], 5],
                                    sym("cl")
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("call-void"),
                                    "rt_ecc_lookup_hw",
                                    vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]],
                                    vec![sym("+"), sym("cb"), vec![sym("shl"), sym("a"), 5]],
                                    sym("c1"),
                                    sym("e"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("b"), 3]]],
                                        0
                                    ]
                                ],
                                vec![sym("ret"), 1]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 14],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u<="), vec![sym("+"), sym("d"), 5], sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("a"), 5], sym("n")]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("f"), 1],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_ecc_inv_n",
                                    vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]],
                                    vec![sym("+"), sym("sb"), vec![sym("shl"), sym("a"), 3]]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_ecc_inv_n_pub",
                                    vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]],
                                    vec![sym("+"), sym("sb"), vec![sym("shl"), sym("a"), 3]]
                                ]
                            ],
                            vec![sym("ret"), 1]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 15],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("f"), 1],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u<="), 256, sym("n")],
                                vec![sym("u<="), vec![sym("+"), sym("d"), 5], sym("n")],
                                vec![sym("u<="), vec![sym("+"), sym("b"), 5], sym("n")],
                                vec![sym("u<="), vec![sym("shl"), vec![sym("+"), sym("a"), 128], 5], sym("cl")]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_ecc_p256_straus",
                                    sym("sb"),
                                    vec![sym("+"), sym("cb"), vec![sym("shl"), sym("a"), 5]],
                                    vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]],
                                    vec![sym("+"), sym("sb"), vec![sym("shl"), sym("b"), 3]],
                                    sym("hw")
                                ],
                                vec![sym("ret"), 1]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u<="), 310, sym("n")],
                                vec![sym("u<="), vec![sym("+"), sym("d"), 256], sym("n")],
                                vec![sym("u<="), vec![sym("+"), sym("b"), 256], sym("n")],
                                vec![sym("u<="), vec![sym("shl"), vec![sym("+"), sym("a"), 96], 5], sym("cl")]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_ecc_ed_straus",
                                    sym("sb"),
                                    vec![sym("+"), sym("cb"), vec![sym("shl"), sym("a"), 5]],
                                    vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]],
                                    vec![sym("+"), sym("sb"), vec![sym("shl"), sym("b"), 3]],
                                    sym("hw")
                                ],
                                vec![sym("ret"), 1]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 16],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("f"), 1],
                            vec![sym("u<="), 220, sym("n")],
                            vec![sym("u<="), vec![sym("+"), sym("d"), 5], sym("n")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("shr"), sym("w"), 56], 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_ecc_p256_vmul",
                                    sym("sb"),
                                    vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]],
                                    sym("hw")
                                ],
                                vec![sym("ret"), 1]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<="), vec![sym("shl"), vec![sym("+"), sym("a"), 1024], 5], sym("cl")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_ecc_p256_comb",
                                        sym("sb"),
                                        vec![sym("+"), sym("cb"), vec![sym("shl"), sym("a"), 5]],
                                        vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]],
                                        sym("hw")
                                    ],
                                    vec![sym("ret"), 1]
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("u>="), sym("op"), 17], vec![sym("u<="), sym("op"), 25]],
                    vec![
                        sym("ret"),
                        vec![
                            sym("call"),
                            "rt_w1d_ecc_p384_op",
                            sym("w"),
                            sym("sb"),
                            sym("n"),
                            sym("hw"),
                            vec![sym("+"), sym("cx"), 32]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("code"),
                            sym("i64"),
                            vec![
                                sym("select"),
                                vec![sym("or"), vec![sym("=="), sym("op"), 8], vec![sym("=="), sym("op"), 9]],
                                1,
                                0
                            ]
                        ],
                        vec![sym("ok"), sym("i64"), vec![sym("call"), "rt_w1d_ecc_ok", sym("w"), sym("n"), sym("cl")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("ok"), 0],
                        vec![
                            sym("call-void"),
                            "rt_w1d_ecc_op",
                            sym("w"),
                            vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]],
                            vec![
                                sym("select"),
                                vec![sym("=="), sym("code"), 1],
                                vec![sym("+"), sym("cb"), vec![sym("shl"), sym("a"), 5]],
                                vec![sym("+"), sym("sb"), vec![sym("shl"), sym("a"), 3]]
                            ],
                            vec![sym("+"), sym("sb"), vec![sym("shl"), sym("b"), 3]],
                            vec![sym("+"), sym("cx"), 32],
                            sym("sb"),
                            sym("hw")
                        ]
                    ],
                    vec![sym("ret"), sym("ok")]
                ]
            ]
        ]
    ]
}

/// Field VM main interpreter loop, output lane sanitizer, and argument validator.
// local
fn xa_air_rt_w1d_ecc_vm_run() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_run",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("cb"), sym("i64")],
                vec![sym("cl"), sym("i64")],
                vec![sym("lo"), sym("i64")],
                vec![sym("hi"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cx"), sym("ptr"), vec![sym("alloca"), 136]],
                    vec![sym("tp"), sym("i64"), vec![sym("+"), vec![sym("ptr->i64"), sym("cx")], 32]],
                    vec![sym("n4"), sym("i64"), vec![sym("-"), sym("n"), 4]],
                    vec![sym("pc"), sym("i64"), sym("lo")],
                    vec![sym("ok"), sym("i64"), 1],
                    vec![sym("hw"), sym("i64"), vec![sym("and"), vec![sym("call"), "rt_w1d_ecc_hw_flags"], 2]]
                ],
                vec![sym("memset"), vec![sym("i64->ptr"), vec![sym("+"), sym("tp"), 64]], 0, 32],
                vec![sym("store"), sym("i64"), sym("cx"), 0, sym("sb")],
                vec![sym("store"), sym("i64"), sym("cx"), 8, sym("n")],
                vec![sym("store"), sym("i64"), sym("cx"), 16, sym("cb")],
                vec![sym("store"), sym("i64"), sym("cx"), 24, sym("cl")],
                vec![sym("store"), sym("i64"), sym("cx"), 128, sym("hw")],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("<"), sym("pc"), sym("hi")], vec![sym("!="), sym("ok"), 0]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("w"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cb")], vec![sym("shl"), sym("pc"), 3]]
                            ],
                            vec![sym("op"), sym("i64"), vec![sym("and"), sym("w"), 63]],
                            vec![sym("k"), sym("i64"), vec![sym("and"), sym("w"), 31]],
                            vec![sym("d"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 6], 8191]],
                            vec![sym("a"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 19], 65535]],
                            vec![sym("b"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 35], 8191]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("k"), 4],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("n4"), 0],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u<="), sym("d"), sym("n4")],
                                        vec![
                                            sym("and"),
                                            vec![sym("u<="), sym("a"), sym("n4")],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("k"), 1],
                                                vec![sym("!="), sym("b"), 0],
                                                vec![sym("u<="), sym("b"), sym("n4")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("dp"), sym("i64"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("d"), 3]]],
                                            vec![sym("ap"), sym("i64"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("a"), 3]]],
                                            vec![sym("bp"), sym("i64"), vec![sym("+"), sym("sb"), vec![sym("shl"), sym("b"), 3]]],
                                            vec![sym("f"), sym("i64"), vec![sym("shr"), sym("op"), 5]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("k"), 0],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("hw"), 0],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("f"), 0],
                                                    vec![sym("call-void"), "rt_fe25519_mul_hw", sym("dp"), sym("ap"), sym("bp")],
                                                    vec![sym("call-void"), "rt_p256_mont_mul_hw", sym("dp"), sym("ap"), sym("bp")]
                                                ],
                                                vec![sym("call-void"), "rt_w1d_ecc_mul", sym("dp"), sym("ap"), sym("bp"), sym("f"), sym("tp")]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("k"), 1],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("hw"), 0],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("f"), 0],
                                                        vec![sym("call-void"), "rt_fe25519_sq_hw", sym("dp"), sym("ap"), sym("b")],
                                                        vec![sym("call-void"), "rt_p256_mont_sq_hw", sym("dp"), sym("ap"), sym("b")]
                                                    ],
                                                    vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("dp"), sym("ap"), sym("b"), sym("f"), sym("tp")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("hw"), 0],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("k"), 2],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("f"), 0],
                                                            vec![sym("call-void"), "rt_fe25519_add_hw", sym("dp"), sym("ap"), sym("bp")],
                                                            vec![sym("call-void"), "rt_p256_add_hw", sym("dp"), sym("ap"), sym("bp")]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("f"), 0],
                                                            vec![sym("call-void"), "rt_fe25519_sub_hw", sym("dp"), sym("ap"), sym("bp")],
                                                            vec![sym("call-void"), "rt_p256_sub_hw", sym("dp"), sym("ap"), sym("bp")]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("k"), 2],
                                                            vec![sym("call-void"), "rt_w1d_ecc_add", sym("tp"), sym("ap"), sym("bp"), sym("f")],
                                                            vec![sym("call-void"), "rt_w1d_ecc_sub", sym("tp"), sym("ap"), sym("bp"), sym("f")]
                                                        ],
                                                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dp")], vec![sym("i64->ptr"), sym("tp")], 32]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("ok"), 0]
                                ],
                                vec![sym("set!"), sym("ok"), 0]
                            ],
                            vec![
                                sym("set!"),
                                sym("ok"),
                                vec![sym("call"), "rt_w1d_ecc_slow", sym("w"), vec![sym("ptr->i64"), sym("cx")]]
                            ]
                        ],
                        vec![sym("set!"), sym("pc"), vec![sym("+"), sym("pc"), 1]]
                    ]
                ],
                vec![sym("memset"), vec![sym("i64->ptr"), sym("tp")], 0, 64],
                vec![sym("ret"), sym("ok")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_san",
            vec![vec![sym("sb"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("sb")]], vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let"),
                        vec![vec![sym("o"), sym("i64"), vec![sym("shl"), sym("i"), 3]]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            sym("o"),
                            vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), sym("o")], 4503599627370495]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_chk",
            vec![
                vec![sym("st"), sym("val")],
                vec![sym("code"), sym("val")],
                vec![sym("lo"), sym("val")],
                vec![sym("hi"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("st")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("code")]],
                    vec![sym("wl"), sym("i64"), vec![sym("val->i64"), sym("lo")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hi")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("ws"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], -5], 248],
                            136
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_i64v", sym("ws")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wc"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("or"), vec![sym("and"), sym("wl"), 7], vec![sym("and"), sym("wh"), 7]], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("u_lo"), sym("i64"), vec![sym("sar"), sym("wl"), 3]],
                        vec![sym("u_hi"), sym("i64"), vec![sym("sar"), sym("wh"), 3]],
                        vec![sym("r_hi"), sym("i64"), vec![sym("and"), sym("u_hi"), 4095]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("u_lo"), 0],
                            vec![sym("<"), sym("u_hi"), 0],
                            vec![sym(">="), sym("u_hi"), 8192],
                            vec![sym(">"), sym("u_lo"), sym("r_hi")],
                            vec![
                                sym("u>"),
                                sym("r_hi"),
                                vec![
                                    sym("shr"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wc"), 2]], 8],
                                    3
                                ]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_ecc_bad"]],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![sym("ret"), 1]
            ]
        ]
    ]
}

/// Field VM execution driver, sandbox fuel precharge, and `i64-vec-ecc` copying/FBIP entrypoints.
// local
fn xa_air_rt_w1d_ecc_vm_entry() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_exec",
            vec![
                vec![sym("ws"), sym("i64")],
                vec![sym("code"), sym("val")],
                vec![sym("lo"), sym("val")],
                vec![sym("hi"), sym("val")]
            ],
            sym("->"),
            None,
            vec![
                sym("let*"),
                vec![
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("code")]],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 3]],
                    vec![sym("u_lo"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("lo")], 3]],
                    vec![sym("u_hi"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("hi")], 3]],
                    vec![sym("r_hi"), sym("i64"), vec![sym("and"), sym("u_hi"), 4095]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("u_lo"), sym("r_hi")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ok"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1d_ecc_run",
                                    vec![sym("+"), sym("ws"), 11],
                                    sym("n"),
                                    vec![sym("+"), sym("wc"), 14],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wc"), 2]], 8],
                                    sym("u_lo"),
                                    sym("r_hi")
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_ecc_scrub_stack"],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ok"), 0],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_ecc_bad"]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("u_hi"), 4096], 0],
                    vec![sym("call-void"), "rt_w1d_ecc_san", vec![sym("+"), sym("ws"), 11], sym("n")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_fuel",
            vec![
                vec![sym("code"), sym("val")],
                vec![sym("lo"), sym("val")],
                vec![sym("hi"), sym("val")],
                vec![sym("n"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("code")], 14]]
                    ],
                    vec![sym("pc"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("lo")], 3]],
                    vec![sym("flags"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("hi")], 3]],
                    vec![sym("end"), sym("i64"), vec![sym("and"), sym("flags"), 4095]],
                    vec![
                        sym("cost"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            1,
                            vec![
                                sym("select"),
                                vec![sym("=="), vec![sym("and"), sym("flags"), 4096], 0],
                                sym("n"),
                                vec![sym("shl"), sym("n"), 1]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("pc"), sym("end")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), sym("pc"), 3]]],
                            vec![sym("op"), sym("i64"), vec![sym("and"), sym("w"), 31]],
                            vec![sym("c0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 48], 255]],
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![sym("+"), sym("c0"), vec![sym("select"), vec![sym("=="), sym("c0"), 0], 1, 0]]
                            ]
                        ],
                        vec![sym("set!"), sym("cost"), vec![sym("+"), sym("cost"), 4]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("op"), 1],
                            vec![
                                sym("set!"),
                                sym("cost"),
                                vec![
                                    sym("+"),
                                    sym("cost"),
                                    vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w"), 35], 8191], 2]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("op"), 12],
                            vec![
                                sym("set!"),
                                sym("cost"),
                                vec![
                                    sym("+"),
                                    sym("cost"),
                                    vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w"), 35], 8191], 6]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("op"), 13],
                            vec![sym("set!"), sym("cost"), vec![sym("+"), sym("cost"), 64]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("op"), 14],
                            vec![sym("set!"), sym("cost"), vec![sym("+"), sym("cost"), 128]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("op"), 15],
                            vec![sym("set!"), sym("cost"), vec![sym("+"), sym("cost"), 24576]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("op"), 16],
                            vec![
                                sym("set!"),
                                sym("cost"),
                                vec![
                                    sym("+"),
                                    sym("cost"),
                                    vec![sym("select"), vec![sym("=="), vec![sym("shr"), sym("w"), 56], 0], 16384, 24576]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("u>="), sym("op"), 17], vec![sym("u<="), sym("op"), 25]],
                            vec![
                                sym("set!"),
                                sym("cost"),
                                vec![
                                    sym("+"),
                                    sym("cost"),
                                    vec![sym("call"), "rt_w1d_ecc_p384_fuel", sym("w"), sym("op"), sym("c")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("op"), 4],
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("op"), 5],
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("op"), 8],
                                        vec![sym("or"), vec![sym("=="), sym("op"), 9], vec![sym("=="), sym("op"), 10]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("cost"),
                                vec![
                                    sym("+"),
                                    sym("cost"),
                                    vec![
                                        sym("shl"),
                                        vec![
                                            sym("*"),
                                            sym("c"),
                                            vec![
                                                sym("select"),
                                                vec![sym("=="), sym("op"), 9],
                                                vec![sym("+"), 1, vec![sym("shr"), sym("w"), 56]],
                                                1
                                            ]
                                        ],
                                        2
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("pc"), vec![sym("+"), sym("pc"), 1]]
                ],
                vec![sym("call-void"), "rt_w1d_sb_charge", sym("cost")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_i64_vec_ecc",
            vec![
                vec![sym("st"), sym("val")],
                vec![sym("code"), sym("val")],
                vec![sym("lo"), sym("val")],
                vec![sym("hi"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("call"), "rt_w1d_ecc_chk", sym("st"), sym("code"), sym("lo"), sym("hi")],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("call-void"),
                    "rt_w1d_ecc_fuel",
                    sym("code"),
                    sym("lo"),
                    sym("hi"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("st")]], 3]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("cnt"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("st")]], 3]
                    ],
                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("cnt"), 3]]],
                    vec![sym("pc"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), sym("pc")],
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("st")], 5]],
                    sym("totb")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("pc")],
                    0,
                    vec![
                        sym("and"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("st")], 5]],
                            0
                        ],
                        -5
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_ecc_exec",
                    vec![sym("+"), sym("pc"), 5],
                    sym("code"),
                    sym("lo"),
                    sym("hi")
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("pc"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_i64_vec_ecc",
            vec![
                vec![sym("st"), sym("val")],
                vec![sym("code"), sym("val")],
                vec![sym("lo"), sym("val")],
                vec![sym("hi"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), vec![sym("sar"), vec![sym("val->i64"), sym("hi")], 3], 4096], 0],
                    vec![sym("=="), vec![sym("call"), "rt_w1d_i64v_inplace", sym("st")], 0]
                ],
                vec![sym("tailcall"), "rt_b_i64_vec_ecc", sym("st"), sym("code"), sym("lo"), sym("hi")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("call"), "rt_w1d_ecc_chk", sym("st"), sym("code"), sym("lo"), sym("hi")],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("call-void"),
                "rt_w1d_ecc_exec",
                vec![sym("val->i64"), sym("st")],
                sym("code"),
                sym("lo"),
                sym("hi")
            ],
            vec![sym("ret"), sym("st")]
        ]
    ]
}

/// Complete modexp, P-384, and ECC VM dispatch/entry routine list merged into `xa-air-rt-w1d-routines`.
pub fn xa_air_rt_w1d_modexp_routines() -> Val {
    xa_append_fast(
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
}

