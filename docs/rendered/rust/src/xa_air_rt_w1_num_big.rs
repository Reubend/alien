// [Alien pure view (rust) | 16 fns, 0 structs | 0 effectful]

/// Wave 1 numeric routines rt_err_f64_int through rt_w1n_alloc_big_raw_slow (part 1 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_1() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_err_f64_int",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_f64_int"]]
        ],
        vec![
            sym("routine"),
            "rt_w1n_fatal_sb_mem",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 424]],
                0,
                1
            ],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_w1n_sb_mem"]]
        ],
        vec![
            sym("routine"),
            "rt_w1n_ws_prefix",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("i")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("c"), 32],
                                vec![sym("!="), sym("c"), 10],
                                vec![sym("!="), sym("c"), 9],
                                vec![sym("!="), sym("c"), 13]
                            ],
                            vec![sym("break")]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), sym("i")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_s2n_ws_fuel",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("call-void"),
                "rt_w1n_sb_charge",
                vec![sym("+"), vec![sym("call"), "rt_w1n_ws_prefix", sym("buf"), sym("n")], 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_sb_charge",
            vec![vec![sym("cost"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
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
                                vec![sym("call-void"), "rt_sandbox_fuel_err"],
                                vec![sym("ret")]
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
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_alloc_big",
            vec![vec![sym("nlimbs"), sym("i64")], vec![sym("sign"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("u<="), sym("nlimbs"), 4],
                    vec![sym("u>="), sym("nlimbs"), 1],
                    vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("totb"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("+"), vec![sym("shl"), sym("nlimbs"), 2], 31], -8]
                        ],
                        vec![sym("p"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("end"), sym("i64"), vec![sym("+"), sym("p"), sym("totb")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u>="), sym("end"), sym("p")],
                            vec![sym("u<="), sym("end"), vec![sym("hl-get")]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]],
                            vec![sym("hp-set"), sym("end")],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 48]],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("sign")],
                            vec![sym("store"), sym("i64"), sym("pp"), 16, sym("nlimbs")],
                            vec![sym("store"), sym("i64"), sym("pp"), 24, 0],
                            vec![sym("if"), vec![sym("u>"), sym("nlimbs"), 2], vec![sym("store"), sym("i64"), sym("pp"), 32, 0]],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 6]]]
                        ]
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_w1n_alloc_big_slow", sym("nlimbs"), sym("sign")]
        ],
        vec![
            sym("routine"),
            "rt_w1n_alloc_big_slow",
            vec![vec![sym("nlimbs"), sym("i64")], vec![sym("sign"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("nlimbs"), 0], vec![sym(">"), sym("nlimbs"), 134217720]],
                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym(">"), sym("nlimbs"), 4096]
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_w1n_fatal_sb_mem"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("totb"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("+"), vec![sym("shl"), sym("nlimbs"), 2], 31], -8]
                    ],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 48]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("sign")],
                vec![sym("store"), sym("i64"), sym("pp"), 16, sym("nlimbs")],
                vec![
                    sym("let"),
                    vec![vec![sym("off"), sym("i64"), 24]],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("off"), sym("totb")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("off")]], 0, 0],
                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 6]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_alloc_big_raw",
            vec![vec![sym("nlimbs"), sym("i64")], vec![sym("sign"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("u<="), sym("nlimbs"), 4],
                    vec![sym("u>"), sym("nlimbs"), 134217720],
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                ],
                vec![sym("tailcall"), "rt_alloc_big", sym("nlimbs"), sym("sign")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("totb"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("+"), vec![sym("shl"), sym("nlimbs"), 2], 31], -8]
                    ],
                    vec![sym("p"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("end"), sym("i64"), vec![sym("+"), sym("p"), sym("totb")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u>="), sym("end"), sym("p")],
                        vec![sym("u<="), sym("end"), vec![sym("hl-get")]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]],
                        vec![sym("hp-set"), sym("end")],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 48]],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, sym("sign")],
                        vec![sym("store"), sym("i64"), sym("pp"), 16, sym("nlimbs")],
                        vec![sym("store"), sym("i64"), sym("pp"), vec![sym("-"), sym("totb"), 8], 0],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 6]]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_alloc_big_raw_slow", sym("totb"), sym("nlimbs"), sym("sign")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_alloc_big_raw_slow",
            vec![vec![sym("totb"), sym("i64")], vec![sym("nlimbs"), sym("i64")], vec![sym("sign"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 48]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("sign")],
                vec![sym("store"), sym("i64"), sym("pp"), 16, sym("nlimbs")],
                vec![sym("store"), sym("i64"), sym("pp"), vec![sym("-"), sym("totb"), 8], 0],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 6]]]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_big_norm through rt_val_to_i64_checked (part 2 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_2() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_big_norm",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![sym("if"), vec![sym("=="), vec![sym("and"), sym("w"), 7], 0], vec![sym("ret"), sym("x")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 6]],
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 16]],
                        vec![sym("limbs_p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 24]]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("n"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("top"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), sym("limbs_p"), vec![sym("*"), vec![sym("-"), sym("n"), 1], 4]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("top"), 0],
                                vec![sym("break")],
                                vec![sym("set!"), sym("n"), vec![sym("-"), sym("n"), 1]]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("ret"), vec![sym("i64->val"), 0]]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 16, sym("n")],
                    vec![sym("if"), vec![sym(">"), sym("n"), 2], vec![sym("ret"), sym("x")]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("u"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("limbs_p"), 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("n"), 2],
                            vec![
                                sym("set!"),
                                sym("u"),
                                vec![
                                    sym("or"),
                                    sym("u"),
                                    vec![
                                        sym("shl"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("limbs_p"), 4]],
                                        32
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("sign"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("sign"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("u"), 1152921504606846975],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("u"), 3]]],
                                    vec![sym("ret"), sym("x")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("u"), 1152921504606846976],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), vec![sym("-"), 0, sym("u")], 3]]],
                                    vec![sym("ret"), sym("x")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_to_big",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![sym("if"), vec![sym("=="), sym("tg"), 6], vec![sym("ret"), sym("x")]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tg"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("v"), sym("i64"), vec![sym("sar"), sym("w"), 3]],
                        vec![sym("sign"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("v"), 0], -1, 1]],
                        vec![
                            sym("u"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("<"), sym("v"), 0], vec![sym("-"), 0, sym("v")], sym("v")]
                        ],
                        vec![sym("hi"), sym("i64"), vec![sym("shr"), sym("u"), 32]],
                        vec![sym("nl"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("hi"), 0], 1, 2]],
                        vec![sym("b"), sym("val"), vec![sym("call"), "rt_alloc_big", sym("nl"), sym("sign")]],
                        vec![sym("bo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 6]],
                        vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bo"), 24]]]
                    ],
                    vec![sym("store"), sym("i32"), sym("lp"), 0, vec![sym("trunc"), sym("i32"), sym("u")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("nl"), 2],
                        vec![sym("store"), sym("i32"), sym("lp"), 4, vec![sym("trunc"), sym("i32"), sym("hi")]]
                    ],
                    vec![sym("ret"), sym("b")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_u64_to_val",
            vec![vec![sym("x"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u<="), sym("x"), 1152921504606846975],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("x"), 3]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("b"), sym("val"), vec![sym("call"), "rt_alloc_big", 2, 1]],
                    vec![sym("bo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 6]],
                    vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bo"), 24]]]
                ],
                vec![sym("store"), sym("i32"), sym("lp"), 0, vec![sym("trunc"), sym("i32"), sym("x")]],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("lp"),
                    4,
                    vec![sym("trunc"), sym("i32"), vec![sym("shr"), sym("x"), 32]]
                ],
                vec![sym("ret"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_i64_to_val",
            vec![vec![sym("x"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym(">="), sym("x"), -1152921504606846976],
                    vec![sym("<="), sym("x"), 1152921504606846975]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("x"), 3]]]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("x"), 1152921504606846975],
                vec![sym("tailcall"), "rt_u64_to_val", sym("x")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("u"), sym("i64"), vec![sym("-"), 0, sym("x")]],
                    vec![sym("b"), sym("val"), vec![sym("call"), "rt_alloc_big", 2, -1]],
                    vec![sym("bo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 6]],
                    vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bo"), 24]]]
                ],
                vec![sym("store"), sym("i32"), sym("lp"), 0, vec![sym("trunc"), sym("i32"), sym("u")]],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("lp"),
                    4,
                    vec![sym("trunc"), sym("i32"), vec![sym("shr"), sym("u"), 32]]
                ],
                vec![sym("ret"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_val_to_i64",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_val_to_i64_checked", sym("x"), 0]
        ],
        vec![
            sym("routine"),
            "rt_val_to_raw_i64",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_val_to_i64_checked", sym("x"), 1]
        ],
        vec![
            sym("routine"),
            "rt_val_to_i64_overflow",
            vec![vec![sym("raw"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("raw"), 0], vec![sym("tailcall"), "rt_prim_oob"]],
            vec![sym("tailcall"), "rt_err_i64raw_ovf"]
        ],
        vec![
            sym("routine"),
            "rt_val_to_i64_checked",
            vec![vec![sym("x"), sym("val")], vec![sym("raw"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![sym("if"), vec![sym("=="), sym("tg"), 0], vec![sym("ret"), vec![sym("sar"), sym("w"), 3]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tg"), 6],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 6]],
                        vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("nl"), 2],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_val_to_i64_overflow", sym("raw")],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("u"), sym("i64"), 0]],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("nl"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 24]]]],
                                vec![
                                    sym("set!"),
                                    sym("u"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lp"), 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("nl"), 2],
                                    vec![
                                        sym("set!"),
                                        sym("u"),
                                        vec![
                                            sym("or"),
                                            sym("u"),
                                            vec![sym("shl"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lp"), 4]], 32]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("sign"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("sign"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>="), sym("u"), -9223372036854775808],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_val_to_i64_overflow", sym("raw")],
                                            vec![sym("ret"), 0]
                                        ]
                                    ],
                                    vec![sym("ret"), sym("u")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("u"), -9223372036854775808],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_val_to_i64_overflow", sym("raw")],
                                            vec![sym("ret"), 0]
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("-"), 0, sym("u")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_big_cmp_abs through rt_big_sub_abs (part 3 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_3() -> Val {
    vec![vec![
        sym("routine"),
        "rt_big_cmp_abs",
        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("pa"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 6]]
                ],
                vec![
                    sym("pb"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 6]]
                ],
                vec![sym("na"), sym("i64"), vec![sym("load"), sym("i64"), sym("pa"), 16]],
                vec![sym("nb"), sym("i64"), vec![sym("load"), sym("i64"), sym("pb"), 16]]
            ],
            vec![sym("if"), vec![sym("u<"), sym("na"), sym("nb")], vec![sym("ret"), -1]],
            vec![sym("if"), vec![sym("u>"), sym("na"), sym("nb")], vec![sym("ret"), 1]],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), sym("na")]],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("i"), 2],
                    vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 2]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("va"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("pa"), sym("i"), 4, 24]],
                            vec![sym("vb"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("pb"), sym("i"), 4, 24]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("va"), sym("vb")],
                            vec![sym("ret"), vec![sym("select"), vec![sym("u<"), sym("va"), sym("vb")], -1, 1]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("i"), 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("va"), sym("i32"), vec![sym("load"), sym("i32"), sym("pa"), 24]],
                            vec![sym("vb"), sym("i32"), vec![sym("load"), sym("i32"), sym("pb"), 24]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("va"), sym("vb")],
                            vec![sym("ret"), vec![sym("select"), vec![sym("u<"), sym("va"), sym("vb")], -1, 1]]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_big_add_abs",
        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("sign"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("na"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 6]],
                        16
                    ]
                ],
                vec![
                    sym("nb"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 6]],
                        16
                    ]
                ],
                vec![sym("a_long"), sym("b1"), vec![sym("u>="), sym("na"), sym("nb")]],
                vec![sym("n"), sym("i64"), vec![sym("select"), sym("a_long"), sym("na"), sym("nb")]],
                vec![sym("k"), sym("i64"), vec![sym("select"), sym("a_long"), sym("nb"), sym("na")]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("call-void"), "rt_w1n_sb_charge", vec![sym("+"), sym("n"), 2]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("out"),
                        sym("val"),
                        vec![sym("call"), "rt_w1n_alloc_big_raw", vec![sym("+"), sym("n"), 1], sym("sign")]
                    ],
                    vec![
                        sym("la"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("a")], 18]]
                    ],
                    vec![
                        sym("lb"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("b")], 18]]
                    ],
                    vec![
                        sym("lo"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 18]]
                    ],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("carry"), sym("i64"), 0]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("kp"), sym("i64"), vec![sym("shr"), sym("k"), 1]], vec![sym("j"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("j"), sym("kp")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("x"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("la"), sym("j"), 8, 0]],
                                vec![sym("y"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("lb"), sym("j"), 8, 0]],
                                vec![true, sym("i64"), vec![sym("+"), vec![sym("+"), sym("x"), sym("y")], sym("carry")]]
                            ],
                            vec![sym("storex"), sym("i64"), sym("lo"), sym("j"), 8, 0, true],
                            vec![
                                sym("set!"),
                                sym("carry"),
                                vec![
                                    sym("shr"),
                                    vec![
                                        sym("or"),
                                        vec![sym("and"), sym("x"), sym("y")],
                                        vec![sym("and"), vec![sym("or"), sym("x"), sym("y")], vec![sym("xor"), true, -1]]
                                    ],
                                    63
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("shl"), sym("kp"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("i"), sym("k")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("s"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("+"),
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("la"), sym("i"), 4, 0]],
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("lb"), sym("i"), 4, 0]]
                                    ],
                                    sym("carry")
                                ]
                            ]
                        ],
                        vec![sym("storex"), sym("i32"), sym("lo"), sym("i"), 4, 0, vec![sym("trunc"), sym("i32"), sym("s")]],
                        vec![sym("set!"), sym("carry"), vec![sym("shr"), sym("s"), 32]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rest"), sym("ptr"), vec![sym("if"), sym("a_long"), sym("la"), sym("lb")]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("rp"), sym("ptr"), vec![sym("ptr+"), sym("rest"), vec![sym("shl"), sym("i"), 2]]],
                            vec![sym("op"), sym("ptr"), vec![sym("ptr+"), sym("lo"), vec![sym("shl"), sym("i"), 2]]],
                            vec![sym("rn"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("n"), sym("i")], 1]],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("j"), sym("rn")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("x"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("rp"), sym("j"), 8, 0]],
                                    vec![true, sym("i64"), vec![sym("+"), sym("x"), sym("carry")]]
                                ],
                                vec![sym("storex"), sym("i64"), sym("op"), sym("j"), 8, 0, true],
                                vec![
                                    sym("set!"),
                                    sym("carry"),
                                    vec![sym("shr"), vec![sym("and"), sym("x"), vec![sym("xor"), true, -1]], 63]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), vec![sym("shl"), sym("rn"), 1]]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("i"), sym("n")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("s"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("rest"), sym("i"), 4, 0]],
                                        sym("carry")
                                    ]
                                ]
                            ],
                            vec![sym("storex"), sym("i32"), sym("lo"), sym("i"), 4, 0, vec![sym("trunc"), sym("i32"), sym("s")]],
                            vec![sym("set!"), sym("carry"), vec![sym("shr"), sym("s"), 32]],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("storex"),
                    sym("i32"),
                    sym("lo"),
                    sym("n"),
                    4,
                    0,
                    vec![sym("trunc"), sym("i32"), sym("carry")]
                ],
                vec![sym("tailcall"), "rt_big_norm", sym("out")]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_big_sub_abs",
        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("sign"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("na"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 6]],
                        16
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("call-void"), "rt_w1n_sb_charge", vec![sym("+"), sym("na"), 1]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_w1n_alloc_big_raw", sym("na"), sym("sign")]],
                    vec![
                        sym("nb"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 6]],
                            16
                        ]
                    ],
                    vec![
                        sym("la"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("a")], 18]]
                    ],
                    vec![
                        sym("lb"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("b")], 18]]
                    ],
                    vec![
                        sym("lo"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 18]]
                    ],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("borrow"), sym("i64"), 0]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("kp"), sym("i64"), vec![sym("shr"), sym("nb"), 1]], vec![sym("j"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("j"), sym("kp")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("x"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("la"), sym("j"), 8, 0]],
                                vec![sym("y"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("lb"), sym("j"), 8, 0]],
                                vec![true, sym("i64"), vec![sym("-"), vec![sym("-"), sym("x"), sym("y")], sym("borrow")]]
                            ],
                            vec![sym("storex"), sym("i64"), sym("lo"), sym("j"), 8, 0, true],
                            vec![
                                sym("set!"),
                                sym("borrow"),
                                vec![
                                    sym("shr"),
                                    vec![
                                        sym("or"),
                                        vec![sym("and"), vec![sym("xor"), sym("x"), -1], sym("y")],
                                        vec![sym("and"), vec![sym("xor"), vec![sym("xor"), sym("x"), sym("y")], -1], true]
                                    ],
                                    63
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("shl"), sym("kp"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("i"), sym("nb")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("d"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![
                                        sym("-"),
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("la"), sym("i"), 4, 0]],
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("lb"), sym("i"), 4, 0]]
                                    ],
                                    sym("borrow")
                                ]
                            ]
                        ],
                        vec![sym("storex"), sym("i32"), sym("lo"), sym("i"), 4, 0, vec![sym("trunc"), sym("i32"), sym("d")]],
                        vec![sym("set!"), sym("borrow"), vec![sym("shr"), sym("d"), 63]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("rp"), sym("ptr"), vec![sym("ptr+"), sym("la"), vec![sym("shl"), sym("i"), 2]]],
                        vec![sym("op"), sym("ptr"), vec![sym("ptr+"), sym("lo"), vec![sym("shl"), sym("i"), 2]]],
                        vec![sym("rn"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("na"), sym("i")], 1]],
                        vec![sym("j"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("j"), sym("rn")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("x"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("rp"), sym("j"), 8, 0]],
                                vec![true, sym("i64"), vec![sym("-"), sym("x"), sym("borrow")]]
                            ],
                            vec![sym("storex"), sym("i64"), sym("op"), sym("j"), 8, 0, true],
                            vec![
                                sym("set!"),
                                sym("borrow"),
                                vec![sym("shr"), vec![sym("and"), vec![sym("xor"), sym("x"), -1], true], 63]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), vec![sym("shl"), sym("rn"), 1]]]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("i"), sym("na")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("d"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("la"), sym("i"), 4, 0]],
                                    sym("borrow")
                                ]
                            ]
                        ],
                        vec![sym("storex"), sym("i32"), sym("lo"), sym("i"), 4, 0, vec![sym("trunc"), sym("i32"), sym("d")]],
                        vec![sym("set!"), sym("borrow"), vec![sym("shr"), sym("d"), 63]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("tailcall"), "rt_big_norm", sym("out")]
            ]
        ]
    ]]
}

/// Wave 1 numeric routines rt_neg through rt_mul2 (part 4 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_4() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_neg",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("d"), sym("i64")], vec![sym("ov"), sym("b1")]],
                        vec![sym("sub-ovf"), 0, sym("w")],
                        vec![sym("if"), vec![sym("not"), sym("ov")], vec![sym("ret"), vec![sym("i64->val"), sym("d")]]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bx"), sym("val"), vec![sym("call"), "rt_to_big", sym("x")]],
                        vec![sym("ob0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("bx")], 6]],
                        vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob0")], 16]],
                        vec![
                            sym("sg"),
                            sym("i64"),
                            vec![sym("-"), 0, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob0")], 8]]
                        ],
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_alloc_big", sym("nl"), sym("sg")]],
                        vec![
                            sym("lb"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bx")], 6], 24]]
                        ],
                        vec![
                            sym("lo"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 6], 24]]
                        ],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("i"), sym("nl")],
                        vec![
                            sym("store"),
                            sym("i32"),
                            sym("lo"),
                            vec![sym("*"), sym("i"), 4],
                            vec![sym("load"), sym("i32"), sym("lb"), vec![sym("*"), sym("i"), 4]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("tailcall"), "rt_big_norm", sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_f64_both",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("wa"), 7], 5], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]], 0],
                            248
                        ],
                        216
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 0],
                            248
                        ],
                        216
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_add2",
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
                    vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("s"), sym("i64")], vec![sym("ov"), sym("b1")]],
                        vec![sym("add-ovf"), sym("wa"), sym("wb")],
                        vec![sym("if"), vec![sym("not"), sym("ov")], vec![sym("ret"), vec![sym("i64->val"), sym("s")]]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_add_slow", sym("a"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_add_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym("=="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("val->i64"), sym("a")], vec![sym("val->i64"), sym("b")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                ],
                vec![
                    sym("tailcall"),
                    "rt_i64_to_val",
                    vec![
                        sym("+"),
                        vec![sym("sar"), vec![sym("val->i64"), sym("a")], 3],
                        vec![sym("sar"), vec![sym("val->i64"), sym("b")], 3]
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_w1n_add_gen", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_w1n_add_gen",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_f64_both", sym("a"), sym("b")], 1],
                vec![sym("tailcall"), "rt_b_f64_add", sym("a"), sym("b")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ba"), sym("val"), vec![sym("call"), "rt_to_big", sym("a")]],
                    vec![sym("bb"), sym("val"), vec![sym("call"), "rt_to_big", sym("b")]],
                    vec![
                        sym("sa"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ba")], 6]],
                            8
                        ]
                    ],
                    vec![
                        sym("sb"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("bb")], 6]],
                            8
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sa"), sym("sb")],
                    vec![sym("tailcall"), "rt_big_add_abs", sym("ba"), sym("bb"), sym("sa")]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), vec![sym("call"), "rt_big_cmp_abs", sym("ba"), sym("bb")], 0],
                    vec![sym("tailcall"), "rt_big_sub_abs", sym("bb"), sym("ba"), sym("sb")],
                    vec![sym("tailcall"), "rt_big_sub_abs", sym("ba"), sym("bb"), sym("sa")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_sub2",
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
                    vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("d"), sym("i64")], vec![sym("ov"), sym("b1")]],
                        vec![sym("sub-ovf"), sym("wa"), sym("wb")],
                        vec![sym("if"), vec![sym("not"), sym("ov")], vec![sym("ret"), vec![sym("i64->val"), sym("d")]]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_sub_slow", sym("a"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_sub_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym("=="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("val->i64"), sym("a")], vec![sym("val->i64"), sym("b")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                ],
                vec![
                    sym("tailcall"),
                    "rt_i64_to_val",
                    vec![
                        sym("-"),
                        vec![sym("sar"), vec![sym("val->i64"), sym("a")], 3],
                        vec![sym("sar"), vec![sym("val->i64"), sym("b")], 3]
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_w1n_sub_gen", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_w1n_sub_gen",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_f64_both", sym("a"), sym("b")], 1],
                vec![sym("tailcall"), "rt_b_f64_sub", sym("a"), sym("b")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("rhs"), sym("val"), vec![sym("call"), "rt_neg", sym("b")]],
                        vec![sym("ba"), sym("val"), vec![sym("call"), "rt_to_big", sym("a")]],
                        vec![sym("bb"), sym("val"), vec![sym("call"), "rt_to_big", sym("rhs")]],
                        vec![
                            sym("sb"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("bb")], 6]],
                                8
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1n_add_big_signed", sym("ba"), sym("bb"), sym("sb")]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bb"), sym("val"), vec![sym("call"), "rt_to_big", sym("b")]],
                    vec![sym("ba"), sym("val"), vec![sym("call"), "rt_to_big", sym("a")]],
                    vec![
                        sym("bsign"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("bb")], 6]],
                            8
                        ]
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1n_add_big_signed",
                    sym("ba"),
                    sym("bb"),
                    vec![
                        sym("select"),
                        vec![sym("=="), vec![sym("val->i64"), sym("b")], 0],
                        sym("bsign"),
                        vec![sym("-"), 0, sym("bsign")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_add_big_signed",
            vec![vec![sym("ba"), sym("val")], vec![sym("bb"), sym("val")], vec![sym("sb"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sa"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ba")], 6]],
                            8
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sa"), sym("sb")],
                    vec![sym("tailcall"), "rt_big_add_abs", sym("ba"), sym("bb"), sym("sa")]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), vec![sym("call"), "rt_big_cmp_abs", sym("ba"), sym("bb")], 0],
                    vec![sym("tailcall"), "rt_big_sub_abs", sym("bb"), sym("ba"), sym("sb")]
                ],
                vec![sym("tailcall"), "rt_big_sub_abs", sym("ba"), sym("bb"), sym("sa")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mul2",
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
                    vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("p"), sym("i64")], vec![sym("ov"), sym("b1")]],
                        vec![sym("mul-ovf"), vec![sym("sar"), sym("wa"), 3], sym("wb")],
                        vec![sym("if"), vec![sym("not"), sym("ov")], vec![sym("ret"), vec![sym("i64->val"), sym("p")]]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_mul_slow", sym("a"), sym("b")]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_w1n_mul_slow through rt_w1n_mul_big_fix (part 5 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_5() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1n_mul_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                        vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                        vec![sym("ta"), sym("i64"), vec![sym("and"), sym("wa"), 7]],
                        vec![sym("tb"), sym("i64"), vec![sym("and"), sym("wb"), 7]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("or"), sym("ta"), sym("tb")], 0],
                        vec![
                            sym("tailcall"),
                            "rt_w1n_mul_fix",
                            vec![sym("sar"), sym("wa"), 3],
                            vec![sym("sar"), sym("wb"), 3]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("ta"), 6], vec![sym("=="), sym("tb"), 0]],
                        vec![sym("tailcall"), "rt_w1n_mul_big_fix", sym("a"), vec![sym("sar"), sym("wb"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("ta"), 0], vec![sym("=="), sym("tb"), 6]],
                        vec![sym("tailcall"), "rt_w1n_mul_big_fix", sym("b"), vec![sym("sar"), sym("wa"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("ta"), 6], vec![sym("=="), sym("tb"), 6]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("na"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 6]], 16]
                                ],
                                vec![
                                    sym("nb"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 6]], 16]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u<="), sym("na"), 4],
                                    vec![sym("u<="), sym("nb"), 4],
                                    vec![sym("or"), vec![sym("u>"), sym("na"), 2], vec![sym("u>"), sym("nb"), 2]]
                                ],
                                vec![sym("tailcall"), "rt_w1n_mul_big_small", sym("a"), sym("b"), sym("na"), sym("nb")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("or"), vec![sym("u>"), sym("na"), 2], vec![sym("u>"), sym("nb"), 2]],
                                    vec![sym("u<="), vec![sym("+"), sym("na"), sym("nb")], 134217700]
                                ],
                                vec![sym("tailcall"), "rt_w1n_mul_big64", sym("a"), sym("b")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_w1n_mul_gen", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_w1n_mul_gen",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_f64_both", sym("a"), sym("b")], 1],
                vec![sym("tailcall"), "rt_b_f64_mul", sym("a"), sym("b")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ba"), sym("val"), vec![sym("call"), "rt_to_big", sym("a")]],
                    vec![sym("bb"), sym("val"), vec![sym("call"), "rt_to_big", sym("b")]],
                    vec![sym("oa0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("ba")], 6]],
                    vec![sym("ob0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("bb")], 6]],
                    vec![sym("na"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oa0")], 16]],
                    vec![sym("nb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob0")], 16]],
                    vec![sym("sa"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oa0")], 8]],
                    vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob0")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1n_sb_charge", vec![sym("+"), vec![sym("*"), sym("na"), sym("nb")], 1]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("call"),
                                "rt_alloc_big",
                                vec![sym("+"), sym("na"), sym("nb")],
                                vec![sym("*"), sym("sa"), sym("sb")]
                            ]
                        ],
                        vec![
                            sym("pa"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ba")], 6]]
                        ],
                        vec![
                            sym("pb"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("bb")], 6]]
                        ],
                        vec![
                            sym("po"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 6]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("<="), sym("na"), 2],
                            vec![sym("<="), sym("nb"), 2],
                            vec![sym(">="), vec![sym("+"), sym("na"), sym("nb")], 2]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("x"), sym("i64"), vec![sym("call"), "rt_w1n_big_u64", sym("pa"), sym("na")]],
                                vec![sym("y"), sym("i64"), vec![sym("call"), "rt_w1n_big_u64", sym("pb"), sym("nb")]],
                                vec![sym("lo"), sym("i64"), vec![sym("*"), sym("x"), sym("y")]]
                            ],
                            vec![sym("store"), sym("i64"), sym("po"), 24, sym("lo")],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("+"), sym("na"), sym("nb")], 4],
                                vec![sym("store"), sym("i64"), sym("po"), 32, vec![sym("umulh"), sym("x"), sym("y")]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("+"), sym("na"), sym("nb")], 3],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("po"),
                                        32,
                                        vec![sym("trunc"), sym("i32"), vec![sym("umulh"), sym("x"), sym("y")]]
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_big_norm", sym("out")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("i"), sym("na")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ai"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("pa"), sym("i"), 4, 24]]
                                    ],
                                    vec![
                                        sym("loi"),
                                        sym("ptr"),
                                        vec![sym("ptr+"), sym("po"), vec![sym("+"), vec![sym("shl"), sym("i"), 2], 24]]
                                    ],
                                    vec![sym("j"), sym("i64"), 0],
                                    vec![sym("carry"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("u<"), sym("j"), sym("nb")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("bj"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("pb"), sym("j"), 4, 24]]
                                            ],
                                            vec![
                                                sym("cur"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("loi"), sym("j"), 4, 0]]
                                            ],
                                            vec![
                                                sym("prod"),
                                                sym("i64"),
                                                vec![sym("+"), vec![sym("+"), vec![sym("*"), sym("ai"), sym("bj")], sym("cur")], sym("carry")]
                                            ]
                                        ],
                                        vec![
                                            sym("storex"),
                                            sym("i32"),
                                            sym("loi"),
                                            sym("j"),
                                            4,
                                            0,
                                            vec![sym("trunc"), sym("i32"), sym("prod")]
                                        ],
                                        vec![sym("set!"), sym("carry"), vec![sym("shr"), sym("prod"), 32]],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                    ]
                                ],
                                vec![
                                    sym("storex"),
                                    sym("i32"),
                                    sym("loi"),
                                    sym("j"),
                                    4,
                                    0,
                                    vec![sym("trunc"), sym("i32"), sym("carry")]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_big_norm", sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_mul_fix",
            vec![vec![sym("x"), sym("i64")], vec![sym("y"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("sign"),
                        sym("i64"),
                        vec![sym("select"), vec![sym("<"), vec![sym("xor"), sym("x"), sym("y")], 0], -1, 1]
                    ],
                    vec![
                        sym("ux"),
                        sym("i64"),
                        vec![sym("select"), vec![sym("<"), sym("x"), 0], vec![sym("-"), 0, sym("x")], sym("x")]
                    ],
                    vec![
                        sym("uy"),
                        sym("i64"),
                        vec![sym("select"), vec![sym("<"), sym("y"), 0], vec![sym("-"), 0, sym("y")], sym("y")]
                    ],
                    vec![sym("lo"), sym("i64"), vec![sym("*"), sym("ux"), sym("uy")]],
                    vec![sym("hi"), sym("i64"), vec![sym("umulh"), sym("ux"), sym("uy")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("hi"), 0],
                    vec![sym("tailcall"), "rt_w1n_signed_u64", sym("lo"), sym("sign")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("nl"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("hi"), 4294967296], 3, 4]],
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_alloc_big", sym("nl"), sym("sign")]],
                        vec![
                            sym("po"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 6]]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("po"), 24, sym("lo")],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("nl"), 3],
                        vec![sym("store"), sym("i32"), sym("po"), 32, vec![sym("trunc"), sym("i32"), sym("hi")]],
                        vec![sym("store"), sym("i64"), sym("po"), 32, sym("hi")]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_mul_big_fix",
            vec![vec![sym("a"), sym("val")], vec![sym("y"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("if"), vec![sym("=="), sym("y"), 0], vec![sym("ret"), vec![sym("i64->val"), 0]]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("oa"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 6]]
                    ],
                    vec![sym("na"), sym("i64"), vec![sym("load"), sym("i64"), sym("oa"), 16]],
                    vec![sym("sa"), sym("i64"), vec![sym("load"), sym("i64"), sym("oa"), 8]],
                    vec![
                        sym("u"),
                        sym("i64"),
                        vec![sym("select"), vec![sym("<"), sym("y"), 0], vec![sym("-"), 0, sym("y")], sym("y")]
                    ],
                    vec![sym("np"), sym("i64"), vec![sym("shr"), sym("na"), 1]],
                    vec![
                        sym("out"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_w1n_alloc_big_raw",
                            vec![sym("+"), sym("na"), 3],
                            vec![sym("select"), vec![sym("<"), sym("y"), 0], vec![sym("-"), 0, sym("sa")], sym("sa")]
                        ]
                    ],
                    vec![
                        sym("la"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("a")], 18]]
                    ],
                    vec![
                        sym("lo"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 18]]
                    ],
                    vec![sym("j"), sym("i64"), 0],
                    vec![sym("carry"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("j"), sym("np")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("x"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("la"), sym("j"), 8, 0]],
                            vec![sym("pl"), sym("i64"), vec![sym("*"), sym("x"), sym("u")]],
                            vec![sym("ph"), sym("i64"), vec![sym("umulh"), sym("x"), sym("u")]],
                            vec![true, sym("i64"), vec![sym("+"), sym("pl"), sym("carry")]]
                        ],
                        vec![sym("storex"), sym("i64"), sym("lo"), sym("j"), 8, 0, true],
                        vec![
                            sym("set!"),
                            sym("carry"),
                            vec![sym("+"), sym("ph"), vec![sym("select"), vec![sym("u<"), true, sym("pl")], 1, 0]]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("na"), 1], 0],
                    vec![
                        sym("progn"),
                        vec![sym("storex"), sym("i64"), sym("lo"), sym("np"), 8, 0, sym("carry")],
                        vec![
                            sym("storex"),
                            sym("i32"),
                            sym("lo"),
                            vec![sym("+"), sym("na"), 2],
                            4,
                            0,
                            vec![sym("trunc"), sym("i32"), 0]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("x"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), sym("la"), vec![sym("-"), sym("na"), 1], 4, 0]
                                ]
                            ],
                            vec![sym("pl"), sym("i64"), vec![sym("*"), sym("x"), sym("u")]],
                            vec![sym("ph"), sym("i64"), vec![sym("umulh"), sym("x"), sym("u")]],
                            vec![true, sym("i64"), vec![sym("+"), sym("pl"), sym("carry")]]
                        ],
                        vec![sym("storex"), sym("i64"), sym("lo"), sym("np"), 8, 0, true],
                        vec![
                            sym("storex"),
                            sym("i64"),
                            sym("lo"),
                            vec![sym("+"), sym("na"), 1],
                            4,
                            0,
                            vec![sym("+"), sym("ph"), vec![sym("select"), vec![sym("u<"), true, sym("pl")], 1, 0]]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_big_norm", sym("out")]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_w1n_mul_big_small through rt_w1n_signed_u64 (part 6 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_6() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1n_mul_big_small",
            vec![
                vec![sym("a"), sym("val")],
                vec![sym("b"), sym("val")],
                vec![sym("na"), sym("i64")],
                vec![sym("nb"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("nw"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("+"), vec![sym("+"), sym("na"), sym("nb")], 1], 1]
                    ],
                    vec![
                        sym("out"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_w1n_alloc_big_raw",
                            vec![sym("shl"), sym("nw"), 1],
                            vec![
                                sym("*"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 6]],
                                    8
                                ],
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 6]],
                                    8
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("la"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("a")], 18]]
                    ],
                    vec![
                        sym("lb"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("b")], 18]]
                    ],
                    vec![
                        sym("lo"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 18]]
                    ],
                    vec![sym("x0"), sym("i64"), 0],
                    vec![sym("x1"), sym("i64"), 0],
                    vec![sym("y0"), sym("i64"), 0],
                    vec![sym("y1"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("na"), 1],
                    vec![
                        sym("set!"),
                        sym("x0"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("la"), 0]]
                    ],
                    vec![sym("set!"), sym("x0"), vec![sym("load"), sym("i64"), sym("la"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("na"), 3],
                    vec![
                        sym("set!"),
                        sym("x1"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("la"), 8]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("na"), 4],
                    vec![sym("set!"), sym("x1"), vec![sym("load"), sym("i64"), sym("la"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("nb"), 1],
                    vec![
                        sym("set!"),
                        sym("y0"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lb"), 0]]
                    ],
                    vec![sym("set!"), sym("y0"), vec![sym("load"), sym("i64"), sym("lb"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("nb"), 3],
                    vec![
                        sym("set!"),
                        sym("y1"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lb"), 8]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("nb"), 4],
                    vec![sym("set!"), sym("y1"), vec![sym("load"), sym("i64"), sym("lb"), 8]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("p00l"), sym("i64"), vec![sym("*"), sym("x0"), sym("y0")]],
                        vec![sym("p00h"), sym("i64"), vec![sym("umulh"), sym("x0"), sym("y0")]],
                        vec![sym("p01l"), sym("i64"), vec![sym("*"), sym("x0"), sym("y1")]],
                        vec![sym("p01h"), sym("i64"), vec![sym("umulh"), sym("x0"), sym("y1")]],
                        vec![sym("p10l"), sym("i64"), vec![sym("*"), sym("x1"), sym("y0")]],
                        vec![sym("p10h"), sym("i64"), vec![sym("umulh"), sym("x1"), sym("y0")]],
                        vec![sym("p11l"), sym("i64"), vec![sym("*"), sym("x1"), sym("y1")]],
                        vec![sym("p11h"), sym("i64"), vec![sym("umulh"), sym("x1"), sym("y1")]],
                        vec![sym("t1"), sym("i64"), vec![sym("+"), sym("p00h"), sym("p01l")]],
                        vec![sym("r1"), sym("i64"), vec![sym("+"), sym("t1"), sym("p10l")]],
                        vec![
                            sym("c1"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("select"), vec![sym("u<"), sym("t1"), sym("p00h")], 1, 0],
                                vec![sym("select"), vec![sym("u<"), sym("r1"), sym("t1")], 1, 0]
                            ]
                        ],
                        vec![sym("t2"), sym("i64"), vec![sym("+"), sym("p01h"), sym("p10h")]],
                        vec![sym("t3"), sym("i64"), vec![sym("+"), sym("t2"), sym("c1")]],
                        vec![sym("r2"), sym("i64"), vec![sym("+"), sym("t3"), sym("p11l")]],
                        vec![
                            sym("r3"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                sym("p11h"),
                                vec![
                                    sym("+"),
                                    vec![sym("select"), vec![sym("u<"), sym("t2"), sym("p01h")], 1, 0],
                                    vec![
                                        sym("+"),
                                        vec![sym("select"), vec![sym("u<"), sym("t3"), sym("t2")], 1, 0],
                                        vec![sym("select"), vec![sym("u<"), sym("r2"), sym("t3")], 1, 0]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("lo"), 0, sym("p00l")],
                    vec![sym("store"), sym("i64"), sym("lo"), 8, sym("r1")],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("nw"), 2],
                        vec![sym("store"), sym("i64"), sym("lo"), 16, sym("r2")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("nw"), 3],
                        vec![sym("store"), sym("i64"), sym("lo"), 24, sym("r3")]
                    ],
                    vec![sym("tailcall"), "rt_big_norm", sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_mul_big64",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("oa"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 6]]
                    ],
                    vec![
                        sym("ob"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 6]]
                    ],
                    vec![sym("na"), sym("i64"), vec![sym("load"), sym("i64"), sym("oa"), 16]],
                    vec![sym("nb"), sym("i64"), vec![sym("load"), sym("i64"), sym("ob"), 16]],
                    vec![sym("pa_n"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("na"), 1], 1]],
                    vec![sym("pb_n"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("nb"), 1], 1]],
                    vec![sym("bf"), sym("i64"), vec![sym("shr"), sym("nb"), 1]],
                    vec![
                        sym("out"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_alloc_big",
                            vec![sym("shl"), vec![sym("+"), sym("pa_n"), sym("pb_n")], 1],
                            vec![
                                sym("*"),
                                vec![sym("load"), sym("i64"), sym("oa"), 8],
                                vec![sym("load"), sym("i64"), sym("ob"), 8]
                            ]
                        ]
                    ],
                    vec![
                        sym("la"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("a")], 18]]
                    ],
                    vec![
                        sym("lb"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("b")], 18]]
                    ],
                    vec![
                        sym("lo"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 18]]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("i"), sym("pa_n")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("x"),
                                sym("i64"),
                                vec![
                                    sym("select"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), vec![sym("+"), sym("i"), 1], sym("pa_n")],
                                        vec![sym("!="), vec![sym("and"), sym("na"), 1], 0]
                                    ],
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i32"), sym("la"), vec![sym("-"), sym("na"), 1], 4, 0]
                                    ],
                                    vec![sym("loadx"), sym("i64"), sym("la"), sym("i"), 8, 0]
                                ]
                            ],
                            vec![sym("row"), sym("ptr"), vec![sym("ptr+"), sym("lo"), vec![sym("shl"), sym("i"), 3]]],
                            vec![sym("j"), sym("i64"), 0],
                            vec![sym("carry"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("j"), sym("bf")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("y"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("lb"), sym("j"), 8, 0]],
                                    vec![sym("pl"), sym("i64"), vec![sym("*"), sym("x"), sym("y")]],
                                    vec![sym("ph"), sym("i64"), vec![sym("umulh"), sym("x"), sym("y")]],
                                    vec![
                                        sym("s1"),
                                        sym("i64"),
                                        vec![sym("+"), sym("pl"), vec![sym("loadx"), sym("i64"), sym("row"), sym("j"), 8, 0]]
                                    ],
                                    vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s1"), sym("carry")]]
                                ],
                                vec![sym("storex"), sym("i64"), sym("row"), sym("j"), 8, 0, sym("s2")],
                                vec![
                                    sym("set!"),
                                    sym("carry"),
                                    vec![
                                        sym("+"),
                                        sym("ph"),
                                        vec![
                                            sym("+"),
                                            vec![sym("select"), vec![sym("u<"), sym("s1"), sym("pl")], 1, 0],
                                            vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s1")], 1, 0]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("nb"), 1], 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("y"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("lb"), vec![sym("-"), sym("nb"), 1], 4, 0]
                                        ]
                                    ],
                                    vec![sym("pl"), sym("i64"), vec![sym("*"), sym("x"), sym("y")]],
                                    vec![sym("ph"), sym("i64"), vec![sym("umulh"), sym("x"), sym("y")]],
                                    vec![
                                        sym("s1"),
                                        sym("i64"),
                                        vec![sym("+"), sym("pl"), vec![sym("loadx"), sym("i64"), sym("row"), sym("j"), 8, 0]]
                                    ],
                                    vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s1"), sym("carry")]]
                                ],
                                vec![sym("storex"), sym("i64"), sym("row"), sym("j"), 8, 0, sym("s2")],
                                vec![
                                    sym("set!"),
                                    sym("carry"),
                                    vec![
                                        sym("+"),
                                        sym("ph"),
                                        vec![
                                            sym("+"),
                                            vec![sym("select"), vec![sym("u<"), sym("s1"), sym("pl")], 1, 0],
                                            vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s1")], 1, 0]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ]
                        ],
                        vec![sym("storex"), sym("i64"), sym("row"), sym("j"), 8, 0, sym("carry")],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("tailcall"), "rt_big_norm", sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_big_u64",
            vec![vec![sym("p"), sym("ptr")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("n"), 2],
                vec![sym("ret"), vec![sym("load"), sym("i64"), sym("p"), 24]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("n"), 1],
                vec![sym("ret"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 24]]]
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1n_signed_u64",
            vec![vec![sym("u"), sym("i64")], vec![sym("sign"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym(">="), sym("sign"), 0], vec![sym("tailcall"), "rt_u64_to_val", sym("u")]],
            vec![
                sym("if"),
                vec![sym("u<="), sym("u"), 1152921504606846976],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), vec![sym("-"), 0, sym("u")], 3]]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("out"), sym("val"), vec![sym("call"), "rt_alloc_big", 2, -1]]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 6]],
                    24,
                    sym("u")
                ],
                vec![sym("ret"), sym("out")]
            ]
        ]
    ]
}

/// Returns the multi-limb branch of rt_divmod_big, spliced into it: Knuth Algorithm D in base 2^32 on normalized
/// scratch copies, writing the quotient and, for mod, the unnormalized remainder.
// local
fn xa_air_rt_w1n_divmod_knuth_d() -> Val {
    vec![sym("let"), vec![
        vec![sym("u_buf"), sym("val"), vec![None]],
        vec![sym("v_buf"), sym("val"), vec![None]],
        vec![sym("lu_i"), sym("i64"), 0],
        vec![sym("lv_i"), sym("i64"), 0]
    ], vec![
        sym("if"),
        vec![sym("<="), sym("na"), 31],
        vec![
            sym("progn"),
            vec![sym("set!"), sym("lu_i"), vec![sym("ptr->i64"), vec![sym("alloca"), 128]]],
            vec![sym("set!"), sym("lv_i"), vec![sym("ptr->i64"), vec![sym("alloca"), 128]]]
        ],
        vec![
            sym("progn"),
            vec![
                sym("set!"),
                sym("u_buf"),
                vec![sym("call"), "rt_str_alloc", vec![sym("shl"), vec![sym("+"), sym("na"), 1], 2]]
            ],
            vec![sym("set!"), sym("v_buf"), vec![sym("call"), "rt_str_alloc", vec![sym("shl"), sym("nb"), 2]]],
            vec![
                sym("set!"),
                sym("lu_i"),
                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("u_buf")], 2], 16]
            ],
            vec![
                sym("set!"),
                sym("lv_i"),
                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("v_buf")], 2], 16]
            ]
        ]
    ], vec![sym("let*"), vec![
        vec![
            sym("la2"),
            sym("ptr"),
            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("ba")], 6], 24]]
        ],
        vec![
            sym("lb2"),
            sym("ptr"),
            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bb")], 6], 24]]
        ],
        vec![
            sym("lq2"),
            sym("ptr"),
            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("q_big")], 6], 24]]
        ],
        vec![
            sym("lr2"),
            sym("ptr"),
            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("r_big")], 6], 24]]
        ],
        vec![sym("lu"), sym("ptr"), vec![sym("i64->ptr"), sym("lu_i")]],
        vec![sym("lv"), sym("ptr"), vec![sym("i64->ptr"), sym("lv_i")]],
        vec![
            sym("top_b"),
            sym("i64"),
            vec![
                sym("zext"),
                sym("i64"),
                vec![sym("load"), sym("i32"), sym("lb2"), vec![sym("*"), vec![sym("-"), sym("nb"), 1], 4]]
            ]
        ],
        vec![sym("s"), sym("i64"), vec![sym("-"), vec![sym("clz"), sym("top_b")], 32]]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("s"), 0],
        vec![
            sym("let"),
            vec![vec![sym("ki"), sym("i64"), 0]],
            vec![
                sym("while"),
                vec![sym("u<"), sym("ki"), sym("nb")],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("lv"),
                    vec![sym("*"), sym("ki"), 4],
                    vec![sym("load"), sym("i32"), sym("lb2"), vec![sym("*"), sym("ki"), 4]]
                ],
                vec![sym("set!"), sym("ki"), vec![sym("+"), sym("ki"), 1]]
            ],
            vec![sym("set!"), sym("ki"), 0],
            vec![
                sym("while"),
                vec![sym("u<"), sym("ki"), sym("na")],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("lu"),
                    vec![sym("*"), sym("ki"), 4],
                    vec![sym("load"), sym("i32"), sym("la2"), vec![sym("*"), sym("ki"), 4]]
                ],
                vec![sym("set!"), sym("ki"), vec![sym("+"), sym("ki"), 1]]
            ],
            vec![
                sym("store"),
                sym("i32"),
                sym("lu"),
                vec![sym("*"), sym("na"), 4],
                vec![sym("trunc"), sym("i32"), 0]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("rs"), sym("i64"), vec![sym("-"), 32, sym("s")]],
                vec![sym("carry"), sym("i64"), 0],
                vec![sym("ki"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("u<"), sym("ki"), sym("nb")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("w"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i32"), sym("lb2"), vec![sym("*"), sym("ki"), 4]]
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("lv"),
                        vec![sym("*"), sym("ki"), 4],
                        vec![sym("trunc"), sym("i32"), vec![sym("or"), vec![sym("shl"), sym("w"), sym("s")], sym("carry")]]
                    ],
                    vec![sym("set!"), sym("carry"), vec![sym("shr"), sym("w"), sym("rs")]],
                    vec![sym("set!"), sym("ki"), vec![sym("+"), sym("ki"), 1]]
                ]
            ],
            vec![sym("set!"), sym("carry"), 0],
            vec![sym("set!"), sym("ki"), 0],
            vec![
                sym("while"),
                vec![sym("u<"), sym("ki"), sym("na")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("w"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i32"), sym("la2"), vec![sym("*"), sym("ki"), 4]]
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("lu"),
                        vec![sym("*"), sym("ki"), 4],
                        vec![sym("trunc"), sym("i32"), vec![sym("or"), vec![sym("shl"), sym("w"), sym("s")], sym("carry")]]
                    ],
                    vec![sym("set!"), sym("carry"), vec![sym("shr"), sym("w"), sym("rs")]],
                    vec![sym("set!"), sym("ki"), vec![sym("+"), sym("ki"), 1]]
                ]
            ],
            vec![
                sym("store"),
                sym("i32"),
                sym("lu"),
                vec![sym("*"), sym("na"), 4],
                vec![sym("trunc"), sym("i32"), sym("carry")]
            ]
        ]
    ], vec![sym("let"), vec![
        vec![
            sym("vn1"),
            sym("i64"),
            vec![
                sym("zext"),
                sym("i64"),
                vec![sym("load"), sym("i32"), sym("lv"), vec![sym("*"), vec![sym("-"), sym("nb"), 1], 4]]
            ]
        ],
        vec![
            sym("vn2"),
            sym("i64"),
            vec![
                sym("zext"),
                sym("i64"),
                vec![sym("load"), sym("i32"), sym("lv"), vec![sym("*"), vec![sym("-"), sym("nb"), 2], 4]]
            ]
        ],
        vec![sym("j"), sym("i64"), vec![sym("-"), sym("na"), sym("nb")]]
    ], vec![sym("while"), vec![sym(">="), sym("j"), 0], vec![
        sym("let*"),
        vec![
            vec![
                sym("luj"),
                sym("ptr"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("lu_i"), vec![sym("shl"), sym("j"), 2]]]
            ],
            vec![
                sym("u2"),
                sym("i64"),
                vec![
                    sym("zext"),
                    sym("i64"),
                    vec![sym("load"), sym("i32"), sym("luj"), vec![sym("*"), sym("nb"), 4]]
                ]
            ],
            vec![
                sym("u1"),
                sym("i64"),
                vec![
                    sym("zext"),
                    sym("i64"),
                    vec![sym("load"), sym("i32"), sym("luj"), vec![sym("*"), vec![sym("-"), sym("nb"), 1], 4]]
                ]
            ],
            vec![
                sym("u0"),
                sym("i64"),
                vec![
                    sym("zext"),
                    sym("i64"),
                    vec![sym("load"), sym("i32"), sym("luj"), vec![sym("*"), vec![sym("-"), sym("nb"), 2], 4]]
                ]
            ],
            vec![sym("num"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("u2"), 32], sym("u1")]],
            vec![sym("qhat"), sym("i64"), vec![sym("udiv"), sym("num"), sym("vn1")]],
            vec![sym("rhat"), sym("i64"), vec![sym("-"), sym("num"), vec![sym("*"), sym("qhat"), sym("vn1")]]]
        ],
        vec![
            sym("if"),
            vec![sym("u>="), sym("qhat"), 4294967296],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("qhat"), 4294967295],
                vec![sym("set!"), sym("rhat"), vec![sym("-"), sym("num"), vec![sym("*"), sym("qhat"), sym("vn1")]]]
            ]
        ],
        vec![
            sym("while"),
            vec![
                sym("and"),
                vec![sym("u<"), sym("rhat"), 4294967296],
                vec![
                    sym("u>"),
                    vec![sym("*"), sym("qhat"), sym("vn2")],
                    vec![sym("or"), vec![sym("shl"), sym("rhat"), 32], sym("u0")]
                ]
            ],
            vec![sym("set!"), sym("qhat"), vec![sym("-"), sym("qhat"), 1]],
            vec![sym("set!"), sym("rhat"), vec![sym("+"), sym("rhat"), sym("vn1")]]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("mcarry"), sym("i64"), 0],
                vec![sym("sborrow"), sym("i64"), 0],
                vec![sym("mi"), sym("i64"), 0]
            ],
            vec![
                sym("let"),
                vec![vec![sym("pn"), sym("i64"), vec![sym("shr"), sym("nb"), 1]], vec![sym("pj"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("pj"), sym("pn")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("vw"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("lv"), sym("pj"), 8, 0]],
                            vec![sym("pl"), sym("i64"), vec![sym("*"), sym("qhat"), sym("vw")]],
                            vec![sym("ph"), sym("i64"), vec![sym("umulh"), sym("qhat"), sym("vw")]],
                            vec![sym("plo"), sym("i64"), vec![sym("+"), sym("pl"), sym("mcarry")]],
                            vec![sym("uw"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("luj"), sym("pj"), 8, 0]],
                            vec![sym("dw"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("uw"), sym("plo")], sym("sborrow")]]
                        ],
                        vec![
                            sym("set!"),
                            sym("mcarry"),
                            vec![sym("+"), sym("ph"), vec![sym("select"), vec![sym("u<"), sym("plo"), sym("pl")], 1, 0]]
                        ],
                        vec![
                            sym("set!"),
                            sym("sborrow"),
                            vec![
                                sym("shr"),
                                vec![
                                    sym("or"),
                                    vec![sym("and"), vec![sym("xor"), sym("uw"), -1], sym("plo")],
                                    vec![sym("and"), vec![sym("xor"), vec![sym("xor"), sym("uw"), sym("plo")], -1], sym("dw")]
                                ],
                                63
                            ]
                        ],
                        vec![sym("storex"), sym("i64"), sym("luj"), sym("pj"), 8, 0, sym("dw")],
                        vec![sym("set!"), sym("pj"), vec![sym("+"), sym("pj"), 1]]
                    ]
                ],
                vec![sym("set!"), sym("mi"), vec![sym("shl"), sym("pn"), 1]]
            ],
            vec![
                sym("while"),
                vec![sym("u<"), sym("mi"), sym("nb")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("vi"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i32"), sym("lv"), vec![sym("*"), sym("mi"), 4]]
                            ]
                        ],
                        vec![sym("p"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("qhat"), sym("vi")], sym("mcarry")]],
                        vec![sym("plo"), sym("i64"), vec![sym("and"), sym("p"), 4294967295]],
                        vec![
                            sym("uji"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i32"), sym("luj"), vec![sym("*"), sym("mi"), 4]]
                            ]
                        ],
                        vec![sym("sub"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("uji"), sym("plo")], sym("sborrow")]]
                    ],
                    vec![sym("set!"), sym("mcarry"), vec![sym("shr"), sym("p"), 32]],
                    vec![sym("set!"), sym("sborrow"), vec![sym("select"), vec![sym("<"), sym("sub"), 0], 1, 0]],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("luj"),
                        vec![sym("*"), sym("mi"), 4],
                        vec![sym("trunc"), sym("i32"), sym("sub")]
                    ],
                    vec![sym("set!"), sym("mi"), vec![sym("+"), sym("mi"), 1]]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tsub"),
                        sym("i64"),
                        vec![
                            sym("-"),
                            vec![
                                sym("-"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i32"), sym("luj"), vec![sym("*"), sym("nb"), 4]]
                                ],
                                sym("mcarry")
                            ],
                            sym("sborrow")
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("luj"),
                    vec![sym("*"), sym("nb"), 4],
                    vec![sym("trunc"), sym("i32"), sym("tsub")]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("tsub"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("ac"), sym("i64"), 0], vec![sym("ai"), sym("i64"), 0]],
                        vec![sym("set!"), sym("qhat"), vec![sym("-"), sym("qhat"), 1]],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("ai"), sym("nb")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sm"),
                                        sym("i64"),
                                        vec![
                                            sym("+"),
                                            vec![
                                                sym("+"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i32"), sym("luj"), vec![sym("*"), sym("ai"), 4]]
                                                ],
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i32"), sym("lv"), vec![sym("*"), sym("ai"), 4]]
                                                ]
                                            ],
                                            sym("ac")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    sym("luj"),
                                    vec![sym("*"), sym("ai"), 4],
                                    vec![sym("trunc"), sym("i32"), sym("sm")]
                                ],
                                vec![sym("set!"), sym("ac"), vec![sym("shr"), sym("sm"), 32]],
                                vec![sym("set!"), sym("ai"), vec![sym("+"), sym("ai"), 1]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            sym("luj"),
                            vec![sym("*"), sym("nb"), 4],
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), sym("luj"), vec![sym("*"), sym("nb"), 4]]
                                    ],
                                    sym("ac")
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("is_mod"), 0],
            vec![
                sym("store"),
                sym("i32"),
                sym("lq2"),
                vec![sym("*"), sym("j"), 4],
                vec![sym("trunc"), sym("i32"), sym("qhat")]
            ]
        ]
    ], vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]]], vec![
        sym("if"),
        vec![sym("!="), sym("is_mod"), 0],
        vec![
            sym("if"),
            vec![sym("=="), sym("s"), 0],
            vec![
                sym("let"),
                vec![vec![sym("ri"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("ri"), sym("nb")],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("lr2"),
                        vec![sym("*"), sym("ri"), 4],
                        vec![sym("load"), sym("i32"), sym("lu"), vec![sym("*"), sym("ri"), 4]]
                    ],
                    vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("ls"), sym("i64"), vec![sym("-"), 32, sym("s")]],
                    vec![sym("ri"), sym("i64"), 0],
                    vec![sym("nbm1"), sym("i64"), vec![sym("-"), sym("nb"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("ri"), sym("nbm1")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("w0"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i32"), sym("lu"), vec![sym("*"), sym("ri"), 4]]
                                ]
                            ],
                            vec![
                                sym("w1"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i32"), sym("lu"), vec![sym("*"), vec![sym("+"), sym("ri"), 1], 4]]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            sym("lr2"),
                            vec![sym("*"), sym("ri"), 4],
                            vec![
                                sym("trunc"),
                                sym("i32"),
                                vec![sym("or"), vec![sym("shr"), sym("w0"), sym("s")], vec![sym("shl"), sym("w1"), sym("ls")]]
                            ]
                        ],
                        vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("wlast"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i32"), sym("lu"), vec![sym("*"), sym("nbm1"), 4]]
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("lr2"),
                        vec![sym("*"), sym("nbm1"), 4],
                        vec![sym("trunc"), sym("i32"), vec![sym("shr"), sym("wlast"), sym("s")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("sa"), sym("sb")],
            vec![
                sym("let"),
                vec![vec![sym("ri"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("ri"), sym("nb")],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i32"), sym("lu"), vec![sym("*"), sym("ri"), 4]]
                            ],
                            0
                        ],
                        vec![sym("progn"), vec![sym("set!"), sym("rem_nz"), 1], vec![sym("break")]]
                    ],
                    vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]
                ]
            ]
        ]
    ]]]]
}

/// Wave 1 numeric routines rt_divmod_big (part 7 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_7() -> Val {
    vec![vec![sym("routine"), "rt_divmod_big", vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("is_mod"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("is_mod"), 0], vec![sym("=="), vec![sym("call"), "rt_f64_both", sym("a"), sym("b")], 1]], vec![sym("tailcall"), "rt_b_f64_div", sym("a"), sym("b")]], vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("b")], 0], vec![sym("let"), vec![vec![sym("ta"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("a")], 7]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("ta"), 0], vec![sym("!="), sym("ta"), 6]], vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]], vec![sym("call-void"), "rt_div_zero"], vec![sym("ret"), vec![None]]]], vec![sym("let*"), vec![vec![sym("ba"), sym("val"), vec![sym("call"), "rt_to_big", sym("a")]], vec![sym("bb"), sym("val"), vec![sym("call"), "rt_to_big", sym("b")]], vec![sym("oa0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("ba")], 6]], vec![sym("ob0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("bb")], 6]], vec![sym("sa"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oa0")], 8]], vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob0")], 8]], vec![sym("na"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oa0")], 16]], vec![sym("nb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob0")], 16]]], vec![sym("while"), vec![sym("and"), vec![sym(">"), sym("na"), 1], vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("oa0"), 24]], vec![sym("*"), vec![sym("-"), sym("na"), 1], 4]]], 0]], vec![sym("set!"), sym("na"), vec![sym("-"), sym("na"), 1]]], vec![sym("while"), vec![sym("and"), vec![sym(">"), sym("nb"), 1], vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("ob0"), 24]], vec![sym("*"), vec![sym("-"), sym("nb"), 1], 4]]], 0]], vec![sym("set!"), sym("nb"), vec![sym("-"), sym("nb"), 1]]], vec![sym("if"), vec![sym("or"), vec![sym("<="), sym("nb"), 0], vec![sym("and"), vec![sym("=="), sym("nb"), 1], vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("ob0"), 24]], 0]], 0]]], vec![sym("progn"), vec![sym("call-void"), "rt_div_zero"], vec![sym("ret"), vec![None]]]], vec![sym("if"), vec![sym("and"), vec![sym("<="), sym("na"), 2], vec![sym("<="), sym("nb"), 2], vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]], vec![sym("let*"), vec![vec![sym("ua"), sym("i64"), vec![sym("call"), "rt_w1n_big_u64", vec![sym("i64->ptr"), sym("oa0")], sym("na")]], vec![sym("ub"), sym("i64"), vec![sym("call"), "rt_w1n_big_u64", vec![sym("i64->ptr"), sym("ob0")], sym("nb")]], vec![sym("q"), sym("i64"), vec![sym("udiv"), sym("ua"), sym("ub")]], vec![sym("r"), sym("i64"), vec![sym("-"), sym("ua"), vec![sym("*"), sym("q"), sym("ub")]]]], vec![sym("if"), vec![sym("=="), sym("is_mod"), 0], vec![sym("if"), vec![sym("=="), sym("sa"), sym("sb")], vec![sym("tailcall"), "rt_u64_to_val", sym("q")], vec![sym("tailcall"), "rt_w1n_signed_u64", vec![sym("+"), sym("q"), vec![sym("select"), vec![sym("!="), sym("r"), 0], 1, 0]], -1]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("r"), 0], vec![sym("!="), sym("sa"), sym("sb")]], vec![sym("set!"), sym("r"), vec![sym("-"), sym("ub"), sym("r")]]], vec![sym("tailcall"), "rt_w1n_signed_u64", sym("r"), sym("sb")]]], vec![sym("if"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("call-void"), "rt_w1n_sb_charge", vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("nb"), 1], vec![sym("u<"), sym("na"), sym("nb")]], vec![sym("+"), sym("na"), 1], vec![sym("+"), vec![sym("*"), vec![sym("-"), vec![sym("+"), sym("na"), 1], sym("nb")], sym("nb")], vec![sym("+"), sym("na"), 1]]]]], vec![sym("let"), vec![vec![sym("q_big"), sym("val"), vec![sym("if"), vec![sym("=="), sym("is_mod"), 0], vec![sym("call"), "rt_alloc_big", sym("na"), 1], vec![sym("i64->val"), 0]]], vec![sym("r_big"), sym("val"), vec![sym("if"), vec![sym("!="), sym("is_mod"), 0], vec![sym("call"), "rt_alloc_big", vec![sym("+"), sym("nb"), 1], 1], vec![sym("i64->val"), 0]]], vec![sym("rem_nz"), sym("i64"), 0]], vec![sym("let*"), vec![vec![sym("la"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("ba")], 6], 24]]], vec![sym("lb"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bb")], 6], 24]]], vec![sym("lq"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("q_big")], 6], 24]]], vec![sym("lr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("r_big")], 6], 24]]]], vec![sym("if"), vec![sym("=="), sym("nb"), 1], vec![sym("let"), vec![vec![sym("d0"), sym("i64"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lb"), 0]]], vec![sym("rem"), sym("i64"), 0], vec![sym("k"), sym("i64"), sym("na")]], vec![sym("while"), vec![sym(">"), sym("k"), 0], vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]], vec![sym("let*"), vec![vec![sym("cur"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("rem"), 32], vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("la"), vec![sym("*"), sym("k"), 4]]]]], vec![sym("qdigit"), sym("i64"), vec![sym("udiv"), sym("cur"), sym("d0")]]], vec![sym("set!"), sym("rem"), vec![sym("-"), sym("cur"), vec![sym("*"), sym("qdigit"), sym("d0")]]], vec![sym("if"), vec![sym("=="), sym("is_mod"), 0], vec![sym("store"), sym("i32"), sym("lq"), vec![sym("*"), sym("k"), 4], vec![sym("trunc"), sym("i32"), sym("qdigit")]]]]], vec![sym("if"), vec![sym("!="), sym("rem"), 0], vec![sym("set!"), sym("rem_nz"), 1]], vec![sym("if"), vec![sym("!="), sym("is_mod"), 0], vec![sym("store"), sym("i32"), sym("lr"), 0, vec![sym("trunc"), sym("i32"), sym("rem")]]]], vec![sym("if"), vec![sym("u<"), sym("na"), sym("nb")], vec![sym("let"), vec![vec![sym("ci"), sym("i64"), 0]], vec![sym("while"), vec![sym("u<"), sym("ci"), sym("na")], vec![sym("let"), vec![vec![sym("w"), sym("i32"), vec![sym("load"), sym("i32"), sym("la"), vec![sym("*"), sym("ci"), 4]]]], vec![sym("if"), vec![sym("!="), vec![sym("zext"), sym("i64"), sym("w")], 0], vec![sym("set!"), sym("rem_nz"), 1]], vec![sym("if"), vec![sym("!="), sym("is_mod"), 0], vec![sym("store"), sym("i32"), sym("lr"), vec![sym("*"), sym("ci"), 4], sym("w")]]], vec![sym("set!"), sym("ci"), vec![sym("+"), sym("ci"), 1]]]], xa_air_rt_w1n_divmod_knuth_d()]], vec![sym("if"), vec![sym("=="), sym("is_mod"), 0], vec![sym("let"), vec![vec![sym("qv"), sym("val"), vec![sym("call"), "rt_big_norm", sym("q_big")]]], vec![sym("if"), vec![sym("=="), sym("sa"), sym("sb")], vec![sym("ret"), sym("qv")]], vec![sym("if"), vec![sym("!="), sym("rem_nz"), 0], vec![sym("set!"), sym("qv"), vec![sym("call"), "rt_add2", sym("qv"), vec![sym("i64->val"), 8]]]], vec![sym("tailcall"), "rt_neg", sym("qv")]], vec![sym("let"), vec![vec![sym("rv"), sym("val"), vec![sym("call"), "rt_big_norm", sym("r_big")]]], vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("rv")], 0], vec![sym("ret"), vec![sym("i64->val"), 0]]], vec![sym("if"), vec![sym("=="), sym("sa"), sym("sb")], vec![sym("if"), vec![sym(">="), sym("sb"), 0], vec![sym("ret"), sym("rv")], vec![sym("tailcall"), "rt_neg", sym("rv")]], vec![sym("let"), vec![vec![sym("br"), sym("val"), vec![sym("call"), "rt_to_big", sym("rv")]]], vec![sym("tailcall"), "rt_big_sub_abs", sym("bb"), sym("br"), sym("sb")]]]]]]]]]]
}

/// Wave 1 numeric routines rt_div2 through rt_cmp (part 8 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_8() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_div2",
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
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                        vec![sym("!="), sym("wb"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("not"),
                            vec![sym("and"), vec![sym("=="), sym("wa"), -9223372036854775808], vec![sym("=="), sym("wb"), -8]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("q"), sym("i64"), vec![sym("sdiv"), sym("wa"), sym("wb")]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("<"), vec![sym("xor"), sym("wa"), sym("wb")], 0],
                                    vec![sym("!="), sym("wa"), vec![sym("*"), sym("q"), sym("wb")]]
                                ],
                                vec![sym("set!"), sym("q"), vec![sym("-"), sym("q"), 1]]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("q"), 3]]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), sym("wa"), 7], 6],
                        vec![sym("=="), vec![sym("and"), sym("wb"), 7], 0],
                        vec![sym("!="), sym("wb"), 0],
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![sym("tailcall"), "rt_w1n_div_big_fixnum", sym("a"), sym("b")]
                ]
            ],
            vec![sym("tailcall"), "rt_divmod_big", sym("a"), sym("b"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1n_div_big_fixnum",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("divisor"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("b")], 3]],
                    vec![
                        sym("d"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![sym("<"), sym("divisor"), 0],
                            vec![sym("-"), 0, sym("divisor")],
                            sym("divisor")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("d"), 4294967295],
                    vec![sym("tailcall"), "rt_divmod_big", sym("a"), sym("b"), 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("na"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 6]],
                                16
                            ]
                        ],
                        vec![
                            sym("neg"),
                            sym("i64"),
                            vec![
                                sym("select"),
                                vec![
                                    sym("<"),
                                    vec![
                                        sym("xor"),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 6]],
                                            8
                                        ],
                                        sym("divisor")
                                    ],
                                    0
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("out"),
                            sym("val"),
                            vec![
                                sym("call"),
                                "rt_w1n_alloc_big_raw",
                                sym("na"),
                                vec![sym("select"), vec![sym("!="), sym("neg"), 0], -1, 1]
                            ]
                        ],
                        vec![
                            sym("la"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("a")], 18]]
                        ],
                        vec![
                            sym("lq"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 18]]
                        ],
                        vec![sym("rem"), sym("i64"), 0],
                        vec![sym("k"), sym("i64"), sym("na")]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("k"), 0],
                        vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("cur"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        vec![sym("shl"), sym("rem"), 32],
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("la"), sym("k"), 4, 0]]
                                    ]
                                ],
                                vec![sym("q"), sym("i64"), vec![sym("udiv"), sym("cur"), sym("d")]]
                            ],
                            vec![sym("set!"), sym("rem"), vec![sym("-"), sym("cur"), vec![sym("*"), sym("q"), sym("d")]]],
                            vec![sym("storex"), sym("i32"), sym("lq"), sym("k"), 4, 0, vec![sym("trunc"), sym("i32"), sym("q")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("neg"), 0], vec![sym("!="), sym("rem"), 0]],
                        vec![
                            sym("let"),
                            vec![vec![sym("i"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("i"), sym("na")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("v"),
                                            sym("i64"),
                                            vec![
                                                sym("+"),
                                                vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("lq"), sym("i"), 4, 0]],
                                                1
                                            ]
                                        ]
                                    ],
                                    vec![sym("storex"), sym("i32"), sym("lq"), sym("i"), 4, 0, vec![sym("trunc"), sym("i32"), sym("v")]],
                                    vec![sym("if"), vec![sym("u<"), sym("v"), 4294967296], vec![sym("break")]],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_big_norm", sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_mod2",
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
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                        vec![sym("!="), sym("wb"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("not"),
                            vec![sym("and"), vec![sym("=="), sym("wa"), -9223372036854775808], vec![sym("=="), sym("wb"), -8]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("r"), sym("i64"), vec![sym("srem"), sym("wa"), sym("wb")]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("r"), 0],
                                    vec![sym("<"), vec![sym("xor"), sym("r"), sym("wb")], 0]
                                ],
                                vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), sym("wb")]]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), sym("r")]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), sym("wa"), 7], 6],
                        vec![sym("=="), vec![sym("and"), sym("wb"), 7], 0],
                        vec![sym("!="), sym("wb"), 0],
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![sym("tailcall"), "rt_w1n_mod_big_fixnum", sym("a"), sym("b")]
                ]
            ],
            vec![sym("tailcall"), "rt_divmod_big", sym("a"), sym("b"), 1]
        ],
        vec![
            sym("routine"),
            "rt_w1n_mod_big_fixnum",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 6]]
                    ],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 16]],
                    vec![sym("divisor"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("b")], 3]],
                    vec![
                        sym("d"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![sym("<"), sym("divisor"), 0],
                            vec![sym("-"), 0, sym("divisor")],
                            sym("divisor")
                        ]
                    ],
                    vec![sym("r"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("d"), 4294967295],
                    vec![
                        sym("let"),
                        vec![vec![sym("k"), sym("i64"), sym("n")]],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("k"), 0],
                            vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]],
                            vec![
                                sym("set!"),
                                sym("r"),
                                vec![
                                    sym("urem"),
                                    vec![
                                        sym("or"),
                                        vec![sym("shl"), sym("r"), 32],
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("p"), sym("k"), 4, 24]]
                                    ],
                                    sym("d")
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("n"), 2],
                        vec![
                            sym("set!"),
                            sym("r"),
                            vec![sym("urem"), vec![sym("load"), sym("i64"), sym("p"), 24], sym("d")]
                        ],
                        vec![sym("tailcall"), "rt_divmod_big", sym("a"), sym("b"), 1]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("r"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("sa"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 8]]],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("xor"), sym("sa"), sym("divisor")], 0],
                            vec![sym("set!"), sym("r"), vec![sym("-"), sym("d"), sym("r")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("divisor"), 0],
                            vec![sym("set!"), sym("r"), vec![sym("-"), 0, sym("r")]]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("r"), 3]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cmp",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("<"), sym("wa"), sym("wb")], vec![sym("ret"), -1]],
                        vec![sym("if"), vec![sym(">"), sym("wa"), sym("wb")], vec![sym("ret"), 1]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_cmp_slow", sym("a"), sym("b")]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_w1n_cmp_slow through rt_b_fx_sub (part 9 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_9() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1n_cmp_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                    vec![sym("ta"), sym("i64"), vec![sym("and"), sym("wa"), 7]],
                    vec![sym("tb"), sym("i64"), vec![sym("and"), sym("wb"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("ta"), 5],
                        vec![sym("=="), sym("tb"), 5],
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]], 0],
                                248
                            ],
                            216
                        ],
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 0],
                                248
                            ],
                            216
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("fa"),
                                sym("f64"),
                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]], 8]
                            ],
                            vec![
                                sym("fb"),
                                sym("f64"),
                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 8]
                            ]
                        ],
                        vec![sym("if"), vec![sym("not"), vec![sym("f-ord"), sym("fa"), sym("fb")]], vec![sym("ret"), 2]],
                        vec![sym("if"), vec![sym("f<"), sym("fa"), sym("fb")], vec![sym("ret"), -1]],
                        vec![sym("if"), vec![sym("f>"), sym("fa"), sym("fb")], vec![sym("ret"), 1]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("ta"), 6], vec![sym("=="), sym("tb"), 6]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sa"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 6]], 8]
                            ],
                            vec![
                                sym("sb"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 6]], 8]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("sa"), sym("sb")], vec![sym("ret"), sym("sa")]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("call-void"),
                                "rt_w1n_sb_charge",
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("shr"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 6]], 16],
                                        6
                                    ],
                                    1
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("sa"), 0],
                            vec![sym("tailcall"), "rt_big_cmp_abs", sym("a"), sym("b")]
                        ],
                        vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_big_cmp_abs", sym("a"), sym("b")]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("ta"), 0], vec![sym("=="), sym("tb"), 6]],
                    vec![
                        sym("ret"),
                        vec![
                            sym("-"),
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 6]], 8]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("ta"), 6], vec![sym("=="), sym("tb"), 0]],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 6]], 8]
                    ]
                ],
                vec![sym("call-void"), "rt_err_not_num"],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cmp_i",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_f64_both", sym("a"), sym("b")], 1],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
            ],
            vec![sym("tailcall"), "rt_cmp", sym("a"), sym("b")]
        ],
        vec![
            sym("routine"),
            "rt_w1n_lt_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("i64"), vec![sym("call"), "rt_cmp", sym("a"), sym("b")]]],
                vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("c"), -1], vec![sym("true")], vec![None]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_lt",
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
                    vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![
                        sym("ret"),
                        vec![sym("if"), vec![sym("<"), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_lt_slow", sym("a"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_gt_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("i64"), vec![sym("call"), "rt_cmp", sym("a"), sym("b")]]],
                vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("c"), 1], vec![sym("true")], vec![None]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_gt",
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
                    vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![
                        sym("ret"),
                        vec![sym("if"), vec![sym(">"), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_gt_slow", sym("a"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_le_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("i64"), vec![sym("call"), "rt_cmp_i", sym("a"), sym("b")]]],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("c"), -1], vec![sym("=="), sym("c"), 0]],
                        vec![sym("true")],
                        vec![None]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_le",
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
                    vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![
                        sym("ret"),
                        vec![sym("if"), vec![sym("<="), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_le_slow", sym("a"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_ge_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("i64"), vec![sym("call"), "rt_cmp_i", sym("a"), sym("b")]]],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("c"), 1], vec![sym("=="), sym("c"), 0]],
                        vec![sym("true")],
                        vec![None]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_ge",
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
                    vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![
                        sym("ret"),
                        vec![sym("if"), vec![sym(">="), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_ge_slow", sym("a"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_num_eq_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("i64"), vec![sym("call"), "rt_cmp", sym("a"), sym("b")]]],
                vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("c"), 0], vec![sym("true")], vec![None]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_num_eq",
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
                    vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![
                        sym("ret"),
                        vec![sym("if"), vec![sym("=="), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_num_eq_slow", sym("a"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_div_zero_val",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_div_zero"],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_add",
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
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_w1n_fmt_bad"]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("wa"), sym("wb")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_sub",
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
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_w1n_fmt_bad"]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("-"), sym("wa"), sym("wb")]]]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_b_fx_mul through rt_w1n_fmt_bad (part 10 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_10() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_fx_mul",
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
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_w1n_fmt_bad"]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("*"), vec![sym("sar"), sym("wa"), 3], sym("wb")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_div",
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
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_w1n_fmt_bad"]
                ],
                vec![sym("if"), vec![sym("=="), sym("wb"), 0], vec![sym("tailcall"), "rt_w1n_div_zero_val"]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ax"), sym("i64"), vec![sym("sar"), sym("wa"), 3]],
                        vec![sym("bx"), sym("i64"), vec![sym("sar"), sym("wb"), 3]],
                        vec![sym("q"), sym("i64"), vec![sym("sdiv"), sym("ax"), sym("bx")]],
                        vec![sym("r"), sym("i64"), vec![sym("srem"), sym("ax"), sym("bx")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("r"), 0],
                            vec![sym("<"), vec![sym("xor"), sym("r"), sym("bx")], 0]
                        ],
                        vec![sym("set!"), sym("q"), vec![sym("-"), sym("q"), 1]]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("q"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_mod",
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
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_w1n_fmt_bad"]
                ],
                vec![sym("if"), vec![sym("=="), sym("wb"), 0], vec![sym("tailcall"), "rt_w1n_div_zero_val"]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ax"), sym("i64"), vec![sym("sar"), sym("wa"), 3]],
                        vec![sym("bx"), sym("i64"), vec![sym("sar"), sym("wb"), 3]],
                        vec![sym("r"), sym("i64"), vec![sym("srem"), sym("ax"), sym("bx")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("r"), 0],
                            vec![sym("<"), vec![sym("xor"), sym("r"), sym("bx")], 0]
                        ],
                        vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), sym("bx")]]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("r"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_lt",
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
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_w1n_fmt_bad"]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("<"), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_gt",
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
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_w1n_fmt_bad"]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym(">"), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_le",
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
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_w1n_fmt_bad"]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("<="), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_ge",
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
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_w1n_fmt_bad"]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym(">="), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_eq",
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
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("wa"), sym("wb")], 7], 0],
                    vec![sym("tailcall"), "rt_w1n_fmt_bad"]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("=="), sym("wa"), sym("wb")], vec![sym("true")], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_fx_sub_v",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("argc"), 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("w0"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 0, 8, 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("w0"), 7], 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("-"), 0, sym("w0")]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("argc"), 2],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("w0"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 0, 8, 0]]
                            ],
                            vec![
                                sym("w1"),
                                sym("i64"),
                                vec![sym("val->i64"), vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 1, 8, 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("w0"), sym("w1")], 7], 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("-"), sym("w0"), sym("w1")]]]
                    ]
                ],
                vec![sym("call-void"), "rt_err_arity"],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_number_to_string",
            vec![vec![sym("n"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("n")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("w"), 792],
                            vec![
                                sym("let"),
                                vec![vec![sym("tbl"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1n_i100_strs"]]]],
                                vec![
                                    sym("ret"),
                                    vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("tbl"), vec![sym("*"), sym("w"), 3]], 2]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("mask"), sym("i64"), vec![sym("sar"), sym("w"), 63]],
                                vec![sym("x"), sym("i64"), vec![sym("sar"), sym("w"), 3]]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1n_fmt_u64",
                                vec![sym("-"), vec![sym("xor"), sym("x"), sym("mask")], sym("mask")],
                                vec![sym("and"), sym("mask"), 1]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 6],
                    vec![sym("tailcall"), "rt_w1n_fmt_big", sym("n")]
                ],
                vec![sym("tailcall"), "rt_w1n_fmt_bad"]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_fmt_bad",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_err_not_num"],
            vec![sym("ret"), vec![None]]
        ]
    ]
}

/// Wave 1 numeric routines rt_w1n_fmt_u64 through rt_w1n_fmt_big_stack (part 11 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_11() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1n_fmt_u64",
            vec![vec![sym("u"), sym("i64")], vec![sym("neg"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>="), sym("u"), 10000],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("u"), 100000000],
                    vec![sym("tailcall"), "rt_w1n_fmt_u64_d8", sym("u"), sym("neg")],
                    vec![sym("tailcall"), "rt_w1n_fmt_u64_long", sym("u"), sym("neg")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("u<"), sym("u"), 10],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("d1"), sym("i64"), vec![sym("+"), sym("u"), 48]],
                        vec![
                            sym("d_out"),
                            sym("i64"),
                            vec![
                                sym("select"),
                                vec![sym("!="), sym("neg"), 0],
                                vec![sym("or"), vec![sym("shl"), sym("d1"), 8], 45],
                                sym("d1")
                            ]
                        ],
                        vec![sym("l_out"), sym("i64"), vec![sym("+"), 1, sym("neg")]],
                        vec![sym("hp"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("end"), sym("i64"), vec![sym("+"), sym("hp"), 24]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u<"), sym("end"), sym("hp")],
                            vec![sym("u>"), sym("end"), vec![sym("hl-get")]]
                        ],
                        vec![sym("tailcall"), "rt_w1n_fmt_short_slow", sym("d_out"), sym("l_out")]
                    ],
                    vec![sym("hp-set"), sym("end")],
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("hp")]]],
                        vec![sym("store"), sym("i64"), sym("p"), 0, 6160],
                        vec![sym("store"), sym("i64"), sym("p"), 8, sym("l_out")],
                        vec![sym("store"), sym("i64"), sym("p"), 16, sym("d_out")],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp"), 2]]]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tbl_i"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_digits100"]], 14]
                    ],
                    vec![sym("digits"), sym("i64"), 0],
                    vec![sym("len"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("u"), 100],
                    vec![
                        sym("progn"),
                        vec![
                            sym("set!"),
                            sym("digits"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i16"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tbl_i"), vec![sym("shl"), sym("u"), 1]]],
                                    0
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("len"), 2]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("q"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("u"), 5243], 19]],
                            vec![sym("r"), sym("i64"), vec![sym("-"), sym("u"), vec![sym("*"), sym("q"), 100]]],
                            vec![
                                sym("lo"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i16"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tbl_i"), vec![sym("shl"), sym("r"), 1]]],
                                        0
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("q"), 10],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("digits"),
                                    vec![sym("or"), vec![sym("+"), sym("q"), 48], vec![sym("shl"), sym("lo"), 8]]
                                ],
                                vec![sym("set!"), sym("len"), 3]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("digits"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![
                                                sym("load"),
                                                sym("i16"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("tbl_i"), vec![sym("shl"), sym("q"), 1]]],
                                                0
                                            ]
                                        ],
                                        vec![sym("shl"), sym("lo"), 16]
                                    ]
                                ],
                                vec![sym("set!"), sym("len"), 4]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("d_out"),
                            sym("i64"),
                            vec![
                                sym("select"),
                                vec![sym("!="), sym("neg"), 0],
                                vec![sym("or"), vec![sym("shl"), sym("digits"), 8], 45],
                                sym("digits")
                            ]
                        ],
                        vec![sym("l_out"), sym("i64"), vec![sym("+"), sym("len"), sym("neg")]],
                        vec![sym("hp"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("end"), sym("i64"), vec![sym("+"), sym("hp"), 24]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u<"), sym("end"), sym("hp")],
                            vec![sym("u>"), sym("end"), vec![sym("hl-get")]]
                        ],
                        vec![sym("tailcall"), "rt_w1n_fmt_short_slow", sym("d_out"), sym("l_out")]
                    ],
                    vec![sym("hp-set"), sym("end")],
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("hp")]]],
                        vec![sym("store"), sym("i64"), sym("p"), 0, 6160],
                        vec![sym("store"), sym("i64"), sym("p"), 8, sym("l_out")],
                        vec![sym("store"), sym("i64"), sym("p"), 16, sym("d_out")],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp"), 2]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_fmt_short_slow",
            vec![vec![sym("digits"), sym("i64")], vec![sym("len"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("len")]]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                    16,
                    sym("digits")
                ],
                vec![sym("ret"), sym("s")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_fmt_neg8_slow",
            vec![vec![sym("digits"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", 9]],
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]
                    ]
                ],
                vec![sym("store"), sym("i8"), sym("p"), 16, vec![sym("trunc"), sym("i8"), 45]],
                vec![sym("store"), sym("i64"), sym("p"), 17, sym("digits")],
                vec![sym("ret"), sym("s")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_fmt_big",
            vec![vec![sym("n"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("obj"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("n")], 6]]
                    ],
                    vec![sym("sign"), sym("i64"), vec![sym("load"), sym("i64"), sym("obj"), 8]],
                    vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), sym("obj"), 16]]
                ],
                vec![sym("if"), vec![sym("<="), sym("nl"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_zero_str"]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("call-void"),
                        "rt_w1n_sb_charge",
                        vec![sym("+"), vec![sym("*"), sym("nl"), sym("nl")], vec![sym("+"), sym("nl"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("nl"), 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("p"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("n")], 6]]
                            ],
                            vec![
                                sym("lo"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 24]]
                            ],
                            vec![
                                sym("hi"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("nl"), 2],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 28]],
                                    0
                                ]
                            ],
                            vec![sym("u"), sym("i64"), vec![sym("or"), sym("lo"), vec![sym("shl"), sym("hi"), 32]]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("u"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_zero_str"]]],
                        vec![
                            sym("tailcall"),
                            "rt_w1n_fmt_u64",
                            sym("u"),
                            vec![sym("select"), vec![sym("<"), sym("sign"), 0], 1, 0]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("nl"), 32],
                        vec![sym("<="), sym("nl"), 256],
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("floor"), sym("i64"), vec![sym("tc-load"), sym("stack-limit")]],
                            vec![sym("fp"), sym("i64"), vec![sym("fp-get")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("floor"), 0],
                                vec![sym("u>"), sym("fp"), sym("floor")],
                                vec![sym("u>"), vec![sym("-"), sym("fp"), sym("floor")], 8192]
                            ],
                            vec![sym("tailcall"), "rt_w1n_fmt_big_stack", sym("n"), sym("nl"), sym("sign")]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("maxd"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("nl"), 10], 16]],
                        vec![sym("digits"), sym("val"), vec![None]],
                        vec![sym("use_stk"), sym("i64"), vec![sym("select"), vec![sym("<="), sym("nl"), 32], 1, 0]],
                        vec![sym("work"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 128]]],
                        vec![sym("buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 352]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("use_stk"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("limbs"), sym("val"), vec![sym("call"), "rt_alloc_big", sym("nl"), 1]]],
                            vec![sym("set!"), sym("digits"), vec![sym("call"), "rt_str_alloc", sym("maxd")]],
                            vec![sym("set!"), sym("work"), vec![sym("+"), vec![sym("val->i64"), sym("limbs")], 18]],
                            vec![sym("set!"), sym("buf"), vec![sym("+"), vec![sym("val->i64"), sym("digits")], 14]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("wp"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1n_fmt_big_digits",
                                    sym("n"),
                                    sym("nl"),
                                    sym("sign"),
                                    vec![sym("i64->ptr"), sym("work")],
                                    vec![sym("i64->ptr"), sym("buf")],
                                    sym("maxd")
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("wp"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_zero_str"]]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("out_len"), sym("i64"), vec![sym("-"), sym("maxd"), sym("wp")]],
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("out_len")]],
                                vec![
                                    sym("src"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("use_stk"), 0],
                                        sym("buf"),
                                        vec![sym("+"), vec![sym("val->i64"), sym("digits")], 14]
                                    ]
                                ],
                                vec![
                                    sym("dst"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 14]]
                                ]
                            ],
                            vec![
                                sym("memcpy"),
                                sym("dst"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("src"), sym("wp")]],
                                sym("out_len")
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_fmt_big_stack",
            vec![vec![sym("n"), sym("val")], vec![sym("nl"), sym("i64")], vec![sym("sign"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("work"), sym("ptr"), vec![sym("alloca"), 1024]],
                    vec![sym("buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 2576]]],
                    vec![sym("cap"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("nl"), 10], 16]],
                    vec![
                        sym("wp"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_w1n_fmt_big_digits",
                            sym("n"),
                            sym("nl"),
                            sym("sign"),
                            sym("work"),
                            vec![sym("i64->ptr"), sym("buf")],
                            sym("cap")
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("wp"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_zero_str"]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("len"), sym("i64"), vec![sym("-"), sym("cap"), sym("wp")]],
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("len")]]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 14]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("wp")]],
                        sym("len")
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_w1n_fmt_big_digits through rt_cstr_to_num (part 12 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_12() -> Val {
    vec![vec![sym("routine"), "rt_w1n_fmt_big_digits", vec![
        vec![sym("n"), sym("val")],
        vec![sym("nl"), sym("i64")],
        vec![sym("sign"), sym("i64")],
        vec![sym("work"), sym("ptr")],
        vec![sym("digits"), sym("ptr")],
        vec![sym("maxd"), sym("i64")]
    ], sym("->"), vec![sym("i64")], vec![
        sym("memcpy"),
        sym("work"),
        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("n")], 18]],
        vec![sym("shl"), sym("nl"), 2]
    ], vec![
        sym("let"),
        vec![
            vec![sym("cur_n"), sym("i64"), sym("nl")],
            vec![sym("wp"), sym("i64"), sym("maxd")],
            vec![
                sym("tbl"),
                sym("ptr"),
                vec![
                    sym("i64->ptr"),
                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_digits100"]], 14]
                ]
            ],
            vec![sym("m1e9"), sym("i64"), 4835703278458517],
            vec![sym("m25"), sym("i64"), 2951479051793528259]
        ],
        vec![
            sym("while"),
            vec![sym(">"), sym("cur_n"), 0],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("loadx"), sym("i32"), sym("work"), vec![sym("-"), sym("cur_n"), 1], 4, 0],
                    0
                ],
                vec![sym("break")],
                vec![sym("set!"), sym("cur_n"), vec![sym("-"), sym("cur_n"), 1]]
            ]
        ],
        vec![sym("if"), vec![sym("<="), sym("cur_n"), 0], vec![sym("ret"), -1]],
        vec![
            sym("while"),
            vec![sym(">"), sym("cur_n"), 0],
            vec![
                sym("let"),
                vec![vec![sym("rem"), sym("i64"), 0], vec![sym("di"), sym("i64"), sym("cur_n")]],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("di"), 0],
                    vec![sym("set!"), sym("di"), vec![sym("-"), sym("di"), 1]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cur"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![sym("shl"), sym("rem"), 32],
                                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("work"), sym("di"), 4, 0]]
                                ]
                            ],
                            vec![
                                sym("q"),
                                sym("i64"),
                                vec![sym("shr"), vec![sym("umulh"), vec![sym("shr"), sym("cur"), 9], sym("m1e9")], 9]
                            ]
                        ],
                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("cur"), vec![sym("*"), sym("q"), 1000000000]]],
                        vec![
                            sym("storex"),
                            sym("i32"),
                            sym("work"),
                            sym("di"),
                            4,
                            0,
                            vec![sym("trunc"), sym("i32"), sym("q")]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("cur_n"), 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("loadx"), sym("i32"), sym("work"), vec![sym("-"), sym("cur_n"), 1], 4, 0],
                            0
                        ],
                        vec![sym("break")],
                        vec![sym("set!"), sym("cur_n"), vec![sym("-"), sym("cur_n"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("cur_n"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("k"), sym("i64"), 0]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("wp"), 9],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), -1]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), 4],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("q"),
                                        sym("i64"),
                                        vec![sym("shr"), vec![sym("umulh"), vec![sym("shr"), sym("rem"), 2], sym("m25")], 2]
                                    ],
                                    vec![sym("r"), sym("i64"), vec![sym("-"), sym("rem"), vec![sym("*"), sym("q"), 100]]]
                                ],
                                vec![sym("set!"), sym("rem"), sym("q")],
                                vec![sym("set!"), sym("wp"), vec![sym("-"), sym("wp"), 2]],
                                vec![
                                    sym("store"),
                                    sym("i16"),
                                    sym("digits"),
                                    sym("wp"),
                                    vec![sym("loadx"), sym("i16"), sym("tbl"), sym("r"), 2, 0]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                            ]
                        ],
                        vec![sym("set!"), sym("wp"), vec![sym("-"), sym("wp"), 1]],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("digits"),
                            sym("wp"),
                            vec![sym("trunc"), sym("i8"), vec![sym("+"), sym("rem"), 48]]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("while"),
                            vec![sym("u>="), sym("rem"), 100],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("wp"), 2],
                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), -1]]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("q"),
                                        sym("i64"),
                                        vec![sym("shr"), vec![sym("umulh"), vec![sym("shr"), sym("rem"), 2], sym("m25")], 2]
                                    ],
                                    vec![sym("r"), sym("i64"), vec![sym("-"), sym("rem"), vec![sym("*"), sym("q"), 100]]]
                                ],
                                vec![sym("set!"), sym("rem"), sym("q")],
                                vec![sym("set!"), sym("wp"), vec![sym("-"), sym("wp"), 2]],
                                vec![
                                    sym("store"),
                                    sym("i16"),
                                    sym("digits"),
                                    sym("wp"),
                                    vec![sym("loadx"), sym("i16"), sym("tbl"), sym("r"), 2, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("rem"), 10],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("wp"), 2],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), -1]]
                                ],
                                vec![sym("set!"), sym("wp"), vec![sym("-"), sym("wp"), 2]],
                                vec![
                                    sym("store"),
                                    sym("i16"),
                                    sym("digits"),
                                    sym("wp"),
                                    vec![sym("loadx"), sym("i16"), sym("tbl"), sym("rem"), 2, 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("rem"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<="), sym("wp"), 0],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), -1]]
                                    ],
                                    vec![sym("set!"), sym("wp"), vec![sym("-"), sym("wp"), 1]],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        sym("digits"),
                                        sym("wp"),
                                        vec![sym("trunc"), sym("i8"), vec![sym("+"), sym("rem"), 48]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("<"), sym("sign"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("<="), sym("wp"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), -1]]
                ],
                vec![sym("set!"), sym("wp"), vec![sym("-"), sym("wp"), 1]],
                vec![sym("store"), sym("i8"), sym("digits"), sym("wp"), vec![sym("trunc"), sym("i8"), 45]]
            ]
        ],
        vec![sym("ret"), sym("wp")]
    ]], vec![
        sym("routine"),
        "rt_cstr_to_num",
        vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
            vec![sym("call-void"), "rt_w1n_s2n_ws_fuel", sym("buf"), sym("n")]
        ],
        vec![
            sym("let"),
            vec![vec![sym("fast"), sym("i64"), vec![sym("call"), "rt_w1n_parse_fixnum_fast", sym("buf"), sym("n")]]],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), sym("fast"), 7], 0],
                vec![sym("ret"), vec![sym("i64->val"), sym("fast")]]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("n"), 67108864],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("i"), sym("i64"), vec![sym("shr"), sym("fast"), 2]],
                    vec![sym("neg"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("fast"), 1], 1]],
                    vec![
                        sym("saw_sign"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("neg"), 0],
                            1,
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">"), sym("i"), 0],
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], vec![sym("-"), sym("i"), 1]]
                                        ],
                                        43
                                    ]
                                ],
                                1,
                                0
                            ]
                        ]
                    ],
                    vec![sym("start"), sym("i64"), vec![sym("-"), sym("i"), sym("saw_sign")]],
                    vec![sym("sublen"), sym("i64"), vec![sym("-"), sym("n"), sym("start")]],
                    vec![sym("tmp"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("sublen")]]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("tmp")], 2], 16]],
                    vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("start")]],
                    sym("sublen")
                ],
                vec![sym("tailcall"), "rt_b_string_to_number", sym("tmp")]
            ]
        ]
    ]]
}

/// Wave 1 numeric routines rt_b_string_to_number (part 13 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_13() -> Val {
    vec![vec![sym("routine"), "rt_b_string_to_number", vec![vec![sym("s"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
    ], vec![sym("let*"), vec![
        vec![sym("os0"), sym("i64"), vec![sym("-"), sym("ws"), 2]],
        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os0")], 8]]
    ], vec![sym("if"), vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("progn"), vec![sym("if"), vec![sym("<="), sym("slen"), 0], vec![sym("ret"), vec![sym("i64->val"), 0]]], vec![
        sym("let*"),
        vec![
            vec![sym("sp0"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("os0"), 16]]],
            vec![
                sym("c0"),
                sym("i64"),
                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), 0]]
            ],
            vec![sym("neg"), sym("i64"), 0],
            vec![sym("i0"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("c0"), 45],
            vec![
                sym("progn"),
                vec![sym("if"), vec![sym("=="), sym("slen"), 1], vec![sym("ret"), vec![sym("i64->val"), 0]]],
                vec![sym("set!"), sym("neg"), 1],
                vec![sym("set!"), sym("i0"), 1]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("!="), sym("neg"), 0], vec![sym("u<="), vec![sym("-"), sym("c0"), 48], 9]],
            vec![
                sym("let"),
                vec![vec![sym("rem0"), sym("i64"), vec![sym("-"), sym("slen"), sym("i0")]]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("rem0"), 67108864],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("n18"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("rem0"), 18], sym("rem0"), 18]],
                        vec![sym("lim"), sym("i64"), vec![sym("+"), sym("i0"), sym("n18")]],
                        vec![sym("p"), sym("i64"), sym("i0")],
                        vec![sym("acc"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("u<="), vec![sym("+"), sym("p"), 8], sym("lim")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("v0"),
                                    sym("i64"),
                                    vec![sym("xor"), vec![sym("load"), sym("i64"), sym("sp0"), sym("p")], 3472328296227680304]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("and"),
                                        vec![sym("or"), sym("v0"), vec![sym("+"), sym("v0"), 434041037028460038]],
                                        -1085102592571150096
                                    ],
                                    0
                                ],
                                vec![sym("break")]
                            ],
                            vec![
                                sym("set!"),
                                sym("v0"),
                                vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v0"), 2561], 8], 71777214294589695]
                            ],
                            vec![
                                sym("set!"),
                                sym("v0"),
                                vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v0"), 6553601], 16], 281470681808895]
                            ],
                            vec![
                                sym("set!"),
                                sym("acc"),
                                vec![
                                    sym("+"),
                                    vec![sym("*"), sym("acc"), 100000000],
                                    vec![sym("shr"), vec![sym("*"), sym("v0"), 42949672960001], 32]
                                ]
                            ],
                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 8]]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("p"), sym("lim")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("d"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), sym("p")]],
                                        48
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("u>"), sym("d"), 9], vec![sym("break")]],
                            vec![sym("set!"), sym("acc"), vec![sym("+"), vec![sym("*"), sym("acc"), 10], sym("d")]],
                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u<="), sym("rem0"), 18],
                            vec![sym("u<"), sym("p"), sym("lim")],
                            vec![
                                sym("u>"),
                                vec![
                                    sym("-"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), sym("p")]],
                                    48
                                ],
                                9
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("i64->val"),
                                vec![
                                    sym("shl"),
                                    vec![sym("select"), vec![sym("!="), sym("neg"), 0], vec![sym("-"), 0, sym("acc")], sym("acc")],
                                    3
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("e"), sym("i64"), sym("p")]],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("e"), 8], sym("slen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("v0"),
                                        sym("i64"),
                                        vec![sym("xor"), vec![sym("load"), sym("i64"), sym("sp0"), sym("e")], 3472328296227680304]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("and"),
                                            vec![sym("or"), sym("v0"), vec![sym("+"), sym("v0"), 434041037028460038]],
                                            -1085102592571150096
                                        ],
                                        0
                                    ],
                                    vec![sym("break")]
                                ],
                                vec![sym("set!"), sym("e"), vec![sym("+"), sym("e"), 8]]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("e"), sym("slen")],
                                vec![
                                    sym("u<="),
                                    vec![
                                        sym("-"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), sym("e")]],
                                        48
                                    ],
                                    9
                                ]
                            ],
                            vec![sym("set!"), sym("e"), vec![sym("+"), sym("e"), 1]]
                        ],
                        vec![sym("tailcall"), "rt_w1n_s2n_big", sym("s"), sym("i0"), sym("e"), sym("neg")]
                    ]
                ]
            ]
        ]
    ]], vec![sym("call-void"), "rt_w1n_s2n_ws_fuel", vec![sym("+"), sym("os0"), 16], sym("slen")]], vec![sym("let"), vec![
        vec![
            sym("fast"),
            sym("i64"),
            vec![sym("call"), "rt_w1n_parse_fixnum_fast", vec![sym("+"), sym("os0"), 16], sym("slen")]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), vec![sym("and"), sym("fast"), 7], 0],
        vec![sym("ret"), vec![sym("i64->val"), sym("fast")]]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("i"), sym("i64"), vec![sym("shr"), sym("fast"), 2]],
            vec![sym("neg"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("fast"), 1], 1]],
            vec![sym("rem"), sym("i64"), vec![sym("-"), sym("slen"), sym("i")]]
        ],
        vec![
            sym("if"),
            vec![sym(">"), sym("rem"), 67108864],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
        ],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym(">"), sym("rem"), 18],
                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("os0"), 16]]],
                    vec![sym("e"), sym("i64"), sym("i")]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), vec![sym("+"), sym("e"), 8], sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("v0"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), sym("sp"), sym("e")], 3472328296227680304]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![sym("or"), sym("v0"), vec![sym("+"), sym("v0"), 434041037028460038]],
                                    -1085102592571150096
                                ],
                                0
                            ],
                            vec![sym("break")]
                        ],
                        vec![sym("set!"), sym("e"), vec![sym("+"), sym("e"), 8]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("<"), sym("e"), sym("slen")],
                        vec![
                            sym("u<="),
                            vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("e")]], 48],
                            9
                        ]
                    ],
                    vec![sym("set!"), sym("e"), vec![sym("+"), sym("e"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), vec![sym("-"), sym("e"), sym("i")], 18],
                    vec![sym("tailcall"), "rt_w1n_s2n_big", sym("s"), sym("i"), sym("e"), sym("neg")]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("acc"), sym("val"), vec![sym("i64->val"), 0]]],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("slen")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1n_sb_charge", 2]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("sp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]]
                        ],
                        vec![sym("start"), sym("i64"), sym("i")],
                        vec![
                            sym("end"),
                            sym("i64"),
                            vec![
                                sym("select"),
                                vec![sym("<"), vec![sym("-"), sym("slen"), sym("i")], 18],
                                sym("slen"),
                                vec![sym("+"), sym("i"), 18]
                            ]
                        ],
                        vec![sym("chunk"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("end")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("v0"),
                                    sym("i64"),
                                    vec![sym("xor"), vec![sym("load"), sym("i64"), sym("sp"), sym("i")], 3472328296227680304]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("and"),
                                        vec![sym("or"), sym("v0"), vec![sym("+"), sym("v0"), 434041037028460038]],
                                        -1085102592571150096
                                    ],
                                    0
                                ],
                                vec![sym("break")]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("v1"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v0"), 2561], 8], 71777214294589695]
                                    ],
                                    vec![
                                        sym("v2"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v1"), 6553601], 16], 281470681808895]
                                    ],
                                    vec![sym("d8"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("v2"), 42949672960001], 32]]
                                ],
                                vec![sym("set!"), sym("chunk"), vec![sym("+"), vec![sym("*"), sym("chunk"), 100000000], sym("d8")]],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("end")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("d"),
                                    sym("i64"),
                                    vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                                ]
                            ],
                            vec![sym("if"), vec![sym("u>"), sym("d"), 9], vec![sym("break")]],
                            vec![sym("set!"), sym("chunk"), vec![sym("+"), vec![sym("*"), sym("chunk"), 10], sym("d")]],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("i"), sym("start")], vec![sym("break")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("val->i64"), sym("acc")], 0],
                        vec![sym("set!"), sym("acc"), vec![sym("i64->val"), vec![sym("shl"), sym("chunk"), 3]]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("k"), sym("i64"), vec![sym("-"), sym("i"), sym("start")]],
                                vec![
                                    sym("pow10"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ryu_pow10_u64"]]]
                                ],
                                vec![sym("power"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("pow10"), sym("k"), 8, 0]],
                                vec![
                                    sym("scaled"),
                                    sym("val"),
                                    vec![sym("call"), "rt_mul2", sym("acc"), vec![sym("i64->val"), vec![sym("shl"), sym("power"), 3]]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("chunk"), 0],
                                vec![
                                    sym("set!"),
                                    sym("acc"),
                                    vec![
                                        sym("call"),
                                        "rt_add2",
                                        sym("scaled"),
                                        vec![sym("i64->val"), vec![sym("shl"), sym("chunk"), 3]]
                                    ]
                                ],
                                vec![sym("set!"), sym("acc"), sym("scaled")]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("i"), sym("end")], vec![sym("break")]]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("neg"), 0],
                    vec![sym("!="), vec![sym("val->i64"), sym("acc")], 0]
                ],
                vec![sym("tailcall"), "rt_neg", sym("acc")],
                vec![sym("ret"), sym("acc")]
            ]
        ]
    ]]]]]]
}

/// Wave 1 numeric routines rt_w1n_s2n_big through rt_b_int (part 14 of 14 of xa-air-rt-w1n-big-routines).
// local
fn xa_air_rt_w1n_big_part_14() -> Val {
    vec![vec![sym("routine"), "rt_w1n_s2n_big", vec![
        vec![sym("s"), sym("val")],
        vec![sym("i0_in"), sym("i64")],
        vec![sym("e"), sym("i64")],
        vec![sym("neg"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![sym("let"), vec![
        vec![
            sym("sp0"),
            sym("ptr"),
            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]]
        ],
        vec![sym("i0"), sym("i64"), sym("i0_in")]
    ], vec![
        sym("while"),
        vec![
            sym("and"),
            vec![sym("<"), sym("i0"), sym("e")],
            vec![
                sym("=="),
                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), sym("i0")]],
                48
            ]
        ],
        vec![sym("set!"), sym("i0"), vec![sym("+"), sym("i0"), 1]]
    ], vec![sym("if"), vec![sym(">="), sym("i0"), sym("e")], vec![sym("ret"), vec![sym("i64->val"), 0]]], vec![
        sym("let"),
        vec![vec![sym("d"), sym("i64"), vec![sym("-"), sym("e"), sym("i0")]]],
        vec![
            sym("if"),
            vec![sym("u<="), sym("d"), 20],
            vec![
                sym("let*"),
                vec![
                    vec![sym("n18"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("d"), 18], sym("d"), 18]],
                    vec![sym("lim"), sym("i64"), vec![sym("+"), sym("i0"), sym("n18")]],
                    vec![sym("p"), sym("i64"), sym("i0")],
                    vec![sym("u"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), vec![sym("+"), sym("p"), 8], sym("lim")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("v0"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), sym("sp0"), sym("p")], 3472328296227680304]
                            ],
                            vec![
                                sym("v1"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v0"), 2561], 8], 71777214294589695]
                            ],
                            vec![
                                sym("v2"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v1"), 6553601], 16], 281470681808895]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("u"),
                            vec![
                                sym("+"),
                                vec![sym("*"), sym("u"), 100000000],
                                vec![sym("shr"), vec![sym("*"), sym("v2"), 42949672960001], 32]
                            ]
                        ],
                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 8]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("p"), sym("lim")],
                    vec![
                        sym("set!"),
                        sym("u"),
                        vec![
                            sym("+"),
                            vec![sym("*"), sym("u"), 10],
                            vec![
                                sym("-"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), sym("p")]],
                                48
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("d"), 18],
                    vec![
                        sym("ret"),
                        vec![
                            sym("i64->val"),
                            vec![
                                sym("shl"),
                                vec![sym("select"), vec![sym("!="), sym("neg"), 0], vec![sym("-"), 0, sym("u")], sym("u")],
                                3
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("u"),
                    vec![
                        sym("+"),
                        vec![sym("*"), sym("u"), 10],
                        vec![
                            sym("-"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), sym("p")]],
                            48
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("sign"), sym("i64"), vec![sym("select"), vec![sym("!="), sym("neg"), 0], -1, 1]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("d"), 19],
                        vec![sym("tailcall"), "rt_w1n_signed_u64", sym("u"), sym("sign")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("d19"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), vec![sym("+"), sym("p"), 1]]],
                                    48
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u<"), sym("u"), 1844674407370955161],
                                vec![sym("and"), vec![sym("=="), sym("u"), 1844674407370955161], vec![sym("u<="), sym("d19"), 5]]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1n_signed_u64",
                                vec![sym("+"), vec![sym("*"), sym("u"), 10], sym("d19")],
                                sym("sign")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("np"), sym("i64"), vec![sym("+"), vec![sym("shr"), vec![sym("*"), sym("d"), 1701], 15], 3]],
                vec![
                    sym("out"),
                    sym("val"),
                    vec![
                        sym("call"),
                        "rt_alloc_big",
                        vec![sym("shl"), sym("np"), 1],
                        vec![sym("select"), vec![sym("!="), sym("neg"), 0], -1, 1]
                    ]
                ],
                vec![
                    sym("pow10"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ryu_pow10_u64"]]]
                ],
                vec![sym("cur_p"), sym("i64"), 0],
                vec![sym("i"), sym("i64"), sym("i0")],
                vec![
                    sym("k"),
                    sym("i64"),
                    vec![sym("-"), sym("d"), vec![sym("*"), 18, vec![sym("udiv"), vec![sym("-"), sym("d"), 1], 18]]]
                ]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("e")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("sp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]]
                        ],
                        vec![
                            sym("lp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 18]]
                        ],
                        vec![sym("cend"), sym("i64"), vec![sym("+"), sym("i"), sym("k")]],
                        vec![sym("chunk"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("cend")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("v0"),
                                    sym("i64"),
                                    vec![sym("xor"), vec![sym("load"), sym("i64"), sym("sp"), sym("i")], 3472328296227680304]
                                ],
                                vec![
                                    sym("v1"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v0"), 2561], 8], 71777214294589695]
                                ],
                                vec![
                                    sym("v2"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v1"), 6553601], 16], 281470681808895]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("chunk"),
                                vec![
                                    sym("+"),
                                    vec![sym("*"), sym("chunk"), 100000000],
                                    vec![sym("shr"), vec![sym("*"), sym("v2"), 42949672960001], 32]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("cend")],
                        vec![
                            sym("set!"),
                            sym("chunk"),
                            vec![
                                sym("+"),
                                vec![sym("*"), sym("chunk"), 10],
                                vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("m"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("pow10"), sym("k"), 8, 0]],
                            vec![sym("j"), sym("i64"), 0],
                            vec![sym("carry"), sym("i64"), sym("chunk")]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("j"), sym("cur_p")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("x"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("lp"), sym("j"), 8, 0]],
                                    vec![sym("pl"), sym("i64"), vec![sym("*"), sym("x"), sym("m")]],
                                    vec![sym("ph"), sym("i64"), vec![sym("umulh"), sym("x"), sym("m")]],
                                    vec![true, sym("i64"), vec![sym("+"), sym("pl"), sym("carry")]]
                                ],
                                vec![sym("storex"), sym("i64"), sym("lp"), sym("j"), 8, 0, true],
                                vec![
                                    sym("set!"),
                                    sym("carry"),
                                    vec![sym("+"), sym("ph"), vec![sym("select"), vec![sym("u<"), true, sym("pl")], 1, 0]]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("carry"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("storex"), sym("i64"), sym("lp"), sym("cur_p"), 8, 0, sym("carry")],
                                vec![sym("set!"), sym("cur_p"), vec![sym("+"), sym("cur_p"), 1]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("k"), 18]
                ]
            ],
            vec![sym("tailcall"), "rt_big_norm", sym("out")]
        ]
    ]]], vec![
        sym("routine"),
        "rt_b_int",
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
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("tg"), 6]],
                vec![sym("ret"), sym("x")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 2],
                vec![sym("tailcall"), "rt_b_string_to_number", sym("x")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 5],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("hdr"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 216],
                        vec![sym("tailcall"), "rt_b_f64_to_int", sym("x")]
                    ]
                ]
            ],
            vec![sym("call-void"), "rt_err_expects", vec![sym("data"), "rt_d_ef_int"], sym("w")],
            vec![sym("ret"), vec![None]]
        ]
    ]]
}

/// Exported shard aggregator for the BigInt half of xa-air-rt-w1n-routines: error/allocation helpers, generic arithmetic,
/// comparisons, unchecked fixnum primitives and number/string conversions, in their canonical runtime order.
pub fn xa_air_rt_w1n_big_routines() -> Val {
    let __th_1 = xa_air_rt_w1n_big_part_14();
    let __th_2 = xa_append_fast(xa_air_rt_w1n_big_part_13(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_w1n_big_part_12(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_w1n_big_part_11(), __th_3);
    let __th_5 = xa_append_fast(xa_air_rt_w1n_big_part_10(), __th_4);
    let __th_6 = xa_append_fast(xa_air_rt_w1n_big_part_9(), __th_5);
    let __th_7 = xa_append_fast(xa_air_rt_w1n_big_part_8(), __th_6);
    let __th_8 = xa_append_fast(xa_air_rt_w1n_big_part_7(), __th_7);
    let __th_9 = xa_append_fast(xa_air_rt_w1n_big_part_6(), __th_8);
    let __th_10 = xa_append_fast(xa_air_rt_w1n_big_part_5(), __th_9);
    let __th_11 = xa_append_fast(xa_air_rt_w1n_big_part_4(), __th_10);
    let __th_12 = xa_append_fast(xa_air_rt_w1n_big_part_3(), __th_11);
    let __th_13 = xa_append_fast(xa_air_rt_w1n_big_part_2(), __th_12);
    xa_append_fast(xa_air_rt_w1n_big_part_1(), __th_13)
}

