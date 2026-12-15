// [Alien pure view (rust) | 16 fns, 0 structs | 0 effectful]

/// Core string and symbol routines rt_str_alloc_slow through rt_b_char_code_at (part 1 of 9 of xa-air-rt-core-str-routines).
// local
fn xa_air_rt_core_str_part_1() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_str_alloc_slow",
            vec![vec![sym("nbytes"), sym("i64")], vec![sym("totb"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("nbytes")],
                vec![sym("store"), sym("i64"), sym("pp"), vec![sym("-"), sym("totb"), 8], 0],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 2]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_str_alloc",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), vec![sym("-"), sym("nbytes"), 1], 67108863],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("nbytes"), 0],
                    vec![sym("ret"), vec![sym("data"), "rt_d_empty"]],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("nbytes"), 0],
                        vec![sym("tailcall"), "rt_prim_oob_val"],
                        vec![sym("tailcall"), "rt_err_str_big_val"]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("nbytes"), 24], -8]],
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                    vec![sym("tailcall"), "rt_str_alloc_slow", sym("nbytes"), sym("totb")]
                ],
                vec![sym("hp-set"), sym("nxt")],
                vec![
                    sym("let"),
                    vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("nbytes")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nxt")], -8, 0],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_str_alloc_any",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u<="), sym("nbytes"), 67108864],
                vec![sym("tailcall"), "rt_str_alloc", sym("nbytes")]
            ],
            vec![sym("if"), vec![sym("u>"), sym("nbytes"), 536870888], vec![sym("tailcall"), "rt_prim_oob_val"]],
            vec![
                sym("tailcall"),
                "rt_str_alloc_slow",
                sym("nbytes"),
                vec![sym("and"), vec![sym("+"), sym("nbytes"), 24], -8]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_string_length",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 2],
                    vec![sym("tailcall"), "rt_err_not_str_val"]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("fix-word"),
                        vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 6], 3]
                    ]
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
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                        ],
                        vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("i"), 0],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("slen")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("i"), 0], vec![sym(">="), sym("i"), sym("slen")]],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b"),
                                sym("i8"),
                                vec![
                                    sym("load"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]],
                                    vec![sym("+"), 16, sym("i")]
                                ]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("zext"), sym("i64"), sym("b")], 3]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Core string and symbol routines rt_str_append2 through rt_str_fill2 (part 2 of 9 of xa-air-rt-core-str-routines).
// local
fn xa_air_rt_core_str_part_2() -> Val {
    vec![vec![sym("routine"), "rt_str_append2", vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![
                sym("!="),
                vec![
                    sym("and"),
                    vec![
                        sym("or"),
                        vec![sym("xor"), vec![sym("val->i64"), sym("a")], 2],
                        vec![sym("xor"), vec![sym("val->i64"), sym("b")], 2]
                    ],
                    7
                ],
                0
            ],
            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
        ],
        vec![sym("tailcall"), "rt_str_append2_slow", sym("a"), sym("b")]
    ], vec![sym("let"), vec![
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
    ], vec![sym("if"), vec![sym("=="), sym("la"), 0], vec![sym("ret"), sym("b")]], vec![sym("if"), vec![sym("=="), sym("lb"), 0], vec![sym("ret"), sym("a")]], vec![sym("let*"), vec![
        vec![sym("n"), sym("i64"), vec![sym("+"), sym("la"), sym("lb")]],
        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
        vec![
            sym("nxt"),
            sym("i64"),
            vec![sym("+"), sym("cur"), vec![sym("and"), vec![sym("+"), sym("n"), 24], -8]]
        ]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("u>"), sym("n"), 67108864],
            vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]
        ],
        vec![sym("tailcall"), "rt_str_append2_slow", sym("a"), sym("b")]
    ], vec![sym("hp-set"), sym("nxt")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nxt")], -8, 0], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), sym("cur")],
        0,
        vec![sym("or"), vec![sym("shl"), vec![sym("-"), sym("nxt"), sym("cur")], 8], 16]
    ], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("n")], vec![
        sym("if"),
        vec![sym("u<="), sym("la"), 16],
        vec![
            sym("progn"),
            vec![
                sym("if"),
                vec![sym("u<"), sym("la"), 8],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("la"), 4],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("la"), 2],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("cur")],
                            16,
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("a")]], 14]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("cur")],
                                16,
                                vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("a")]], 14]
                            ],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("la")]],
                                14,
                                vec![
                                    sym("load"),
                                    sym("i16"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("a")], sym("la")]],
                                    12
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("cur")],
                            16,
                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("a")]], 14]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("la")]],
                            12,
                            vec![
                                sym("load"),
                                sym("i32"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("a")], sym("la")]],
                                10
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("cur")],
                        16,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("a")]], 14]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("la")]],
                        8,
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("a")], sym("la")]],
                            6
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("db"), sym("i64"), vec![sym("+"), sym("cur"), sym("la")]]],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("lb"), 16],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("lb"), 8],
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("lb"), 4],
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), sym("lb"), 2],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("db")],
                                        16,
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 14]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i16"),
                                            vec![sym("i64->ptr"), sym("db")],
                                            16,
                                            vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 14]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i16"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("db"), sym("lb")]],
                                            14,
                                            vec![
                                                sym("load"),
                                                sym("i16"),
                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("b")], sym("lb")]],
                                                12
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), sym("db")],
                                        16,
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 14]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("db"), sym("lb")]],
                                        12,
                                        vec![
                                            sym("load"),
                                            sym("i32"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("b")], sym("lb")]],
                                            10
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("db")],
                                    16,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 14]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("db"), sym("lb")]],
                                    8,
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("b")], sym("lb")]],
                                        6
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_str_fill_at",
                    sym("cur"),
                    sym("db"),
                    vec![sym("val->i64"), sym("b")],
                    sym("lb")
                ]
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("u<="), sym("lb"), 16],
        vec![
            sym("let"),
            vec![vec![sym("db"), sym("i64"), vec![sym("+"), sym("cur"), sym("la")]]],
            vec![
                sym("if"),
                vec![sym("u<"), sym("lb"), 8],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("lb"), 4],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("lb"), 2],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("db")],
                            16,
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 14]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("db")],
                                16,
                                vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 14]
                            ],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("db"), sym("lb")]],
                                14,
                                vec![
                                    sym("load"),
                                    sym("i16"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("b")], sym("lb")]],
                                    12
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("db")],
                            16,
                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 14]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("db"), sym("lb")]],
                            12,
                            vec![
                                sym("load"),
                                sym("i32"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("b")], sym("lb")]],
                                10
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("db")],
                        16,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 14]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("db"), sym("lb")]],
                        8,
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("b")], sym("lb")]],
                            6
                        ]
                    ]
                ]
            ],
            vec![
                sym("tailcall"),
                "rt_str_fill_at",
                sym("cur"),
                sym("cur"),
                vec![sym("val->i64"), sym("a")],
                sym("la")
            ]
        ]
    ], vec![
        sym("tailcall"),
        "rt_str_fill2",
        sym("cur"),
        vec![sym("val->i64"), sym("a")],
        sym("la"),
        vec![sym("val->i64"), sym("b")],
        sym("lb")
    ]]]], vec![
        sym("routine"),
        "rt_str_fill2",
        vec![
            vec![sym("dst"), sym("i64")],
            vec![sym("wa"), sym("i64")],
            vec![sym("la"), sym("i64")],
            vec![sym("wb"), sym("i64")],
            vec![sym("lb"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("u>="), sym("la"), 64],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), 16]],
                vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), 14]],
                sym("la")
            ],
            vec![
                sym("let"),
                vec![vec![sym("off"), sym("i64"), 8], vec![sym("lim"), sym("i64"), vec![sym("-"), sym("la"), 8]]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("dst")],
                    16,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 14]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), sym("la")]],
                    8,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("la")]], 6]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("off"), sym("lim")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), sym("off")]],
                        16,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), sym("off")]], 14]
                    ],
                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                ]
            ]
        ],
        vec![
            sym("tailcall"),
            "rt_str_fill_at",
            sym("dst"),
            vec![sym("+"), sym("dst"), sym("la")],
            sym("wb"),
            sym("lb")
        ]
    ]]
}

/// Core string and symbol routines rt_str_append2_slow through rt_str_append_fill (part 3 of 9 of xa-air-rt-core-str-routines).
// local
fn xa_air_rt_core_str_part_3() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_str_append2_slow",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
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
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("la"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8]
                        ],
                        vec![
                            sym("lb"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("la"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_sb_charge", 1], vec![sym("ret"), sym("b")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("lb"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_sb_charge", 1], vec![sym("ret"), sym("a")]]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_sb_charge",
                        vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), sym("la"), sym("lb")], 6]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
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
                            sym("if"),
                            vec![sym("<"), sym("la"), 64],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("da"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]]],
                                    vec![sym("sa"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("oa"), 16]]],
                                    vec![sym("k"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("la")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("da"),
                                        sym("k"),
                                        vec![sym("load"), sym("i64"), sym("sa"), sym("k")]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("la")],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        sym("da"),
                                        sym("k"),
                                        vec![sym("load"), sym("i8"), sym("sa"), sym("k")]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                vec![sym("i64->ptr"), vec![sym("+"), sym("oa"), 16]],
                                sym("la")
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("lb"), 64],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("db"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("oo"), 16], sym("la")]]
                                    ],
                                    vec![sym("sb"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ob"), 16]]],
                                    vec![sym("k"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("lb")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("db"),
                                        sym("k"),
                                        vec![sym("load"), sym("i64"), sym("sb"), sym("k")]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("lb")],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        sym("db"),
                                        sym("k"),
                                        vec![sym("load"), sym("i8"), sym("sb"), sym("k")]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("oo"), 16], sym("la")]],
                                vec![sym("i64->ptr"), vec![sym("+"), sym("ob"), 16]],
                                sym("lb")
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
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
            vec![
                sym("let"),
                vec![vec![sym("tot"), sym("i64"), 0], vec![sym("i"), sym("i64"), 0]],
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
                                sym("tailcall"),
                                "rt_variadic_string_append",
                                vec![None],
                                sym("argc"),
                                vec![sym("ptr->i64"), sym("argv")]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("tot"),
                            vec![sym("+"), sym("tot"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tot"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![
                            sym("nxt"),
                            sym("i64"),
                            vec![sym("+"), sym("cur"), vec![sym("and"), vec![sym("+"), sym("tot"), 24], -8]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("tot"), 67108864],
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
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nxt")], -8, 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("cur")],
                        0,
                        vec![sym("or"), vec![sym("shl"), vec![sym("-"), sym("nxt"), sym("cur")], 8], 16]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("tot")],
                    vec![
                        sym("tailcall"),
                        "rt_str_append_fill",
                        sym("cur"),
                        sym("argc"),
                        vec![sym("ptr->i64"), sym("argv")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_str_append_fill",
            vec![vec![sym("dst"), sym("i64")], vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("dw"), sym("i64"), sym("dst")], vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ws"),
                                sym("i64"),
                                vec![
                                    sym("val->i64"),
                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("argv")], sym("i"), 8, 0]
                                ]
                            ],
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("n"), 0],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("n"), 16],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), sym("n"), 8],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<"), sym("n"), 4],
                                            vec![
                                                sym("if"),
                                                vec![sym("u<"), sym("n"), 2],
                                                vec![
                                                    sym("store"),
                                                    sym("i8"),
                                                    vec![sym("i64->ptr"), sym("dw")],
                                                    16,
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ws")], 14]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("store"),
                                                        sym("i16"),
                                                        vec![sym("i64->ptr"), sym("dw")],
                                                        16,
                                                        vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("ws")], 14]
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i16"),
                                                        vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("n")]],
                                                        14,
                                                        vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("n")]], 12]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("store"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), sym("dw")],
                                                    16,
                                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("ws")], 14]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("n")]],
                                                    12,
                                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("n")]], 10]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("dw")],
                                                16,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 14]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("n")]],
                                                8,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("n")]], 6]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("dw"), vec![sym("+"), sym("dw"), sym("n")]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("off"), sym("i64"), 8], vec![sym("lim"), sym("i64"), vec![sym("-"), sym("n"), 8]]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("dw")],
                                        16,
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 14]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("n")]],
                                        8,
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("n")]], 6]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("u<"), sym("off"), sym("lim")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("off")]],
                                            16,
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("off")]], 14]
                                        ],
                                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                                    ],
                                    vec![sym("set!"), sym("dw"), vec![sym("+"), sym("dw"), vec![sym("+"), sym("lim"), 8]]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 2]]]
            ]
        ]
    ]
}

/// Core string and symbol routines rt_variadic_string_append through rt_str_join_fill0 (part 4 of 9 of xa-air-rt-core-str-routines).
// local
fn xa_air_rt_core_str_part_4() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_variadic_string_append",
            vec![vec![sym("args"), sym("val")], vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_sb_charge", vec![sym("+"), 1, sym("argc")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("av"), sym("i64"), sym("argv")],
                    vec![sym("tot"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("s"), sym("val"), vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("i")]],
                            vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("argc"), 1030],
                                    vec![sym("call-void"), "rt_err_expects", vec![sym("data"), "rt_d_efs_sapp"], sym("ws")],
                                    vec![sym("call-void"), "rt_err_not_str"]
                                ],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("tot"),
                            vec![
                                sym("+"),
                                sym("tot"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tot"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("call-void"),
                    "rt_sb_charge",
                    vec![sym("shr"), vec![sym("if"), vec![sym("u>"), sym("tot"), 67108864], 67108864, sym("tot")], 6]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("tot")]],
                        vec![sym("dst_off"), sym("i64"), 0],
                        vec![sym("j"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), sym("argc")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("s"), sym("val"), vec![sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("j")]],
                                vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                                vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]],
                                vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("slen"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("slen"), 64],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("da"),
                                                sym("ptr"),
                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("oo"), 16], sym("dst_off")]]
                                            ],
                                            vec![sym("sa"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]]],
                                            vec![sym("k"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("slen")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("da"),
                                                sym("k"),
                                                vec![sym("load"), sym("i64"), sym("sa"), sym("k")]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), sym("slen")],
                                            vec![
                                                sym("store"),
                                                sym("i8"),
                                                sym("da"),
                                                sym("k"),
                                                vec![sym("load"), sym("i8"), sym("sa"), sym("k")]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ]
                                    ],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("oo"), 16], sym("dst_off")]],
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]],
                                        sym("slen")
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("dst_off"), vec![sym("+"), sym("dst_off"), sym("slen")]],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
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
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("sep")], 7], 2],
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                ],
                vec![sym("tailcall"), "rt_string_join_slow", sym("lst"), sym("sep")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("c"), sym("i64"), vec![sym("val->i64"), sym("lst")]],
                    vec![sym("cnt"), sym("i64"), 0],
                    vec![sym("sum"), sym("i64"), 0]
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
                            vec![sym("tailcall"), "rt_string_join_slow", sym("lst"), sym("sep")]
                        ],
                        vec![
                            sym("set!"),
                            sym("sum"),
                            vec![sym("+"), sym("sum"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 6]]
                        ],
                        vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]],
                        vec![
                            sym("set!"),
                            sym("c"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 15]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("c"), 7],
                    vec![sym("tailcall"), "rt_string_join_slow", sym("lst"), sym("sep")]
                ],
                vec![sym("if"), vec![sym("=="), sym("cnt"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cnt"), 1],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("lst")]], 7]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tot"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                sym("sum"),
                                vec![
                                    sym("*"),
                                    vec![sym("-"), sym("cnt"), 1],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("sep")]], 6]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("tot"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![
                                sym("nxt"),
                                sym("i64"),
                                vec![sym("+"), sym("cur"), vec![sym("and"), vec![sym("+"), sym("tot"), 24], -8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("tot"), 67108864],
                                vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]
                            ],
                            vec![sym("tailcall"), "rt_string_join_slow", sym("lst"), sym("sep")]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nxt")], -8, 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("cur")],
                            0,
                            vec![sym("or"), vec![sym("shl"), vec![sym("-"), sym("nxt"), sym("cur")], 8], 16]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("tot")],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("sep")]], 6],
                                0
                            ],
                            vec![sym("tailcall"), "rt_str_join_fill0", sym("cur"), vec![sym("val->i64"), sym("lst")]]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_str_join_fill",
                            sym("cur"),
                            vec![sym("val->i64"), sym("lst")],
                            vec![sym("val->i64"), sym("sep")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_str_join_fill0",
            vec![vec![sym("dst"), sym("i64")], vec![sym("c"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]],
                    vec![sym("cv"), sym("val"), vec![sym("i64->val"), sym("c")]]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("val->i64"), sym("cv")], 7],
                    vec![
                        sym("let"),
                        vec![vec![sym("wv"), sym("val"), vec![sym("load"), sym("val"), sym("cv"), 7]]],
                        vec![
                            sym("if"),
                            vec![sym("u<="), vec![sym("load"), sym("i64"), sym("wv"), 6], 16],
                            vec![
                                sym("let"),
                                vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("wv"), 6]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("n"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("u<"), sym("n"), 8],
                                            vec![
                                                sym("if"),
                                                vec![sym("u<"), sym("n"), 4],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("u<"), sym("n"), 2],
                                                    vec![sym("store"), sym("i8"), sym("dp"), 16, vec![sym("load"), sym("i8"), sym("wv"), 14]],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("store"), sym("i16"), sym("dp"), 16, vec![sym("load"), sym("i16"), sym("wv"), 14]],
                                                        vec![
                                                            sym("store"),
                                                            sym("i16"),
                                                            vec![sym("ptr+"), sym("dp"), sym("n")],
                                                            14,
                                                            vec![
                                                                sym("load"),
                                                                sym("i16"),
                                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("wv")], sym("n")]],
                                                                12
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i32"), sym("dp"), 16, vec![sym("load"), sym("i32"), sym("wv"), 14]],
                                                    vec![
                                                        sym("store"),
                                                        sym("i32"),
                                                        vec![sym("ptr+"), sym("dp"), sym("n")],
                                                        12,
                                                        vec![
                                                            sym("load"),
                                                            sym("i32"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("wv")], sym("n")]],
                                                            10
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("wv"), 14]],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("ptr+"), sym("dp"), sym("n")],
                                                    8,
                                                    vec![
                                                        sym("load"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("wv")], sym("n")]],
                                                        6
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), sym("n")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("wv"), 6]],
                                    vec![sym("off"), sym("i64"), 8],
                                    vec![sym("lim"), sym("i64"), vec![sym("-"), sym("n"), 8]]
                                ],
                                vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("wv"), 14]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("ptr+"), sym("dp"), sym("n")],
                                    8,
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("wv")], sym("n")]],
                                        6
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("u<"), sym("off"), sym("lim")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("ptr+"), sym("dp"), sym("off")],
                                        16,
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("wv")], sym("off")]],
                                            14
                                        ]
                                    ],
                                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                                ],
                                vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), vec![sym("+"), sym("lim"), 8]]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("cv"), vec![sym("load"), sym("val"), sym("cv"), 15]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 2]]]
            ]
        ]
    ]
}

/// Core string and symbol routines rt_str_join_fill through rt_string_join_slow (part 5 of 9 of xa-air-rt-core-str-routines).
// local
fn xa_air_rt_core_str_part_5() -> Val {
    vec![vec![sym("routine"), "rt_str_join_fill", vec![vec![sym("dst"), sym("i64")], vec![sym("c"), sym("i64")], vec![sym("wsep"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("dw"), sym("i64"), sym("dst")]], vec![
        sym("while"),
        vec![sym("=="), 1, 1],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("we"),
                    sym("i64"),
                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 7]]
                ],
                vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 6]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("n"), 0],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("n"), 16],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("n"), 8],
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("n"), 4],
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), sym("n"), 2],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("dw")],
                                        16,
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("we")], 14]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i16"),
                                            vec![sym("i64->ptr"), sym("dw")],
                                            16,
                                            vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("we")], 14]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i16"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("n")]],
                                            14,
                                            vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("we"), sym("n")]], 12]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), sym("dw")],
                                        16,
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("we")], 14]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("n")]],
                                        12,
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("we"), sym("n")]], 10]
                                    ]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("dw")],
                                    16,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 14]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("n")]],
                                    8,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("we"), sym("n")]], 6]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("dw"), vec![sym("+"), sym("dw"), sym("n")]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), 8], vec![sym("lim"), sym("i64"), vec![sym("-"), sym("n"), 8]]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("dw")],
                            16,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], 14]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("n")]],
                            8,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("we"), sym("n")]], 6]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("off"), sym("lim")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("off")]],
                                16,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("we"), sym("off")]], 14]
                            ],
                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                        ],
                        vec![sym("set!"), sym("dw"), vec![sym("+"), sym("dw"), vec![sym("+"), sym("lim"), 8]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("set!"),
            sym("c"),
            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("c")], 15]]
        ],
        vec![sym("if"), vec![sym("=="), sym("c"), 7], vec![sym("break")]],
        vec![
            sym("let"),
            vec![vec![sym("sl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wsep")], 6]]],
            vec![
                sym("if"),
                vec![sym("u<="), sym("sl"), 16],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("sl"), 8],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("sl"), 4],
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("sl"), 2],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), sym("dw")],
                                    16,
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("wsep")], 14]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i16"),
                                        vec![sym("i64->ptr"), sym("dw")],
                                        16,
                                        vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("wsep")], 14]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i16"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("sl")]],
                                        14,
                                        vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("wsep"), sym("sl")]], 12]
                                    ]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), sym("dw")],
                                    16,
                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("wsep")], 14]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("sl")]],
                                    12,
                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("wsep"), sym("sl")]], 10]
                                ]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("dw")],
                                16,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wsep")], 14]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("sl")]],
                                8,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wsep"), sym("sl")]], 6]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("dw"), vec![sym("+"), sym("dw"), sym("sl")]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("off"), sym("i64"), 8], vec![sym("lim"), sym("i64"), vec![sym("-"), sym("sl"), 8]]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("dw")],
                        16,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wsep")], 14]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("sl")]],
                        8,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wsep"), sym("sl")]], 6]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("off"), sym("lim")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("dw"), sym("off")]],
                            16,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("wsep"), sym("off")]], 14]
                        ],
                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                    ],
                    vec![sym("set!"), sym("dw"), vec![sym("+"), sym("dw"), vec![sym("+"), sym("lim"), 8]]]
                ]
            ]
        ]
    ], vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 2]]]]], vec![
        sym("routine"),
        "rt_string_join_slow",
        vec![vec![sym("lst"), sym("val")], vec![sym("sep"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("wsep"), sym("i64"), vec![sym("val->i64"), sym("sep")]]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("wsep"), 7], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
            ],
            vec![sym("call-void"), "rt_sb_charge", 1],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("val"), sym("lst")],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                    vec![sym("cnt"), sym("i64"), 0],
                    vec![sym("sum"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![sym("if"), vec![sym("=="), sym("sb"), 2], vec![sym("call-void"), "rt_sb_charge", 1]],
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
                            vec![
                                vec![
                                    sym("elen"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("we"), 2]], 8]
                                ]
                            ],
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
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("sep")], 2]],
                                8
                            ]
                        ],
                        vec![
                            sym("tot"),
                            sym("i64"),
                            vec![sym("+"), sym("sum"), vec![sym("*"), vec![sym("-"), sym("cnt"), 1], sym("seplen")]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("tot"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 2],
                        vec![
                            sym("call-void"),
                            "rt_sb_charge",
                            vec![sym("shr"), vec![sym("if"), vec![sym("u>"), sym("tot"), 67108864], 67108864, sym("tot")], 6]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("tot")]],
                            vec![sym("dst_off"), sym("i64"), 0],
                            vec![sym("c2"), sym("val"), sym("lst")],
                            vec![sym("fst"), sym("i64"), 1]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("c2")], 7], 1],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("fst"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("sep")], 2]],
                                        vec![sym("sl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]],
                                        vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("sl"), 0],
                                        vec![
                                            sym("memcpy"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("oo"), 16], sym("dst_off")]],
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]],
                                            sym("sl")
                                        ]
                                    ],
                                    vec![sym("set!"), sym("dst_off"), vec![sym("+"), sym("dst_off"), sym("sl")]]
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
                                    vec![sym("oe"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("el")], 2]],
                                    vec![sym("el_len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oe")], 8]],
                                    vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("el_len"), 0],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("oo"), 16], sym("dst_off")]],
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("oe"), 16]],
                                        sym("el_len")
                                    ]
                                ],
                                vec![sym("set!"), sym("dst_off"), vec![sym("+"), sym("dst_off"), sym("el_len")]],
                                vec![sym("set!"), sym("c2"), sym("tl")]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]]
}

/// Core string and symbol routines rt_b_substring through rt_str_fill_at (part 6 of 9 of xa-air-rt-core-str-routines).
// local
fn xa_air_rt_core_str_part_6() -> Val {
    vec![vec![
        sym("routine"),
        "rt_b_substring",
        vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")], vec![sym("end"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![
                            sym("or"),
                            vec![sym("xor"), vec![sym("val->i64"), sym("s")], 2],
                            vec![sym("or"), vec![sym("val->i64"), sym("start")], vec![sym("val->i64"), sym("end")]]
                        ],
                        7
                    ],
                    0
                ],
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
            ],
            vec![sym("tailcall"), "rt_substring_slow", sym("s"), sym("start"), sym("end")]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("slen"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("s")]], 6]
                ],
                vec![sym("si"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("start")], 3]],
                vec![sym("ei"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("end")], 3]]
            ],
            vec![
                sym("if"),
                vec![sym("u>"), sym("si"), sym("slen")],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("si"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), sym("slen")]],
                        vec![sym("if"), vec![sym("<"), sym("si"), 0], vec![sym("set!"), sym("si"), 0]]
                    ],
                    vec![sym("set!"), sym("si"), sym("slen")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("u>"), sym("ei"), sym("slen")],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("ei"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("ei"), vec![sym("+"), sym("ei"), sym("slen")]],
                        vec![sym("if"), vec![sym("<"), sym("ei"), 0], vec![sym("set!"), sym("ei"), 0]]
                    ],
                    vec![sym("set!"), sym("ei"), sym("slen")]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), vec![sym("-"), sym("ei"), sym("si")]]],
                vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![sym("if"), vec![sym("=="), sym("n"), sym("slen")], vec![sym("ret"), sym("s")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![
                            sym("nxt"),
                            sym("i64"),
                            vec![sym("+"), sym("cur"), vec![sym("and"), vec![sym("+"), sym("n"), 24], -8]]
                        ],
                        vec![sym("w"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("s")], sym("si")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("n"), 67108864],
                            vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]
                        ],
                        vec![sym("tailcall"), "rt_substring_slow", sym("s"), sym("start"), sym("end")]
                    ],
                    vec![sym("hp-set"), sym("nxt")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nxt")], -8, 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("cur")],
                        0,
                        vec![sym("or"), vec![sym("shl"), vec![sym("-"), sym("nxt"), sym("cur")], 8], 16]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("n")],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("n"), 16],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("n"), 8],
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("n"), 4],
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), sym("n"), 2],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("cur")],
                                            16,
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("w")], 14]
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
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("n")]],
                                            14,
                                            vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("n")]], 12]
                                        ],
                                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                                    ]
                                ],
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
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("n")]],
                                        12,
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("n")]], 10]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                                ]
                            ],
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
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), sym("n")]],
                                    8,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("n")]], 6]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_str_fill_long", sym("cur"), sym("w"), sym("n")]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_str_fill_long",
        vec![vec![sym("dst"), sym("i64")], vec![sym("w"), sym("i64")], vec![sym("n"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("u>="), sym("n"), 64],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), 16]],
                vec![sym("i64->ptr"), vec![sym("+"), sym("w"), 14]],
                sym("n")
            ],
            vec![
                sym("let"),
                vec![vec![sym("off"), sym("i64"), 8], vec![sym("lim"), sym("i64"), vec![sym("-"), sym("n"), 8]]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("dst")],
                    16,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 14]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), sym("n")]],
                    8,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("n")]], 6]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("off"), sym("lim")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), sym("off")]],
                        16,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("off")]], 14]
                    ],
                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                ]
            ]
        ],
        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 2]]]
    ], vec![
        sym("routine"),
        "rt_str_fill_at",
        vec![
            vec![sym("dst"), sym("i64")],
            vec![sym("d"), sym("i64")],
            vec![sym("w"), sym("i64")],
            vec![sym("n"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("u<="), sym("n"), 16],
            vec![
                sym("if"),
                vec![sym("u<"), sym("n"), 8],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("n"), 4],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("n"), 2],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("d")],
                            16,
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("w")], 14]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("d")],
                                16,
                                vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("w")], 14]
                            ],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("n")]],
                                14,
                                vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("n")]], 12]
                            ]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("d")],
                            16,
                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("w")], 14]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("n")]],
                            12,
                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("n")]], 10]
                        ]
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("d")],
                        16,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 14]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("n")]],
                        8,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("n")]], 6]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("u>="), sym("n"), 64],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("d"), 16]],
                    vec![sym("i64->ptr"), vec![sym("+"), sym("w"), 14]],
                    sym("n")
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("off"), sym("i64"), 8], vec![sym("lim"), sym("i64"), vec![sym("-"), sym("n"), 8]]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("d")],
                        16,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 14]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("n")]],
                        8,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("n")]], 6]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("off"), sym("lim")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("d"), sym("off")]],
                            16,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), sym("off")]], 14]
                        ],
                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                    ]
                ]
            ]
        ],
        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 2]]]
    ]]
}

/// Core string and symbol routines rt_substring_slow through rt_b_string_downcase (part 7 of 9 of xa-air-rt-core-str-routines).
// local
fn xa_air_rt_core_str_part_7() -> Val {
    vec![vec![
        sym("routine"),
        "rt_substring_slow",
        vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")], vec![sym("end"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                vec![sym("w1"), sym("i64"), vec![sym("val->i64"), sym("start")]],
                vec![sym("w2"), sym("i64"), vec![sym("val->i64"), sym("end")]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("w1"), 7], 0],
                    vec![sym("!="), vec![sym("and"), sym("w2"), 7], 0]
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                    ],
                    vec![sym("si"), sym("i64"), vec![sym("sar"), sym("w1"), 3]],
                    vec![sym("ei"), sym("i64"), vec![sym("sar"), sym("w2"), 3]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("si"), 0],
                    vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), sym("slen")]]
                ],
                vec![sym("if"), vec![sym("<"), sym("si"), 0], vec![sym("set!"), sym("si"), 0]],
                vec![sym("if"), vec![sym(">"), sym("si"), sym("slen")], vec![sym("set!"), sym("si"), sym("slen")]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("ei"), 0],
                    vec![sym("set!"), sym("ei"), vec![sym("+"), sym("ei"), sym("slen")]]
                ],
                vec![sym("if"), vec![sym("<"), sym("ei"), 0], vec![sym("set!"), sym("ei"), 0]],
                vec![sym("if"), vec![sym(">"), sym("ei"), sym("slen")], vec![sym("set!"), sym("ei"), sym("slen")]],
                vec![
                    sym("let"),
                    vec![vec![sym("sub_len"), sym("i64"), vec![sym("-"), sym("ei"), sym("si")]]],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("sub_len"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_sb_charge", 1],
                            vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("sub_len"), 6]]],
                    vec![sym("if"), vec![sym("=="), sym("sub_len"), sym("slen")], vec![sym("ret"), sym("s")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc_any", sym("sub_len")]],
                            vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                            vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("os"), 16], sym("si")]],
                            sym("sub_len")
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ], vec![sym("routine"), "rt_string_downcase_slow", vec![vec![sym("s"), sym("val")]], sym("->"), vec![sym("val")], vec![
        sym("let*"),
        vec![
            vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
            vec![
                sym("slen"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
            ]
        ],
        vec![sym("call-void"), "rt_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("slen"), 6]]],
        vec![sym("if"), vec![sym("=="), sym("slen"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
        vec![
            sym("let"),
            vec![
                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), sym("ws"), 2], 16]]],
                vec![sym("m80"), sym("i64"), -9187201950435737472],
                vec![sym("c3f"), sym("i64"), 4557430888798830399],
                vec![sym("c25"), sym("i64"), 2676586395008836901],
                vec![sym("has_up"), sym("i64"), 0],
                vec![sym("si"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<="), vec![sym("+"), sym("si"), 8], sym("slen")],
                vec![
                    sym("let"),
                    vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), sym("si")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("w"), sym("m80")], 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![sym("xor"), vec![sym("+"), sym("w"), sym("c3f")], vec![sym("+"), sym("w"), sym("c25")]],
                                    sym("m80")
                                ],
                                0
                            ],
                            vec![sym("progn"), vec![sym("set!"), sym("has_up"), 1], vec![sym("break")]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("e8"), sym("i64"), vec![sym("+"), sym("si"), 8]],
                                vec![sym("j"), sym("i64"), sym("si")]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("j"), sym("e8")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("c"),
                                            sym("i64"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("j")]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), vec![sym("-"), sym("c"), 65], 26],
                                        vec![sym("progn"), vec![sym("set!"), sym("has_up"), 1], vec![sym("break")]]
                                    ]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("has_up"), 0], vec![sym("break")]]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 8]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("has_up"), 0],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("si"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("si")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), vec![sym("-"), sym("c"), 65], 26],
                            vec![sym("progn"), vec![sym("set!"), sym("has_up"), 1], vec![sym("break")]]
                        ]
                    ],
                    vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 1]]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("has_up"), 0], vec![sym("ret"), sym("s")]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc_any", sym("slen")]],
                vec![
                    sym("oo"),
                    sym("i64"),
                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                ],
                vec![sym("os"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]],
                vec![sym("m80"), sym("i64"), -9187201950435737472],
                vec![sym("c3f"), sym("i64"), 4557430888798830399],
                vec![sym("c25"), sym("i64"), 2676586395008836901],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("slen")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("w"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("os"), sym("i")]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("w"), sym("m80")], 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("up"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("xor"), vec![sym("+"), sym("w"), sym("c3f")], vec![sym("+"), sym("w"), sym("c25")]],
                                        sym("m80")
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), sym("i")]],
                                0,
                                vec![sym("or"), sym("w"), vec![sym("shr"), sym("up"), 2]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("e8"), sym("i64"), vec![sym("+"), sym("i"), 8]], vec![sym("j"), sym("i64"), sym("i")]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("j"), sym("e8")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("c"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("os")], sym("j")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), vec![sym("-"), sym("c"), 65], 26],
                                        vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 32]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), sym("oo")],
                                        sym("j"),
                                        vec![sym("trunc"), sym("i8"), sym("c")]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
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
                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("os")], sym("i")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<"), vec![sym("-"), sym("c"), 65], 26],
                        vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 32]]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), sym("oo")],
                        sym("i"),
                        vec![sym("trunc"), sym("i8"), sym("c")]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ],
            vec![sym("ret"), sym("out")]
        ]
    ]], vec![
        sym("routine"),
        "rt_b_string_downcase",
        vec![vec![sym("s"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                vec![sym("tailcall"), "rt_err_not_str_val"]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_string_downcase_slow", sym("s")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]],
                vec![sym("if"), vec![sym("=="), sym("slen"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]]],
                        vec![sym("w"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("slen"), 8],
                        vec![
                            sym("set!"),
                            sym("w"),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), sym("sp"), 0],
                                vec![sym("shr"), -1, vec![sym("shl"), vec![sym("-"), 8, sym("slen")], 3]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("si"), sym("i64"), 0], vec![sym("lim"), sym("i64"), vec![sym("-"), sym("slen"), 8]]],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("si"), sym("lim")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("cw"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), sym("si")]],
                                        vec![sym("lo"), sym("i64"), vec![sym("and"), sym("cw"), 9187201950435737471]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("and"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("+"), sym("lo"), 4557430888798830399],
                                                        vec![sym("+"), sym("lo"), 2676586395008836901]
                                                    ],
                                                    vec![sym("xor"), sym("cw"), -1]
                                                ],
                                                -9187201950435737472
                                            ],
                                            0
                                        ],
                                        vec![sym("tailcall"), "rt_string_downcase_slow", sym("s")]
                                    ]
                                ],
                                vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 8]]
                            ],
                            vec![sym("set!"), sym("w"), vec![sym("load"), sym("i64"), sym("sp"), sym("lim")]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("lo"), sym("i64"), vec![sym("and"), sym("w"), 9187201950435737471]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("and"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("+"), sym("lo"), 4557430888798830399],
                                            vec![sym("+"), sym("lo"), 2676586395008836901]
                                        ],
                                        vec![sym("xor"), sym("w"), -1]
                                    ],
                                    -9187201950435737472
                                ],
                                0
                            ],
                            vec![sym("tailcall"), "rt_string_downcase_slow", sym("s")]
                        ]
                    ],
                    vec![sym("ret"), sym("s")]
                ]
            ]
        ]
    ]]
}

/// Core string and symbol routines rt_b_string_ref through rt_b_str (part 8 of 9 of xa-air-rt-core-str-routines).
// local
fn xa_air_rt_core_str_part_8() -> Val {
    vec![vec![
        sym("routine"),
        "rt_b_string_ref",
        vec![vec![sym("s"), sym("val")], vec![sym("idx"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                    ],
                    vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("i"), 0],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("slen")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("i"), 0], vec![sym(">="), sym("i"), sym("slen")]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 1]],
                        vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                        vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                        vec![
                            sym("b"),
                            sym("i8"),
                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]], sym("i")]
                        ]
                    ],
                    vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]], 0, sym("b")],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_b_char_code",
        vec![vec![sym("s"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("w"), 7], 2],
                vec![sym("tailcall"), "rt_err_not_str_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 6]]],
                vec![sym("if"), vec![sym("<="), sym("slen"), 0], vec![sym("ret"), vec![sym("i64->val"), 0]]],
                vec![
                    sym("let"),
                    vec![vec![sym("b"), sym("i8"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("w")], 14]]],
                    vec![
                        sym("ret"),
                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("zext"), sym("i64"), sym("b")], 3]]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_b_symbol_to_string",
        vec![vec![sym("sym"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sym")]]],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), vec![sym("-"), sym("w"), 3], 7], 0],
                vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("w")], 5]]
            ],
            vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), vec![sym("data"), "rt_d_nil"]]],
            vec![
                sym("if"),
                vec![sym("=="), sym("w"), vec![sym("val->i64"), vec![sym("true")]]],
                vec![sym("ret"), vec![sym("data"), "rt_d_t"]]
            ],
            vec![sym("tailcall"), "rt_err_type_val"]
        ]
    ], vec![
        sym("routine"),
        "rt_b_string_to_symbol",
        vec![vec![sym("s"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("os"), sym("i64"), vec![sym("-"), sym("ws"), 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("slen"), 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c0"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]], 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("c0"), 116], vec![sym("=="), sym("c0"), 84]],
                            vec![
                                sym("let"),
                                vec![vec![sym("tv"), sym("i64"), vec![sym("val->i64"), vec![sym("true")]]]],
                                vec![sym("if"), vec![sym("!="), sym("tv"), 7], vec![sym("ret"), vec![sym("i64->val"), sym("tv")]]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("h"), sym("i64"), -3750763034362895579], vec![sym("i"), sym("i64"), 0]],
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
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]], sym("i")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">="), sym("c"), 65], vec![sym("<="), sym("c"), 90]],
                                vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 32]]
                            ],
                            vec![sym("set!"), sym("h"), vec![sym("*"), vec![sym("xor"), sym("h"), sym("c")], 1099511628211]],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("cur"), sym("i64"), vec![sym("tc-load"), sym("weak-sym-head")]]],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("cur"), 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16], sym("h")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("nv"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 8]],
                                        vec![sym("no"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("nv")], 2]],
                                        vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("no")], 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("nl"), sym("slen")],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("eq_p"), sym("i64"), 1], vec![sym("k"), sym("i64"), 0]],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("k"), sym("slen")],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("c1"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]], sym("k")]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("c2"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("no"), 16]], sym("k")]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("and"), vec![sym(">="), sym("c1"), 65], vec![sym("<="), sym("c1"), 90]],
                                                        vec![sym("set!"), sym("c1"), vec![sym("+"), sym("c1"), 32]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("c1"), sym("c2")],
                                                        vec![sym("progn"), vec![sym("set!"), sym("eq_p"), 0], vec![sym("break")]]
                                                    ],
                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("eq_p"), 0],
                                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 3]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nm"), sym("val"), vec![sym("call"), "rt_b_string_downcase", sym("s")]],
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 32]],
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                            vec![sym("head"), sym("i64"), vec![sym("tc-load"), sym("weak-sym-head")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, 8216],
                        vec![sym("store"), sym("val"), sym("pp"), 8, sym("nm")],
                        vec![sym("store"), sym("i64"), sym("pp"), 16, sym("h")],
                        vec![sym("store"), sym("i64"), sym("pp"), 24, sym("head")],
                        vec![sym("tc-store"), sym("weak-sym-head"), sym("p")],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 3]]]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_intern_buf",
        vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("n")]]],
            vec![
                sym("if"),
                vec![sym(">"), sym("n"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]],
                        vec![sym("i64->ptr"), sym("buf")],
                        sym("n")
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_b_string_to_symbol", sym("s")]
        ]
    ], vec![
        sym("routine"),
        "rt_b_sym",
        vec![vec![sym("x"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("tg"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("x")], 7]]],
            vec![sym("if"), vec![sym("=="), sym("tg"), 3], vec![sym("ret"), sym("x")]],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 2],
                vec![sym("tailcall"), "rt_b_string_to_symbol", sym("x")]
            ],
            vec![sym("call-void"), "rt_err_user"],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("routine"),
        "rt_b_str",
        vec![vec![sym("x"), sym("val")]],
        sym("->"),
        vec![sym("val")],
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
                vec![sym("or"), vec![sym("=="), sym("tg"), 3], vec![sym("=="), sym("w"), 7]],
                vec![sym("tailcall"), "rt_b_symbol_to_string", sym("x")]
            ],
            vec![sym("tailcall"), "rt_b_format_sexp", sym("x")]
        ]
    ]]
}

/// Core string and symbol routines rt_b_number_to_string through rt_b_int (part 9 of 9 of xa-air-rt-core-str-routines).
// local
fn xa_air_rt_core_str_part_9() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_number_to_string",
            vec![vec![sym("n"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("n")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("x"), sym("i64"), vec![sym("sar"), sym("w"), 3]],
                        vec![sym("neg"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("x"), 0], 1, 0]],
                        vec![
                            sym("u"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("<"), sym("x"), 0], vec![sym("-"), 0, sym("x")], sym("x")]
                        ],
                        vec![sym("tmp"), sym("i64"), sym("u")],
                        vec![sym("nd"), sym("i64"), 1]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("u>="), sym("tmp"), 10],
                        vec![sym("set!"), sym("nd"), vec![sym("+"), sym("nd"), 1]],
                        vec![sym("set!"), sym("tmp"), vec![sym("udiv"), sym("tmp"), 10]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tot"), sym("i64"), vec![sym("+"), sym("nd"), sym("neg")]],
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("tot")]],
                            vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                            vec![sym("idx"), sym("i64"), vec![sym("-"), sym("tot"), 1]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u>="), sym("u"), 10],
                            vec![
                                sym("let"),
                                vec![vec![sym("d"), sym("i64"), vec![sym("+"), vec![sym("urem"), sym("u"), 10], 48]]],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                    sym("idx"),
                                    vec![sym("trunc"), sym("i8"), sym("d")]
                                ],
                                vec![sym("set!"), sym("u"), vec![sym("udiv"), sym("u"), 10]],
                                vec![sym("set!"), sym("idx"), vec![sym("-"), sym("idx"), 1]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                            sym("idx"),
                            vec![sym("trunc"), sym("i8"), vec![sym("+"), sym("u"), 48]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("neg"), 0],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                0,
                                vec![sym("trunc"), sym("i8"), 45]
                            ]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_string_to_number",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("os"), sym("i64"), vec![sym("-"), sym("ws"), 2]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]],
                        vec![sym("i"), sym("i64"), 0],
                        vec![sym("sign"), sym("i64"), 1]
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
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]], sym("i")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("c"), 32],
                                    vec![sym("=="), sym("c"), 10],
                                    vec![sym("=="), sym("c"), 9],
                                    vec![sym("=="), sym("c"), 13]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                vec![sym("break")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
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
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]], sym("i")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("c"), 45],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("sign"), -1],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("c"), 43],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("acc"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("slen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d"),
                                        sym("i64"),
                                        vec![
                                            sym("-"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]], sym("i")]
                                            ],
                                            48
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                    vec![sym("break")]
                                ],
                                vec![sym("set!"), sym("acc"), vec![sym("+"), vec![sym("*"), sym("acc"), 10], sym("d")]],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("*"), sym("acc"), sym("sign")], 3]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_int",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("x")], 7]]],
                vec![sym("if"), vec![sym("=="), sym("tg"), 0], vec![sym("ret"), sym("x")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![sym("tailcall"), "rt_b_string_to_number", sym("x")]
                ],
                vec![sym("call-void"), "rt_err_not_num"],
                vec![sym("ret"), vec![None]]
            ]
        ]
    ]
}

/// Returns M4a core string allocation, indexing, concatenation, downcasing, symbol interning, and number/string conversions.
pub fn xa_air_rt_core_str_routines() -> Val {
    let __th_1 = xa_air_rt_core_str_part_9();
    let __th_2 = xa_append_fast(xa_air_rt_core_str_part_8(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_core_str_part_7(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_core_str_part_6(), __th_3);
    let __th_5 = xa_append_fast(xa_air_rt_core_str_part_5(), __th_4);
    let __th_6 = xa_append_fast(xa_air_rt_core_str_part_4(), __th_5);
    let __th_7 = xa_append_fast(xa_air_rt_core_str_part_3(), __th_6);
    let __th_8 = xa_append_fast(xa_air_rt_core_str_part_2(), __th_7);
    xa_append_fast(xa_air_rt_core_str_part_1(), __th_8)
}

/// Core vector, formatting and printing routines rt_vec_slow through rt_vec_ref_raw (part 1 of 5 of xa-air-rt-core-vec-io-routines).
// local
fn xa_air_rt_core_vec_io_part_1() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_vec_slow",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), sym("argc"), 33554432],
                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]],
                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("argc"), 3]]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("argc")],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("argc"), 0],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                        vec![sym("i64->ptr"), sym("av")],
                        vec![sym("shl"), sym("argc"), 3]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_vec",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), sym("argc"), 33554432],
                vec![sym("tailcall"), "rt_vec_slow", sym("argc"), sym("argv")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bytes"), sym("i64"), vec![sym("shl"), sym("argc"), 3]],
                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, sym("bytes")]],
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                    vec![sym("tailcall"), "rt_vec_slow", sym("argc"), sym("argv")]
                ],
                vec![sym("hp-set"), sym("nxt")],
                vec![
                    sym("let"),
                    vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]],
                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("argc")],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("bytes"), 32],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("dp"), sym("ptr"), vec![sym("ptr+"), sym("pp"), 16]],
                                vec![sym("sp"), sym("ptr"), sym("argv")],
                                vec![sym("end32"), sym("i64"), vec![sym("-"), sym("nxt"), 32]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("u<"), vec![sym("ptr->i64"), sym("dp")], sym("end32")],
                                vec![sym("store"), sym("val"), sym("dp"), 0, vec![sym("load"), sym("val"), sym("sp"), 0]],
                                vec![sym("store"), sym("val"), sym("dp"), 8, vec![sym("load"), sym("val"), sym("sp"), 8]],
                                vec![sym("store"), sym("val"), sym("dp"), 16, vec![sym("load"), sym("val"), sym("sp"), 16]],
                                vec![sym("store"), sym("val"), sym("dp"), 24, vec![sym("load"), sym("val"), sym("sp"), 24]],
                                vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 32]],
                                vec![sym("set!"), sym("sp"), vec![sym("ptr+"), sym("sp"), 32]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("ts"), sym("ptr"), vec![sym("ptr+"), sym("argv"), vec![sym("-"), sym("bytes"), 32]]],
                                    vec![sym("td"), sym("ptr"), vec![sym("i64->ptr"), sym("end32")]]
                                ],
                                vec![sym("store"), sym("val"), sym("td"), 0, vec![sym("load"), sym("val"), sym("ts"), 0]],
                                vec![sym("store"), sym("val"), sym("td"), 8, vec![sym("load"), sym("val"), sym("ts"), 8]],
                                vec![sym("store"), sym("val"), sym("td"), 16, vec![sym("load"), sym("val"), sym("ts"), 16]],
                                vec![sym("store"), sym("val"), sym("td"), 24, vec![sym("load"), sym("val"), sym("ts"), 24]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("bytes"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("val"), sym("pp"), 16, vec![sym("load"), sym("val"), sym("argv"), 0]],
                                vec![
                                    sym("if"),
                                    vec![sym("u>="), sym("bytes"), 16],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("val"), sym("pp"), 24, vec![sym("load"), sym("val"), sym("argv"), 8]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("bytes"), 24],
                                            vec![sym("store"), sym("val"), sym("pp"), 32, vec![sym("load"), sym("val"), sym("argv"), 16]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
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
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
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
                        vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("sub"), 104],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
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
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_f64_box",
            vec![vec![sym("x"), sym("f64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
                    vec![
                        sym("progn"),
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let"),
                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, 4312],
                            vec![sym("store"), sym("f64"), sym("pp"), 8, sym("x")],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_f64_box_slow", sym("x")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_f64_box_slow",
            vec![vec![sym("x"), sym("f64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bits"), sym("i64"), vec![sym("f64->bits"), sym("x")]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 16]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, 4312],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("bits")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ],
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
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_err_expects", vec![sym("data"), "rt_d_ef_vref"], sym("wv")],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sub"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wv"), 5]], 0],
                                248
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
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("sub"), 104],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_err_expects", vec![sym("data"), "rt_d_ef_vref"], sym("wv")],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("n"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wv"), 5]], 8]
                            ],
                            vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("i"), 0],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("n")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("i"), 0], vec![sym(">="), sym("i"), sym("n")]],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("wv"), 5]], sym("i"), 8, 16]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_vec_ref_raw",
            vec![vec![sym("col"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("is_i64"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("oc"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("col")], 5]],
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oc")], 0]],
                    vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8], 3]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]],
                    vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("i"), 0],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("n")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("i"), 0], vec![sym(">="), sym("i"), sym("n")]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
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
                        "rt_i64_to_val",
                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_f64_box",
                        vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("oc")], sym("i"), 8, 8]
                    ]
                ]
            ]
        ]
    ]
}

/// Core vector, formatting and printing routines rt_try_unbox_i64 through rt_b_at (part 2 of 5 of xa-air-rt-core-vec-io-routines).
// local
fn xa_air_rt_core_vec_io_part_2() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_try_unbox_i64",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tag"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![sym("if"), vec![sym("=="), sym("tag"), 0], vec![sym("ret"), vec![sym("sar"), sym("w"), 3], 1]],
                vec![sym("if"), vec![sym("!="), sym("tag"), 6], vec![sym("ret"), 0, 0]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 6]]],
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 16]]
                    ],
                    vec![sym("if"), vec![sym("u>"), sym("n"), 2], vec![sym("ret"), 0, 0]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("mag"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("n"), 0],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 24]],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("n"), 2],
                            vec![
                                sym("set!"),
                                sym("mag"),
                                vec![
                                    sym("or"),
                                    sym("mag"),
                                    vec![sym("shl"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 28]], 32]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("load"), sym("i64"), sym("p"), 8], 0],
                            vec![
                                sym("progn"),
                                vec![sym("if"), vec![sym("u>"), sym("mag"), -9223372036854775808], vec![sym("ret"), 0, 0]],
                                vec![sym("ret"), vec![sym("-"), 0, sym("mag")], 1]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("mag"), 0], vec![sym("ret"), 0, 0]],
                        vec![sym("ret"), sym("mag"), 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_vec_set_raw",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("idx"), sym("val")],
                vec![sym("replacement"), sym("val")],
                vec![sym("sub"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("totb"),
                        sym("i64"),
                        vec![
                            sym("shr"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                0
                            ],
                            8
                        ]
                    ],
                    vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("totb"), 8], 3]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]],
                    vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                    vec![sym("raw_bits"), sym("i64"), 0],
                    vec![sym("raw_ok"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("i"), 0],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("n")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("i"), 0], vec![sym(">="), sym("i"), sym("n")]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("i"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 152],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("bits"), sym("i64")], vec![sym("ok"), sym("i64")]],
                            vec![sym("call"), "rt_try_unbox_i64", sym("replacement")],
                            vec![sym("set!"), sym("raw_bits"), sym("bits")],
                            vec![sym("set!"), sym("raw_ok"), sym("ok")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("replacement")]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("w"), 7], 5],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), 0], 248], 216],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("raw_bits"), vec![sym("load"), sym("i64"), sym("p"), 8]],
                                            vec![sym("set!"), sym("raw_ok"), 1]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("raw_ok"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                            vec![
                                sym("src"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]]
                            ]
                        ],
                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("p")], sym("src"), sym("totb")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("p")],
                            0,
                            vec![sym("or"), vec![sym("shl"), sym("totb"), 8], sym("sub")]
                        ],
                        vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("p")], sym("i"), 8, 8, sym("raw_bits")],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rev"), sym("val"), vec![None]], vec![sym("j"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), sym("n")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("el"),
                                    sym("val"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("j"), sym("i")],
                                        sym("replacement"),
                                        vec![
                                            sym("call"),
                                            "rt_vec_ref_raw",
                                            sym("v"),
                                            vec![sym("fix-word"), vec![sym("shl"), sym("j"), 3]],
                                            vec![sym("if"), vec![sym("=="), sym("sub"), 152], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("rev"), vec![sym("call"), "rt_b_cons", sym("el"), sym("rev")]]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("size"), sym("i64"), vec![sym("+"), 16, vec![sym("*"), sym("n"), 8]]],
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("size")]],
                            vec![sym("cur"), sym("val"), sym("rev")],
                            vec![sym("j2"), sym("i64"), vec![sym("-"), sym("n"), 1]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("p")],
                            0,
                            vec![sym("or"), vec![sym("shl"), sym("size"), 8], 104]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8, sym("n")],
                        vec![
                            sym("while"),
                            vec![sym(">="), sym("j2"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("cp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]]
                                    ]
                                ],
                                vec![
                                    sym("storex"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), sym("p")],
                                    sym("j2"),
                                    8,
                                    16,
                                    vec![sym("load"), sym("val"), sym("cp"), 8]
                                ],
                                vec![sym("set!"), sym("cur"), vec![sym("load"), sym("val"), sym("cp"), 16]]
                            ],
                            vec![sym("set!"), sym("j2"), vec![sym("-"), sym("j2"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_vec_set",
            vec![vec![sym("v"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("val_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wv"), 7], 5],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_err_expects", vec![sym("data"), "rt_d_ef_vset"], sym("wv")],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sub"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wv"), 5]], 0],
                                248
                            ]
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
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_err_expects", vec![sym("data"), "rt_d_ef_vset"], sym("wv")],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wv"), 5]], 8]
                        ],
                        vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("i"), 0],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("n")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("i"), 0], vec![sym(">="), sym("i"), sym("n")]],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("*"), sym("n"), 8]]],
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                            vec![sym("ov"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]]
                        ],
                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("p")], vec![sym("i64->ptr"), sym("ov")], sym("totb")],
                        vec![sym("storex"), sym("val"), vec![sym("i64->ptr"), sym("p")], sym("i"), 8, 16, sym("val_v")],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_len",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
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
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![sym("=="), sym("sub"), 120],
                                vec![sym("=="), sym("sub"), 152]
                            ],
                            vec![sym("tailcall"), "rt_b_vec_len", sym("v")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_err_len_type", sym("v")],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_at",
            vec![vec![sym("col"), sym("val")], vec![sym("idx"), sym("val")]],
            sym("->"),
            vec![sym("val")],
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
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![sym("=="), sym("sub"), 120],
                                vec![sym("=="), sym("sub"), 152]
                            ],
                            vec![sym("tailcall"), "rt_b_vec_ref", sym("col"), sym("idx")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_err_user"],
                vec![sym("ret"), vec![None]]
            ]
        ]
    ]
}

/// Core vector, formatting and printing routines rt_b_put through rt_b_print_err (part 3 of 5 of xa-air-rt-core-vec-io-routines).
// local
fn xa_air_rt_core_vec_io_part_3() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_put",
            vec![vec![sym("col"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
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
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![sym("=="), sym("sub"), 120],
                                vec![sym("=="), sym("sub"), 152]
                            ],
                            vec![sym("tailcall"), "rt_b_vec_set", sym("col"), sym("k"), sym("v")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_err_not_vec"],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_quote_str",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("os0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os0")], 8]],
                    vec![sym("extra"), sym("i64"), 2],
                    vec![sym("i"), sym("i64"), 0]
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
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("os0"), 16]], sym("i")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("c"), 34], vec![sym("=="), sym("c"), 92]],
                            vec![sym("set!"), sym("extra"), vec![sym("+"), sym("extra"), 1]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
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
                        vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                        vec![sym("wp"), sym("i64"), 1],
                        vec![sym("j"), sym("i64"), 0]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                        0,
                        vec![sym("trunc"), sym("i8"), 34]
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
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]], sym("j")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("c"), 34], vec![sym("=="), sym("c"), 92]],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                        sym("wp"),
                                        vec![sym("trunc"), sym("i8"), 92]
                                    ],
                                    vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 1]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                                sym("wp"),
                                vec![sym("trunc"), sym("i8"), sym("c")]
                            ],
                            vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 1]],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                        sym("wp"),
                        vec![sym("trunc"), sym("i8"), 34]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_format_sexp",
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
                vec![sym("if"), vec![sym("=="), sym("tg"), 2], vec![sym("tailcall"), "rt_quote_str", sym("x")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 3],
                    vec![sym("tailcall"), "rt_b_symbol_to_string", sym("x")]
                ],
                vec![sym("if"), vec![sym("=="), sym("tg"), 4], vec![sym("ret"), vec![sym("data"), "rt_d_clo_str"]]],
                vec![sym("if"), vec![sym("=="), sym("tg"), 6], vec![sym("ret"), vec![sym("data"), "rt_d_big_str"]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("hd"), sym("val"), vec![sym("call"), "rt_b_car", sym("x")]],
                            vec![sym("hs"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("hd")]],
                            vec![
                                sym("acc"),
                                sym("val"),
                                vec![sym("call"), "rt_str_append2", vec![sym("data"), "rt_d_lparen"], sym("hs")]
                            ],
                            vec![sym("cur"), sym("val"), vec![sym("call"), "rt_b_cdr", sym("x")]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("eh"), sym("val"), vec![sym("call"), "rt_b_car", sym("cur")]],
                                    vec![sym("es"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("eh")]],
                                    vec![
                                        sym("sp"),
                                        sym("val"),
                                        vec![sym("call"), "rt_str_append2", sym("acc"), vec![sym("data"), "rt_d_sp"]]
                                    ]
                                ],
                                vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_str_append2", sym("sp"), sym("es")]],
                                vec![sym("set!"), sym("cur"), vec![sym("call"), "rt_b_cdr", sym("cur")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("val->i64"), sym("cur")], 7],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("ds"),
                                        sym("val"),
                                        vec![sym("call"), "rt_str_append2", sym("acc"), vec![sym("data"), "rt_d_dot"]]
                                    ],
                                    vec![sym("ts"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("cur")]]
                                ],
                                vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_str_append2", sym("ds"), sym("ts")]]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_str_append2", sym("acc"), vec![sym("data"), "rt_d_rparen"]]
                    ]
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
                            vec![sym("=="), sym("sub"), 216],
                            vec![sym("ret"), vec![sym("data"), "rt_d_f64_str"]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 104],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("n"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                                    ],
                                    vec![sym("acc"), sym("val"), vec![sym("data"), "rt_d_vec_open"]],
                                    vec![sym("i"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("n")],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("i"), 0],
                                        vec![
                                            sym("set!"),
                                            sym("acc"),
                                            vec![sym("call"), "rt_str_append2", sym("acc"), vec![sym("data"), "rt_d_sp"]]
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
                                        vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_str_append2", sym("acc"), sym("es")]],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_str_append2", sym("acc"), vec![sym("data"), "rt_d_rparen"]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("data"), "rt_d_obj_str"]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_print_fd",
            vec![vec![sym("fd"), sym("i64")], vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]],
                    vec![sym("last"), sym("val"), vec![None]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 1], 0]
                    ],
                    vec![sym("call-void"), "rt_sb_cap_err"]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("i"), 0],
                        vec![sym("call-void"), "rt_write_cstr", sym("fd"), vec![sym("data"), "rt_d_sp"]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("arg"),
                                sym("val"),
                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("i"), 8, 0]
                            ]
                        ],
                        vec![sym("set!"), sym("last"), sym("arg")],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("arg")], 7], 2],
                            vec![sym("call-void"), "rt_write_cstr", sym("fd"), sym("arg")],
                            vec![
                                sym("let"),
                                vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("arg")]]],
                                vec![sym("call-void"), "rt_write_cstr", sym("fd"), sym("s")]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("call-void"), "rt_write_cstr", sym("fd"), vec![sym("data"), "rt_d_nl"]],
                vec![sym("ret"), sym("last")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_print",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("tailcall"), "rt_print_fd", 1, sym("argc"), sym("argv")]
        ],
        vec![
            sym("routine"),
            "rt_b_print_err",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("tailcall"), "rt_print_fd", 2, sym("argc"), sym("argv")]
        ],
        vec![
            sym("routine"),
            "rt_b_print_str",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 1], 0]
                ],
                vec![sym("call-void"), "rt_sb_cap_err"]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("s")], 7], 2],
                vec![sym("call-void"), "rt_err_type"]
            ],
            vec![sym("call-void"), "rt_write_cstr", 1, sym("s")],
            vec![sym("call-void"), "rt_write_cstr", 1, vec![sym("data"), "rt_d_nl"]],
            vec![sym("ret"), sym("s")]
        ],
        vec![
            sym("routine"),
            "rt_b_print_err_str",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("=="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], 1], 0]
                ],
                vec![sym("call-void"), "rt_sb_cap_err"]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("s")], 7], 2],
                vec![sym("call-void"), "rt_err_type"]
            ],
            vec![sym("call-void"), "rt_write_cstr", 2, sym("s")],
            vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_nl"]],
            vec![sym("ret"), sym("s")]
        ]
    ]
}

/// Core vector, formatting and printing routines rt_b_error through rt_prof_write_u00xx (part 4 of 5 of xa-air-rt-core-vec-io-routines).
// local
fn xa_air_rt_core_vec_io_part_4() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_error",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("let"),
                vec![vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]], vec![sym("i"), sym("i64"), 0]],
                vec![sym("call-void"), "rt_restore_heap_regs"],
                vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_err_pfx"]],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("argc"), 0],
                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_msg_error"]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("i"), 0],
                        vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_sp"]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("arg"),
                                sym("val"),
                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("i"), 8, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("arg")], 7], 2],
                            vec![sym("call-void"), "rt_write_cstr", 2, sym("arg")],
                            vec![
                                sym("let"),
                                vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("arg")]]],
                                vec![sym("call-void"), "rt_write_cstr", 2, sym("s")]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_nl"]],
                vec![sym("call-void"), "rt_print_backtrace"],
                vec![sym("sys-void"), sym("exit_group"), 1],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_time_ns",
            None,
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]]],
                vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                vec![sym("store"), sym("i64"), sym("ts"), 8, 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("_rc"),
                            sym("i64"),
                            vec![sym("sys"), sym("clock_gettime"), 1, vec![sym("ptr->i64"), sym("ts")]]
                        ],
                        vec![sym("sec"), sym("i64"), vec![sym("load"), sym("i64"), sym("ts"), 0]],
                        vec![sym("nsec"), sym("i64"), vec![sym("load"), sym("i64"), sym("ts"), 8]],
                        vec![sym("tot"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("sec"), 1000000000], sym("nsec")]]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("tot"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_sys_wall_seconds",
            None,
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]]],
                vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                vec![sym("store"), sym("i64"), sym("ts"), 8, 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![sym("sys"), sym("clock_gettime"), 0, vec![sym("ptr->i64"), sym("ts")]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), vec![sym("fix-word"), -8]]],
                    vec![
                        sym("let"),
                        vec![vec![sym("sec"), sym("i64"), vec![sym("load"), sym("i64"), sym("ts"), 0]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">="), sym("sec"), 0],
                                vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("sec"), 3], 3], sym("sec")]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("sec"), 3]]]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), -8]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_prof_write_u64",
            vec![vec![sym("fd"), sym("i64")], vec![sym("v"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 24]],
                    vec![sym("pos"), sym("i64"), 24],
                    vec![sym("u"), sym("i64"), sym("v")]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("u"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("pos"), 23],
                        vec![sym("store"), sym("i8"), sym("buf"), 23, vec![sym("trunc"), sym("i8"), 48]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("u"), 0],
                        vec![sym("set!"), sym("pos"), vec![sym("-"), sym("pos"), 1]],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("buf"),
                            sym("pos"),
                            vec![sym("trunc"), sym("i8"), vec![sym("+"), vec![sym("urem"), sym("u"), 10], 48]]
                        ],
                        vec![sym("set!"), sym("u"), vec![sym("udiv"), sym("u"), 10]]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_write_all",
                    sym("fd"),
                    vec![sym("+"), vec![sym("ptr->i64"), sym("buf")], sym("pos")],
                    vec![sym("-"), 24, sym("pos")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_prof_write_cstr_raw",
            vec![vec![sym("fd"), sym("i64")], vec![sym("cstr"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("cstr"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("cstr")]], vec![sym("n"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("n")]], 0],
                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![sym("call-void"), "rt_write_all", sym("fd"), sym("cstr"), sym("n")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_prof_utf8_len",
            vec![vec![sym("p"), sym("ptr")], vec![sym("i"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym(">="), sym("b"), 194], vec![sym("<="), sym("b"), 223]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("b1"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), vec![sym("+"), sym("i"), 1]]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym(">="), sym("b1"), 128], vec![sym("<="), sym("b1"), 191]],
                        vec![sym("ret"), 2],
                        vec![sym("ret"), 0]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym(">="), sym("b"), 224], vec![sym("<="), sym("b"), 239]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("b1"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), vec![sym("+"), sym("i"), 1]]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("b1"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b2"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), vec![sym("+"), sym("i"), 2]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("b2"), 128], vec![sym(">"), sym("b2"), 191]],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("b"), 224],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">="), sym("b1"), 160], vec![sym("<="), sym("b1"), 191]],
                                vec![sym("ret"), 3],
                                vec![sym("ret"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("b"), 237],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">="), sym("b1"), 128], vec![sym("<="), sym("b1"), 159]],
                                    vec![sym("ret"), 3],
                                    vec![sym("ret"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">="), sym("b1"), 128], vec![sym("<="), sym("b1"), 191]],
                                    vec![sym("ret"), 3],
                                    vec![sym("ret"), 0]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym(">="), sym("b"), 240], vec![sym("<="), sym("b"), 244]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("b1"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), vec![sym("+"), sym("i"), 1]]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("b1"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b2"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), vec![sym("+"), sym("i"), 2]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("b2"), 128], vec![sym(">"), sym("b2"), 191]],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("b3"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), vec![sym("+"), sym("i"), 3]]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("b3"), 128], vec![sym(">"), sym("b3"), 191]],
                                vec![sym("ret"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("b"), 240],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">="), sym("b1"), 144], vec![sym("<="), sym("b1"), 191]],
                                    vec![sym("ret"), 4],
                                    vec![sym("ret"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("b"), 244],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">="), sym("b1"), 128], vec![sym("<="), sym("b1"), 143]],
                                        vec![sym("ret"), 4],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">="), sym("b1"), 128], vec![sym("<="), sym("b1"), 191]],
                                        vec![sym("ret"), 4],
                                        vec![sym("ret"), 0]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_prof_write_u00xx",
            vec![vec![sym("fd"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![sym("hi"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("b"), 4], 15]],
                    vec![sym("lo"), sym("i64"), vec![sym("and"), sym("b"), 15]],
                    vec![
                        sym("hc"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("hi"), 10],
                            vec![sym("+"), sym("hi"), 48],
                            vec![sym("+"), sym("hi"), 87]
                        ]
                    ],
                    vec![
                        sym("lc"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("lo"), 10],
                            vec![sym("+"), sym("lo"), 48],
                            vec![sym("+"), sym("lo"), 87]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i8"), sym("buf"), 0, vec![sym("trunc"), sym("i8"), 92]],
                vec![sym("store"), sym("i8"), sym("buf"), 1, vec![sym("trunc"), sym("i8"), 117]],
                vec![sym("store"), sym("i8"), sym("buf"), 2, vec![sym("trunc"), sym("i8"), 48]],
                vec![sym("store"), sym("i8"), sym("buf"), 3, vec![sym("trunc"), sym("i8"), 48]],
                vec![sym("store"), sym("i8"), sym("buf"), 4, vec![sym("trunc"), sym("i8"), sym("hc")]],
                vec![sym("store"), sym("i8"), sym("buf"), 5, vec![sym("trunc"), sym("i8"), sym("lc")]],
                vec![sym("call-void"), "rt_write_all", sym("fd"), vec![sym("ptr->i64"), sym("buf")], 6]
            ]
        ]
    ]
}

/// Core vector, formatting and printing routines rt_prof_write_json_cstr through rt_cli_env_telemetry (part 5 of 5 of xa-air-rt-core-vec-io-routines).
// local
fn xa_air_rt_core_vec_io_part_5() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_prof_write_json_cstr",
            vec![vec![sym("fd"), sym("i64")], vec![sym("cstr"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("cstr"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("cstr")]],
                    vec![sym("start"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("i")]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("b"), 0], vec![sym("break")]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("b"), 128],
                            vec![
                                sym("let"),
                                vec![vec![sym("k"), sym("i64"), vec![sym("call"), "rt_prof_utf8_len", sym("p"), sym("i"), sym("b")]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("k"), 0],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("k")]],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("i"), sym("start")],
                                            vec![
                                                sym("call-void"),
                                                "rt_write_all",
                                                sym("fd"),
                                                vec![sym("+"), sym("cstr"), sym("start")],
                                                vec![sym("-"), sym("i"), sym("start")]
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_write_cstr", sym("fd"), vec![sym("data"), "rt_d_profj_ufffd"]],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                        vec![sym("set!"), sym("start"), sym("i")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("b"), 34],
                                    vec![sym("=="), sym("b"), 92],
                                    vec![sym("<"), sym("b"), 32],
                                    vec![sym("=="), sym("b"), 127]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("i"), sym("start")],
                                        vec![
                                            sym("call-void"),
                                            "rt_write_all",
                                            sym("fd"),
                                            vec![sym("+"), sym("cstr"), sym("start")],
                                            vec![sym("-"), sym("i"), sym("start")]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("b"), 34],
                                        vec![sym("call-void"), "rt_write_cstr", sym("fd"), vec![sym("data"), "rt_d_profj_esc_q"]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("b"), 92],
                                            vec![sym("call-void"), "rt_write_cstr", sym("fd"), vec![sym("data"), "rt_d_profj_esc_bs"]],
                                            vec![sym("call-void"), "rt_prof_write_u00xx", sym("fd"), sym("b")]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                    vec![sym("set!"), sym("start"), sym("i")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("i"), sym("start")],
                    vec![
                        sym("call-void"),
                        "rt_write_all",
                        sym("fd"),
                        vec![sym("+"), sym("cstr"), sym("start")],
                        vec![sym("-"), sym("i"), sym("start")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_print_profile",
            vec![vec![sym("json_flag"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("tab"), sym("i64"), vec![sym("sym-addr"), "xa_prof_table"]],
                    vec![sym("emitted"), sym("i64"), 0],
                    vec![sym("top"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("json_flag"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0], 0],
                            vec![sym("ret")]
                        ],
                        vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_prof_hdr"]]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_profj_hdr"]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0], 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_profj_end"]],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("top"), 25],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cur"), sym("i64"), sym("tab")],
                            vec![sym("best_p"), sym("i64"), 0],
                            vec![sym("best_cyc"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("calls"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                                    vec![sym("cyc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>"), sym("calls"), 0],
                                        vec![sym("or"), vec![sym("=="), sym("best_p"), 0], vec![sym("u>"), sym("cyc"), sym("best_cyc")]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("best_p"), sym("cur")],
                                        vec![sym("set!"), sym("best_cyc"), sym("cyc")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 24]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("best_p"), 0], vec![sym("break")]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("nm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("best_p")], 0]],
                                vec![
                                    sym("calls"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("best_p")], 8]
                                ],
                                vec![
                                    sym("cyc"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("best_p")], 16]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("json_flag"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_prof_at"]],
                                    vec![sym("call-void"), "rt_prof_write_cstr_raw", 2, sym("nm")],
                                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_prof_calls"]],
                                    vec![sym("call-void"), "rt_prof_write_u64", 2, sym("calls")],
                                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_prof_cyc"]],
                                    vec![sym("call-void"), "rt_prof_write_u64", 2, sym("cyc")],
                                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_nl"]]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("emitted"), 0],
                                        vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_profj_comma"]]
                                    ],
                                    vec![sym("set!"), sym("emitted"), vec![sym("+"), sym("emitted"), 1]],
                                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_profj_fn"]],
                                    vec![sym("call-void"), "rt_prof_write_json_cstr", 2, sym("nm")],
                                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_profj_calls"]],
                                    vec![sym("call-void"), "rt_prof_write_u64", 2, sym("calls")],
                                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_profj_cyc"]],
                                    vec![sym("call-void"), "rt_prof_write_u64", 2, sym("cyc")],
                                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_profj_rbrace"]]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("best_p")], 8, 0],
                            vec![sym("set!"), sym("top"), vec![sym("+"), sym("top"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("json_flag"), 0],
                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_profj_end"]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_print_profile_empty",
            vec![vec![sym("json_flag"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), sym("json_flag"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_profj_hdr"]],
                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_profj_end"]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_env_prefix_eq1",
            vec![vec![sym("ent"), sym("i64")], vec![sym("pfx_s"), sym("val")], vec![sym("plen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("ent")]],
                    vec![
                        sym("pp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("pfx_s")], 2], 16]]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("plen")],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), sym("i")]],
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("pp"), sym("i")]]
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ep"), sym("plen")]],
                            49
                        ],
                        vec![
                            sym("=="),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), sym("ep"), vec![sym("+"), sym("plen"), 1]]
                            ],
                            0
                        ]
                    ],
                    vec![sym("ret"), 1],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_cli_env_telemetry",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("envp"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0]
                    ],
                    vec![sym("flags"), sym("i64"), 0],
                    vec![sym("idx"), sym("i64"), 0]
                ],
                vec![sym("if"), vec![sym("=="), sym("envp"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ent"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("envp")], sym("idx"), 8, 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("ent"), 0], vec![sym("break")]],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ent")], 0]],
                                65
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("call"), "rt_cli_env_prefix_eq1", sym("ent"), vec![sym("data"), "rt_d_env_gcstats"], 15],
                                        0
                                    ],
                                    vec![sym("set!"), sym("flags"), vec![sym("or"), sym("flags"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("call"), "rt_cli_env_prefix_eq1", sym("ent"), vec![sym("data"), "rt_d_env_profjson"], 19],
                                        0
                                    ],
                                    vec![sym("set!"), sym("flags"), vec![sym("or"), sym("flags"), 2]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("call"), "rt_cli_env_prefix_eq1", sym("ent"), vec![sym("data"), "rt_d_env_noavx2"], 14],
                                        0
                                    ],
                                    vec![sym("set!"), sym("flags"), vec![sym("or"), sym("flags"), 4]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]]
                    ]
                ],
                vec![sym("ret"), sym("flags")]
            ]
        ]
    ]
}

/// Returns M4a core vector ops, f64 boxing, polymorphic len/at/put stubs, S-exp formatter, print, and error routines.
pub fn xa_air_rt_core_vec_io_routines() -> Val {
    let __th_1 = xa_air_rt_core_vec_io_part_5();
    let __th_2 = xa_append_fast(xa_air_rt_core_vec_io_part_4(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_core_vec_io_part_3(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_core_vec_io_part_2(), __th_3);
    xa_append_fast(xa_air_rt_core_vec_io_part_1(), __th_4)
}

