// [Alien pure view (rust) | 33 fns, 0 structs | 0 effectful]

/// Part 1 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_eq_bytes` .. `rt_w1d_eq_self_kind` (5 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_eq_bytes",
            vec![vec![sym("b1"), sym("i64")], vec![sym("b2"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("b1"), sym("b2")], vec![sym("ret"), 1]],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym(">"), sym("n"), 64],
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                ],
                vec![sym("tailcall"), "rt_w1d_eq_bytes_sb", sym("b1"), sym("b2"), sym("n")]
            ],
            vec![sym("tailcall"), "rt_w1d_eq_bytes_raw", sym("b1"), sym("n"), sym("b2"), sym("n")]
        ],
        vec![
            sym("routine"),
            "rt_w1d_eq_rec_top",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("rem"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("s0"), sym("i64"), vec![sym("tc-load"), sym("stack-limit")]],
                    vec![sym("slim"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("s0"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("act"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122888]],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("act"), 0],
                            vec![sym("set!"), sym("slim"), sym("s0")],
                            vec![
                                sym("let"),
                                vec![vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 40]]],
                                vec![
                                    sym("set!"),
                                    sym("slim"),
                                    vec![sym("if"), vec![sym("!="), sym("sb"), 0], vec![sym("+"), sym("sb"), 20480], sym("s0")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), sym("rem"), sym("slim")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_eq_cross_struct",
            vec![
                vec![sym("rs"), sym("val")],
                vec![sym("bv"), sym("val")],
                vec![sym("is_i64"), sym("i64")],
                vec![sym("nrem"), sym("i64")],
                vec![sym("slim"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rp_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("rs")], 5]],
                    vec![sym("bp_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("bv")], 5]],
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rp_i")], 0]],
                    vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8], 3]],
                    vec![sym("bn"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp_i")], 8]]
                ],
                vec![sym("if"), vec![sym("!="), sym("n"), sym("bn")], vec![sym("ret"), 0]],
                vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("ret"), 1]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("nrem"), 0],
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("slim"), 0],
                            vec![sym("u<="), vec![sym("fp-get")], sym("slim")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("nrem"), 1], 0],
                        vec![sym("ret"), 2],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_depth"], vec![sym("ret"), 0]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("n"), 1]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("s0"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("rp_i")], 8]],
                        vec![
                            sym("v0"),
                            sym("val"),
                            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("bp_i")], 0, 8, 16]
                        ],
                        vec![
                            sym("r"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1d_eq_rec", sym("s0"), sym("v0"), sym("nrem"), sym("slim")]
                        ]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("r"), 1], vec![sym("ret"), sym("r")]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 1]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("rp_c"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("rs")], 5]],
                                vec![sym("bp_c"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("bv")], 5]],
                                vec![
                                    sym("vel"),
                                    sym("val"),
                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("bp_c")], sym("i"), 8, 16]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("is_i64"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rw"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("rp_c")], sym("i"), 8, 8]
                                        ],
                                        vec![sym("vw"), sym("i64"), vec![sym("val->i64"), sym("vel")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("vw"), 7], 0],
                                        vec![sym("if"), vec![sym("!="), sym("rw"), vec![sym("sar"), sym("vw"), 3]], vec![sym("ret"), 0]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("vw"), 7], 6],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("qp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("vw"), 6]]],
                                                    vec![sym("sn"), sym("i64"), vec![sym("load"), sym("i64"), sym("qp"), 8]],
                                                    vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), sym("qp"), 16]]
                                                ],
                                                vec![sym("if"), vec![sym("u>"), sym("nl"), 2], vec![sym("ret"), 0]],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("mg"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("if"),
                                                                vec![sym(">"), sym("nl"), 0],
                                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("qp"), 24]],
                                                                0
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym(">"), sym("nl"), 1],
                                                        vec![
                                                            sym("set!"),
                                                            sym("mg"),
                                                            vec![
                                                                sym("or"),
                                                                sym("mg"),
                                                                vec![sym("shl"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("qp"), 28]], 32]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym(">="), sym("sn"), 0],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("or"), vec![sym("<"), sym("mg"), 0], vec![sym("!="), sym("rw"), sym("mg")]],
                                                            vec![sym("ret"), 0]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("or"),
                                                                vec![sym("u>"), sym("mg"), -9223372036854775808],
                                                                vec![sym("!="), sym("rw"), vec![sym("-"), 0, sym("mg")]]
                                                            ],
                                                            vec![sym("ret"), 0]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("ret"), 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rf"),
                                            sym("f64"),
                                            vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("rp_c")], sym("i"), 8, 8]
                                        ],
                                        vec![sym("vw"), sym("i64"), vec![sym("val->i64"), sym("vel")]]
                                    ],
                                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("vw"), 7], 5], vec![sym("ret"), 0]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("vp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("vw"), 5]]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("vp"), 0], 248], 216],
                                            vec![sym("ret"), 0]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("not"), vec![sym("f=="), sym("rf"), vec![sym("load"), sym("f64"), sym("vp"), 8]]],
                                            vec![sym("ret"), 0]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_eq_ieee_obj",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sub"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                            248
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("sub"), 216],
                            vec![sym("=="), sym("sub"), 56],
                            vec![sym("=="), sym("sub"), 88],
                            vec![sym("=="), sym("sub"), 120]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_eq_self_kind",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                vec![sym("if"), vec![sym("=="), sym("tg"), 1], vec![sym("ret"), 2]],
                vec![sym("if"), vec![sym("!="), sym("tg"), 5], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sub"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("sub"), 104], vec![sym("=="), sym("sub"), 168]],
                        vec![sym("ret"), 2]
                    ],
                    vec![sym("tailcall"), "rt_w1d_eq_ieee_obj", sym("w")]
                ]
            ]
        ]
    ]
}

/// Part 2 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_key_eq_rem` .. `rt_w1d_has_nan_mmap` (5 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_key_eq_rem",
            vec![
                vec![sym("a"), sym("val")],
                vec![sym("b"), sym("val")],
                vec![sym("rem"), sym("i64")],
                vec![sym("slim_in"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                    vec![sym("ta"), sym("i64"), vec![sym("and"), sym("wa"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wa"), sym("wb")],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("ta"), 1], vec![sym("!="), sym("ta"), 5]],
                            vec![sym("ret"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ta"), 5],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sub"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], -5], 248]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("sub"), 216],
                                        vec![sym("!="), sym("sub"), 104],
                                        vec![sym("!="), sym("sub"), 168],
                                        vec![sym("!="), sym("sub"), 56],
                                        vec![sym("!="), sym("sub"), 88],
                                        vec![sym("!="), sym("sub"), 120]
                                    ],
                                    vec![sym("ret"), 1]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("slim_in"), 0],
                            vec![sym("tailcall"), "rt_w1d_eq_rec_top", sym("a"), sym("b"), sym("rem")],
                            vec![sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), sym("rem"), sym("slim_in")]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("ta"), vec![sym("and"), sym("wb"), 7]], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ta"), 2],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("let"),
                            vec![vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 6]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 6]],
                                vec![sym("ret"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("la"), 16],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("la"), 8],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 14],
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 14]
                                                    ],
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("la")]], 6],
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("la")]], 6]
                                                    ]
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("la"), 4],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("wa")], 14]],
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("wb")], 14]]
                                                    ],
                                                    vec![
                                                        sym("=="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("la")]], 10]
                                                        ],
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("la")]], 10]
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
                            vec![
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_raw",
                                vec![sym("+"), sym("wa"), 14],
                                sym("la"),
                                vec![sym("+"), sym("wb"), 14],
                                sym("la")
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("ta"), 1],
                        vec![sym("!="), sym("ta"), 5],
                        vec![sym("!="), sym("ta"), 6],
                        vec![sym("!="), sym("ta"), 2]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("slim_in"), 0],
                    vec![sym("tailcall"), "rt_w1d_eq_rec_top", sym("a"), sym("b"), sym("rem")],
                    vec![sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), sym("rem"), sym("slim_in")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_key_eq",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                    vec![sym("ta"), sym("i64"), vec![sym("and"), sym("wa"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wa"), sym("wb")],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("ta"), 1], vec![sym("!="), sym("ta"), 5]],
                            vec![sym("ret"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ta"), 5],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sub"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], -5], 248]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("sub"), 216],
                                        vec![sym("!="), sym("sub"), 104],
                                        vec![sym("!="), sym("sub"), 168],
                                        vec![sym("!="), sym("sub"), 56],
                                        vec![sym("!="), sym("sub"), 88],
                                        vec![sym("!="), sym("sub"), 120]
                                    ],
                                    vec![sym("ret"), 1]
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_equal_bool", sym("a"), sym("b")]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("ta"), vec![sym("and"), sym("wb"), 7]], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ta"), 2],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("let"),
                            vec![vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 6]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 6]],
                                vec![sym("ret"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("la"), 16],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("la"), 8],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 14],
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 14]
                                                    ],
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("la")]], 6],
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("la")]], 6]
                                                    ]
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("la"), 4],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("wa")], 14]],
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("wb")], 14]]
                                                    ],
                                                    vec![
                                                        sym("=="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("la")]], 10]
                                                        ],
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("la")]], 10]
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
                            vec![
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_raw",
                                vec![sym("+"), sym("wa"), 14],
                                sym("la"),
                                vec![sym("+"), sym("wb"), 14],
                                sym("la")
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("ta"), 1],
                        vec![sym("!="), sym("ta"), 5],
                        vec![sym("!="), sym("ta"), 6],
                        vec![sym("!="), sym("ta"), 2]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("tailcall"), "rt_equal_bool", sym("a"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_nan_cand",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                vec![sym("if"), vec![sym("=="), sym("tg"), 1], vec![sym("ret"), 1]],
                vec![sym("if"), vec![sym("!="), sym("tg"), 5], vec![sym("ret"), 0]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]],
                        vec![sym("sub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("op"), 0], 248]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 216],
                        vec![
                            sym("let"),
                            vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("op"), 8]]],
                            vec![sym("ret"), vec![sym("if"), vec![sym("f-ord"), sym("fv"), sym("fv")], 0, 2]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("sub"), 56],
                            vec![sym("=="), sym("sub"), 88],
                            vec![sym("=="), sym("sub"), 104],
                            vec![sym("=="), sym("sub"), 120],
                            vec![sym("=="), sym("sub"), 168],
                            vec![sym("=="), sym("sub"), 232]
                        ],
                        vec![sym("ret"), 1]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sb_try_charge",
            vec![vec![sym("tc"), sym("i64")], vec![sym("cost"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                    2
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cur"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("cur"), sym("cost")],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0, -1],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]],
                        0,
                        vec![sym("-"), sym("cur"), sym("cost")]
                    ]
                ]
            ],
            vec![sym("ret"), 1]
        ],
        vec![
            sym("routine"),
            "rt_w1d_has_nan_mmap",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("nbytes"), sym("i64")],
                vec![sym("other_bytes"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sb"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("total"), sym("i64"), vec![sym("+"), sym("nbytes"), sym("other_bytes")]],
                            vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                            vec![
                                sym("sbhp"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                            ],
                            vec![
                                sym("used"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("cur_hp"), sym("sbhp")],
                                    vec![sym("-"), sym("cur_hp"), sym("sbhp")],
                                    0
                                ]
                            ],
                            vec![
                                sym("mlft"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("total"), 67108864],
                                vec![sym("u>"), sym("used"), sym("mlft")],
                                vec![sym("u>"), sym("total"), vec![sym("-"), sym("mlft"), sym("used")]]
                            ],
                            vec![sym("ret"), 0, 3]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, 34, -1, 0]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                        vec![sym("ret"), 0, vec![sym("if"), vec![sym("=="), sym("sb"), 2], 3, 4]]
                    ],
                    vec![sym("ret"), sym("m"), 0]
                ]
            ]
        ]
    ]
}

/// Part 3 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_has_nan_v_grow` .. `rt_w1d_eq_self_fast` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_has_nan_v_grow",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("v_ptr"), sym("i64")],
                vec![sym("v_cap"), sym("i64")],
                vec![sym("other_bytes"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>="), sym("v_cap"), 67108864],
                vec![
                    sym("ret"),
                    0,
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                            2
                        ],
                        3,
                        4
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ncap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), sym("v_cap"), 64], 512, vec![sym("shl"), sym("v_cap"), 1]]
                    ],
                    vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("ncap"), 3]],
                    vec![
                        sym("old_b"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), sym("v_cap"), 64], 0, vec![sym("shl"), sym("v_cap"), 3]]
                    ]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("nv"), sym("i64")], vec![sym("err"), sym("i64")]],
                    vec![
                        sym("call"),
                        "rt_w1d_has_nan_mmap",
                        sym("tc"),
                        sym("nbytes"),
                        vec![sym("+"), sym("other_bytes"), sym("old_b")]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("err"), 0], vec![sym("ret"), 0, sym("err")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("nmask"), sym("i64"), vec![sym("-"), sym("ncap"), 1]], vec![sym("ri"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("ri"), sym("v_cap")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ek"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("v_ptr")], sym("ri"), 8, 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("ek"), 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("rk"), sym("i64"), vec![sym("shr"), sym("ek"), 3]],
                                            vec![
                                                sym("rj"),
                                                sym("i64"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("*"), vec![sym("xor"), sym("rk"), vec![sym("shr"), sym("rk"), 30]], -7046029254386353131],
                                                    sym("nmask")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![
                                                sym("!="),
                                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("nv")], sym("rj"), 8, 0],
                                                0
                                            ],
                                            vec![sym("set!"), sym("rj"), vec![sym("and"), vec![sym("+"), sym("rj"), 1], sym("nmask")]]
                                        ],
                                        vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("nv")], sym("rj"), 8, 0, sym("ek")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("v_cap"), 64],
                        vec![sym("sys-void"), sym("munmap"), sym("v_ptr"), vec![sym("shl"), sym("v_cap"), 3]]
                    ],
                    vec![sym("ret"), sym("nv"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_has_nan_s_grow",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("s_ptr"), sym("i64")],
                vec![sym("s_cap"), sym("i64")],
                vec![sym("s_len"), sym("i64")],
                vec![sym("other_bytes"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>="), sym("s_cap"), 67108864],
                vec![
                    sym("ret"),
                    0,
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                            2
                        ],
                        3,
                        4
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ncap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), sym("s_cap"), 64], 512, vec![sym("shl"), sym("s_cap"), 1]]
                    ],
                    vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("ncap"), 3]],
                    vec![
                        sym("old_b"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), sym("s_cap"), 64], 0, vec![sym("shl"), sym("s_cap"), 3]]
                    ]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("ns"), sym("i64")], vec![sym("err"), sym("i64")]],
                    vec![
                        sym("call"),
                        "rt_w1d_has_nan_mmap",
                        sym("tc"),
                        sym("nbytes"),
                        vec![sym("+"), sym("other_bytes"), sym("old_b")]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("err"), 0], vec![sym("ret"), 0, sym("err")]],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("ns")],
                        vec![sym("i64->ptr"), sym("s_ptr")],
                        vec![sym("shl"), sym("s_len"), 3]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("s_cap"), 64],
                        vec![sym("sys-void"), sym("munmap"), sym("s_ptr"), vec![sym("shl"), sym("s_cap"), 3]]
                    ],
                    vec![sym("ret"), sym("ns"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_has_nan_eq",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![sym("if"), vec![sym("=="), vec![sym("call"), "rt_w1d_has_nan", sym("w")], 0], 1, 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_eq_self_fast",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]],
                            vec![sym("sub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("op"), 0], 248]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 216],
                            vec![
                                sym("let"),
                                vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("op"), 8]]],
                                vec![sym("ret"), vec![sym("if"), vec![sym("f-ord"), sym("fv"), sym("fv")], 1, 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 104],
                            vec![
                                sym("let"),
                                vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]]],
                                vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), 1]],
                                vec![sym("if"), vec![sym("u>"), sym("n"), 16], vec![sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("k"), sym("i64"), 0]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("k"), sym("n")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("el"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("op"), sym("k"), 8, 16]],
                                                vec![sym("et"), sym("i64"), vec![sym("and"), sym("el"), 7]]
                                            ],
                                            vec![sym("if"), vec![sym("=="), sym("et"), 1], vec![sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("et"), 5],
                                                vec![
                                                    sym("let*"),
                                                    vec![
                                                        vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("el"), 5]]],
                                                        vec![sym("esub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("ep"), 0], 248]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("esub"), 216],
                                                        vec![
                                                            sym("let"),
                                                            vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("ep"), 8]]],
                                                            vec![sym("if"), vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]], vec![sym("ret"), 0]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("or"),
                                                                vec![sym("=="), sym("esub"), 56],
                                                                vec![sym("=="), sym("esub"), 88],
                                                                vec![sym("=="), sym("esub"), 104],
                                                                vec![sym("=="), sym("esub"), 120],
                                                                vec![sym("=="), sym("esub"), 168],
                                                                vec![sym("=="), sym("esub"), 232]
                                                            ],
                                                            vec![sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                    ],
                                    vec![sym("ret"), 1]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 168],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), sym("op"), 8], 0],
                                vec![sym("ret"), 1],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("r"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_w1d_hnode_no_nan", vec![sym("load"), sym("val"), sym("op"), 16]]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("!="), sym("r"), 2], vec![sym("ret"), sym("r")]],
                                    vec![sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 56],
                                vec![sym("=="), sym("sub"), 88],
                                vec![sym("=="), sym("sub"), 120],
                                vec![sym("=="), sym("sub"), 232]
                            ],
                            vec![sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                        ],
                        vec![sym("ret"), 1]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cur"), sym("i64"), sym("w")], vec![sym("rem"), sym("i64"), 16]],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("rem"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]]],
                                vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 8]],
                                vec![sym("ht"), sym("i64"), vec![sym("and"), sym("hd"), 7]]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("ht"), 1], vec![sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ht"), 5],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("hp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("hd"), 5]]],
                                        vec![sym("hsub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("hp"), 0], 248]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("hsub"), 216],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("hp"), 8]]],
                                            vec![sym("if"), vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]], vec![sym("ret"), 0]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("=="), sym("hsub"), 56],
                                                vec![sym("=="), sym("hsub"), 88],
                                                vec![sym("=="), sym("hsub"), 104],
                                                vec![sym("=="), sym("hsub"), 120],
                                                vec![sym("=="), sym("hsub"), 168],
                                                vec![sym("=="), sym("hsub"), 232]
                                            ],
                                            vec![sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("tl"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 16]],
                                    vec![sym("tt"), sym("i64"), vec![sym("and"), sym("tl"), 7]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tt"), 1],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("cur"), sym("tl")],
                                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 1]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("if"), vec![sym("!="), sym("tt"), 5], vec![sym("ret"), 1]],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("tl"), 5]]],
                                                vec![sym("tsub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("tp"), 0], 248]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("tsub"), 216],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("tp"), 8]]],
                                                    vec![sym("ret"), vec![sym("if"), vec![sym("f-ord"), sym("fv"), sym("fv")], 1, 0]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("=="), sym("tsub"), 56],
                                                    vec![sym("=="), sym("tsub"), 88],
                                                    vec![sym("=="), sym("tsub"), 104],
                                                    vec![sym("=="), sym("tsub"), 120],
                                                    vec![sym("=="), sym("tsub"), 168],
                                                    vec![sym("=="), sym("tsub"), 232]
                                                ],
                                                vec![sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                                            ],
                                            vec![sym("ret"), 1]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                ]
            ]
        ]
    ]
}

/// Piece 1 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
// local
fn xa_air_rt_w1d_has_nan_piece_1() -> Val {
    vec![
        sym("let*"),
        vec![
            vec![sym("v_ptr"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]],
            vec![sym("s_ptr"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]],
            vec![sym("v_cap"), sym("i64"), 64],
            vec![sym("v_len"), sym("i64"), 0],
            vec![sym("s_cap"), sym("i64"), 64],
            vec![sym("s_len"), sym("i64"), 0],
            vec![sym("cur"), sym("i64"), sym("root_w")],
            vec![sym("res"), sym("i64"), 0],
            vec![sym("zi"), sym("i64"), 0]
        ],
        vec![
            sym("impl"),
            vec![
                sym("x86-64"),
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("vz"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 0]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("zi"), 512],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("v_ptr")],
                            sym("zi"),
                            sym("vz")
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("v_ptr")],
                            vec![sym("+"), sym("zi"), 16],
                            sym("vz")
                        ],
                        vec![sym("set!"), sym("zi"), vec![sym("+"), sym("zi"), 32]]
                    ]
                ]
            ],
            vec![
                sym("aarch64"),
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("vz"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 0]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("zi"), 512],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("v_ptr")],
                            sym("zi"),
                            sym("vz")
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("v_ptr")],
                            vec![sym("+"), sym("zi"), 16],
                            sym("vz")
                        ],
                        vec![sym("set!"), sym("zi"), vec![sym("+"), sym("zi"), 32]]
                    ]
                ]
            ],
            vec![
                sym("portable"),
                vec![
                    sym("while"),
                    vec![sym("<"), sym("zi"), 64],
                    vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("v_ptr")], sym("zi"), 8, 0, 0],
                    vec![sym("set!"), sym("zi"), vec![sym("+"), sym("zi"), 1]]
                ]
            ]
        ]
    ]
}

/// Piece 2 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
// local
fn xa_air_rt_w1d_has_nan_piece_2() -> Val {
    vec![
        sym("while"),
        vec![sym("=="), 1, 1],
        vec![
            sym("if"),
            vec![sym("=="), sym("cur"), 0],
            vec![
                sym("progn"),
                vec![sym("if"), vec![sym("=="), sym("s_len"), 0], vec![sym("break")]],
                vec![sym("set!"), sym("s_len"), vec![sym("-"), sym("s_len"), 1]],
                vec![
                    sym("set!"),
                    sym("cur"),
                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8, 0]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("is_sb"), 0],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_sb_try_charge", sym("tc"), 1], 0],
                vec![sym("progn"), vec![sym("set!"), sym("res"), 2], vec![sym("break")]]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("mask"), sym("i64"), vec![sym("-"), sym("v_cap"), 1]],
                vec![sym("hk"), sym("i64"), vec![sym("shr"), sym("cur"), 3]],
                vec![
                    sym("idx"),
                    sym("i64"),
                    vec![
                        sym("and"),
                        vec![sym("*"), vec![sym("xor"), sym("hk"), vec![sym("shr"), sym("hk"), 30]], -7046029254386353131],
                        sym("mask")
                    ]
                ],
                vec![sym("seen"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ek"),
                            sym("i64"),
                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8, 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ek"), sym("cur")],
                        vec![sym("progn"), vec![sym("set!"), sym("seen"), 1], vec![sym("break")]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("ek"), 0], vec![sym("break")]],
                    vec![sym("set!"), sym("idx"), vec![sym("and"), vec![sym("+"), sym("idx"), 1], sym("mask")]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("seen"), 0],
                vec![sym("progn"), vec![sym("set!"), sym("cur"), 0], vec![sym("continue")]]
            ],
            vec![
                sym("if"),
                vec![sym(">="), vec![sym("shl"), sym("v_len"), 1], sym("v_cap")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("other_b"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("=="), sym("s_cap"), 64], 0, vec![sym("shl"), sym("s_cap"), 3]]
                        ]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("nv"), sym("i64")], vec![sym("err"), sym("i64")]],
                        vec![sym("call"), "rt_w1d_has_nan_v_grow", sym("tc"), sym("v_ptr"), sym("v_cap"), sym("other_b")],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("err"), 0],
                            vec![sym("progn"), vec![sym("set!"), sym("res"), sym("err")], vec![sym("break")]]
                        ],
                        vec![sym("set!"), sym("v_ptr"), sym("nv")],
                        vec![
                            sym("set!"),
                            sym("v_cap"),
                            vec![sym("if"), vec![sym("=="), sym("v_cap"), 64], 512, vec![sym("shl"), sym("v_cap"), 1]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("nmask"), sym("i64"), vec![sym("-"), sym("v_cap"), 1]]],
                            vec![
                                sym("set!"),
                                sym("idx"),
                                vec![
                                    sym("and"),
                                    vec![sym("*"), vec![sym("xor"), sym("hk"), vec![sym("shr"), sym("hk"), 30]], -7046029254386353131],
                                    sym("nmask")
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![
                                    sym("!="),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8, 0],
                                    0
                                ],
                                vec![sym("set!"), sym("idx"), vec![sym("and"), vec![sym("+"), sym("idx"), 1], sym("nmask")]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8, 0, sym("cur")],
            vec![sym("set!"), sym("v_len"), vec![sym("+"), sym("v_len"), 1]]
        ]
    ]
}

/// Piece 3 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
// local
fn xa_air_rt_w1d_has_nan_piece_3() -> Val {
    vec![
        vec![
            sym("let"),
            vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("cur"), 7]]],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 1],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]]],
                        vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                        vec![sym("tl"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 16]],
                        vec![sym("ht"), sym("i64"), vec![sym("and"), sym("hd"), 7]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("ht"), 1], vec![sym("=="), sym("ht"), 5]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("hc"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("=="), sym("ht"), 1], 1, vec![sym("call"), "rt_w1d_nan_cand", sym("hd")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("hc"), 2],
                                vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("hc"), 1],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("s_len"), sym("s_cap")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("other_b"),
                                                    sym("i64"),
                                                    vec![sym("if"), vec![sym("=="), sym("v_cap"), 64], 0, vec![sym("shl"), sym("v_cap"), 3]]
                                                ]
                                            ],
                                            vec![
                                                sym("let-mv"),
                                                vec![vec![sym("ns"), sym("i64")], vec![sym("err"), sym("i64")]],
                                                vec![
                                                    sym("call"),
                                                    "rt_w1d_has_nan_s_grow",
                                                    sym("tc"),
                                                    sym("s_ptr"),
                                                    sym("s_cap"),
                                                    sym("s_len"),
                                                    sym("other_b")
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("err"), 0],
                                                    vec![sym("progn"), vec![sym("set!"), sym("res"), sym("err")], vec![sym("break")]]
                                                ],
                                                vec![sym("set!"), sym("s_ptr"), sym("ns")],
                                                vec![
                                                    sym("set!"),
                                                    sym("s_cap"),
                                                    vec![sym("if"), vec![sym("=="), sym("s_cap"), 64], 512, vec![sym("shl"), sym("s_cap"), 1]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8, 0, sym("hd")],
                                    vec![sym("set!"), sym("s_len"), vec![sym("+"), sym("s_len"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("tt"), sym("i64"), vec![sym("and"), sym("tl"), 7]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tt"), 1],
                            vec![sym("progn"), vec![sym("set!"), sym("cur"), sym("tl")], vec![sym("continue")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tt"), 5],
                            vec![
                                sym("let"),
                                vec![vec![sym("tc_c"), sym("i64"), vec![sym("call"), "rt_w1d_nan_cand", sym("tl")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tc_c"), 2],
                                    vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tc_c"), 1],
                                    vec![sym("progn"), vec![sym("set!"), sym("cur"), sym("tl")], vec![sym("continue")]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("cur"), 0],
                    vec![sym("continue")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 5],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 5]]],
                        vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 0]],
                        vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 216],
                        vec![
                            sym("let"),
                            vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("op"), 8]]],
                            vec![
                                sym("if"),
                                vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]],
                                vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                            ],
                            vec![sym("set!"), sym("cur"), 0],
                            vec![sym("continue")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 56],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("is_sb"), 0],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("call"),
                                            "rt_w1d_sb_try_charge",
                                            sym("tc"),
                                            vec![sym("+"), vec![sym("shr"), sym("n"), 3], 1]
                                        ],
                                        0
                                    ],
                                    vec![sym("progn"), vec![sym("set!"), sym("res"), 2], vec![sym("break")]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("k"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("n")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("fv"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("op"), sym("k"), 8, 16]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]],
                                            vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("res"), 0], vec![sym("break")]],
                            vec![sym("set!"), sym("cur"), 0],
                            vec![sym("continue")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 88],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("is_sb"), 0],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("call"),
                                            "rt_w1d_sb_try_charge",
                                            sym("tc"),
                                            vec![sym("+"), vec![sym("shr"), sym("n"), 3], 1]
                                        ],
                                        0
                                    ],
                                    vec![sym("progn"), vec![sym("set!"), sym("res"), 2], vec![sym("break")]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("k"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("n")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("fv"),
                                                sym("f64"),
                                                vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("op"), sym("k"), 4, 16]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]],
                                            vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("res"), 0], vec![sym("break")]],
                            vec![sym("set!"), sym("cur"), 0],
                            vec![sym("continue")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 120],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 16], 3]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("is_sb"), 0],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("call"),
                                            "rt_w1d_sb_try_charge",
                                            sym("tc"),
                                            vec![sym("+"), vec![sym("shr"), sym("n"), 3], 1]
                                        ],
                                        0
                                    ],
                                    vec![sym("progn"), vec![sym("set!"), sym("res"), 2], vec![sym("break")]]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("s0"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                                    vec![sym("sc"), sym("i64"), vec![sym("call"), "rt_w1d_nan_cand", sym("s0")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sc"), 2],
                                    vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sc"), 1],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("s_len"), sym("s_cap")],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("other_b"),
                                                        sym("i64"),
                                                        vec![sym("if"), vec![sym("=="), sym("v_cap"), 64], 0, vec![sym("shl"), sym("v_cap"), 3]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("let-mv"),
                                                    vec![vec![sym("ns"), sym("i64")], vec![sym("err"), sym("i64")]],
                                                    vec![
                                                        sym("call"),
                                                        "rt_w1d_has_nan_s_grow",
                                                        sym("tc"),
                                                        sym("s_ptr"),
                                                        sym("s_cap"),
                                                        sym("s_len"),
                                                        sym("other_b")
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("err"), 0],
                                                        vec![sym("progn"), vec![sym("set!"), sym("res"), sym("err")], vec![sym("break")]]
                                                    ],
                                                    vec![sym("set!"), sym("s_ptr"), sym("ns")],
                                                    vec![
                                                        sym("set!"),
                                                        sym("s_cap"),
                                                        vec![sym("if"), vec![sym("=="), sym("s_cap"), 64], 512, vec![sym("shl"), sym("s_cap"), 1]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8, 0, sym("s0")],
                                        vec![sym("set!"), sym("s_len"), vec![sym("+"), sym("s_len"), 1]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("k"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("n")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("fv"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("op"), sym("k"), 8, 16]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]],
                                            vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("res"), 0], vec![sym("break")]],
                            vec![sym("set!"), sym("cur"), 0],
                            vec![sym("continue")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 168],
                        vec![
                            sym("let"),
                            vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]]],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("cnt"), 0],
                                vec![sym("progn"), vec![sym("set!"), sym("cur"), 0], vec![sym("continue")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("rh"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 16]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("rh"), 7],
                                    vec![sym("progn"), vec![sym("set!"), sym("cur"), 0], vec![sym("continue")]]
                                ],
                                vec![sym("set!"), sym("cur"), sym("rh")],
                                vec![sym("continue")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("sub"), 104], vec![sym("=="), sym("sub"), 232]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("n"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sub"), 104],
                                        vec![sym("load"), sym("i64"), sym("op"), 8],
                                        vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 16], 3]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("is_sb"), 0],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("call"), "rt_w1d_sb_try_charge", sym("tc"), vec![sym("+"), sym("n"), 1]],
                                        0
                                    ],
                                    vec![sym("progn"), vec![sym("set!"), sym("res"), 2], vec![sym("break")]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("k"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("n")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("el"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("op"), sym("k"), 8, 16]],
                                            vec![sym("et"), sym("i64"), vec![sym("and"), sym("el"), 7]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("=="), sym("et"), 1], vec![sym("=="), sym("et"), 5]],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("ec"),
                                                        sym("i64"),
                                                        vec![sym("if"), vec![sym("=="), sym("et"), 1], 1, vec![sym("call"), "rt_w1d_nan_cand", sym("el")]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("ec"), 2],
                                                    vec![sym("progn"), vec![sym("set!"), sym("res"), 1], vec![sym("break")]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("ec"), 1],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym(">="), sym("s_len"), sym("s_cap")],
                                                            vec![
                                                                sym("let"),
                                                                vec![
                                                                    vec![
                                                                        sym("other_b"),
                                                                        sym("i64"),
                                                                        vec![sym("if"), vec![sym("=="), sym("v_cap"), 64], 0, vec![sym("shl"), sym("v_cap"), 3]]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("let-mv"),
                                                                    vec![vec![sym("ns"), sym("i64")], vec![sym("err"), sym("i64")]],
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_w1d_has_nan_s_grow",
                                                                        sym("tc"),
                                                                        sym("s_ptr"),
                                                                        sym("s_cap"),
                                                                        sym("s_len"),
                                                                        sym("other_b")
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("!="), sym("err"), 0],
                                                                        vec![sym("progn"), vec![sym("set!"), sym("res"), sym("err")], vec![sym("break")]]
                                                                    ],
                                                                    vec![sym("set!"), sym("s_ptr"), sym("ns")],
                                                                    vec![
                                                                        sym("set!"),
                                                                        sym("s_cap"),
                                                                        vec![sym("if"), vec![sym("=="), sym("s_cap"), 64], 512, vec![sym("shl"), sym("s_cap"), 1]]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8, 0, sym("el")],
                                                        vec![sym("set!"), sym("s_len"), vec![sym("+"), sym("s_len"), 1]]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("res"), 0], vec![sym("break")]],
                            vec![sym("set!"), sym("cur"), 0],
                            vec![sym("continue")]
                        ]
                    ]
                ]
            ],
            vec![sym("set!"), sym("cur"), 0]
        ]
    ]
}

/// Rebuilds the oversized `rt_w1d_has_nan` routine form from inline quoted heads and same-shard
/// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
fn xa_air_rt_w1d_has_nan_form() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            vec![
                sym("routine"),
                "rt_w1d_has_nan",
                vec![vec![sym("root_w"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")]
            ],
            vec![
                xa_air_rt_w1d_concat(
                    vec![
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                vec![
                                    sym("slim"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 504]], 0]
                                ],
                                vec![
                                    sym("is_sb"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                                            2
                                        ],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("slim"), 0],
                                    vec![sym("u<="), vec![sym("fp-get")], sym("slim")]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_sb_stack_err"], vec![sym("ret"), 0]]
                            ]
                        ],
                        vec![
                            xa_air_rt_w1d_concat(
                                vec![
                                    xa_air_rt_w1d_has_nan_piece_1(),
                                    vec![xa_air_rt_w1d_concat(vec![xa_air_rt_w1d_has_nan_piece_2(), xa_air_rt_w1d_has_nan_piece_3()])],
                                    vec![
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("v_cap"), 64],
                                            vec![sym("sys-void"), sym("munmap"), sym("v_ptr"), vec![sym("shl"), sym("v_cap"), 3]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("s_cap"), 64],
                                            vec![sym("sys-void"), sym("munmap"), sym("s_ptr"), vec![sym("shl"), sym("s_cap"), 3]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("res"), 2],
                                            vec![sym("progn"), vec![sym("call-void"), "rt_sandbox_fuel_err"], vec![sym("ret"), 0]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("res"), 3],
                                            vec![sym("progn"), vec![sym("call-void"), "rt_sandbox_mem_err"], vec![sym("ret"), 0]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("res"), 4],
                                            vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), 0]]
                                        ],
                                        vec![sym("ret"), sym("res")]
                                    ]
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    )
}

/// Piece 1 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
fn xa_air_rt_w1d_eq_rec_piece_1() -> Val {
    vec![
        sym("while"),
        vec![sym("=="), 1, 1],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
            vec![sym("call-void"), "rt_w1d_sb_charge", 1]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), sym("ta"), 1],
                vec![
                    sym("or"),
                    vec![sym("<"), sym("rem"), 2],
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("slim"), 0],
                        vec![sym("u<="), vec![sym("fp-get")], sym("slim")]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("rem"), 1], 0],
                vec![sym("ret"), 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_depth"], vec![sym("ret"), 0]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ta"), 1],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pa_i"), sym("i64"), vec![sym("-"), sym("wa"), 1]],
                    vec![sym("pb_i"), sym("i64"), vec![sym("-"), sym("wb"), 1]],
                    vec![sym("ha"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                    vec![sym("hb"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pb_i")], 8]],
                    vec![sym("haw"), sym("i64"), vec![sym("val->i64"), sym("ha")]],
                    vec![sym("hbw"), sym("i64"), vec![sym("val->i64"), sym("hb")]],
                    vec![sym("ht"), sym("i64"), vec![sym("and"), sym("haw"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("haw"), sym("hbw")],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("ht"), 1], vec![sym("=="), sym("ht"), 5]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("r"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                        vec![sym("call"), "rt_w1d_eq_self_fast", sym("haw")],
                                        vec![sym("call"), "rt_w1d_eq_rec", sym("ha"), sym("hb"), sym("nrem"), sym("slim")]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("r"), 1], vec![sym("ret"), sym("r")]]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), sym("ht"), vec![sym("and"), sym("hbw"), 7]],
                                vec![sym("=="), sym("ht"), 0],
                                vec![sym("=="), sym("ht"), 3],
                                vec![sym("=="), sym("ht"), 4],
                                vec![sym("=="), sym("ht"), 7]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("ht"), 2],
                                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("haw")], 6]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hbw")], 6]],
                                    vec![sym("ret"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("call"),
                                            "rt_w1d_eq_bytes_raw",
                                            vec![sym("+"), sym("haw"), 14],
                                            sym("la"),
                                            vec![sym("+"), sym("hbw"), 14],
                                            sym("la")
                                        ],
                                        0
                                    ],
                                    vec![sym("ret"), 0]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("r"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_w1d_eq_rec", sym("ha"), sym("hb"), sym("nrem"), sym("slim")]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("!="), sym("r"), 1], vec![sym("ret"), sym("r")]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("ca"),
                    vec![
                        sym("load"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ca")], 1]],
                        16
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("cb"),
                    vec![
                        sym("load"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cb")], 1]],
                        16
                    ]
                ],
                vec![sym("set!"), sym("wa"), vec![sym("val->i64"), sym("ca")]],
                vec![sym("set!"), sym("wb"), vec![sym("val->i64"), sym("cb")]],
                vec![sym("set!"), sym("ta"), vec![sym("and"), sym("wa"), 7]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wa"), sym("wb")],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("ta"), 1], vec![sym("!="), sym("ta"), 5]],
                            vec![sym("ret"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("tailcall"), "rt_w1d_eq_self_fast", sym("wa")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("sk"), sym("i64"), vec![sym("call"), "rt_w1d_eq_self_kind", sym("wa")]]],
                            vec![sym("if"), vec![sym("=="), sym("sk"), 0], vec![sym("ret"), 1]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sk"), 2],
                                vec![
                                    sym("ret"),
                                    vec![sym("if"), vec![sym("=="), vec![sym("call"), "rt_w1d_has_nan", sym("wa")], 0], 1, 0]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("ta"), vec![sym("and"), sym("wb"), 7]],
                        vec![sym("=="), sym("ta"), 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("continue")]
            ]
        ]
    ]
}

/// Piece 2 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
fn xa_air_rt_w1d_eq_rec_piece_2() -> Val {
    vec![
        sym("let*"),
        vec![
            vec![sym("pa_i"), sym("i64"), vec![sym("-"), sym("wa"), 5]],
            vec![sym("pb_i"), sym("i64"), vec![sym("-"), sym("wb"), 5]],
            vec![sym("hdra"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 0]],
            vec![sym("hdrb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 0]],
            vec![sym("suba"), sym("i64"), vec![sym("and"), sym("hdra"), 248]],
            vec![sym("subb"), sym("i64"), vec![sym("and"), sym("hdrb"), 248]]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("suba"), sym("subb")],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("suba"), 152], vec![sym("=="), sym("subb"), 104]],
                    vec![sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 1, sym("nrem"), sym("slim")]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("suba"), 104], vec![sym("=="), sym("subb"), 152]],
                    vec![sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 1, sym("nrem"), sym("slim")]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("suba"), 120], vec![sym("=="), sym("subb"), 104]],
                    vec![sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 0, sym("nrem"), sym("slim")]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("suba"), 104], vec![sym("=="), sym("subb"), 120]],
                    vec![sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 0, sym("nrem"), sym("slim")]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("suba"), 72],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]
                    ],
                    1,
                    0
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("suba"), 216],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![
                        sym("f=="),
                        vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pa_i")], 8],
                        vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pb_i")], 8]
                    ],
                    1,
                    0
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("suba"), 200],
            vec![
                sym("let"),
                vec![
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 24]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 24]]
                ],
                vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bsa"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                        vec![sym("bsb"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pb_i")], 8]],
                        vec![
                            sym("oa"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bsa")], 2], 16],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 16]
                            ]
                        ],
                        vec![
                            sym("ob"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bsb")], 2], 16],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 16]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_eq_bytes", sym("oa"), sym("ob"), sym("la")]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("suba"), 168],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ca_cnt"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]
                    ],
                    vec![
                        sym("cb_cnt"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("ca_cnt"), sym("cb_cnt")], vec![sym("ret"), 0]],
                vec![sym("if"), vec![sym("=="), sym("ca_cnt"), 0], vec![sym("ret"), 1]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("rem"), 2],
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("slim"), 0],
                            vec![sym("u<="), vec![sym("fp-get")], sym("slim")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("rem"), 1], 0],
                        vec![sym("ret"), 2],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_depth"], vec![sym("ret"), 0]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_hnode_eq_sb",
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pa_i")], 16],
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pb_i")], 16],
                        sym("nrem"),
                        sym("slim")
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1d_hnode_eq",
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pa_i")], 16],
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("pb_i")], 16],
                    sym("nrem"),
                    sym("slim")
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("suba"), 104],
            vec![
                sym("let"),
                vec![
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                vec![sym("if"), vec![sym("=="), sym("la"), 0], vec![sym("ret"), 1]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<"), sym("rem"), 2],
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("slim"), 0],
                            vec![sym("u<="), vec![sym("fp-get")], sym("slim")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("rem"), 1], 0],
                        vec![sym("ret"), 2],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_depth"], vec![sym("ret"), 0]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("la"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("k"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("la")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("ea"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ca")], 5]],
                                        sym("k"),
                                        8,
                                        16
                                    ]
                                ],
                                vec![
                                    sym("eb"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cb")], 5]],
                                        sym("k"),
                                        8,
                                        16
                                    ]
                                ],
                                vec![sym("eaw"), sym("i64"), vec![sym("val->i64"), sym("ea")]],
                                vec![sym("ebw"), sym("i64"), vec![sym("val->i64"), sym("eb")]],
                                vec![sym("et"), sym("i64"), vec![sym("and"), sym("eaw"), 7]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("eaw"), sym("ebw")],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("et"), 1], vec![sym("=="), sym("et"), 5]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("r"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                                    vec![sym("call"), "rt_w1d_eq_self_fast", sym("eaw")],
                                                    vec![sym("call"), "rt_w1d_eq_rec", sym("ea"), sym("eb"), sym("nrem"), sym("slim")]
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("!="), sym("r"), 1], vec![sym("ret"), sym("r")]]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("!="), sym("et"), vec![sym("and"), sym("ebw"), 7]],
                                            vec![sym("=="), sym("et"), 0],
                                            vec![sym("=="), sym("et"), 3],
                                            vec![sym("=="), sym("et"), 4],
                                            vec![sym("=="), sym("et"), 7]
                                        ],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), sym("et"), 2],
                                            vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("eaw")], 6]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ebw")], 6]],
                                                vec![sym("ret"), 0]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("=="),
                                                    vec![
                                                        sym("call"),
                                                        "rt_w1d_eq_bytes_raw",
                                                        vec![sym("+"), sym("eaw"), 14],
                                                        sym("la"),
                                                        vec![sym("+"), sym("ebw"), 14],
                                                        sym("la")
                                                    ],
                                                    0
                                                ],
                                                vec![sym("ret"), 0]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("r"),
                                                    sym("i64"),
                                                    vec![sym("call"), "rt_w1d_eq_rec", sym("ea"), sym("eb"), sym("nrem"), sym("slim")]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("!="), sym("r"), 1], vec![sym("ret"), sym("r")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("suba"), 136],
            vec![
                sym("let"),
                vec![
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                vec![
                    sym("tailcall"),
                    "rt_w1d_eq_bytes",
                    vec![sym("+"), sym("pa_i"), 16],
                    vec![sym("+"), sym("pb_i"), 16],
                    vec![sym("shl"), sym("la"), 3]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("suba"), 56],
            vec![
                sym("let"),
                vec![
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("la"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("k"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("la")],
                        vec![
                            sym("if"),
                            vec![
                                sym("not"),
                                vec![
                                    sym("f=="),
                                    vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pa_i")], sym("k"), 8, 16],
                                    vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pb_i")], sym("k"), 8, 16]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("suba"), 88],
            vec![
                sym("let"),
                vec![
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("la"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("k"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("la")],
                        vec![
                            sym("if"),
                            vec![
                                sym("not"),
                                vec![
                                    sym("f=="),
                                    vec![
                                        sym("f32->f64"),
                                        vec![sym("loadx"), sym("f32"), vec![sym("i64->ptr"), sym("pa_i")], sym("k"), 4, 16]
                                    ],
                                    vec![
                                        sym("f32->f64"),
                                        vec![sym("loadx"), sym("f32"), vec![sym("i64->ptr"), sym("pb_i")], sym("k"), 4, 16]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("suba"), 184],
            vec![
                sym("let"),
                vec![
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                vec![
                    sym("tailcall"),
                    "rt_w1d_eq_bytes",
                    vec![sym("+"), vec![sym("-"), sym("wa"), 5], 16],
                    vec![sym("+"), vec![sym("-"), sym("wb"), 5], 16],
                    vec![sym("*"), sym("la"), 4]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("suba"), 248],
            vec![
                sym("let"),
                vec![
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]]
                ],
                vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                vec![
                    sym("tailcall"),
                    "rt_w1d_eq_bytes",
                    vec![sym("+"), vec![sym("-"), sym("wa"), 5], 16],
                    vec![sym("+"), vec![sym("-"), sym("wb"), 5], 16],
                    sym("la")
                ]
            ]
        ]
    ]
}

/// Piece 3 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
fn xa_air_rt_w1d_eq_rec_piece_3() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("suba"), 120], vec![sym("=="), sym("suba"), 152]],
            vec![
                sym("progn"),
                vec![sym("if"), vec![sym("!="), sym("hdra"), sym("hdrb")], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("wa"), sym("wb")],
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("rem"), 2],
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("slim"), 0],
                                vec![sym("u<="), vec![sym("fp-get")], sym("slim")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("rem"), 1], 0],
                        vec![sym("ret"), 2],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_depth"], vec![sym("ret"), 0]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdra"), 8], 16], 3]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("n"), 1]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("s0a"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ca")], 5]],
                                    8
                                ]
                            ],
                            vec![
                                sym("s0b"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cb")], 5]],
                                    8
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("val->i64"), sym("s0a")], vec![sym("val->i64"), sym("s0b")]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("r"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_w1d_eq_rec", sym("s0a"), sym("s0b"), sym("nrem"), sym("slim")]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("!="), sym("r"), 1], vec![sym("ret"), sym("r")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("k"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("n")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("pa_c"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("ca")], 5]],
                                    vec![sym("pb_c"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("cb")], 5]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("suba"), 120],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("not"),
                                            vec![
                                                sym("f=="),
                                                vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pa_c")], sym("k"), 8, 16],
                                                vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("pb_c")], sym("k"), 8, 16]
                                            ]
                                        ],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pa_c")], sym("k"), 8, 16],
                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pb_c")], sym("k"), 8, 16]
                                        ],
                                        vec![sym("ret"), 0]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), 1]
                    ]
                ]
            ]
        ]
    ]
}

/// Piece 4 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
// local
fn xa_air_rt_w1d_eq_rec_piece_4() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), sym("ta"), 2],
            vec![
                sym("let*"),
                vec![
                    vec![sym("oa"), sym("i64"), vec![sym("-"), sym("wa"), 2]],
                    vec![sym("ob"), sym("i64"), vec![sym("-"), sym("wb"), 2]],
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oa")], 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob")], 8]]
                ],
                vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_eq_bytes",
                        vec![sym("+"), sym("oa"), 16],
                        vec![sym("+"), sym("ob"), 16],
                        sym("la")
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_eq_bytes_raw",
                        vec![sym("+"), sym("oa"), 16],
                        sym("la"),
                        vec![sym("+"), sym("ob"), 16],
                        sym("lb")
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ta"), 6],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pa_i"), sym("i64"), vec![sym("-"), sym("wa"), 6]],
                    vec![sym("pb_i"), sym("i64"), vec![sym("-"), sym("wb"), 6]],
                    vec![sym("sa"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 8]],
                    vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 8]],
                    vec![sym("na"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa_i")], 16]],
                    vec![sym("nb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pb_i")], 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("!="), sym("sa"), sym("sb")], vec![sym("!="), sym("na"), sym("nb")]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("na"), 8],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("shr"), sym("na"), 3]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("k"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("na")],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pa_i")], sym("k"), 4, 24]
                                ],
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pb_i")], sym("k"), 4, 24]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![sym("ret"), 0]
    ]
}

/// Rebuilds the oversized `rt_w1d_eq_rec` routine form from inline quoted heads and same-shard
/// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
fn xa_air_rt_w1d_eq_rec_form() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            vec![
                sym("routine"),
                "rt_w1d_eq_rec",
                vec![
                    vec![sym("a"), sym("val")],
                    vec![sym("b"), sym("val")],
                    vec![sym("rem"), sym("i64")],
                    vec![sym("slim"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")]
            ],
            vec![
                xa_air_rt_w1d_concat(
                    vec![
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("wa0"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                                vec![sym("wb0"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                                vec![sym("ta0"), sym("i64"), vec![sym("and"), sym("wa0"), 7]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("wa0"), sym("wb0")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("ta0"), 1], vec![sym("!="), sym("ta0"), 5]],
                                        vec![sym("ret"), 1]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                        vec![sym("tailcall"), "rt_w1d_eq_self_fast", sym("wa0")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("sk"), sym("i64"), vec![sym("call"), "rt_w1d_eq_self_kind", sym("wa0")]]],
                                        vec![sym("if"), vec![sym("=="), sym("sk"), 0], vec![sym("ret"), 1]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sk"), 2],
                                            vec![
                                                sym("ret"),
                                                vec![sym("if"), vec![sym("=="), vec![sym("call"), "rt_w1d_has_nan", sym("wa0")], 0], 1, 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), sym("ta0"), vec![sym("and"), sym("wb0"), 7]],
                                    vec![sym("=="), sym("ta0"), 0]
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            xa_air_rt_w1d_concat(
                                vec![
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("ca"), sym("val"), sym("a")],
                                            vec![sym("cb"), sym("val"), sym("b")],
                                            vec![sym("wa"), sym("i64"), sym("wa0")],
                                            vec![sym("wb"), sym("i64"), sym("wb0")],
                                            vec![sym("ta"), sym("i64"), sym("ta0")],
                                            vec![sym("nrem"), sym("i64"), vec![sym("-"), sym("rem"), 2]]
                                        ]
                                    ],
                                    vec![
                                        xa_air_rt_w1d_concat(
                                            vec![
                                                xa_air_rt_w1d_eq_rec_piece_1(),
                                                vec![
                                                    xa_air_rt_w1d_concat(
                                                        vec![
                                                            vec![sym("if"), vec![sym("=="), sym("ta"), 5]],
                                                            vec![xa_air_rt_w1d_concat(vec![xa_air_rt_w1d_eq_rec_piece_2(), xa_air_rt_w1d_eq_rec_piece_3()])]
                                                        ]
                                                    )
                                                ],
                                                xa_air_rt_w1d_eq_rec_piece_4()
                                            ]
                                        )
                                    ],
                                    vec![vec![sym("ret"), 0]]
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    )
}

/// Part 4 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_equal_slow` .. `rt_b_put` (6 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_equal_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("s0"), sym("i64"), vec![sym("tc-load"), sym("stack-limit")]],
                    vec![sym("slim"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("s0"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("act"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122888]],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("act"), 0],
                            vec![sym("set!"), sym("slim"), sym("s0")],
                            vec![
                                sym("let"),
                                vec![vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 40]]],
                                vec![
                                    sym("set!"),
                                    sym("slim"),
                                    vec![sym("if"), vec![sym("!="), sym("sb"), 0], vec![sym("+"), sym("sb"), 20480], sym("s0")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), 1024, sym("slim")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_equal_bool",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                    vec![sym("ta"), sym("i64"), vec![sym("and"), sym("wa"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wa"), sym("wb")],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("ta"), 1], vec![sym("!="), sym("ta"), 5]],
                            vec![sym("ret"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("tailcall"), "rt_w1d_eq_self_fast", sym("wa")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ta"), 5],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sub"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], -5], 248]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("sub"), 216],
                                        vec![sym("!="), sym("sub"), 104],
                                        vec![sym("!="), sym("sub"), 168],
                                        vec![sym("!="), sym("sub"), 56],
                                        vec![sym("!="), sym("sub"), 88],
                                        vec![sym("!="), sym("sub"), 120]
                                    ],
                                    vec![sym("ret"), 1]
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_equal_slow", sym("a"), sym("b")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("ta"), vec![sym("and"), sym("wb"), 7]],
                        vec![sym("=="), sym("ta"), 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ta"), 2],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("let"),
                            vec![vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 6]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 6]],
                                vec![sym("ret"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("la"), 16],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("la"), 8],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("=="),
                                                    vec![
                                                        sym("or"),
                                                        vec![
                                                            sym("xor"),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 14],
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 14]
                                                        ],
                                                        vec![
                                                            sym("xor"),
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("la")]], 6],
                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("la")]], 6]
                                                        ]
                                                    ],
                                                    0
                                                ],
                                                1,
                                                0
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("la"), 4],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("=="),
                                                    vec![
                                                        sym("or"),
                                                        vec![
                                                            sym("xor"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("wa")], 14]],
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("wb")], 14]]
                                                        ],
                                                        vec![
                                                            sym("xor"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("la")]], 10]
                                                            ],
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("la")]], 10]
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
                                    vec![sym("if"), vec![sym("=="), sym("la"), 0], vec![sym("ret"), 1]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("wa")], 14]],
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("wb")], 14]]
                                        ],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("la")]], 13]
                                            ],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), sym("la")]], 13]
                                            ]
                                        ],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), sym("la"), 3],
                                            vec![
                                                sym("!="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("wa")], 15]],
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("wb")], 15]]
                                            ]
                                        ],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![sym("ret"), 1]
                                ]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_eq_bytes_raw",
                                vec![sym("+"), sym("wa"), 14],
                                sym("la"),
                                vec![sym("+"), sym("wb"), 14],
                                sym("la")
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("ta"), 3],
                        vec![sym("=="), sym("ta"), 4],
                        vec![sym("=="), sym("ta"), 7]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("tailcall"), "rt_w1d_equal_slow", sym("a"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_len",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), vec![sym("i64->val"), 0]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![sym("tailcall"), "rt_b_string_length", sym("v")]
                ],
                vec![sym("if"), vec![sym("=="), sym("tg"), 1], vec![sym("tailcall"), "rt_b_length", sym("v")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("vp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]],
                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("vp"), 0]],
                            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![sym("=="), sym("sub"), 168],
                                vec![sym("=="), sym("sub"), 136],
                                vec![sym("=="), sym("sub"), 56],
                                vec![sym("=="), sym("sub"), 88],
                                vec![sym("=="), sym("sub"), 184],
                                vec![sym("=="), sym("sub"), 248]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("load"), sym("i64"), sym("vp"), 8], 3]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 200],
                            vec![
                                sym("ret"),
                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("load"), sym("i64"), sym("vp"), 24], 3]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8]]]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_len_type_val", sym("v")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_raws_at",
            vec![vec![sym("col"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("is_i64"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("hdr"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("col")], 5]],
                            0
                        ]
                    ],
                    vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8], 3]],
                    vec![sym("i"), sym("i64"), vec![sym("call"), "rt_w1d_idx_bounds", sym("idx"), sym("n")]],
                    vec![sym("oc"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("col")], 5]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("i"), 0],
                    vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("oc")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("is_i64"), 0],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_i64_to_val",
                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_f64_box",
                        vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_at",
            vec![vec![sym("col"), sym("val")], vec![sym("idx"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("col")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![sym("tailcall"), "rt_b_char_code_at", sym("col"), sym("idx")]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tg"), 1], vec![sym("=="), sym("w"), 7]],
                    vec![sym("tailcall"), "rt_b_nth", sym("idx"), sym("col")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sub"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                    248
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 104],
                            vec![sym("tailcall"), "rt_b_vec_ref", sym("col"), sym("idx")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 120],
                            vec![sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 152],
                            vec![sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 200],
                            vec![sym("tailcall"), "rt_b_slice_ref", sym("col"), sym("idx")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 136],
                            vec![sym("tailcall"), "rt_b_i64_vec_ref", sym("col"), sym("idx")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 56],
                            vec![sym("tailcall"), "rt_b_f64_vec_ref", sym("col"), sym("idx")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 88],
                            vec![sym("tailcall"), "rt_b_f32_vec_ref", sym("col"), sym("idx")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 184],
                            vec![sym("tailcall"), "rt_b_i32_vec_ref", sym("col"), sym("idx")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 248],
                            vec![sym("tailcall"), "rt_b_u8_vec_ref", sym("col"), sym("idx")]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_expects_val", vec![sym("data"), "rt_d_ef_at"], sym("w")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_put",
            vec![vec![sym("col"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("col")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sub"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                    248
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 168],
                            vec![sym("tailcall"), "rt_w1d_map_put_unchecked", sym("col"), sym("k"), sym("v")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![sym("=="), sym("sub"), 120],
                                vec![sym("=="), sym("sub"), 152]
                            ],
                            vec![sym("tailcall"), "rt_b_vec_set", sym("col"), sym("k"), sym("v")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 136],
                            vec![sym("tailcall"), "rt_b_i64_vec_set", sym("col"), sym("k"), sym("v")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 56],
                            vec![sym("tailcall"), "rt_b_f64_vec_set", sym("col"), sym("k"), sym("v")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 88],
                            vec![sym("tailcall"), "rt_b_f32_vec_set", sym("col"), sym("k"), sym("v")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 184],
                            vec![sym("tailcall"), "rt_b_i32_vec_set", sym("col"), sym("k"), sym("v")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 248],
                            vec![sym("tailcall"), "rt_b_u8_vec_set", sym("col"), sym("k"), sym("v")]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_expects_val", vec![sym("data"), "rt_d_ef_put"], sym("w")]
            ]
        ]
    ]
}

/// Part 5 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_b_vec_ref` .. `rt_w1d_substring_clamp` (9 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_vec_ref",
            vec![vec![sym("v"), sym("val")], vec![sym("idx"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wv"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_expects_val", vec![sym("data"), "rt_d_ef_vref"], sym("wv")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sub"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv")], -5], 248]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 104],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv")], 3]],
                                    vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u>="), sym("i"), sym("n")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("i"), 0],
                                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("n")]]
                                        ],
                                        vec![sym("if"), vec![sym("u>="), sym("i"), sym("n")], vec![sym("tailcall"), "rt_prim_oob_val"]]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("wv")], sym("i"), 8, 11]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 120],
                        vec![sym("tailcall"), "rt_vec_ref_raw", sym("v"), sym("idx"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 152],
                        vec![sym("tailcall"), "rt_vec_ref_raw", sym("v"), sym("idx"), 1]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_expects_val", vec![sym("data"), "rt_d_ef_vref"], sym("wv")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_vec_len",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5]],
                        vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 104],
                        vec![
                            sym("ret"),
                            vec![
                                sym("fix-word"),
                                vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 3], 3]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8]]]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_char_code_at",
            vec![vec![sym("s"), sym("val")], vec![sym("idx"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                        vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("i"), sym("slen")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("i"), 0],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("slen")]]
                            ],
                            vec![sym("if"), vec![sym("u>="), sym("i"), sym("slen")], vec![sym("tailcall"), "rt_prim_oob_val"]]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![
                            sym("fix-word"),
                            vec![
                                sym("shl"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ws")], vec![sym("+"), 14, sym("i")]]
                                ],
                                3
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_string_ref",
            vec![vec![sym("s"), sym("val")], vec![sym("idx"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                        vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("i"), sym("slen")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("i"), 0],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("slen")]]
                            ],
                            vec![sym("if"), vec![sym("u>="), sym("i"), sym("slen")], vec![sym("tailcall"), "rt_prim_oob_val"]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ws")], vec![sym("+"), 14, sym("i")]]
                                ]
                            ],
                            vec![sym("tbl"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_byte_strs"]]]
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("tbl"), vec![sym("*"), sym("b"), 24]], 2]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_str_copy_finish",
            vec![vec![sym("cur"), sym("i64")], vec![sym("src"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>="), sym("n"), 64],
                vec![
                    sym("impl"),
                    vec![
                        sym("x86-64"),
                        vec![sym("call-void"), "rt_w1f_u8_copy_avx", vec![sym("+"), sym("cur"), 16], sym("src"), sym("n")]
                    ],
                    vec![
                        sym("aarch64"),
                        vec![sym("call-void"), "rt_w1f_u8_copy_avx", vec![sym("+"), sym("cur"), 16], sym("src"), sym("n")]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]],
                            vec![sym("i64->ptr"), sym("src")],
                            sym("n")
                        ]
                    ]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]],
                    vec![sym("i64->ptr"), sym("src")],
                    sym("n")
                ]
            ],
            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
        ],
        vec![
            sym("routine"),
            "rt_w1d_substring_slow",
            vec![vec![sym("s"), sym("val")], vec![sym("si"), sym("i64")], vec![sym("sub_len"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc_any", sym("sub_len")]],
                    vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                    vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("sub_len"), 64],
                    vec![
                        sym("impl"),
                        vec![
                            sym("x86-64"),
                            vec![
                                sym("call-void"),
                                "rt_w1f_u8_copy_avx",
                                vec![sym("+"), sym("oo"), 16],
                                vec![sym("+"), vec![sym("+"), sym("os"), 16], sym("si")],
                                sym("sub_len")
                            ]
                        ],
                        vec![
                            sym("aarch64"),
                            vec![
                                sym("call-void"),
                                "rt_w1f_u8_copy_avx",
                                vec![sym("+"), sym("oo"), 16],
                                vec![sym("+"), vec![sym("+"), sym("os"), 16], sym("si")],
                                sym("sub_len")
                            ]
                        ],
                        vec![
                            sym("portable"),
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("os"), 16], sym("si")]],
                                sym("sub_len")
                            ]
                        ]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("os"), 16], sym("si")]],
                        sym("sub_len")
                    ]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_substring_sb",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")], vec![sym("end"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                    vec![sym("si"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("start")], 3]],
                    vec![sym("ei"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("end")], 3]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("si"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), sym("slen")]],
                        vec![sym("if"), vec![sym("<"), sym("si"), 0], vec![sym("set!"), sym("si"), 0]]
                    ]
                ],
                vec![sym("if"), vec![sym(">"), sym("si"), sym("slen")], vec![sym("set!"), sym("si"), sym("slen")]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("ei"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("ei"), vec![sym("+"), sym("ei"), sym("slen")]],
                        vec![sym("if"), vec![sym("<"), sym("ei"), 0], vec![sym("set!"), sym("ei"), 0]]
                    ]
                ],
                vec![sym("if"), vec![sym(">"), sym("ei"), sym("slen")], vec![sym("set!"), sym("ei"), sym("slen")]],
                vec![
                    sym("let"),
                    vec![vec![sym("sub_len"), sym("i64"), vec![sym("-"), sym("ei"), sym("si")]]],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("sub_len"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                            vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("sub_len"), 6]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub_len"), 1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("b"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), vec![sym("val->i64"), sym("s")]],
                                            vec![sym("+"), 14, sym("si")]
                                        ]
                                    ]
                                ],
                                vec![sym("tbl"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_byte_strs"]]]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("tbl"), vec![sym("*"), sym("b"), 24]], 2]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("si"), 0], vec![sym("=="), sym("sub_len"), sym("slen")]],
                        vec![sym("ret"), sym("s")]
                    ],
                    vec![sym("tailcall"), "rt_w1d_substring_slow", sym("s"), sym("si"), sym("sub_len")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_str_copy_med",
            vec![vec![sym("cur"), sym("i64")], vec![sym("src"), sym("i64")], vec![sym("len"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("src")]]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("dp"),
                    0,
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 0]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("dp"),
                    16,
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 16]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("dp"),
                    vec![sym("-"), sym("len"), 32],
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("len"), 32]]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("dp"),
                    vec![sym("-"), sym("len"), 16],
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("len"), 16]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_substring_clamp",
            vec![
                vec![sym("ws"), sym("i64")],
                vec![sym("si_in"), sym("i64")],
                vec![sym("ei_in"), sym("i64")],
                vec![sym("slen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("si"), sym("i64"), sym("si_in")], vec![sym("ei"), sym("i64"), sym("ei_in")]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("si"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), sym("slen")]],
                        vec![sym("if"), vec![sym("<"), sym("si"), 0], vec![sym("set!"), sym("si"), 0]]
                    ]
                ],
                vec![sym("if"), vec![sym(">"), sym("si"), sym("slen")], vec![sym("set!"), sym("si"), sym("slen")]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("ei"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("ei"), vec![sym("+"), sym("ei"), sym("slen")]],
                        vec![sym("if"), vec![sym("<"), sym("ei"), 0], vec![sym("set!"), sym("ei"), 0]]
                    ]
                ],
                vec![sym("if"), vec![sym(">"), sym("ei"), sym("slen")], vec![sym("set!"), sym("ei"), sym("slen")]],
                vec![
                    sym("let"),
                    vec![vec![sym("sub_len"), sym("i64"), vec![sym("-"), sym("ei"), sym("si")]]],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("sub_len"), 0],
                        vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub_len"), 1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("b"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ws")], vec![sym("+"), 14, sym("si")]]
                                    ]
                                ],
                                vec![sym("tbl"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_byte_strs"]]]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("tbl"), vec![sym("*"), sym("b"), 24]], 2]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("si"), 0], vec![sym("=="), sym("sub_len"), sym("slen")]],
                        vec![sym("ret"), vec![sym("i64->val"), sym("ws")]]
                    ],
                    vec![sym("tailcall"), "rt_w1d_substring_alloc", sym("ws"), sym("si"), sym("sub_len")]
                ]
            ]
        ]
    ]
}

/// Part 6 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_substring_alloc` .. `rt_w1d_str_append2_copy_long` (5 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_substring_alloc",
            vec![vec![sym("ws"), sym("i64")], vec![sym("si"), sym("i64")], vec![sym("sub_len"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("sub_len"), 24], -8]],
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_substring_slow",
                        vec![sym("i64->val"), sym("ws")],
                        sym("si"),
                        sym("sub_len")
                    ]
                ],
                vec![sym("hp-set"), sym("nxt")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nxt")], -8, 0],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("cur")],
                    0,
                    vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("sub_len")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("+"), sym("ws"), sym("si")]]],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("sub_len"), 16],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("sub_len"), 8],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("cur")],
                                    16,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 14]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("sub_len")]],
                                    8,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("sub_len")]], 6]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>="), sym("sub_len"), 4],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), sym("cur")],
                                        16,
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("w")], 14]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("sub_len")]],
                                        12,
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("sub_len")]], 10]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i16"),
                                        vec![sym("i64->ptr"), sym("cur")],
                                        16,
                                        vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("w")], 14]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i16"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("sub_len")]],
                                        14,
                                        vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("sub_len")]], 12]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("sub_len"), 32],
                        vec![
                            sym("progn"),
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                vec![sym("i64->ptr"), sym("cur")],
                                16,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], vec![sym("i64->ptr"), sym("w")], 14]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("sub_len")]],
                                0,
                                vec![
                                    sym("vload"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("sub_len")]],
                                    -2
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("sub_len"), 64],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_str_copy_finish",
                            sym("cur"),
                            vec![sym("+"), sym("w"), 14],
                            sym("sub_len")
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_str_copy_med",
                            sym("cur"),
                            vec![sym("+"), sym("w"), 14],
                            sym("sub_len")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_substring",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")], vec![sym("end"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("w1"), sym("i64"), vec![sym("val->i64"), sym("start")]],
                    vec![sym("w2"), sym("i64"), vec![sym("val->i64"), sym("end")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("xor"), sym("ws"), 2], vec![sym("or"), sym("w1"), sym("w2")]],
                            7
                        ],
                        0
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                        vec![sym("tailcall"), "rt_w1d_err_not_str_val"],
                        vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_substring_sb",
                        vec![sym("i64->val"), sym("ws")],
                        vec![sym("i64->val"), sym("w1")],
                        vec![sym("i64->val"), sym("w2")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                        vec![sym("si"), sym("i64"), vec![sym("sar"), sym("w1"), 3]],
                        vec![sym("ei"), sym("i64"), vec![sym("sar"), sym("w2"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("u>"), sym("si"), sym("slen")], vec![sym("u>"), sym("ei"), sym("slen")]],
                        vec![sym("tailcall"), "rt_w1d_substring_clamp", sym("ws"), sym("si"), sym("ei"), sym("slen")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sub_len"), sym("i64"), vec![sym("-"), sym("ei"), sym("si")]]],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("sub_len"), 0],
                            vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub_len"), 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("b"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ws")], vec![sym("+"), 14, sym("si")]]
                                        ]
                                    ],
                                    vec![sym("tbl"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_byte_strs"]]]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("tbl"), vec![sym("*"), sym("b"), 24]], 2]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub_len"), sym("slen")],
                            vec![sym("ret"), vec![sym("i64->val"), sym("ws")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("sub_len"), 32],
                            vec![sym("tailcall"), "rt_w1d_substring_alloc", sym("ws"), sym("si"), sym("sub_len")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("sub_len"), 24], -8]],
                                vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                                vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_substring_slow",
                                    vec![sym("i64->val"), sym("ws")],
                                    sym("si"),
                                    sym("sub_len")
                                ]
                            ],
                            vec![sym("hp-set"), sym("nxt")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nxt")], -8, 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("cur")],
                                0,
                                vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("sub_len")],
                            vec![
                                sym("let"),
                                vec![vec![sym("w"), sym("i64"), vec![sym("+"), sym("ws"), sym("si")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("sub_len"), 16],
                                    vec![
                                        sym("if"),
                                        vec![sym("u>="), sym("sub_len"), 8],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("cur")],
                                                16,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 14]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("sub_len")]],
                                                8,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("sub_len")]], 6]
                                            ],
                                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("u>="), sym("sub_len"), 4],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("store"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), sym("cur")],
                                                    16,
                                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("w")], 14]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("sub_len")]],
                                                    12,
                                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("sub_len")]], 10]
                                                ],
                                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("store"),
                                                    sym("i16"),
                                                    vec![sym("i64->ptr"), sym("cur")],
                                                    16,
                                                    vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("w")], 14]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i16"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("sub_len")]],
                                                    14,
                                                    vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("sub_len")]], 12]
                                                ],
                                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("i64->ptr"), sym("cur")],
                                    16,
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], vec![sym("i64->ptr"), sym("w")], 14]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("sub_len")]],
                                    0,
                                    vec![
                                        sym("vload"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("sub_len")]],
                                        -2
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_str_append2_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("la"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("a")]], 6]
                    ],
                    vec![
                        sym("lb"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 6]
                    ],
                    vec![
                        sym("out"),
                        sym("val"),
                        vec![sym("call"), "rt_str_alloc", vec![sym("+"), sym("la"), sym("lb")]]
                    ],
                    vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                    vec![sym("oa"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 2]],
                    vec![sym("ob"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 2]]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                    vec![sym("i64->ptr"), vec![sym("+"), sym("oa"), 16]],
                    sym("la")
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("oo"), 16], sym("la")]],
                    vec![sym("i64->ptr"), vec![sym("+"), sym("ob"), 16]],
                    sym("lb")
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_str_append2_sb",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("la"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("a")]], 6]
                    ],
                    vec![
                        sym("lb"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 6]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("la"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1d_sb_charge", 1], vec![sym("ret"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("lb"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w1d_sb_charge", 1], vec![sym("ret"), sym("a")]]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), sym("la"), sym("lb")], 6]]
                ],
                vec![sym("tailcall"), "rt_w1d_str_append2_slow", sym("a"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_str_append2_copy_long",
            vec![
                vec![sym("cur"), sym("i64")],
                vec![sym("wa"), sym("i64")],
                vec![sym("wb"), sym("i64")],
                vec![sym("la"), sym("i64")],
                vec![sym("lb"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]],
                vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), 14]],
                sym("la")
            ],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("cur"), 16], sym("la")]],
                vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), 14]],
                sym("lb")
            ],
            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
        ]
    ]
}

/// Part 7 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_str_append2_fill` .. `rt_w1d_str_append_fill` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_07() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_str_append2_fill",
            vec![
                vec![sym("cur"), sym("i64")],
                vec![sym("wa"), sym("i64")],
                vec![sym("wb"), sym("i64")],
                vec![sym("la"), sym("i64")],
                vec![sym("lb"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("da"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]]],
                    vec![sym("sa"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), 14]]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("la"), 8],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("la"), 16],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("da"), 0, vec![sym("load"), sym("i64"), sym("sa"), 0]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("da"),
                                vec![sym("-"), sym("la"), 8],
                                vec![sym("load"), sym("i64"), sym("sa"), vec![sym("-"), sym("la"), 8]]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("da"), 0, vec![sym("load"), sym("i64"), sym("sa"), 0]],
                            vec![sym("store"), sym("i64"), sym("da"), 8, vec![sym("load"), sym("i64"), sym("sa"), 8]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("da"),
                                vec![sym("-"), sym("la"), 16],
                                vec![sym("load"), sym("i64"), sym("sa"), vec![sym("-"), sym("la"), 16]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("da"),
                                vec![sym("-"), sym("la"), 8],
                                vec![sym("load"), sym("i64"), sym("sa"), vec![sym("-"), sym("la"), 8]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("la"), 4],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i32"), sym("da"), 0, vec![sym("load"), sym("i32"), sym("sa"), 0]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("da"),
                                vec![sym("-"), sym("la"), 4],
                                vec![sym("load"), sym("i32"), sym("sa"), vec![sym("-"), sym("la"), 4]]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i8"), sym("da"), 0, vec![sym("load"), sym("i8"), sym("sa"), 0]],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("la"), 1],
                                vec![sym("store"), sym("i8"), sym("da"), 1, vec![sym("load"), sym("i8"), sym("sa"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("la"), 2],
                                vec![sym("store"), sym("i8"), sym("da"), 2, vec![sym("load"), sym("i8"), sym("sa"), 2]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("db"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("cur"), 16], sym("la")]]
                    ],
                    vec![sym("sb"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), 14]]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("lb"), 8],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("lb"), 16],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("db"), 0, vec![sym("load"), sym("i64"), sym("sb"), 0]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("db"),
                                vec![sym("-"), sym("lb"), 8],
                                vec![sym("load"), sym("i64"), sym("sb"), vec![sym("-"), sym("lb"), 8]]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("db"), 0, vec![sym("load"), sym("i64"), sym("sb"), 0]],
                            vec![sym("store"), sym("i64"), sym("db"), 8, vec![sym("load"), sym("i64"), sym("sb"), 8]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("db"),
                                vec![sym("-"), sym("lb"), 16],
                                vec![sym("load"), sym("i64"), sym("sb"), vec![sym("-"), sym("lb"), 16]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("db"),
                                vec![sym("-"), sym("lb"), 8],
                                vec![sym("load"), sym("i64"), sym("sb"), vec![sym("-"), sym("lb"), 8]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("lb"), 4],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i32"), sym("db"), 0, vec![sym("load"), sym("i32"), sym("sb"), 0]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("db"),
                                vec![sym("-"), sym("lb"), 4],
                                vec![sym("load"), sym("i32"), sym("sb"), vec![sym("-"), sym("lb"), 4]]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i8"), sym("db"), 0, vec![sym("load"), sym("i8"), sym("sb"), 0]],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("lb"), 1],
                                vec![sym("store"), sym("i8"), sym("db"), 1, vec![sym("load"), sym("i8"), sym("sb"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("lb"), 2],
                                vec![sym("store"), sym("i8"), sym("db"), 2, vec![sym("load"), sym("i8"), sym("sb"), 2]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
        ],
        vec![
            sym("routine"),
            "rt_str_append2",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wa"), 7], 2],
                        vec![sym("!="), vec![sym("and"), sym("wb"), 7], 2]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_str_append2_sb",
                        vec![sym("i64->val"), sym("wa")],
                        vec![sym("i64->val"), sym("wb")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 6]],
                        vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 6]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("la"), 0], vec![sym("ret"), vec![sym("i64->val"), sym("wb")]]],
                    vec![sym("if"), vec![sym("=="), sym("lb"), 0], vec![sym("ret"), vec![sym("i64->val"), sym("wa")]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("u>"), sym("la"), 67108864], vec![sym("u>"), sym("lb"), 67108864]],
                        vec![sym("tailcall"), "rt_err_str_big_val"]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("tot"), sym("i64"), vec![sym("+"), sym("la"), sym("lb")]]],
                        vec![sym("if"), vec![sym("u>"), sym("tot"), 67108864], vec![sym("tailcall"), "rt_err_str_big_val"]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("tot"), 24], -8]],
                                vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                                vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u<"), sym("nxt"), sym("cur")],
                                    vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_str_append2_slow",
                                    vec![sym("i64->val"), sym("wa")],
                                    vec![sym("i64->val"), sym("wb")]
                                ]
                            ],
                            vec![sym("hp-set"), sym("nxt")],
                            vec![
                                sym("let"),
                                vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("tot")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("pp"),
                                    vec![sym("+"), 16, sym("tot")],
                                    vec![sym("trunc"), sym("i8"), 0]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("lb2"), sym("i64"), vec![sym("-"), sym("tot"), sym("la")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("u>"), sym("la"), 32], vec![sym("u>"), sym("lb2"), 32]],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_str_append2_copy_long",
                                        sym("cur"),
                                        sym("wa"),
                                        sym("wb"),
                                        sym("la"),
                                        sym("lb2")
                                    ]
                                ],
                                vec![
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
        vec![
            sym("routine"),
            "rt_w1d_str_append_copy_long",
            vec![vec![sym("cur"), sym("i64")], vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("dst"), sym("i64"), vec![sym("+"), sym("cur"), 16]], vec![sym("j"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("argc")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ws"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("loadx"), sym("val"), sym("argv"), sym("j"), 8, 0]]
                            ],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("slen"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("dst")],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]],
                                    sym("slen")
                                ],
                                vec![sym("set!"), sym("dst"), vec![sym("+"), sym("dst"), sym("slen")]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_str_append_fill",
            vec![vec![sym("cur"), sym("i64")], vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dst"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]]],
                    vec![sym("j"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("argc")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ws"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("loadx"), sym("val"), sym("argv"), sym("j"), 8, 0]]
                            ],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("slen"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("slen"), 8],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("slen"), 16],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("o8"), sym("i64"), vec![sym("-"), sym("slen"), 8]]],
                                            vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o8"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("o8"), sym("i64"), vec![sym("-"), sym("slen"), 8]],
                                                vec![sym("o16"), sym("i64"), vec![sym("-"), sym("slen"), 16]]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                            vec![sym("store"), sym("i64"), sym("dst"), 8, vec![sym("load"), sym("i64"), sym("sp"), 8]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o16"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o16")]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o8"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("slen"), 4],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("o4"), sym("i64"), vec![sym("-"), sym("slen"), 4]]],
                                            vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("load"), sym("i32"), sym("sp"), 0]],
                                            vec![
                                                sym("store"),
                                                sym("i32"),
                                                sym("dst"),
                                                sym("o4"),
                                                vec![sym("load"), sym("i32"), sym("sp"), sym("o4")]
                                            ]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i8"), sym("dst"), 0, vec![sym("load"), sym("i8"), sym("sp"), 0]],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("slen"), 1],
                                                vec![sym("store"), sym("i8"), sym("dst"), 1, vec![sym("load"), sym("i8"), sym("sp"), 1]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("slen"), 2],
                                                vec![sym("store"), sym("i8"), sym("dst"), 2, vec![sym("load"), sym("i8"), sym("sp"), 2]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("dst"), vec![sym("ptr+"), sym("dst"), sym("slen")]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
            ]
        ]
    ]
}

/// Part 8 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_b_string_append` .. `rt_w1d_join_copy_long` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_08() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_string_append",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("tailcall"),
                    "rt_variadic_string_append",
                    vec![None],
                    sym("argc"),
                    vec![sym("ptr->i64"), sym("argv")]
                ]
            ],
            vec![sym("if"), vec![sym("<="), sym("argc"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
            vec![
                sym("if"),
                vec![sym("=="), sym("argc"), 1],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("s"), sym("val"), vec![sym("load"), sym("val"), sym("argv"), 0]],
                        vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                        vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                    ],
                    vec![sym("ret"), sym("s")]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("tot"), sym("i64"), 0],
                    vec![sym("big"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ws"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("loadx"), sym("val"), sym("argv"), sym("i"), 8, 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("argc"), 1030],
                                vec![sym("tailcall"), "rt_w1d_err_expects_val", vec![sym("data"), "rt_d_efs_sapp"], sym("ws")],
                                vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]],
                            vec![sym("if"), vec![sym("u>"), sym("slen"), 67108864], vec![sym("tailcall"), "rt_err_str_big_val"]],
                            vec![sym("if"), vec![sym("u>"), sym("slen"), 32], vec![sym("set!"), sym("big"), 1]],
                            vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), sym("slen")]],
                            vec![sym("if"), vec![sym("u>"), sym("tot"), 67108864], vec![sym("tailcall"), "rt_err_str_big_val"]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("if"), vec![sym("=="), sym("tot"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("tot"), 24], -8]],
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u<"), sym("nxt"), sym("cur")],
                            vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_variadic_string_append",
                            vec![None],
                            sym("argc"),
                            vec![sym("ptr->i64"), sym("argv")]
                        ]
                    ],
                    vec![sym("hp-set"), sym("nxt")],
                    vec![
                        sym("let"),
                        vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, sym("tot")],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("pp"),
                            vec![sym("+"), 16, sym("tot")],
                            vec![sym("trunc"), sym("i8"), 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("!="), sym("big"), 0], vec![sym("u>"), sym("tot"), 256]],
                        vec![sym("tailcall"), "rt_w1d_str_append_copy_long", sym("cur"), sym("argc"), sym("argv")]
                    ],
                    vec![sym("tailcall"), "rt_w1d_str_append_fill", sym("cur"), sym("argc"), sym("argv")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_string_join_slow",
            vec![vec![sym("lst"), sym("val")], vec![sym("sep"), sym("val")], vec![sym("tot"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("tot")]],
                    vec![
                        sym("dst"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                    ],
                    vec![sym("c2"), sym("val"), sym("lst")],
                    vec![
                        sym("seplen"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("sep")]], 6]
                    ],
                    vec![sym("fst"), sym("i64"), 1]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("c2")], 7], 1],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("fst"), 0], vec![sym(">"), sym("seplen"), 0]],
                        vec![
                            sym("progn"),
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), sym("dst")],
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("sep")], 14]],
                                sym("seplen")
                            ],
                            vec![sym("set!"), sym("dst"), vec![sym("+"), sym("dst"), sym("seplen")]]
                        ]
                    ],
                    vec![sym("set!"), sym("fst"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("c2")], 1]]
                            ],
                            vec![sym("el"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 8]],
                            vec![sym("tl"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 16]],
                            vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("el")]],
                            vec![sym("elen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 6]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("elen"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("dst")],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("we"), 14]],
                                    sym("elen")
                                ],
                                vec![sym("set!"), sym("dst"), vec![sym("+"), sym("dst"), sym("elen")]]
                            ]
                        ],
                        vec![sym("set!"), sym("c2"), sym("tl")]
                    ]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_string_join_sb",
            vec![vec![sym("lst"), sym("val")], vec![sym("sep"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1d_sb_charge", 1],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("val"), sym("lst")],
                    vec![sym("cnt"), sym("i64"), 0],
                    vec![sym("sum"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]]
                            ],
                            vec![sym("el"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 8]],
                            vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("we"), 7], 2],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("elen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 6]]],
                            vec![sym("set!"), sym("sum"), vec![sym("+"), sym("sum"), sym("elen")]],
                            vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                            vec![sym("set!"), sym("cur"), vec![sym("load"), sym("val"), sym("cp"), 16]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("val->i64"), sym("cur")], 7],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_pair"], vec![sym("ret"), vec![None]]]
                ],
                vec![sym("if"), vec![sym("=="), sym("cnt"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cnt"), 1],
                    vec![
                        sym("ret"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("lst")], 1]],
                            8
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("seplen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("sep")]], 6]
                        ],
                        vec![
                            sym("tot"),
                            sym("i64"),
                            vec![sym("+"), sym("sum"), vec![sym("*"), vec![sym("-"), sym("cnt"), 1], sym("seplen")]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("tot"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        vec![sym("shr"), vec![sym("if"), vec![sym("u>"), sym("tot"), 67108864], 67108864, sym("tot")], 6]
                    ],
                    vec![sym("tailcall"), "rt_w1d_string_join_slow", sym("lst"), sym("sep"), sym("tot")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_join_copy_long",
            vec![
                vec![sym("cur"), sym("i64")],
                vec![sym("lst"), sym("val")],
                vec![sym("sep"), sym("val")],
                vec![sym("seplen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dst"), sym("i64"), vec![sym("+"), sym("cur"), 16]],
                    vec![sym("c2"), sym("i64"), vec![sym("val->i64"), sym("lst")]],
                    vec![sym("fst"), sym("i64"), 1]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), sym("c2"), 7], 1],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("fst"), 0], vec![sym(">"), sym("seplen"), 0]],
                        vec![
                            sym("progn"),
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), sym("dst")],
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("sep")], 14]],
                                sym("seplen")
                            ],
                            vec![sym("set!"), sym("dst"), vec![sym("+"), sym("dst"), sym("seplen")]]
                        ]
                    ],
                    vec![sym("set!"), sym("fst"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("we"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c2")], 7]]
                            ],
                            vec![sym("elen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 6]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("elen"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("dst")],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("we"), 14]],
                                    sym("elen")
                                ],
                                vec![sym("set!"), sym("dst"), vec![sym("+"), sym("dst"), sym("elen")]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("c2"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c2")], 15]]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
            ]
        ]
    ]
}

/// Part 9 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_join_fill_nosep` .. `rt_w1d_join_nosep` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_09() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_join_fill_nosep",
            vec![vec![sym("cur"), sym("i64")], vec![sym("lw"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dst"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]]],
                    vec![sym("c2"), sym("i64"), sym("lw")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("c2"), 7],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("we"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c2")], 7]]
                            ],
                            vec![sym("elen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 6]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("elen"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("we"), 14]]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("elen"), 8],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("elen"), 16],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("o8"), sym("i64"), vec![sym("-"), sym("elen"), 8]]],
                                            vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o8"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("o8"), sym("i64"), vec![sym("-"), sym("elen"), 8]],
                                                vec![sym("o16"), sym("i64"), vec![sym("-"), sym("elen"), 16]]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                            vec![sym("store"), sym("i64"), sym("dst"), 8, vec![sym("load"), sym("i64"), sym("sp"), 8]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o16"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o16")]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o8"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("elen"), 4],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("o4"), sym("i64"), vec![sym("-"), sym("elen"), 4]]],
                                            vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("load"), sym("i32"), sym("sp"), 0]],
                                            vec![
                                                sym("store"),
                                                sym("i32"),
                                                sym("dst"),
                                                sym("o4"),
                                                vec![sym("load"), sym("i32"), sym("sp"), sym("o4")]
                                            ]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i8"), sym("dst"), 0, vec![sym("load"), sym("i8"), sym("sp"), 0]],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("elen"), 1],
                                                vec![sym("store"), sym("i8"), sym("dst"), 1, vec![sym("load"), sym("i8"), sym("sp"), 1]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("elen"), 2],
                                                vec![sym("store"), sym("i8"), sym("dst"), 2, vec![sym("load"), sym("i8"), sym("sp"), 2]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("dst"), vec![sym("ptr+"), sym("dst"), sym("elen")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("c2"),
                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c2")], 15]]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_join_nosep",
            vec![vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("lw"), sym("i64"), vec![sym("val->i64"), sym("lst")]]],
                vec![sym("if"), vec![sym("=="), sym("lw"), 7], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("lw"), 7], 1],
                    vec![sym("tailcall"), "rt_err_pair_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tl0"),
                            sym("i64"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lw")], 15]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tl0"), 7],
                        vec![
                            sym("let"),
                            vec![vec![sym("el0"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lw")], 7]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("el0")], 7], 2],
                                vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ],
                            vec![sym("ret"), sym("el0")]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("c"), sym("i64"), sym("lw")],
                        vec![sym("tot"), sym("i64"), 0],
                        vec![sym("big"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("and"), sym("c"), 7], 1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("we"),
                                    sym("i64"),
                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 7]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("we"), 7], 2],
                                vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("elen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 6]]],
                                vec![sym("if"), vec![sym("u>"), sym("elen"), 67108864], vec![sym("tailcall"), "rt_err_str_big_val"]],
                                vec![sym("if"), vec![sym("u>"), sym("elen"), 32], vec![sym("set!"), sym("big"), 1]],
                                vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), sym("elen")]],
                                vec![sym("if"), vec![sym("u>"), sym("tot"), 67108864], vec![sym("tailcall"), "rt_err_str_big_val"]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("c"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 15]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("c"), 7], vec![sym("tailcall"), "rt_err_pair_val"]],
                    vec![sym("if"), vec![sym("=="), sym("tot"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("tot"), 24], -8]],
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u<"), sym("nxt"), sym("cur")],
                                vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_string_join_slow",
                                vec![sym("i64->val"), sym("lw")],
                                vec![sym("data"), "rt_d_empty"],
                                sym("tot")
                            ]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let"),
                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("tot")],
                            vec![
                                sym("store"),
                                sym("i8"),
                                sym("pp"),
                                vec![sym("+"), 16, sym("tot")],
                                vec![sym("trunc"), sym("i8"), 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("!="), sym("big"), 0], vec![sym("u>"), sym("tot"), 1024]],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_join_copy_long",
                                sym("cur"),
                                vec![sym("i64->val"), sym("lw")],
                                vec![sym("data"), "rt_d_empty"],
                                0
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_join_fill_nosep", sym("cur"), sym("lw")]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 10 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_join_fill_sep1` .. `rt_w1d_join_sep1` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_10() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_join_fill_sep1",
            vec![vec![sym("cur"), sym("i64")], vec![sym("lw"), sym("i64")], vec![sym("sepb"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("dst"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]]],
                    vec![
                        sym("w0"),
                        sym("i64"),
                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lw")], 7]]
                    ],
                    vec![sym("e0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w0")], 6]],
                    vec![
                        sym("c2"),
                        sym("i64"),
                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lw")], 15]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("e0"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("w0"), 14]]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("e0"), 8],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("e0"), 16],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("o8"), sym("i64"), vec![sym("-"), sym("e0"), 8]]],
                                    vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dst"),
                                        sym("o8"),
                                        vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("o8"), sym("i64"), vec![sym("-"), sym("e0"), 8]],
                                        vec![sym("o16"), sym("i64"), vec![sym("-"), sym("e0"), 16]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                    vec![sym("store"), sym("i64"), sym("dst"), 8, vec![sym("load"), sym("i64"), sym("sp"), 8]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dst"),
                                        sym("o16"),
                                        vec![sym("load"), sym("i64"), sym("sp"), sym("o16")]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dst"),
                                        sym("o8"),
                                        vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("e0"), 4],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("o4"), sym("i64"), vec![sym("-"), sym("e0"), 4]]],
                                    vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("load"), sym("i32"), sym("sp"), 0]],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("dst"),
                                        sym("o4"),
                                        vec![sym("load"), sym("i32"), sym("sp"), sym("o4")]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i8"), sym("dst"), 0, vec![sym("load"), sym("i8"), sym("sp"), 0]],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("e0"), 1],
                                        vec![sym("store"), sym("i8"), sym("dst"), 1, vec![sym("load"), sym("i8"), sym("sp"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("e0"), 2],
                                        vec![sym("store"), sym("i8"), sym("dst"), 2, vec![sym("load"), sym("i8"), sym("sp"), 2]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("dst"), vec![sym("ptr+"), sym("dst"), sym("e0")]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("c2"), 7],
                    vec![sym("store"), sym("i8"), sym("dst"), 0, vec![sym("trunc"), sym("i8"), sym("sepb")]],
                    vec![sym("set!"), sym("dst"), vec![sym("ptr+"), sym("dst"), 1]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("we"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c2")], 7]]
                            ],
                            vec![sym("elen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 6]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("elen"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("we"), 14]]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("elen"), 8],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("elen"), 16],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("o8"), sym("i64"), vec![sym("-"), sym("elen"), 8]]],
                                            vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o8"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("o8"), sym("i64"), vec![sym("-"), sym("elen"), 8]],
                                                vec![sym("o16"), sym("i64"), vec![sym("-"), sym("elen"), 16]]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                            vec![sym("store"), sym("i64"), sym("dst"), 8, vec![sym("load"), sym("i64"), sym("sp"), 8]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o16"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o16")]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o8"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("elen"), 4],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("o4"), sym("i64"), vec![sym("-"), sym("elen"), 4]]],
                                            vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("load"), sym("i32"), sym("sp"), 0]],
                                            vec![
                                                sym("store"),
                                                sym("i32"),
                                                sym("dst"),
                                                sym("o4"),
                                                vec![sym("load"), sym("i32"), sym("sp"), sym("o4")]
                                            ]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i8"), sym("dst"), 0, vec![sym("load"), sym("i8"), sym("sp"), 0]],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("elen"), 1],
                                                vec![sym("store"), sym("i8"), sym("dst"), 1, vec![sym("load"), sym("i8"), sym("sp"), 1]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("elen"), 2],
                                                vec![sym("store"), sym("i8"), sym("dst"), 2, vec![sym("load"), sym("i8"), sym("sp"), 2]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("dst"), vec![sym("ptr+"), sym("dst"), sym("elen")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("c2"),
                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c2")], 15]]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_join_sep1",
            vec![vec![sym("lst"), sym("val")], vec![sym("sepb"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("lw"), sym("i64"), vec![sym("val->i64"), sym("lst")]]],
                vec![sym("if"), vec![sym("=="), sym("lw"), 7], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("lw"), 7], 1],
                    vec![sym("tailcall"), "rt_err_pair_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tl0"),
                            sym("i64"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lw")], 15]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tl0"), 7],
                        vec![
                            sym("let"),
                            vec![vec![sym("el0"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lw")], 7]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("el0")], 7], 2],
                                vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ],
                            vec![sym("ret"), sym("el0")]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("c"), sym("i64"), sym("lw")],
                        vec![sym("tot"), sym("i64"), -1],
                        vec![sym("big"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("and"), sym("c"), 7], 1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("we"),
                                    sym("i64"),
                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 7]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("we"), 7], 2],
                                vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("elen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 6]]],
                                vec![sym("if"), vec![sym("u>"), sym("elen"), 67108864], vec![sym("tailcall"), "rt_err_str_big_val"]],
                                vec![sym("if"), vec![sym("u>"), sym("elen"), 32], vec![sym("set!"), sym("big"), 1]],
                                vec![sym("set!"), sym("tot"), vec![sym("+"), vec![sym("+"), sym("tot"), sym("elen")], 1]],
                                vec![sym("if"), vec![sym("u>"), sym("tot"), 67108864], vec![sym("tailcall"), "rt_err_str_big_val"]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("c"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 15]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("c"), 7], vec![sym("tailcall"), "rt_err_pair_val"]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("tot"), 24], -8]],
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u<"), sym("nxt"), sym("cur")],
                                vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sep1"),
                                        sym("val"),
                                        vec![
                                            sym("i64->val"),
                                            vec![
                                                sym("or"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("val->i64"), vec![sym("data"), "rt_d_byte_strs"]],
                                                    vec![sym("*"), sym("sepb"), 24]
                                                ],
                                                2
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_string_join_slow",
                                    vec![sym("i64->val"), sym("lw")],
                                    sym("sep1"),
                                    sym("tot")
                                ]
                            ]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let"),
                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("tot")],
                            vec![
                                sym("store"),
                                sym("i8"),
                                sym("pp"),
                                vec![sym("+"), 16, sym("tot")],
                                vec![sym("trunc"), sym("i8"), 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("!="), sym("big"), 0], vec![sym("u>"), sym("tot"), 1024]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sep1"),
                                        sym("val"),
                                        vec![
                                            sym("i64->val"),
                                            vec![
                                                sym("or"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("val->i64"), vec![sym("data"), "rt_d_byte_strs"]],
                                                    vec![sym("*"), sym("sepb"), 24]
                                                ],
                                                2
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_join_copy_long",
                                    sym("cur"),
                                    vec![sym("i64->val"), sym("lw")],
                                    sym("sep1"),
                                    1
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_join_fill_sep1", sym("cur"), sym("lw"), sym("sepb")]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 11 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_join_fill_sepN` .. `rt_b_string_join` (3 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_11() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_join_fill_sepN",
            vec![
                vec![sym("cur"), sym("i64")],
                vec![sym("lw"), sym("i64")],
                vec![sym("wsep"), sym("i64")],
                vec![sym("seplen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("dst"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]]],
                    vec![
                        sym("w0"),
                        sym("i64"),
                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lw")], 7]]
                    ],
                    vec![sym("e0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w0")], 6]],
                    vec![
                        sym("c2"),
                        sym("i64"),
                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lw")], 15]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("e0"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("w0"), 14]]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("e0"), 8],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("e0"), 16],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("o8"), sym("i64"), vec![sym("-"), sym("e0"), 8]]],
                                    vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dst"),
                                        sym("o8"),
                                        vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("o8"), sym("i64"), vec![sym("-"), sym("e0"), 8]],
                                        vec![sym("o16"), sym("i64"), vec![sym("-"), sym("e0"), 16]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                    vec![sym("store"), sym("i64"), sym("dst"), 8, vec![sym("load"), sym("i64"), sym("sp"), 8]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dst"),
                                        sym("o16"),
                                        vec![sym("load"), sym("i64"), sym("sp"), sym("o16")]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dst"),
                                        sym("o8"),
                                        vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("e0"), 4],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("o4"), sym("i64"), vec![sym("-"), sym("e0"), 4]]],
                                    vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("load"), sym("i32"), sym("sp"), 0]],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("dst"),
                                        sym("o4"),
                                        vec![sym("load"), sym("i32"), sym("sp"), sym("o4")]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i8"), sym("dst"), 0, vec![sym("load"), sym("i8"), sym("sp"), 0]],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("e0"), 1],
                                        vec![sym("store"), sym("i8"), sym("dst"), 1, vec![sym("load"), sym("i8"), sym("sp"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("e0"), 2],
                                        vec![sym("store"), sym("i8"), sym("dst"), 2, vec![sym("load"), sym("i8"), sym("sp"), 2]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("dst"), vec![sym("ptr+"), sym("dst"), sym("e0")]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("c2"), 7],
                    vec![
                        sym("let"),
                        vec![vec![sym("ssp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wsep"), 14]]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("seplen"), 8],
                            vec![
                                sym("let"),
                                vec![vec![sym("so8"), sym("i64"), vec![sym("-"), sym("seplen"), 8]]],
                                vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("ssp"), 0]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dst"),
                                    sym("so8"),
                                    vec![sym("load"), sym("i64"), sym("ssp"), sym("so8")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("seplen"), 4],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("so4"), sym("i64"), vec![sym("-"), sym("seplen"), 4]]],
                                    vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("load"), sym("i32"), sym("ssp"), 0]],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("dst"),
                                        sym("so4"),
                                        vec![sym("load"), sym("i32"), sym("ssp"), sym("so4")]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i8"), sym("dst"), 0, vec![sym("load"), sym("i8"), sym("ssp"), 0]],
                                    vec![sym("store"), sym("i8"), sym("dst"), 1, vec![sym("load"), sym("i8"), sym("ssp"), 1]],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("seplen"), 2],
                                        vec![sym("store"), sym("i8"), sym("dst"), 2, vec![sym("load"), sym("i8"), sym("ssp"), 2]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("dst"), vec![sym("ptr+"), sym("dst"), sym("seplen")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("we"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c2")], 7]]
                            ],
                            vec![sym("elen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 6]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("elen"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("we"), 14]]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("elen"), 8],
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("elen"), 16],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("o8"), sym("i64"), vec![sym("-"), sym("elen"), 8]]],
                                            vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o8"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("o8"), sym("i64"), vec![sym("-"), sym("elen"), 8]],
                                                vec![sym("o16"), sym("i64"), vec![sym("-"), sym("elen"), 16]]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                                            vec![sym("store"), sym("i64"), sym("dst"), 8, vec![sym("load"), sym("i64"), sym("sp"), 8]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o16"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o16")]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dst"),
                                                sym("o8"),
                                                vec![sym("load"), sym("i64"), sym("sp"), sym("o8")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("elen"), 4],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("o4"), sym("i64"), vec![sym("-"), sym("elen"), 4]]],
                                            vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("load"), sym("i32"), sym("sp"), 0]],
                                            vec![
                                                sym("store"),
                                                sym("i32"),
                                                sym("dst"),
                                                sym("o4"),
                                                vec![sym("load"), sym("i32"), sym("sp"), sym("o4")]
                                            ]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i8"), sym("dst"), 0, vec![sym("load"), sym("i8"), sym("sp"), 0]],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("elen"), 1],
                                                vec![sym("store"), sym("i8"), sym("dst"), 1, vec![sym("load"), sym("i8"), sym("sp"), 1]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("elen"), 2],
                                                vec![sym("store"), sym("i8"), sym("dst"), 2, vec![sym("load"), sym("i8"), sym("sp"), 2]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("dst"), vec![sym("ptr+"), sym("dst"), sym("elen")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("c2"),
                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c2")], 15]]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_join_sepN",
            vec![vec![sym("lst"), sym("val")], vec![sym("sep"), sym("val")], vec![sym("seplen"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lw"), sym("i64"), vec![sym("val->i64"), sym("lst")]],
                    vec![sym("wsep"), sym("i64"), vec![sym("val->i64"), sym("sep")]]
                ],
                vec![sym("if"), vec![sym("=="), sym("lw"), 7], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("lw"), 7], 1],
                    vec![sym("tailcall"), "rt_err_pair_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tl0"),
                            sym("i64"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lw")], 15]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tl0"), 7],
                        vec![
                            sym("let"),
                            vec![vec![sym("el0"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("lw")], 7]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("el0")], 7], 2],
                                vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ],
                            vec![sym("ret"), sym("el0")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("seplen"), 67108864],
                    vec![sym("tailcall"), "rt_err_str_big_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("c"), sym("i64"), sym("lw")],
                        vec![sym("tot"), sym("i64"), vec![sym("-"), 0, sym("seplen")]],
                        vec![sym("big"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("and"), sym("c"), 7], 1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("we"),
                                    sym("i64"),
                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 7]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("we"), 7], 2],
                                vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("elen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 6]]],
                                vec![sym("if"), vec![sym("u>"), sym("elen"), 67108864], vec![sym("tailcall"), "rt_err_str_big_val"]],
                                vec![sym("if"), vec![sym("u>"), sym("elen"), 32], vec![sym("set!"), sym("big"), 1]],
                                vec![
                                    sym("set!"),
                                    sym("tot"),
                                    vec![sym("+"), vec![sym("+"), sym("tot"), sym("elen")], sym("seplen")]
                                ],
                                vec![sym("if"), vec![sym(">"), sym("tot"), 67108864], vec![sym("tailcall"), "rt_err_str_big_val"]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("c"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 15]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("c"), 7], vec![sym("tailcall"), "rt_err_pair_val"]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("tot"), 24], -8]],
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u<"), sym("nxt"), sym("cur")],
                                vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_string_join_slow",
                                vec![sym("i64->val"), sym("lw")],
                                vec![sym("i64->val"), sym("wsep")],
                                sym("tot")
                            ]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let"),
                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("tot")],
                            vec![
                                sym("store"),
                                sym("i8"),
                                sym("pp"),
                                vec![sym("+"), 16, sym("tot")],
                                vec![sym("trunc"), sym("i8"), 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), sym("big"), 0],
                                vec![sym("u>"), sym("tot"), 1024],
                                vec![sym("u>"), sym("seplen"), 16]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_join_copy_long",
                                sym("cur"),
                                vec![sym("i64->val"), sym("lw")],
                                vec![sym("i64->val"), sym("wsep")],
                                sym("seplen")
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_join_fill_sepN", sym("cur"), sym("lw"), sym("wsep"), sym("seplen")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_string_join",
            vec![vec![sym("lst"), sym("val")], vec![sym("sep"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wsep"), sym("i64"), vec![sym("val->i64"), sym("sep")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wsep"), 7], 2],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("tailcall"), "rt_w1d_string_join_sb", sym("lst"), sym("sep")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("seplen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wsep")], 6]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("seplen"), 0],
                        vec![sym("tailcall"), "rt_w1d_join_nosep", sym("lst")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("seplen"), 1],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_join_sep1",
                            sym("lst"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("wsep")], 14]]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_join_sepN", sym("lst"), sym("sep"), sym("seplen")]
                ]
            ]
        ]
    ]
}

/// Part 12 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_vec_set_slow` .. `rt_w1d_nth_sb` (5 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_12() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_vec_set_slow",
            vec![vec![sym("v"), sym("val")], vec![sym("i"), sym("i64")], vec![sym("val_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                            8
                        ]
                    ],
                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), 3]]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                    vec![sym("ov"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]]
                ],
                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("p")], vec![sym("i64->ptr"), sym("ov")], sym("totb")],
                vec![sym("storex"), sym("val"), vec![sym("i64->ptr"), sym("p")], sym("i"), 8, 16, sym("val_v")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_vec_set_long",
            vec![
                vec![sym("cur"), sym("i64")],
                vec![sym("ov"), sym("i64")],
                vec![sym("totb"), sym("i64")],
                vec![sym("i"), sym("i64")],
                vec![sym("val_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), sym("cur")],
                vec![sym("i64->ptr"), sym("ov")],
                sym("totb")
            ],
            vec![sym("storex"), sym("val"), vec![sym("i64->ptr"), sym("cur")], sym("i"), 8, 16, sym("val_v")],
            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
        ],
        vec![
            sym("routine"),
            "rt_b_vec_set",
            vec![vec![sym("v"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("val_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wv"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_expects_val", vec![sym("data"), "rt_d_ef_vset"], sym("wv")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ov"), sym("i64"), vec![sym("-"), sym("wv"), 5]],
                        vec![
                            sym("sub"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ov")], 0], 248]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                        vec![sym("tailcall"), "rt_vec_set_raw", sym("v"), sym("idx"), sym("val_v"), sym("sub")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("sub"), 104],
                        vec![sym("tailcall"), "rt_w1d_err_expects_val", vec![sym("data"), "rt_d_ef_vset"], sym("wv")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ov")], 8]],
                            vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("i"), 0],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("n")]]
                        ],
                        vec![sym("if"), vec![sym("u>="), sym("i"), sym("n")], vec![sym("tailcall"), "rt_prim_oob_val"]],
                        vec![
                            sym("let"),
                            vec![vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), 3]]]],
                            vec![
                                sym("if"),
                                vec![sym("u>"), vec![sym("+"), vec![sym("hp-get")], sym("totb")], vec![sym("hl-get")]],
                                vec![sym("tailcall"), "rt_w1d_vec_set_slow", sym("v"), sym("i"), sym("val_v")]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("cur"), sym("i64"), vec![sym("hp-get")]]],
                                vec![sym("hp-set"), vec![sym("+"), sym("cur"), sym("totb")]],
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("totb"), 64],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_vec_set_long",
                                        sym("cur"),
                                        vec![sym("-"), vec![sym("val->i64"), sym("v")], 5],
                                        sym("totb"),
                                        sym("i"),
                                        sym("val_v")
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]],
                                        vec![
                                            sym("sp"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<="), sym("totb"), 32],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("vstore"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                0,
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 0]
                                            ],
                                            vec![
                                                sym("vstore"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                vec![sym("-"), sym("totb"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 16]]
                                            ]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("vstore"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                0,
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 0]
                                            ],
                                            vec![
                                                sym("vstore"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                16,
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 16]
                                            ],
                                            vec![
                                                sym("vstore"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                vec![sym("-"), sym("totb"), 32],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 32]]
                                            ],
                                            vec![
                                                sym("vstore"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                vec![sym("-"), sym("totb"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 16]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("storex"), sym("val"), vec![sym("i64->ptr"), sym("cur")], sym("i"), 8, 16, sym("val_v")],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("cur"), 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_append",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("argc"), 0], vec![sym("ret"), vec![None]]],
            vec![
                sym("if"),
                vec![sym("=="), sym("argc"), 1],
                vec![sym("ret"), vec![sym("load"), sym("val"), sym("argv"), 0]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("argc"), 2],
                    vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("a"), sym("val"), vec![sym("load"), sym("val"), sym("argv"), 0]],
                        vec![sym("b"), sym("val"), vec![sym("load"), sym("val"), sym("argv"), 8]],
                        vec![sym("c0"), sym("i64"), vec![sym("val->i64"), sym("a")]]
                    ],
                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("c0"), 7], 1], vec![sym("ret"), sym("b")]],
                    vec![
                        sym("let"),
                        vec![vec![sym("n"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("and"), sym("c0"), 7], 1],
                                vec![sym("<="), sym("n"), 33554432]
                            ],
                            vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]],
                            vec![
                                sym("set!"),
                                sym("c0"),
                                vec![
                                    sym("val->i64"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("c0"), 1]], 16]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("n"), 33554432],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("totb"), sym("i64"), vec![sym("*"), sym("n"), 24]],
                                    vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                                    vec![sym("hlim"), sym("i64"), vec![sym("hl-get")]],
                                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), sym("totb")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>="), sym("nxt"), sym("hp0")],
                                        vec![sym("u<="), sym("nxt"), sym("hlim")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("hp-set"), sym("nxt")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("wp"), sym("i64"), sym("hp0")],
                                                vec![sym("c1"), sym("i64"), vec![sym("val->i64"), sym("a")]]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("u<"), sym("wp"), sym("nxt")],
                                                vec![
                                                    sym("let*"),
                                                    vec![
                                                        vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("c1"), 1]]],
                                                        vec![sym("hd"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 8]],
                                                        vec![sym("tl"), sym("i64"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("cp"), 16]]],
                                                        vec![sym("wpp"), sym("ptr"), vec![sym("i64->ptr"), sym("wp")]],
                                                        vec![sym("nwp"), sym("i64"), vec![sym("+"), sym("wp"), 24]]
                                                    ],
                                                    vec![sym("store"), sym("i64"), sym("wpp"), 0, 6152],
                                                    vec![sym("store"), sym("val"), sym("wpp"), 8, sym("hd")],
                                                    vec![
                                                        sym("store"),
                                                        sym("val"),
                                                        sym("wpp"),
                                                        16,
                                                        vec![sym("i64->val"), vec![sym("or"), sym("nwp"), 1]]
                                                    ],
                                                    vec![sym("set!"), sym("wp"), sym("nwp")],
                                                    vec![sym("set!"), sym("c1"), sym("tl")]
                                                ]
                                            ],
                                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 24]], 16, sym("b")],
                                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp0"), 1]]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("tailcall"),
                "rt_variadic_append",
                vec![None],
                sym("argc"),
                vec![sym("ptr->i64"), sym("argv")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_nth_sb",
            vec![vec![sym("i"), sym("i64")], vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("lst")]],
                    vec![sym("rem"), sym("i64"), sym("i")]
                ],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym(">"), sym("rem"), 0], vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("rem"), 63], 0],
                        vec![sym("call-void"), "rt_sb_charge", 1]
                    ],
                    vec![
                        sym("set!"),
                        sym("cur"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]
                        ]
                    ],
                    vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 8]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ]
    ]
}

/// Part 13 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_b_nth` .. `rt_b_length` (3 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_13() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_nth",
            vec![vec![sym("idx"), sym("val")], vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]],
                    vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("lst")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("wi"), 512],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("wi"), 0],
                        vec![sym("ret"), vec![None]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("tailcall"), "rt_w1d_nth_sb", vec![sym("sar"), sym("wi"), 3], sym("lst")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wi"), 0],
                    vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 7]]
                ],
                vec![
                    sym("set!"),
                    sym("cur"),
                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wi"), 8],
                    vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 7]]
                ],
                vec![
                    sym("set!"),
                    sym("cur"),
                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wi"), 16],
                    vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 7]]
                ],
                vec![
                    sym("set!"),
                    sym("cur"),
                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("wi"), 24],
                    vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 7]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), vec![sym("-"), vec![sym("sar"), sym("wi"), 3], 3]]],
                    vec![
                        sym("while"),
                        vec![
                            sym("and"),
                            vec![sym(">="), sym("i"), 4],
                            vec![sym("=="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 4]]
                    ],
                    vec![
                        sym("while"),
                        vec![
                            sym("and"),
                            vec![sym(">"), sym("i"), 0],
                            vec![sym("=="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                        vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 7]],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_length_sb",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cur"), sym("i64"), vec![sym("val->i64"), sym("v")]], vec![sym("cnt"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), sym("cur"), 7], 1],
                    vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("cnt"), 63], 0],
                        vec![sym("call-void"), "rt_sb_charge", 1]
                    ],
                    vec![
                        sym("set!"),
                        sym("cur"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cur"), 1]], 16]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("cnt"), 3]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_length",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![
                        sym("ret"),
                        vec![
                            sym("fix-word"),
                            vec![
                                sym("shl"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 2]], 8],
                                3
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("hdr"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0]
                            ],
                            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 104],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("fix-word"),
                                    vec![
                                        sym("shl"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8],
                                        3
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8]]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("tailcall"), "rt_w1d_length_sb", sym("v")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cur"), sym("i64"), sym("w")], vec![sym("cnt"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                            vec![sym("break")]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                            vec![sym("break")]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cur"), 1], 7], 0],
                            vec![sym("break")]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 15]]
                        ],
                        vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("cnt"), 3]]]
                ]
            ]
        ]
    ]
}

/// Part 14 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_b_reverse`, verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_14() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_reverse",
            vec![vec![sym("lst"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_reverse_onto", sym("lst"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("c1"), sym("i64"), vec![sym("val->i64"), sym("lst")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("c1"), 1], 7], 0],
                    vec![sym("ret"), vec![None]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("t1"),
                            sym("i64"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c1")], 15]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("t1"), 1], 7], 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                                vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), 24]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                                vec![sym("tailcall"), "rt_reverse_onto", sym("lst"), vec![None]]
                            ],
                            vec![sym("hp-set"), sym("nxt")],
                            vec![
                                sym("let"),
                                vec![vec![sym("wpp"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]]],
                                vec![sym("store"), sym("i64"), sym("wpp"), 0, 6152],
                                vec![
                                    sym("store"),
                                    sym("val"),
                                    sym("wpp"),
                                    8,
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c1")], 7]
                                ],
                                vec![sym("store"), sym("i64"), sym("wpp"), 16, 7],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("hp0"), 1]]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("t2"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("t1")], 15]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("t2"), 1], 7], 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), 48]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                                    vec![sym("tailcall"), "rt_reverse_onto", sym("lst"), vec![None]]
                                ],
                                vec![sym("hp-set"), sym("nxt")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("wpp"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]]],
                                    vec![sym("store"), sym("i64"), sym("wpp"), 0, 6152],
                                    vec![
                                        sym("store"),
                                        sym("val"),
                                        sym("wpp"),
                                        8,
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c1")], 7]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("wpp"), 16, 7],
                                    vec![sym("store"), sym("i64"), sym("wpp"), 24, 6152],
                                    vec![
                                        sym("store"),
                                        sym("val"),
                                        sym("wpp"),
                                        32,
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("t1")], 7]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("wpp"), 40, vec![sym("+"), sym("hp0"), 1]],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("hp0"), 25]]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                                vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                                vec![sym("wp"), sym("i64"), vec![sym("+"), sym("hp0"), 48]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("wp"), sym("lim")],
                                vec![sym("tailcall"), "rt_reverse_onto", sym("lst"), vec![None]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("wpp"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]],
                                    vec![sym("hdr"), sym("i64"), 6152]
                                ],
                                vec![sym("store"), sym("i64"), sym("wpp"), 0, sym("hdr")],
                                vec![
                                    sym("store"),
                                    sym("val"),
                                    sym("wpp"),
                                    8,
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c1")], 7]
                                ],
                                vec![sym("store"), sym("i64"), sym("wpp"), 16, 7],
                                vec![sym("store"), sym("i64"), sym("wpp"), 24, sym("hdr")],
                                vec![
                                    sym("store"),
                                    sym("val"),
                                    sym("wpp"),
                                    32,
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("t1")], 7]
                                ],
                                vec![sym("store"), sym("i64"), sym("wpp"), 40, vec![sym("+"), sym("hp0"), 1]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("c"), sym("i64"), sym("t2")]],
                                    vec![
                                        sym("while"),
                                        vec![sym("u<="), vec![sym("+"), sym("wp"), 96], sym("lim")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("w"), sym("ptr"), vec![sym("i64->ptr"), sym("wp")]],
                                                vec![
                                                    sym("cn1"),
                                                    sym("i64"),
                                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 15]]
                                                ],
                                                vec![sym("v0"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 7]]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("w"), 0, sym("hdr")],
                                            vec![sym("store"), sym("val"), sym("w"), 8, sym("v0")],
                                            vec![sym("store"), sym("i64"), sym("w"), 16, vec![sym("-"), sym("wp"), 23]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cn1"), 1], 7], 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("hp-set"), vec![sym("+"), sym("wp"), 24]],
                                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("wp"), 1]]]
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("cn2"),
                                                        sym("i64"),
                                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cn1")], 15]]
                                                    ],
                                                    vec![sym("v1"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cn1")], 7]]
                                                ],
                                                vec![sym("store"), sym("i64"), sym("w"), 24, sym("hdr")],
                                                vec![sym("store"), sym("val"), sym("w"), 32, sym("v1")],
                                                vec![sym("store"), sym("i64"), sym("w"), 40, vec![sym("+"), sym("wp"), 1]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cn2"), 1], 7], 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("hp-set"), vec![sym("+"), sym("wp"), 48]],
                                                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("wp"), 25]]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("cn3"),
                                                            sym("i64"),
                                                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cn2")], 15]]
                                                        ],
                                                        vec![sym("v2"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cn2")], 7]]
                                                    ],
                                                    vec![sym("store"), sym("i64"), sym("w"), 48, sym("hdr")],
                                                    vec![sym("store"), sym("val"), sym("w"), 56, sym("v2")],
                                                    vec![sym("store"), sym("i64"), sym("w"), 64, vec![sym("+"), sym("wp"), 25]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("cn3"), 1], 7], 0],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("hp-set"), vec![sym("+"), sym("wp"), 72]],
                                                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("wp"), 49]]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("cn4"),
                                                                sym("i64"),
                                                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cn3")], 15]]
                                                            ],
                                                            vec![sym("v3"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cn3")], 7]]
                                                        ],
                                                        vec![sym("store"), sym("i64"), sym("w"), 72, sym("hdr")],
                                                        vec![sym("store"), sym("val"), sym("w"), 80, sym("v3")],
                                                        vec![sym("store"), sym("i64"), sym("w"), 88, vec![sym("+"), sym("wp"), 49]],
                                                        vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 96]],
                                                        vec![sym("set!"), sym("c"), sym("cn4")],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("c"), 1], 7], 0],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("hp-set"), sym("wp")],
                                                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("-"), sym("wp"), 23]]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("=="), 1, 1],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("nxt1"), sym("i64"), vec![sym("+"), sym("wp"), 24]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("u>"), sym("nxt1"), sym("lim")],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("hp-set"), sym("wp")],
                                                    vec![
                                                        sym("tailcall"),
                                                        "rt_reverse_onto",
                                                        vec![sym("i64->val"), sym("c")],
                                                        vec![sym("i64->val"), vec![sym("-"), sym("wp"), 23]]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("w"), sym("ptr"), vec![sym("i64->ptr"), sym("wp")]],
                                                    vec![
                                                        sym("cn"),
                                                        sym("i64"),
                                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 15]]
                                                    ],
                                                    vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 7]]
                                                ],
                                                vec![sym("store"), sym("i64"), sym("w"), 0, sym("hdr")],
                                                vec![sym("store"), sym("val"), sym("w"), 8, sym("v")],
                                                vec![sym("store"), sym("i64"), sym("w"), 16, vec![sym("-"), sym("wp"), 23]],
                                                vec![sym("set!"), sym("wp"), sym("nxt1")],
                                                vec![sym("set!"), sym("c"), sym("cn")],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("and"), vec![sym("-"), sym("c"), 1], 7], 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("hp-set"), sym("wp")],
                                                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("-"), sym("wp"), 23]]]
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
}

/// Part 15 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_big_to_str` .. `rt_w1d_quote_bytes` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_15() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_big_to_str",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("nl"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("x")], 6]],
                            16
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<="), sym("nl"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("max_dig"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("nl"), 10], 2]],
                        vec![
                            sym("wstr"),
                            sym("val"),
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("nl"), 256],
                                vec![sym("call"), "rt_str_alloc", vec![sym("shl"), sym("nl"), 2]],
                                vec![None]
                            ]
                        ],
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("max_dig")]],
                        vec![
                            sym("sbuf"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("nl"), 256],
                                vec![sym("ptr->i64"), vec![sym("alloca"), 1024]],
                                0
                            ]
                        ],
                        vec![
                            sym("wbuf_i"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("nl"), 256],
                                sym("sbuf"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("wstr")], 2], 16]
                            ]
                        ],
                        vec![sym("src_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("x")], 6]],
                        vec![
                            sym("sign2"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("src_i")], 8]
                        ],
                        vec![sym("wp"), sym("i64"), sym("max_dig")],
                        vec![sym("rem_nl"), sym("i64"), sym("nl")],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("rem_nl")],
                        vec![
                            sym("storex"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("wbuf_i")],
                            sym("i"),
                            4,
                            0,
                            vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("src_i")], sym("i"), 4, 24]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("rem_nl"), 0],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("rem_nl"), 64],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("shr"), sym("rem_nl"), 5]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("rem"), sym("i64"), 0], vec![sym("k"), sym("i64"), vec![sym("-"), sym("rem_nl"), 1]]],
                            vec![
                                sym("while"),
                                vec![sym(">="), sym("k"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("cur"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                vec![sym("shl"), sym("rem"), 32],
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("wbuf_i")], sym("k"), 4, 0]
                                                ]
                                            ]
                                        ],
                                        vec![sym("q"), sym("i64"), vec![sym("udiv"), sym("cur"), 10]]
                                    ],
                                    vec![sym("set!"), sym("rem"), vec![sym("urem"), sym("cur"), 10]],
                                    vec![
                                        sym("storex"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), sym("wbuf_i")],
                                        sym("k"),
                                        4,
                                        0,
                                        vec![sym("trunc"), sym("i32"), sym("q")]
                                    ]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                            ],
                            vec![
                                sym("while"),
                                vec![
                                    sym("and"),
                                    vec![sym(">"), sym("rem_nl"), 0],
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("loadx"),
                                            sym("i32"),
                                            vec![sym("i64->ptr"), sym("wbuf_i")],
                                            vec![sym("-"), sym("rem_nl"), 1],
                                            4,
                                            0
                                        ],
                                        0
                                    ]
                                ],
                                vec![sym("set!"), sym("rem_nl"), vec![sym("-"), sym("rem_nl"), 1]]
                            ],
                            vec![sym("set!"), sym("wp"), vec![sym("-"), sym("wp"), 1]],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]],
                                sym("wp"),
                                vec![sym("trunc"), sym("i8"), vec![sym("+"), sym("rem"), 48]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("sign2"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("wp"), vec![sym("-"), sym("wp"), 1]],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]],
                                sym("wp"),
                                vec![sym("trunc"), sym("i8"), 45]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("dlen"), sym("i64"), vec![sym("-"), sym("max_dig"), sym("wp")]],
                            vec![sym("res"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("dlen")]],
                            vec![sym("ro"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("res")], 2]],
                            vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("ro"), 16]],
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("oo"), 16], sym("wp")]],
                            sym("dlen")
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_quote_bytes",
            vec![vec![sym("s_or_sl"), sym("val")], vec![sym("is_slice"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("is_slice"), 0],
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s_or_sl")], 2]],
                                8
                            ],
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s_or_sl")], 5]],
                                24
                            ]
                        ]
                    ],
                    vec![sym("extra"), sym("i64"), 2],
                    vec![sym("src0"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("is_slice"), 0],
                    vec![
                        sym("set!"),
                        sym("src0"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s_or_sl")], 2], 16]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s_or_sl")], 5]]
                            ],
                            vec![sym("bs"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 8]]
                        ],
                        vec![
                            sym("set!"),
                            sym("src0"),
                            vec![
                                sym("+"),
                                vec![sym("-"), vec![sym("val->i64"), sym("bs")], 2],
                                vec![sym("+"), 16, vec![sym("load"), sym("i64"), sym("sp"), 16]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("p0"), sym("ptr"), vec![sym("i64->ptr"), sym("src0")]], vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("slen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("c"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p0"), sym("i")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("c"), 34],
                                    vec![sym("=="), sym("c"), 92],
                                    vec![sym("=="), sym("c"), 10],
                                    vec![sym("=="), sym("c"), 9],
                                    vec![sym("=="), sym("c"), 13]
                                ],
                                vec![sym("set!"), sym("extra"), vec![sym("+"), sym("extra"), 1]]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![sym("call"), "rt_str_alloc", vec![sym("+"), sym("slen"), sym("extra")]]
                        ],
                        vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                        vec![sym("src1"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("is_slice"), 0],
                        vec![
                            sym("set!"),
                            sym("src1"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s_or_sl")], 2], 16]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s_or_sl")], 5]]
                                ],
                                vec![sym("bs"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 8]]
                            ],
                            vec![
                                sym("set!"),
                                sym("src1"),
                                vec![
                                    sym("+"),
                                    vec![sym("-"), vec![sym("val->i64"), sym("bs")], 2],
                                    vec![sym("+"), 16, vec![sym("load"), sym("i64"), sym("sp"), 16]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("p1"), sym("ptr"), vec![sym("i64->ptr"), sym("src1")]],
                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]]],
                            vec![sym("wp"), sym("i64"), 1],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![sym("store"), sym("i8"), sym("op"), 0, vec![sym("trunc"), sym("i8"), 34]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), sym("slen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p1"), sym("j")]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("c"), 34], vec![sym("=="), sym("c"), 92]],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i8"), sym("op"), sym("wp"), vec![sym("trunc"), sym("i8"), 92]],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            sym("op"),
                                            vec![sym("+"), sym("wp"), 1],
                                            vec![sym("trunc"), sym("i8"), sym("c")]
                                        ],
                                        vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 2]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("c"), 10],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i8"), sym("op"), sym("wp"), vec![sym("trunc"), sym("i8"), 92]],
                                            vec![
                                                sym("store"),
                                                sym("i8"),
                                                sym("op"),
                                                vec![sym("+"), sym("wp"), 1],
                                                vec![sym("trunc"), sym("i8"), 110]
                                            ],
                                            vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 2]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("c"), 9],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i8"), sym("op"), sym("wp"), vec![sym("trunc"), sym("i8"), 92]],
                                                vec![
                                                    sym("store"),
                                                    sym("i8"),
                                                    sym("op"),
                                                    vec![sym("+"), sym("wp"), 1],
                                                    vec![sym("trunc"), sym("i8"), 116]
                                                ],
                                                vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 2]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("c"), 13],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i8"), sym("op"), sym("wp"), vec![sym("trunc"), sym("i8"), 92]],
                                                    vec![
                                                        sym("store"),
                                                        sym("i8"),
                                                        sym("op"),
                                                        vec![sym("+"), sym("wp"), 1],
                                                        vec![sym("trunc"), sym("i8"), 114]
                                                    ],
                                                    vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 2]]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i8"), sym("op"), sym("wp"), vec![sym("trunc"), sym("i8"), sym("c")]],
                                                    vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![sym("store"), sym("i8"), sym("op"), sym("wp"), vec![sym("trunc"), sym("i8"), 34]],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 16 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_fmt_sym` .. `rt_w1d_join_rev_chunks` (3 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_16() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_fmt_sym",
            vec![vec![sym("sym"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sn"), sym("val"), vec![sym("call"), "rt_b_symbol_to_string", sym("sym")]],
                    vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("sn")], 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("slen"), 0],
                    vec![
                        sym("ret"),
                        vec![
                            sym("call"),
                            "rt_str_append2",
                            vec![sym("data"), "rt_d_fmt_bar"],
                            vec![sym("data"), "rt_d_fmt_bar"]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sp_i"), sym("i64"), vec![sym("+"), sym("os"), 16]],
                        vec![sym("lut_i"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lut_delim"]]],
                        vec![sym("needs_bar"), sym("i64"), 0],
                        vec![sym("esc_extra"), sym("i64"), 0],
                        vec![
                            sym("c0"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp_i")], 0]]
                        ],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("c0"), 35], vec![sym("set!"), sym("needs_bar"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("slen"), 1], vec![sym("=="), sym("c0"), 46]],
                        vec![sym("set!"), sym("needs_bar"), 1]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("slen"), 3],
                            vec![sym("=="), sym("c0"), 110],
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp_i")], 1]],
                                105
                            ],
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp_i")], 2]],
                                108
                            ]
                        ],
                        vec![sym("set!"), sym("needs_bar"), 1]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("slen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("c"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp_i")], sym("i")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("c"), 124], vec![sym("=="), sym("c"), 92]],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("needs_bar"), 1],
                                    vec![sym("set!"), sym("esc_extra"), vec![sym("+"), sym("esc_extra"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("lut_i")], sym("c")]
                                            ],
                                            0
                                        ],
                                        vec![sym("and"), vec![sym(">="), sym("c"), 65], vec![sym("<="), sym("c"), 90]]
                                    ],
                                    vec![sym("set!"), sym("needs_bar"), 1]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("needs_bar"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("k0"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("=="), sym("c0"), 45], vec![sym(">"), sym("slen"), 1]],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("k0"), sym("slen")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("dk"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp_i")], sym("k0")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<"), sym("dk"), 48], vec![sym(">"), sym("dk"), 57]],
                                        vec![sym("break")]
                                    ]
                                ],
                                vec![sym("set!"), sym("k0"), vec![sym("+"), sym("k0"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("k0"), sym("slen")],
                                vec![sym("set!"), sym("needs_bar"), 1],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("p1"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("=="), sym("c0"), 45], vec![sym("=="), sym("c0"), 43]],
                                                1,
                                                0
                                            ]
                                        ],
                                        vec![sym("e1"), sym("i64"), 0]
                                    ],
                                    vec![sym("set!"), sym("e1"), sym("p1")],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("e1"), sym("slen")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("d1"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp_i")], sym("e1")]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("<"), sym("d1"), 48], vec![sym(">"), sym("d1"), 57]],
                                                vec![sym("break")]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("e1"), vec![sym("+"), sym("e1"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("e1"), sym("p1")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("e2"), sym("i64"), sym("e1")],
                                                vec![sym("has_dot"), sym("i64"), 0],
                                                vec![sym("bad_dot"), sym("i64"), 0]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("<"), sym("e1"), sym("slen")],
                                                    vec![
                                                        sym("=="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp_i")], sym("e1")]
                                                        ],
                                                        46
                                                    ]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("set!"), sym("e2"), vec![sym("+"), sym("e1"), 1]],
                                                    vec![
                                                        sym("while"),
                                                        vec![sym("<"), sym("e2"), sym("slen")],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("d2"),
                                                                    sym("i64"),
                                                                    vec![
                                                                        sym("zext"),
                                                                        sym("i64"),
                                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp_i")], sym("e2")]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("or"), vec![sym("<"), sym("d2"), 48], vec![sym(">"), sym("d2"), 57]],
                                                                vec![sym("break")]
                                                            ]
                                                        ],
                                                        vec![sym("set!"), sym("e2"), vec![sym("+"), sym("e2"), 1]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("e2"), vec![sym("+"), sym("e1"), 1]],
                                                        vec![sym("set!"), sym("bad_dot"), 1],
                                                        vec![sym("set!"), sym("has_dot"), 1]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("bad_dot"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("e3"), sym("i64"), sym("e2")], vec![sym("has_exp"), sym("i64"), 0]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("<"), sym("e2"), sym("slen")],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("ce"),
                                                                    sym("i64"),
                                                                    vec![
                                                                        sym("zext"),
                                                                        sym("i64"),
                                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp_i")], sym("e2")]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("or"), vec![sym("=="), sym("ce"), 101], vec![sym("=="), sym("ce"), 69]],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![vec![sym("j"), sym("i64"), vec![sym("+"), sym("e2"), 1]]],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("<"), sym("j"), sym("slen")],
                                                                        vec![
                                                                            sym("let"),
                                                                            vec![
                                                                                vec![
                                                                                    sym("cs"),
                                                                                    sym("i64"),
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp_i")], sym("j")]
                                                                                    ]
                                                                                ]
                                                                            ],
                                                                            vec![
                                                                                sym("if"),
                                                                                vec![sym("or"), vec![sym("=="), sym("cs"), 45], vec![sym("=="), sym("cs"), 43]],
                                                                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    vec![sym("set!"), sym("e3"), sym("j")],
                                                                    vec![
                                                                        sym("while"),
                                                                        vec![sym("<"), sym("e3"), sym("slen")],
                                                                        vec![
                                                                            sym("let"),
                                                                            vec![
                                                                                vec![
                                                                                    sym("d3"),
                                                                                    sym("i64"),
                                                                                    vec![
                                                                                        sym("zext"),
                                                                                        sym("i64"),
                                                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp_i")], sym("e3")]
                                                                                    ]
                                                                                ]
                                                                            ],
                                                                            vec![
                                                                                sym("if"),
                                                                                vec![sym("or"), vec![sym("<"), sym("d3"), 48], vec![sym(">"), sym("d3"), 57]],
                                                                                vec![sym("break")]
                                                                            ]
                                                                        ],
                                                                        vec![sym("set!"), sym("e3"), vec![sym("+"), sym("e3"), 1]]
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym(">"), sym("e3"), sym("j")],
                                                                        vec![sym("set!"), sym("has_exp"), 1],
                                                                        vec![sym("set!"), sym("e3"), -1]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), sym("e3"), sym("slen")],
                                                            vec![sym("or"), vec![sym("!="), sym("has_dot"), 0], vec![sym("!="), sym("has_exp"), 0]]
                                                        ],
                                                        vec![sym("set!"), sym("needs_bar"), 1]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("needs_bar"), 0], vec![sym("ret"), sym("sn")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![sym("call"), "rt_str_alloc", vec![sym("+"), vec![sym("+"), sym("slen"), sym("esc_extra")], 2]]
                            ],
                            vec![
                                sym("sp2"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("sn")], 2], 16]
                            ],
                            vec![
                                sym("op2"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                            ],
                            vec![sym("wp"), sym("i64"), 1],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("op2")],
                            0,
                            vec![sym("trunc"), sym("i8"), 124]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), sym("slen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sp2")], sym("j")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("c"), 124], vec![sym("=="), sym("c"), 92]],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("op2")],
                                            sym("wp"),
                                            vec![sym("trunc"), sym("i8"), 92]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("op2")],
                                            vec![sym("+"), sym("wp"), 1],
                                            vec![sym("trunc"), sym("i8"), sym("c")]
                                        ],
                                        vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 2]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("op2")],
                                            sym("wp"),
                                            vec![sym("trunc"), sym("i8"), sym("c")]
                                        ],
                                        vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 1]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("op2")],
                            sym("wp"),
                            vec![sym("trunc"), sym("i8"), 124]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_fmt_tag_len",
            vec![vec![sym("pfx"), sym("val")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ns"), sym("val"), vec![sym("call"), "rt_w1d_u64_to_str", sym("n")]],
                    vec![sym("s1"), sym("val"), vec![sym("call"), "rt_str_append2", sym("pfx"), sym("ns")]]
                ],
                vec![sym("tailcall"), "rt_str_append2", sym("s1"), vec![sym("data"), "rt_d_fmt_gt"]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_join_rev_chunks",
            vec![vec![sym("rchunks"), sym("val")], vec![sym("tot_len"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("<="), sym("tot_len"), 0],
                vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("tot_len")]],
                    vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                    vec![sym("pos"), sym("i64"), sym("tot_len")],
                    vec![sym("cur"), sym("val"), sym("rchunks")]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]]
                            ],
                            vec![sym("s"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 8]],
                            vec![sym("tl"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 16]],
                            vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("slen"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("pos"), vec![sym("-"), sym("pos"), sym("slen")]],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("oo"), 16], sym("pos")]],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]],
                                    sym("slen")
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("cur"), sym("tl")]
                    ]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ]
    ]
}

/// Part 17 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_fmt_list`, verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_17() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_fmt_list",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("stk"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_b_cons",
                            vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), 8], sym("x")],
                            vec![None]
                        ]
                    ],
                    vec![sym("out"), sym("val"), vec![None]],
                    vec![sym("tot"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("stk")], 7], 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ent"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("stk")], 1]],
                                    8
                                ]
                            ],
                            vec![
                                sym("rest"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("stk")], 1]],
                                    16
                                ]
                            ],
                            vec![
                                sym("tag"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ent")], 1]],
                                    8
                                ]
                            ],
                            vec![
                                sym("item"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ent")], 1]],
                                    16
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("stk"), sym("rest")],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tag"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("out"), vec![sym("call"), "rt_b_cons", sym("item"), sym("out")]],
                                vec![
                                    sym("set!"),
                                    sym("tot"),
                                    vec![
                                        sym("+"),
                                        sym("tot"),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("item")], 2]],
                                            8
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("item")], 7], 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_w1d_fmt_inner", sym("item")]]],
                                    vec![sym("set!"), sym("out"), vec![sym("call"), "rt_b_cons", sym("s"), sym("out")]],
                                    vec![
                                        sym("set!"),
                                        sym("tot"),
                                        vec![
                                            sym("+"),
                                            sym("tot"),
                                            vec![
                                                sym("load"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                                                8
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("hd"),
                                            sym("val"),
                                            vec![
                                                sym("load"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("item")], 1]],
                                                8
                                            ]
                                        ],
                                        vec![
                                            sym("tl"),
                                            sym("val"),
                                            vec![
                                                sym("load"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("item")], 1]],
                                                16
                                            ]
                                        ],
                                        vec![sym("isq"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("hd")], 7], 3],
                                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("tl")], 7], 1],
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("val->i64"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("tl")], 1]],
                                                        16
                                                    ]
                                                ],
                                                7
                                            ]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("sn"),
                                                    sym("val"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hd")], 3]],
                                                        8
                                                    ]
                                                ],
                                                vec![sym("sn_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("sn")], 2]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sn_i")], 8], 5],
                                                    vec![
                                                        sym("=="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("sn_i"), 16]], 0]
                                                        ],
                                                        113
                                                    ],
                                                    vec![
                                                        sym("=="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("sn_i"), 16]], 1]
                                                        ],
                                                        117
                                                    ],
                                                    vec![
                                                        sym("=="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("sn_i"), 16]], 2]
                                                        ],
                                                        111
                                                    ],
                                                    vec![
                                                        sym("=="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("sn_i"), 16]], 3]
                                                        ],
                                                        116
                                                    ],
                                                    vec![
                                                        sym("=="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("sn_i"), 16]], 4]
                                                        ],
                                                        101
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("isq"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("isq"), 1],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("set!"),
                                                sym("out"),
                                                vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_fmt_squote"], sym("out")]
                                            ],
                                            vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), 1]],
                                            vec![
                                                sym("set!"),
                                                sym("stk"),
                                                vec![
                                                    sym("call"),
                                                    "rt_b_cons",
                                                    vec![
                                                        sym("call"),
                                                        "rt_b_cons",
                                                        vec![sym("fix-word"), 8],
                                                        vec![
                                                            sym("load"),
                                                            sym("val"),
                                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("tl")], 1]],
                                                            8
                                                        ]
                                                    ],
                                                    sym("stk")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("rl"), sym("val"), vec![None]],
                                                vec![sym("cur"), sym("val"), sym("item")],
                                                vec![sym("fst"), sym("i64"), 1]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("out"),
                                                vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_lparen"], sym("out")]
                                            ],
                                            vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), 1]],
                                            vec![
                                                sym("while"),
                                                vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("el"),
                                                            sym("val"),
                                                            vec![
                                                                sym("load"),
                                                                sym("val"),
                                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                                                8
                                                            ]
                                                        ]
                                                    ],
                                                    vec![sym("set!"), sym("rl"), vec![sym("call"), "rt_b_cons", sym("el"), sym("rl")]],
                                                    vec![
                                                        sym("set!"),
                                                        sym("cur"),
                                                        vec![
                                                            sym("load"),
                                                            sym("val"),
                                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                                            16
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("stk"),
                                                vec![
                                                    sym("call"),
                                                    "rt_b_cons",
                                                    vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), 0], vec![sym("data"), "rt_d_rparen"]],
                                                    sym("stk")
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("val->i64"), sym("cur")], 7],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("set!"),
                                                        sym("stk"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_b_cons",
                                                            vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), 8], sym("cur")],
                                                            sym("stk")
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("set!"),
                                                        sym("stk"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_b_cons",
                                                            vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), 0], vec![sym("data"), "rt_d_dot"]],
                                                            sym("stk")
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("rl")], 7], 1],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("fst"), 0],
                                                    vec![
                                                        sym("set!"),
                                                        sym("stk"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_b_cons",
                                                            vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), 0], vec![sym("data"), "rt_d_sp"]],
                                                            sym("stk")
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("set!"),
                                                    sym("stk"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_b_cons",
                                                        vec![
                                                            sym("call"),
                                                            "rt_b_cons",
                                                            vec![sym("fix-word"), 8],
                                                            vec![
                                                                sym("load"),
                                                                sym("val"),
                                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rl")], 1]],
                                                                8
                                                            ]
                                                        ],
                                                        sym("stk")
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("fst"), 0],
                                                vec![
                                                    sym("set!"),
                                                    sym("rl"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("rl")], 1]],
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
                ],
                vec![sym("tailcall"), "rt_w1d_join_rev_chunks", sym("out"), sym("tot")]
            ]
        ]
    ]
}

/// Part 18 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
/// `rt_w1d_fmt_inner` .. `rt_b_sym` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_poly_part_18() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_fmt_inner",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), vec![sym("data"), "rt_d_nil"]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("w"), vec![sym("val->i64"), vec![sym("true")]]],
                    vec![sym("ret"), vec![sym("data"), "rt_d_t"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![sym("tailcall"), "rt_b_number_to_string", sym("x")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 6],
                    vec![sym("tailcall"), "rt_b_number_to_string", sym("x")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 0]
                ],
                vec![sym("if"), vec![sym("=="), sym("tg"), 3], vec![sym("tailcall"), "rt_w1d_fmt_sym", sym("x")]],
                vec![sym("if"), vec![sym("=="), sym("tg"), 4], vec![sym("ret"), vec![sym("data"), "rt_d_clo_str"]]],
                vec![sym("if"), vec![sym("=="), sym("tg"), 1], vec![sym("tailcall"), "rt_w1d_fmt_list", sym("x")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("op_i"), sym("i64"), vec![sym("-"), sym("w"), 5]],
                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 0]],
                            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 216],
                            vec![sym("ret"), vec![sym("call-rt"), "rt_b_f64_to_str", sym("x")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 200],
                            vec![sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 168],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                vec![sym("data"), "rt_d_fmt_map_pfx"],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 136],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                vec![sym("data"), "rt_d_fmt_i64v_pfx"],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 56],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                vec![sym("data"), "rt_d_fmt_f64v_pfx"],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 88],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                vec![sym("data"), "rt_d_fmt_f32v_pfx"],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 184],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                vec![sym("data"), "rt_d_fmt_i32v_pfx"],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 248],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                vec![sym("data"), "rt_d_fmt_u8v_pfx"],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 176],
                            vec![sym("ret"), vec![sym("data"), "rt_d_fmt_fut"]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 64],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_fmt_tag_len",
                                vec![sym("data"), "rt_d_fmt_eb_pfx"],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 24]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("sub"), 96], vec![sym("ret"), vec![sym("data"), "rt_d_fmt_mb"]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 72],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("pv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 8]],
                                    vec![sym("ns"), sym("val"), vec![sym("call"), "rt_w1d_u64_to_str", vec![sym("shr"), sym("pv"), 32]]],
                                    vec![
                                        sym("ls"),
                                        sym("val"),
                                        vec![sym("call"), "rt_w1d_u64_to_str", vec![sym("and"), sym("pv"), 4294967295]]
                                    ],
                                    vec![
                                        sym("s1"),
                                        sym("val"),
                                        vec![sym("call"), "rt_str_append2", vec![sym("data"), "rt_d_fmt_pid_pfx"], sym("ns")]
                                    ],
                                    vec![
                                        sym("s2"),
                                        sym("val"),
                                        vec![sym("call"), "rt_str_append2", sym("s1"), vec![sym("data"), "rt_d_fmt_dotch"]]
                                    ],
                                    vec![sym("s3"), sym("val"), vec![sym("call"), "rt_str_append2", sym("s2"), sym("ls")]]
                                ],
                                vec![sym("tailcall"), "rt_str_append2", sym("s3"), vec![sym("data"), "rt_d_fmt_gt"]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 104],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], 8]],
                                    vec![
                                        sym("rchunks"),
                                        sym("val"),
                                        vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_vec_open"], vec![None]]
                                    ],
                                    vec![sym("tot"), sym("i64"), 2],
                                    vec![sym("i"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("n")],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("i"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("set!"),
                                                sym("rchunks"),
                                                vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_sp"], sym("rchunks")]
                                            ],
                                            vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), 1]]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("el"),
                                                sym("val"),
                                                vec![
                                                    sym("loadx"),
                                                    sym("val"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("x")], 5]],
                                                    sym("i"),
                                                    8,
                                                    16
                                                ]
                                            ],
                                            vec![sym("es"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("el")]]
                                        ],
                                        vec![sym("set!"), sym("rchunks"), vec![sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
                                        vec![
                                            sym("set!"),
                                            sym("tot"),
                                            vec![
                                                sym("+"),
                                                sym("tot"),
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("es")], 2]],
                                                    8
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("rchunks"),
                                    vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_rparen"], sym("rchunks")]
                                ],
                                vec![sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), vec![sym("+"), sym("tot"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8], 3]],
                                    vec![
                                        sym("rchunks"),
                                        sym("val"),
                                        vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_vec_open"], vec![None]]
                                    ],
                                    vec![sym("tot"), sym("i64"), 2],
                                    vec![sym("i"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("n")],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("i"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("set!"),
                                                sym("rchunks"),
                                                vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_sp"], sym("rchunks")]
                                            ],
                                            vec![sym("set!"), sym("tot"), vec![sym("+"), sym("tot"), 1]]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("oc"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("x")], 5]],
                                            vec![
                                                sym("el"),
                                                sym("val"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("i"), 0],
                                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("oc")], 8],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("sub"), 120],
                                                        vec![
                                                            sym("call"),
                                                            "rt_f64_box",
                                                            vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                                                        ],
                                                        vec![
                                                            sym("call"),
                                                            "rt_w1d_i64_to_val",
                                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("es"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("el")]]
                                        ],
                                        vec![sym("set!"), sym("rchunks"), vec![sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
                                        vec![
                                            sym("set!"),
                                            sym("tot"),
                                            vec![
                                                sym("+"),
                                                sym("tot"),
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("es")], 2]],
                                                    8
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("rchunks"),
                                    vec![sym("call"), "rt_b_cons", vec![sym("data"), "rt_d_rparen"], sym("rchunks")]
                                ],
                                vec![sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), vec![sym("+"), sym("tot"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("data"), "rt_d_obj_str"]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_format_sexp",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("x")], 7], 1],
                vec![sym("tailcall"), "rt_w1d_fmt_list", sym("x")]
            ],
            vec![sym("tailcall"), "rt_w1d_fmt_inner", sym("x")]
        ],
        vec![
            sym("routine"),
            "rt_b_str",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![sym("if"), vec![sym("=="), sym("tg"), 2], vec![sym("ret"), sym("x")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![sym("tailcall"), "rt_b_number_to_string", sym("x")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 6],
                    vec![sym("tailcall"), "rt_b_number_to_string", sym("x")]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tg"), 3], vec![sym("=="), sym("w"), 7]],
                    vec![sym("tailcall"), "rt_b_symbol_to_string", sym("x")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sub"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                    248
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 200],
                            vec![sym("tailcall"), "rt_b_slice_to_string", sym("x")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 216],
                            vec![sym("tailcall"), "rt_b_f64_to_str", sym("x")]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_b_format_sexp", sym("x")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sym",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("x")], 7]]],
                vec![sym("if"), vec![sym("=="), sym("tg"), 3], vec![sym("ret"), sym("x")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![sym("tailcall"), "rt_b_string_to_symbol", sym("x")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sub"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("x")], 5]],
                                        0
                                    ],
                                    248
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 200],
                            vec![sym("tailcall"), "rt_b_slice_to_symbol", sym("x")]
                        ]
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1d_err_expects_val",
                    vec![sym("data"), "rt_d_ef_sym"],
                    vec![sym("val->i64"), sym("x")]
                ]
            ]
        ]
    ]
}

/// Part 19 of the Group G polymorphic routine bundle: frameless strbuf copy/clear/to-str and sandboxed byte-eq helpers.
// local
fn xa_air_rt_w1d_poly_part_19() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_eq_bytes_sb",
            vec![vec![sym("b1"), sym("i64")], vec![sym("b2"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("shr"), sym("n"), 6]],
            vec![sym("tailcall"), "rt_w1d_eq_bytes_raw", sym("b1"), sym("n"), sym("b2"), sym("n")]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_copy_long",
            vec![
                vec![sym("sb"), sym("val")],
                vec![sym("src_i"), sym("i64")],
                vec![sym("dst_i"), sym("i64")],
                vec![sym("count"), sym("i64")],
                vec![sym("new_n"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst_i")]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("src_i")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("count"), 2048],
                    vec![
                        sym("impl"),
                        vec![
                            sym("x86-64"),
                            vec![sym("call-void"), "rt_w1f_u8_copy_avx", sym("dst_i"), sym("src_i"), sym("count")]
                        ],
                        vec![
                            sym("aarch64"),
                            vec![sym("call-void"), "rt_w1f_u8_copy_avx", sym("dst_i"), sym("src_i"), sym("count")]
                        ],
                        vec![sym("portable"), vec![sym("memcpy"), sym("dp"), sym("sp"), sym("count")]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), 0],
                            vec![sym("lim"), sym("i64"), vec![sym("-"), sym("count"), 32]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("off"), sym("lim")],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("dp"),
                                sym("off"),
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("off")]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("dp"),
                                vec![sym("+"), sym("off"), 16],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("+"), sym("off"), 16]]
                            ],
                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 32]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            sym("lim"),
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("lim")]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            vec![sym("-"), sym("count"), 16],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("count"), 16]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("val->i64"), sym("sb")]],
                3,
                sym("new_n")
            ],
            vec![sym("ret"), sym("sb")]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_to_str_slow",
            vec![vec![sym("sb"), sym("val")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("n"), 6]]]
            ],
            vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc_any", sym("n")]],
                    vec![
                        sym("dst"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 14]]
                    ],
                    vec![
                        sym("src"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("sb")], 19]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("n"), 512],
                    vec![sym("memcpy"), sym("dst"), sym("src"), sym("n")],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("n"), 32],
                        vec![
                            sym("let"),
                            vec![vec![sym("off"), sym("i64"), 0], vec![sym("lim"), sym("i64"), vec![sym("-"), sym("n"), 32]]],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("off"), sym("lim")],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dst"),
                                    sym("off"),
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("src"), sym("off")]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dst"),
                                    vec![sym("+"), sym("off"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("src"), vec![sym("+"), sym("off"), 16]]
                                ],
                                vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 32]]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("dst"),
                                sym("lim"),
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("src"), sym("lim")]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("dst"),
                                vec![sym("-"), sym("n"), 16],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("src"), vec![sym("-"), sym("n"), 16]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("n"), 16],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dst"),
                                    0,
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("src"), 0]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dst"),
                                    vec![sym("-"), sym("n"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("src"), vec![sym("-"), sym("n"), 16]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("n"), 8],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("src"), 0]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dst"),
                                        vec![sym("-"), sym("n"), 8],
                                        vec![sym("load"), sym("i64"), sym("src"), vec![sym("-"), sym("n"), 8]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("n"), 4],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("load"), sym("i32"), sym("src"), 0]],
                                        vec![
                                            sym("store"),
                                            sym("i32"),
                                            sym("dst"),
                                            vec![sym("-"), sym("n"), 4],
                                            vec![sym("load"), sym("i32"), sym("src"), vec![sym("-"), sym("n"), 4]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("n"), 2],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i16"), sym("dst"), 0, vec![sym("load"), sym("i16"), sym("src"), 0]],
                                            vec![
                                                sym("store"),
                                                sym("i8"),
                                                sym("dst"),
                                                vec![sym("-"), sym("n"), 1],
                                                vec![sym("load"), sym("i8"), sym("src"), vec![sym("-"), sym("n"), 1]]
                                            ]
                                        ],
                                        vec![sym("store"), sym("i8"), sym("dst"), 0, vec![sym("load"), sym("i8"), sym("src"), 0]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_str_fill_long",
            vec![vec![sym("dst"), sym("i64")], vec![sym("src_i"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), 16]]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("src_i")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("n"), 512],
                    vec![sym("memcpy"), sym("dp"), sym("sp"), sym("n")],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), 0], vec![sym("lim"), sym("i64"), vec![sym("-"), sym("n"), 32]]],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("off"), sym("lim")],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("dp"),
                                sym("off"),
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("off")]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("dp"),
                                vec![sym("+"), sym("off"), 16],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("+"), sym("off"), 16]]
                            ],
                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 32]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            sym("lim"),
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("lim")]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            vec![sym("-"), sym("n"), 16],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("n"), 16]]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 2]]]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_clear_slow",
            vec![vec![sym("sb"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("sb")]], 3, 0],
                    vec![sym("ret"), sym("sb")]
                ]
            ],
            vec![sym("tailcall"), "rt_b_strbuf_clear", sym("sb")]
        ]
    ]
}

/// Part 20 of the Group G polymorphic routine bundle: bounded byte scan (`rt_w1d_bounded_scan`, `rt_b_bytes_find_byte_in`)
/// and `rt_w1d_sfind_tail8` (placed here so data_bytes and data_str stay under the 3000 LOC shard cap).
// local
fn xa_air_rt_w1d_poly_part_20() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_bounded_scan",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("start"), sym("val")],
                vec![sym("end"), sym("val")],
                vec![sym("mode"), sym("i64")],
                vec![sym("target"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("a"), sym("i64"), vec![sym("val->i64"), sym("start")]],
                    vec![sym("b"), sym("i64"), vec![sym("val->i64"), sym("end")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("a"), sym("b")], 7], 0],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                        vec![sym("lo"), sym("i64"), vec![sym("sar"), sym("a"), 3]],
                        vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("b"), 3]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("hi"), 0], vec![sym("set!"), sym("hi"), 0]],
                    vec![sym("if"), vec![sym(">"), sym("hi"), sym("n")], vec![sym("set!"), sym("hi"), sym("n")]],
                    vec![sym("if"), vec![sym("<"), sym("lo"), 0], vec![sym("set!"), sym("lo"), 0]],
                    vec![sym("if"), vec![sym(">"), sym("lo"), sym("hi")], vec![sym("set!"), sym("lo"), sym("hi")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![sym("+"), 1, vec![sym("shr"), vec![sym("-"), sym("hi"), sym("lo")], 6]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("mode"), 0],
                            vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("lo"), sym("hi"), sym("target")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("mode"), 1],
                            vec![sym("tailcall"), "rt_w1d_json_special", vec![sym("+"), sym("ws"), 14], sym("lo"), sym("hi")]
                        ],
                        vec![sym("tailcall"), "rt_w1d_skip_ws_rest", vec![sym("+"), sym("ws"), 14], sym("lo"), sym("hi")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_find_byte_in",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("start"), sym("val")],
                vec![sym("end"), sym("val")],
                vec![sym("ch"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("a"), sym("i64"), vec![sym("val->i64"), sym("start")]],
                    vec![sym("b"), sym("i64"), vec![sym("val->i64"), sym("end")]],
                    vec![sym("wch"), sym("i64"), vec![sym("val->i64"), sym("ch")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("or"), vec![sym("xor"), sym("ws"), 2], sym("a")],
                                vec![sym("or"), sym("b"), sym("wch")]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("wch"), 7], 0],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                            vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("target"), sym("i64"), vec![sym("and"), vec![sym("sar"), sym("wch"), 3], 255]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("tailcall"), "rt_w1d_bounded_scan", sym("s"), sym("start"), sym("end"), 0, sym("target")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                            vec![sym("lo"), sym("i64"), vec![sym("sar"), sym("a"), 3]],
                            vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("b"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("u>"), sym("hi"), sym("n")], vec![sym("u>"), sym("lo"), sym("hi")]],
                            vec![
                                sym("progn"),
                                vec![sym("if"), vec![sym("<"), sym("hi"), 0], vec![sym("set!"), sym("hi"), 0]],
                                vec![sym("if"), vec![sym(">"), sym("hi"), sym("n")], vec![sym("set!"), sym("hi"), sym("n")]],
                                vec![sym("if"), vec![sym("<"), sym("lo"), 0], vec![sym("set!"), sym("lo"), 0]],
                                vec![sym("if"), vec![sym(">"), sym("lo"), sym("hi")], vec![sym("set!"), sym("lo"), sym("hi")]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("lo"), sym("hi")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                        vec![
                            sym("let"),
                            vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]]]],
                            vec![
                                sym("impl"),
                                vec![
                                    sym("x86-64"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("n"), 16],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("vt"),
                                                    vec![sym("vec"), sym("i8"), 16],
                                                    vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], sym("target")]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym(">="), vec![sym("-"), sym("hi"), sym("lo")], 64],
                                                    vec![
                                                        sym("!="),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                                        0
                                                    ]
                                                ],
                                                vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("lo"), sym("hi"), sym("target")]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<="), vec![sym("+"), sym("lo"), 16], sym("hi")],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("m0"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("vmask"),
                                                                vec![
                                                                    sym("veq"),
                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("lo")],
                                                                    sym("vt")
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("m0"), 0],
                                                        vec![
                                                            sym("ret"),
                                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("lo"), vec![sym("ctz"), sym("m0")]], 3]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![sym("p"), sym("i64"), vec![sym("+"), sym("lo"), 16]],
                                                            vec![sym("cap"), sym("i64"), vec![sym("+"), sym("lo"), 272]]
                                                        ],
                                                        vec![sym("if"), vec![sym(">"), sym("cap"), sym("hi")], vec![sym("set!"), sym("cap"), sym("hi")]],
                                                        vec![
                                                            sym("while"),
                                                            vec![sym("<="), vec![sym("+"), sym("p"), 32], sym("cap")],
                                                            vec![
                                                                sym("let"),
                                                                vec![
                                                                    vec![
                                                                        sym("v0"),
                                                                        vec![sym("vec"), sym("i8"), 16],
                                                                        vec![
                                                                            sym("veq"),
                                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("p")],
                                                                            sym("vt")
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("v1"),
                                                                        vec![sym("vec"), sym("i8"), 16],
                                                                        vec![
                                                                            sym("veq"),
                                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("+"), sym("p"), 16]],
                                                                            sym("vt")
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("!="), vec![sym("vmask"), vec![sym("vor"), sym("v0"), sym("v1")]], 0],
                                                                    vec![
                                                                        sym("let"),
                                                                        vec![vec![sym("ma"), sym("i64"), vec![sym("vmask"), sym("v0")]]],
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("!="), sym("ma"), 0],
                                                                            vec![
                                                                                sym("ret"),
                                                                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("p"), vec![sym("ctz"), sym("ma")]], 3]]
                                                                            ],
                                                                            vec![
                                                                                sym("ret"),
                                                                                vec![
                                                                                    sym("fix-word"),
                                                                                    vec![
                                                                                        sym("shl"),
                                                                                        vec![sym("+"), vec![sym("+"), sym("p"), 16], vec![sym("ctz"), vec![sym("vmask"), sym("v1")]]],
                                                                                        3
                                                                                    ]
                                                                                ]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 32]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("<="), vec![sym("+"), sym("p"), 16], sym("cap")],
                                                            vec![
                                                                sym("let"),
                                                                vec![
                                                                    vec![
                                                                        sym("m1"),
                                                                        sym("i64"),
                                                                        vec![
                                                                            sym("vmask"),
                                                                            vec![
                                                                                sym("veq"),
                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("p")],
                                                                                sym("vt")
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("!="), sym("m1"), 0],
                                                                    vec![
                                                                        sym("ret"),
                                                                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("p"), vec![sym("ctz"), sym("m1")]], 3]]
                                                                    ]
                                                                ],
                                                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 16]]
                                                            ]
                                                        ],
                                                        vec![sym("if"), vec![sym("=="), sym("p"), sym("hi")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("<"), vec![sym("-"), sym("hi"), sym("p")], 16],
                                                            vec![
                                                                sym("let*"),
                                                                vec![
                                                                    vec![
                                                                        sym("base"),
                                                                        sym("i64"),
                                                                        vec![
                                                                            sym("select"),
                                                                            vec![sym("<="), vec![sym("+"), sym("p"), 16], sym("n")],
                                                                            sym("p"),
                                                                            vec![sym("-"), sym("n"), 16]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("mt"),
                                                                        sym("i64"),
                                                                        vec![
                                                                            sym("shr"),
                                                                            vec![
                                                                                sym("vmask"),
                                                                                vec![
                                                                                    sym("veq"),
                                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("base")],
                                                                                    sym("vt")
                                                                                ]
                                                                            ],
                                                                            vec![sym("-"), sym("p"), sym("base")]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("!="), sym("mt"), 0],
                                                                    vec![
                                                                        sym("let"),
                                                                        vec![vec![sym("idx"), sym("i64"), vec![sym("+"), sym("p"), vec![sym("ctz"), sym("mt")]]]],
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("<"), sym("idx"), sym("hi")],
                                                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("idx"), 3]]]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![sym("ret"), vec![sym("i64->val"), -8]]
                                                            ]
                                                        ],
                                                        vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p"), sym("hi"), sym("target")]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("base"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("select"),
                                                            vec![sym("<="), vec![sym("+"), sym("lo"), 16], sym("n")],
                                                            sym("lo"),
                                                            vec![sym("-"), sym("n"), 16]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("mt"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("shr"),
                                                            vec![
                                                                sym("vmask"),
                                                                vec![
                                                                    sym("veq"),
                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("base")],
                                                                    sym("vt")
                                                                ]
                                                            ],
                                                            vec![sym("-"), sym("lo"), sym("base")]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("mt"), 0],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("idx"), sym("i64"), vec![sym("+"), sym("lo"), vec![sym("ctz"), sym("mt")]]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("<"), sym("idx"), sym("hi")],
                                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("idx"), 3]]]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("ret"), vec![sym("i64->val"), -8]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), vec![sym("-"), sym("hi"), sym("lo")], 16],
                                        vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("lo"), sym("hi"), sym("target")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("lo"), sym("hi")],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("lo")]],
                                        sym("target")
                                    ],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("lo"), 3]]]
                                ],
                                vec![sym("set!"), sym("lo"), vec![sym("+"), sym("lo"), 1]]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sfind_tail8",
            vec![
                vec![sym("hp"), sym("ptr")],
                vec![sym("np"), sym("ptr")],
                vec![sym("si"), sym("i64")],
                vec![sym("lim"), sym("i64")],
                vec![sym("nlen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ones"), sym("i64"), 72340172838076673],
                    vec![sym("highs"), sym("i64"), -9187201950435737472],
                    vec![
                        sym("pat0"),
                        sym("i64"),
                        vec![
                            sym("*"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), 0]],
                            sym("ones")
                        ]
                    ],
                    vec![
                        sym("x0"),
                        sym("i64"),
                        vec![sym("xor"), vec![sym("load"), sym("i64"), sym("hp"), sym("si")], sym("pat0")]
                    ],
                    vec![
                        sym("hz0"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("and"), vec![sym("-"), sym("x0"), sym("ones")], vec![sym("xor"), sym("x0"), -1]],
                            sym("highs")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("hz0"), 0],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_sfind_tail",
                        sym("hp"),
                        sym("np"),
                        vec![sym("+"), sym("si"), vec![sym("shr"), vec![sym("ctz"), sym("hz0")], 3]],
                        sym("lim"),
                        sym("nlen")
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("last8"), sym("i64"), vec![sym("-"), sym("lim"), 7]],
                        vec![
                            sym("y0"),
                            sym("i64"),
                            vec![sym("xor"), vec![sym("load"), sym("i64"), sym("hp"), sym("last8")], sym("pat0")]
                        ],
                        vec![
                            sym("hy0"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("and"), vec![sym("-"), sym("y0"), sym("ones")], vec![sym("xor"), sym("y0"), -1]],
                                sym("highs")
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hy0"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("cand"),
                                    sym("i64"),
                                    vec![sym("+"), sym("last8"), vec![sym("shr"), vec![sym("ctz"), sym("hy0")], 3]]
                                ],
                                vec![sym("lo"), sym("i64"), vec![sym("+"), sym("si"), 8]]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_sfind_tail",
                                sym("hp"),
                                sym("np"),
                                vec![sym("select"), vec![sym("<"), sym("cand"), sym("lo")], sym("lo"), sym("cand")],
                                sym("lim"),
                                sym("nlen")
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), -8]]
                ]
            ]
        ]
    ]
}

/// Returns Wave 1 Data upgraded polymorphic routines (equal, len, at, put, format-sexp, str, sym)
/// that override M4a core stubs to handle maps, slices, packed vectors, and BigInts.
pub fn xa_air_rt_w1d_poly_routines() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            xa_air_rt_w1d_poly_part_01(),
            xa_air_rt_w1d_poly_part_02(),
            xa_air_rt_w1d_poly_part_03(),
            vec![xa_air_rt_w1d_has_nan_form()],
            vec![xa_air_rt_w1d_eq_rec_form()],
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
}

/// The beam result sort kernels shared by f64-beam-sort and the pool walk of f32-beam-search.
pub fn xa_air_rt_w1d_beam_sort() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_pairs_order",
            vec![vec![sym("h"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("wh"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("pe"), sym("i64"), vec![sym("+"), sym("h"), vec![sym("shl"), sym("n"), 4]]],
                    vec![sym("p"), sym("i64"), vec![sym("+"), sym("h"), 16]],
                    vec![sym("q"), sym("i64"), sym("h")]
                ],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("<"), sym("p"), sym("pe")],
                        vec![
                            sym("f<"),
                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("p")], 0],
                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("p")], -16]
                        ]
                    ],
                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym(">="), sym("p"), sym("pe")], vec![sym("=="), sym("wh"), 0]],
                    vec![sym("ret"), vec![sym("select"), vec![sym(">="), sym("p"), sym("pe")], 2, 0]]
                ],
                vec![sym("set!"), sym("p"), vec![sym("+"), sym("h"), 16]],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("<"), sym("p"), sym("pe")],
                        vec![
                            sym("f<"),
                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("p")], 0],
                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("q")], 0]
                        ],
                        vec![
                            sym("or"),
                            vec![sym(">="), vec![sym("+"), sym("p"), 16], sym("pe")],
                            vec![
                                sym("f<"),
                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("p")], 16],
                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("q")], 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 32]],
                    vec![sym("set!"), sym("q"), vec![sym("+"), sym("q"), 16]]
                ],
                vec![sym("ret"), vec![sym("select"), vec![sym(">="), sym("p"), sym("pe")], 1, 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_pairs_select",
            vec![vec![sym("h"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pe"), sym("i64"), vec![sym("+"), sym("h"), vec![sym("shl"), sym("n"), 4]]],
                    vec![
                        sym("pm"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            sym("h"),
                            vec![
                                sym("shl"),
                                vec![sym("-"), vec![sym("select"), vec![sym("<"), sym("m"), sym("n")], sym("m"), sym("n")], 1],
                                4
                            ]
                        ]
                    ],
                    vec![sym("pt"), sym("i64"), vec![sym("+"), sym("h"), 16]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("pt"), sym("pe")],
                    vec![
                        sym("let"),
                        vec![vec![sym("key"), sym("f64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pt")], 0]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<="), sym("pt"), sym("pm")],
                                vec![sym("f<"), sym("key"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pm")], 0]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("pay"), sym("f64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pt")], 8]],
                                    vec![
                                        sym("pj"),
                                        sym("i64"),
                                        vec![sym("select"), vec![sym("<="), sym("pt"), sym("pm")], sym("pt"), sym("pm")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("pt"), sym("pm")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("f64"),
                                            vec![sym("i64->ptr"), sym("pt")],
                                            0,
                                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pm")], 0]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("f64"),
                                            vec![sym("i64->ptr"), sym("pt")],
                                            8,
                                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pm")], 8]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("and"),
                                        vec![sym(">"), sym("pj"), sym("h")],
                                        vec![sym("f<"), sym("key"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], -16]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("f64"),
                                        vec![sym("i64->ptr"), sym("pj")],
                                        0,
                                        vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], -16]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("f64"),
                                        vec![sym("i64->ptr"), sym("pj")],
                                        8,
                                        vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], -8]
                                    ],
                                    vec![sym("set!"), sym("pj"), vec![sym("-"), sym("pj"), 16]]
                                ],
                                vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], 0, sym("key")],
                                vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], 8, sym("pay")],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym(">"), sym("pj"), sym("h")],
                                        vec![
                                            sym("not"),
                                            vec![sym("f<"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pj")], -16], sym("key")]
                                        ]
                                    ],
                                    vec![sym("ret"), 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("not"),
                                    vec![sym("f<"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("pm")], 0], sym("key")]
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("pt"), vec![sym("+"), sym("pt"), 16]]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_beam_sort_run",
            vec![vec![sym("ws"), sym("i64")], vec![sym("b"), sym("i64")], vec![sym("m"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 11]]],
                    vec![
                        sym("k"),
                        sym("i64"),
                        vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]]
                    ],
                    vec![
                        sym("rn0"),
                        sym("i64"),
                        vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 24]]
                    ],
                    vec![
                        sym("rn"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![sym("and"), vec![sym(">="), sym("rn0"), 0], vec![sym("<="), sym("rn0"), sym("k")]],
                            sym("rn0"),
                            sym("k")
                        ]
                    ],
                    vec![
                        sym("rb"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("+"), sym("ws"), 11], vec![sym("shl"), vec![sym("+"), sym("b"), 4], 3]]
                    ],
                    vec![
                        sym("sel"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("m"), 0],
                                vec![sym("<="), vec![sym("shl"), sym("m"), 2], sym("k")]
                            ],
                            1,
                            0
                        ]
                    ],
                    vec![
                        sym("o"),
                        sym("i64"),
                        vec![sym("call"), "rt_w1d_pairs_order", sym("rb"), sym("rn"), vec![sym("-"), 1, sym("sel")]]
                    ],
                    vec![sym("j"), sym("i64"), vec![sym("-"), vec![sym("shr"), sym("rn"), 1], 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("o"), 2], vec![sym("!="), sym("sel"), 0]],
                    vec![sym("call-void"), "rt_w1d_pairs_reverse", sym("rb"), sym("rn")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("o"), 2],
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("sel"), 0],
                            vec![sym("!="), vec![sym("call"), "rt_w1d_pairs_select", sym("rb"), sym("rn"), sym("m")], 0]
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("o"), 0],
                    vec![
                        sym("while"),
                        vec![sym(">="), sym("j"), 0],
                        vec![
                            sym("call-void"),
                            "rt_w1d_heap_down_max",
                            sym("rb"),
                            sym("rn"),
                            sym("j"),
                            vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("rb")], sym("j"), 16, 0],
                            vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("rb")], sym("j"), 16, 8],
                            0
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("rn"), 1],
                    vec![
                        sym("call-void"),
                        "rt_w1d_heap_down_max",
                        sym("rb"),
                        sym("rn"),
                        0,
                        vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("rb")], 0],
                        vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("rb")], 8],
                        vec![sym("-"), sym("rn"), 1]
                    ]
                ],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Public beam builtins: copying rt_b_* forms and in-place rt_fbip_* forms (unique s in mutable memory).
pub fn xa_air_rt_w1d_beam_pub() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_f64_beam_reset",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("beam_v"), sym("val")],
                vec![sym("k_v"), sym("val")],
                vec![sym("a_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("call"), "rt_w1d_beam_reset_chk", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("val"), vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                vec![
                    sym("call-void"),
                    "rt_w1d_beam_reset_run",
                    vec![sym("val->i64"), sym("c")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("beam_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("k_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("a_v")], 3]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f64_beam_reset",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("beam_v"), sym("val")],
                vec![sym("k_v"), sym("val")],
                vec![sym("a_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                vec![sym("tailcall"), "rt_b_f64_beam_reset", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("call"), "rt_w1d_beam_reset_chk", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("call-void"),
                "rt_w1d_beam_reset_run",
                vec![sym("val->i64"), sym("s")],
                vec![sym("sar"), vec![sym("val->i64"), sym("beam_v")], 3],
                vec![sym("sar"), vec![sym("val->i64"), sym("k_v")], 3],
                vec![sym("sar"), vec![sym("val->i64"), sym("a_v")], 3]
            ],
            vec![sym("ret"), sym("s")]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_beam_merge",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("ko_v"), sym("val")],
                vec![sym("ids"), sym("val")],
                vec![sym("io_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("beam_v"), sym("val")],
                vec![sym("skip"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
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
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("val"), vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                vec![
                    sym("call-void"),
                    "rt_w1d_beam_merge_run",
                    vec![sym("val->i64"), sym("c")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("ko_v")], 3],
                    vec![sym("val->i64"), sym("ids")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("io_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("beam_v")], 3],
                    vec![sym("val->i64"), sym("skip")]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f64_beam_merge",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("ko_v"), sym("val")],
                vec![sym("ids"), sym("val")],
                vec![sym("io_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("beam_v"), sym("val")],
                vec![sym("skip"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                vec![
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
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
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
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("call-void"),
                "rt_w1d_beam_merge_run",
                vec![sym("val->i64"), sym("s")],
                vec![sym("sar"), vec![sym("val->i64"), sym("ko_v")], 3],
                vec![sym("val->i64"), sym("ids")],
                vec![sym("sar"), vec![sym("val->i64"), sym("io_v")], 3],
                vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                vec![sym("sar"), vec![sym("val->i64"), sym("beam_v")], 3],
                vec![sym("val->i64"), sym("skip")]
            ],
            vec![sym("ret"), sym("s")]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_beam_pop",
            vec![vec![sym("s"), sym("val")], vec![sym("beam_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("val"), vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                vec![
                    sym("call-void"),
                    "rt_w1d_beam_pop_run",
                    vec![sym("val->i64"), sym("c")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("beam_v")], 3]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f64_beam_pop",
            vec![vec![sym("s"), sym("val")], vec![sym("beam_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                vec![sym("tailcall"), "rt_b_f64_beam_pop", sym("s"), sym("beam_v")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("call-void"),
                "rt_w1d_beam_pop_run",
                vec![sym("val->i64"), sym("s")],
                vec![sym("sar"), vec![sym("val->i64"), sym("beam_v")], 3]
            ],
            vec![sym("ret"), sym("s")]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_beam_sort",
            vec![vec![sym("s"), sym("val")], vec![sym("beam_v"), sym("val")], vec![sym("m_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("m_v")], 7], 0],
                    vec![sym("<"), vec![sym("val->i64"), sym("m_v")], 0]
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("val"), vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                vec![
                    sym("call-void"),
                    "rt_w1d_beam_sort_run",
                    vec![sym("val->i64"), sym("c")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("beam_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("m_v")], 3]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f64_beam_sort",
            vec![vec![sym("s"), sym("val")], vec![sym("beam_v"), sym("val")], vec![sym("m_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                vec![sym("tailcall"), "rt_b_f64_beam_sort", sym("s"), sym("beam_v"), sym("m_v")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("m_v")], 7], 0],
                    vec![sym("<"), vec![sym("val->i64"), sym("m_v")], 0]
                ],
                vec![sym("tailcall"), "rt_prim_oob_val"]
            ],
            vec![
                sym("call-void"),
                "rt_w1d_beam_sort_run",
                vec![sym("val->i64"), sym("s")],
                vec![sym("sar"), vec![sym("val->i64"), sym("beam_v")], 3],
                vec![sym("sar"), vec![sym("val->i64"), sym("m_v")], 3]
            ],
            vec![sym("ret"), sym("s")]
        ]
    ]
}

/// One best-first expansion step over a beam block (visited filter + score + merge + pop) and its builtin forms.
pub fn xa_air_rt_w1d_beam_step() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_beam_step_chk",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("b_v"), sym("val")],
                vec![sym("q"), sym("val")],
                vec![sym("fl"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("skip"), sym("val")],
                vec![sym("sl_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_beam_chk", sym("s"), sym("b_v")], 0],
                vec![sym("ret"), -1]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wq"), sym("i64"), vec![sym("val->i64"), sym("q")]],
                    vec![sym("wf"), sym("i64"), vec![sym("val->i64"), sym("fl")]],
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("skip")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wq"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wq")], -5], 248],
                            88
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f32v", sym("wq")], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wf"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wf")], -5], 248],
                            88
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f32v", sym("wf")], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wv"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv")], -5], 248],
                            184
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_i32v", sym("wv")], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wk")], -5], 248],
                            248
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_u8v", sym("wk")], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("val->i64"), sym("rs_v")],
                                vec![
                                    sym("or"),
                                    vec![sym("val->i64"), sym("off_v")],
                                    vec![sym("or"), vec![sym("val->i64"), sym("cnt_v")], vec![sym("val->i64"), sym("sl_v")]]
                                ]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), -1]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("b"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("b_v")], 3]],
                        vec![sym("rs"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3]],
                        vec![sym("off"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3]],
                        vec![sym("cnt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3]],
                        vec![sym("sl"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("sl_v")], 3]],
                        vec![
                            sym("ns"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("s")]], 3]
                        ],
                        vec![sym("nf"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wf")], 3]],
                        vec![sym("nv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv")], 3]],
                        vec![sym("nk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wk")], 3]],
                        vec![
                            sym("sp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("s")], 11]]
                        ],
                        vec![
                            sym("bk"),
                            sym("i64"),
                            vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]]
                        ],
                        vec![
                            sym("ba"),
                            sym("i64"),
                            vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 16]]
                        ],
                        vec![
                            sym("bend"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), sym("b"), 4],
                                vec![sym("shl"), vec![sym("+"), sym("bk"), sym("ba")], 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("b"), 1],
                            vec![sym("<"), sym("rs"), 1],
                            vec![sym(">"), sym("rs"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wq")], 3]],
                            vec![sym(">"), sym("rs"), sym("nf")],
                            vec![sym("<"), sym("off"), 0],
                            vec![sym("<"), sym("cnt"), 0],
                            vec![sym(">"), sym("cnt"), 512],
                            vec![sym(">"), sym("off"), sym("nv")],
                            vec![sym(">"), vec![sym("+"), sym("off"), sym("cnt")], sym("nv")],
                            vec![sym("<="), sym("sl"), sym("bend")],
                            vec![sym(">"), sym("sl"), sym("ns")]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), -1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![sym("+"), 1, vec![sym("*"), sym("cnt"), vec![sym("+"), sym("rs"), 1]]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ip"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("v")], 11]]
                            ],
                            vec![sym("nrow"), sym("i64"), vec![sym("udiv"), sym("nf"), sym("rs")]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("cnt")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("x"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("ip"), vec![sym("+"), sym("off"), sym("i")], 4, 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), sym("x"), 0],
                                        vec![sym(">="), sym("x"), sym("nrow")],
                                        vec![sym(">="), sym("x"), vec![sym("shl"), vec![sym("-"), sym("ns"), sym("sl")], 1]],
                                        vec![sym("and"), vec![sym(">"), sym("nk"), 0], vec![sym(">="), sym("x"), sym("nk")]]
                                    ],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), -1]]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("ret"), 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_beam_step_run",
            vec![
                vec![sym("ws"), sym("i64")],
                vec![sym("b"), sym("i64")],
                vec![sym("wq"), sym("i64")],
                vec![sym("wf"), sym("i64")],
                vec![sym("rs"), sym("i64")],
                vec![sym("wv"), sym("i64")],
                vec![sym("off"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("wk"), sym("i64")],
                vec![sym("sl"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![
                sym("let*"),
                vec![
                    vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 4096]],
                    vec![sym("ids"), sym("ptr"), vec![sym("alloca"), 2048]],
                    vec![
                        sym("vp"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![sym("+"), vec![sym("+"), sym("wv"), 11], vec![sym("shl"), sym("off"), 2]]
                        ]
                    ],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 11]]],
                    vec![
                        sym("st"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("ws"), 11], vec![sym("shl"), sym("sl"), 3]]]
                    ],
                    vec![
                        sym("gen"),
                        sym("i64"),
                        vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("sp"), vec![sym("-"), sym("sl"), 1], 8, 0]]
                    ],
                    vec![sym("g32"), sym("i32"), vec![sym("trunc"), sym("i32"), sym("gen")]],
                    vec![sym("w"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("cnt")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("x"),
                                sym("i64"),
                                vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4, 0]]
                            ],
                            vec![
                                sym("nw"),
                                sym("i64"),
                                vec![
                                    sym("select"),
                                    vec![
                                        sym("!="),
                                        vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("st"), sym("x"), 4, 0]],
                                        vec![sym("sext"), sym("i64"), sym("g32")]
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        vec![sym("storex"), sym("i32"), sym("st"), sym("x"), 4, 0, sym("g32")],
                        vec![
                            sym("storex"),
                            sym("i32"),
                            sym("ids"),
                            sym("w"),
                            4,
                            0,
                            vec![sym("trunc"), sym("i32"), sym("x")]
                        ],
                        vec![sym("set!"), sym("w"), vec![sym("+"), sym("w"), sym("nw")]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("w"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_w1d_f32_dots",
                            vec![sym("+"), sym("wq"), 11],
                            vec![sym("+"), sym("wf"), 11],
                            sym("rs"),
                            sym("rs"),
                            vec![sym("ptr->i64"), sym("ids")],
                            0,
                            sym("w"),
                            vec![sym("ptr->i64"), sym("buf")]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_beam_merge_core",
                            sym("ws"),
                            vec![sym("ptr->i64"), sym("buf")],
                            vec![sym("ptr->i64"), sym("ids")],
                            0,
                            sym("w"),
                            sym("b"),
                            sym("wk")
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("k"),
                            sym("i64"),
                            vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 0]]
                        ],
                        vec![
                            sym("cn"),
                            sym("i64"),
                            vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 8]]
                        ],
                        vec![
                            sym("rn"),
                            sym("i64"),
                            vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8, 24]]
                        ],
                        vec![
                            sym("rp"),
                            sym("ptr"),
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), vec![sym("+"), sym("ws"), 11], vec![sym("shl"), vec![sym("+"), sym("b"), 4], 3]]
                            ]
                        ],
                        vec![
                            sym("cp"),
                            sym("ptr"),
                            vec![
                                sym("i64->ptr"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), sym("ws"), 11],
                                    vec![sym("shl"), vec![sym("+"), vec![sym("+"), sym("b"), 4], vec![sym("shl"), sym("k"), 1]], 3]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<="), sym("cn"), 0],
                            vec![
                                sym("and"),
                                vec![sym(">="), sym("rn"), sym("k")],
                                vec![sym(">"), sym("k"), 0],
                                vec![
                                    sym("f>"),
                                    vec![sym("load"), sym("f64"), sym("cp"), 0],
                                    vec![sym("load"), sym("f64"), sym("rp"), 0]
                                ]
                            ]
                        ],
                        vec![sym("storex"), sym("f64"), sym("sp"), vec![sym("-"), sym("b"), 1], 8, 0, vec![sym("f"), -1.0]],
                        vec![
                            sym("progn"),
                            vec![
                                sym("storex"),
                                sym("f64"),
                                sym("sp"),
                                vec![sym("-"), sym("b"), 1],
                                8,
                                0,
                                vec![sym("load"), sym("f64"), sym("cp"), 8]
                            ],
                            vec![sym("call-void"), "rt_w1d_beam_pop_run", sym("ws"), sym("b")]
                        ]
                    ]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f32_beam_step",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("b_v"), sym("val")],
                vec![sym("q"), sym("val")],
                vec![sym("fl"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("skip"), sym("val")],
                vec![sym("sl_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("lim"),
                        sym("i64"),
                        vec![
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
                vec![sym("if"), vec![sym("<"), sym("lim"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let"),
                    vec![vec![sym("c"), sym("val"), vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                    vec![
                        sym("call-void"),
                        "rt_w1d_beam_step_run",
                        vec![sym("val->i64"), sym("c")],
                        vec![sym("sar"), vec![sym("val->i64"), sym("b_v")], 3],
                        vec![sym("val->i64"), sym("q")],
                        vec![sym("val->i64"), sym("fl")],
                        vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3],
                        vec![sym("val->i64"), sym("v")],
                        vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3],
                        vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                        vec![sym("val->i64"), sym("skip")],
                        vec![sym("sar"), vec![sym("val->i64"), sym("sl_v")], 3]
                    ],
                    vec![sym("ret"), sym("c")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f32_beam_step",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("b_v"), sym("val")],
                vec![sym("q"), sym("val")],
                vec![sym("fl"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("skip"), sym("val")],
                vec![sym("sl_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                vec![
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
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("lim"),
                        sym("i64"),
                        vec![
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
                vec![sym("if"), vec![sym("<"), sym("lim"), 0], vec![sym("ret"), vec![None]]],
                vec![
                    sym("call-void"),
                    "rt_w1d_beam_step_run",
                    vec![sym("val->i64"), sym("s")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("b_v")], 3],
                    vec![sym("val->i64"), sym("q")],
                    vec![sym("val->i64"), sym("fl")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3],
                    vec![sym("val->i64"), sym("v")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                    vec![sym("val->i64"), sym("skip")],
                    vec![sym("sar"), vec![sym("val->i64"), sym("sl_v")], 3]
                ],
                vec![sym("ret"), sym("s")]
            ]
        ]
    ]
}

