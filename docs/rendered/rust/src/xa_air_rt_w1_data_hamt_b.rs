// [Alien pure view (rust) | 28 fns, 0 structs | 0 effectful]

/// Part 17 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_root_split` .. `rt_w1d_map_put_root_ins` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_17() -> Val {
    vec![vec![sym("routine"), "rt_w1d_map_put_root_split", vec![
        vec![sym("m"), sym("val")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("h"), sym("i64")],
        vec![sym("sflag"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![sym("slot_idx"), sym("i64"), vec![sym("and"), sym("sflag"), 31]],
        vec![sym("fbip"), sym("i64"), vec![sym("and"), sym("sflag"), 65536]],
        vec![
            sym("rw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
            ]
        ],
        vec![
            sym("el"),
            sym("val"),
            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("rw")], sym("slot_idx"), 8, 11]
        ],
        vec![
            sym("pkw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("el")]], 7]
            ]
        ],
        vec![sym("ptg"), sym("i64"), vec![sym("and"), sym("pkw"), 7]],
        vec![sym("h0"), sym("i64"), 0]
    ], vec![sym("if"), vec![sym("=="), sym("ptg"), 2], vec![
        sym("let"),
        vec![vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6]]],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("u>"), sym("plen"), 32]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("fbip"), 0],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
                vec![sym("tailcall"), "rt_w1d_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("seed"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                ],
                vec![
                    sym("sn"),
                    sym("i64"),
                    vec![sym("*"), vec![sym("xor"), sym("seed"), sym("plen")], -1800455987208640293]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("plen"), 8],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("plen"), 16],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("a"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 14], sym("seed")]
                            ],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("plen"), 1, 6],
                                    sym("sn")
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h0"),
                            vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("a0"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 14], sym("seed")]
                            ],
                            vec![
                                sym("b0"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 22], sym("sn")]
                            ],
                            vec![
                                sym("h1"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("*"), sym("a0"), sym("b0")], vec![sym("umulh"), sym("a0"), sym("b0")]]
                            ],
                            vec![
                                sym("a1"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("plen"), 1, -2],
                                    sym("h1")
                                ]
                            ],
                            vec![
                                sym("b1"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("plen"), 1, 6],
                                    sym("sn")
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h0"),
                            vec![sym("xor"), vec![sym("*"), sym("a1"), sym("b1")], vec![sym("umulh"), sym("a1"), sym("b1")]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("plen"), 4],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("a"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], 14]],
                                    sym("seed")
                                ]
                            ],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], sym("plen"), 1, 10]
                                    ],
                                    sym("sn")
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h0"),
                            vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("plen"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("w"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], 14]],
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("shl"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], vec![sym("shr"), sym("plen"), 1], 1, 14]
                                                ],
                                                8
                                            ],
                                            vec![
                                                sym("shl"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("plen"), 1, 13]
                                                ],
                                                16
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("a"), sym("i64"), vec![sym("xor"), sym("w"), sym("seed")]]
                            ],
                            vec![
                                sym("set!"),
                                sym("h0"),
                                vec![sym("xor"), vec![sym("*"), sym("a"), sym("sn")], vec![sym("umulh"), sym("a"), sym("sn")]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h0"),
                            vec![sym("xor"), vec![sym("*"), sym("seed"), sym("sn")], vec![sym("umulh"), sym("seed"), sym("sn")]]
                        ]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("ptg"), 3],
        vec![sym("set!"), sym("h0"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 13]],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("ptg"), 0], vec![sym("=="), sym("ptg"), 7]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("seed"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                    ],
                    vec![sym("x"), sym("i64"), vec![sym("xor"), sym("pkw"), sym("seed")]],
                    vec![
                        sym("y"),
                        sym("i64"),
                        vec![sym("*"), vec![sym("xor"), sym("x"), vec![sym("shr"), sym("x"), 30]], -4658895280553007687]
                    ],
                    vec![
                        sym("z"),
                        sym("i64"),
                        vec![sym("*"), vec![sym("xor"), sym("y"), vec![sym("shr"), sym("y"), 27]], -7723592293110705685]
                    ]
                ],
                vec![sym("set!"), sym("h0"), vec![sym("xor"), sym("z"), vec![sym("shr"), sym("z"), 31]]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("fbip"), 0],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
                vec![sym("tailcall"), "rt_w1d_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
            ]
        ]
    ]], vec![
        sym("let"),
        vec![
            vec![sym("i0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("h0"), 5], 31]],
            vec![sym("i1"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("h"), 5], 31]]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("i0"), sym("i1")],
            vec![
                sym("if"),
                vec![sym("!="), sym("fbip"), 0],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
                vec![sym("tailcall"), "rt_w1d_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("fbip"), 0],
            vec![
                sym("tailcall"),
                "rt_w1d_fbip_map_put_root_split_do",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("slot_idx"),
                vec![sym("or"), sym("i0"), vec![sym("shl"), sym("i1"), 8]]
            ],
            vec![
                sym("tailcall"),
                "rt_w1d_map_put_root_split_do",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("slot_idx"),
                vec![sym("or"), sym("i0"), vec![sym("shl"), sym("i1"), 8]]
            ]
        ]
    ]]], vec![sym("routine"), "rt_w1d_map_put_root_ins", vec![
        vec![sym("m"), sym("val")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("slot_idx"), sym("i64")],
        vec![sym("nbmap"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![
            sym("rw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
            ]
        ],
        vec![
            sym("need"),
            sym("i64"),
            vec![
                sym("+"),
                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 8],
                56
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("u>"), vec![sym("+"), vec![sym("hp-get")], sym("need")], vec![sym("hl-get")]],
        vec![sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
    ], vec![sym("let*"), vec![
        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
    ], vec![sym("hp-set"), vec![sym("+"), sym("cur"), sym("need")]], vec![sym("store"), sym("i64"), sym("pp"), 0, 6152], vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")], vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")], vec![sym("store"), sym("i64"), sym("pp"), 32, sym("nbmap")], vec![
        sym("let*"),
        vec![
            vec![sym("hn_p"), sym("i64"), vec![sym("+"), sym("cur"), 24]],
            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("hn_p")]],
            vec![sym("new_totb"), sym("i64"), vec![sym("-"), sym("need"), 48]],
            vec![sym("pre_b"), sym("i64"), vec![sym("shl"), sym("slot_idx"), 3]],
            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("rw"), 5]]]
        ],
        vec![
            sym("store"),
            sym("i64"),
            sym("dp"),
            0,
            vec![sym("or"), vec![sym("shl"), sym("new_totb"), 8], 232]
        ],
        vec![
            sym("store"),
            sym("val"),
            sym("dp"),
            vec![sym("+"), 16, sym("pre_b")],
            vec![sym("i64->val"), vec![sym("+"), sym("cur"), 1]]
        ],
        vec![
            sym("let"),
            vec![vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("hn_p"), sym("new_totb")]]]],
            vec![sym("store"), sym("i64"), sym("np"), 0, 6312],
            vec![
                sym("store"),
                sym("i64"),
                sym("np"),
                8,
                vec![
                    sym("+"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 3],
                    1
                ]
            ],
            vec![sym("store"), sym("val"), sym("np"), 16, vec![sym("i64->val"), vec![sym("+"), sym("hn_p"), 5]]]
        ],
        vec![
            sym("if"),
            vec![sym(">"), sym("pre_b"), 0],
            vec![
                sym("if"),
                vec![sym(">"), sym("pre_b"), 32],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cd"), sym("ptr"), vec![sym("ptr+"), sym("dp"), 16]],
                        vec![sym("cs"), sym("ptr"), vec![sym("ptr+"), sym("sp"), 16]],
                        vec![sym("rem"), sym("i64"), sym("pre_b")]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("rem"), 32],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("cd"),
                            0,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("cd"),
                            16,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 16]
                        ],
                        vec![sym("set!"), sym("cd"), vec![sym("ptr+"), sym("cd"), 32]],
                        vec![sym("set!"), sym("cs"), vec![sym("ptr+"), sym("cs"), 32]],
                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 32]]
                    ],
                    vec![
                        sym("vstore"),
                        vec![sym("vec"), sym("i8"), 16],
                        sym("dp"),
                        vec![sym("-"), sym("pre_b"), 16],
                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("pre_b"), 16]]
                    ],
                    vec![
                        sym("vstore"),
                        vec![sym("vec"), sym("i8"), 16],
                        sym("dp"),
                        sym("pre_b"),
                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("pre_b"), 16],
                    vec![
                        sym("progn"),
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
                            sym("pre_b"),
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("sp"), 16]]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("tail_b"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("new_totb"), 24], sym("pre_b")]]],
            vec![
                sym("if"),
                vec![sym(">"), sym("tail_b"), 0],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("tail_b"), 32],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cd"), sym("ptr"), vec![sym("ptr+"), sym("dp"), vec![sym("+"), 24, sym("pre_b")]]],
                            vec![sym("cs"), sym("ptr"), vec![sym("ptr+"), sym("sp"), vec![sym("+"), 16, sym("pre_b")]]],
                            vec![sym("rem"), sym("i64"), sym("tail_b")]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("rem"), 32],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                16,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 16]
                            ],
                            vec![sym("set!"), sym("cd"), vec![sym("ptr+"), sym("cd"), 32]],
                            vec![sym("set!"), sym("cs"), vec![sym("ptr+"), sym("cs"), 32]],
                            vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 32]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            vec![sym("-"), sym("new_totb"), 32],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("new_totb"), 40]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            vec![sym("-"), sym("new_totb"), 16],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("new_totb"), 24]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("tail_b"), 16],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("cd"), sym("ptr"), vec![sym("ptr+"), sym("dp"), vec![sym("+"), 24, sym("pre_b")]]],
                                vec![sym("cs"), sym("ptr"), vec![sym("ptr+"), sym("sp"), vec![sym("+"), 16, sym("pre_b")]]]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                vec![sym("-"), sym("tail_b"), 16],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("tail_b"), 16]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("dp"),
                            vec![sym("+"), 24, sym("pre_b")],
                            vec![sym("load"), sym("i64"), sym("sp"), vec![sym("+"), 16, sym("pre_b")]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("ret"),
            vec![sym("i64->val"), vec![sym("+"), vec![sym("+"), sym("hn_p"), sym("new_totb")], 5]]
        ]
    ]]]]]
}

/// Part 18 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_root_upd` .. `rt_w1d_map_put_lvl2_upd` (3 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_18() -> Val {
    vec![vec![sym("routine"), "rt_w1d_map_put_root_upd", vec![
        vec![sym("m"), sym("val")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("slot_idx"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![
        sym("let*"),
        vec![
            vec![
                sym("rw"),
                sym("i64"),
                vec![
                    sym("val->i64"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                ]
            ],
            vec![
                sym("totb"),
                sym("i64"),
                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 8]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("u>"),
                vec![sym("+"), vec![sym("hp-get")], vec![sym("+"), sym("totb"), 48]],
                vec![sym("hl-get")]
            ],
            vec![sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), vec![sym("+"), sym("totb"), 48]]],
                vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
            ],
            vec![sym("hp-set"), sym("nxt")],
            vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
            vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")],
            vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hn_p"), sym("i64"), vec![sym("+"), sym("cur"), 24]],
                    vec![sym("cd"), sym("ptr"), vec![sym("i64->ptr"), sym("hn_p")]],
                    vec![
                        sym("cs"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![
                                sym("-"),
                                vec![
                                    sym("val->i64"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                                ],
                                5
                            ]
                        ]
                    ],
                    vec![sym("mp_new"), sym("i64"), vec![sym("+"), sym("hn_p"), sym("totb")]],
                    vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("mp_new")]]
                ],
                vec![sym("store"), sym("i64"), sym("np"), 0, 6312],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("np"),
                    8,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 3]
                ],
                vec![
                    sym("store"),
                    sym("val"),
                    sym("np"),
                    16,
                    vec![sym("i64->val"), vec![sym("or"), sym("hn_p"), 5]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("totb"), 64],
                    vec![
                        sym("let"),
                        vec![vec![sym("end64"), sym("i64"), vec![sym("-"), sym("mp_new"), 64]]],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("end64")],
                            0,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("totb"), 64]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("end64")],
                            16,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("totb"), 48]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("end64")],
                            32,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("totb"), 32]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("end64")],
                            48,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("totb"), 16]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), vec![sym("ptr->i64"), sym("cd")], sym("end64")],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                16,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 16]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                32,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 32]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                48,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 48]
                            ],
                            vec![sym("set!"), sym("cd"), vec![sym("ptr+"), sym("cd"), 64]],
                            vec![sym("set!"), sym("cs"), vec![sym("ptr+"), sym("cs"), 64]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("totb"), 32],
                        vec![
                            sym("progn"),
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                16,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 16]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                vec![sym("-"), sym("totb"), 32],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("totb"), 32]]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                vec![sym("-"), sym("totb"), 16],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("totb"), 16]]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                vec![sym("-"), sym("totb"), 16],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("totb"), 16]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("storex"),
                    sym("val"),
                    vec![sym("i64->ptr"), sym("hn_p")],
                    sym("slot_idx"),
                    8,
                    16,
                    vec![sym("i64->val"), vec![sym("or"), sym("cur"), 1]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("mp_new"), 5]]]
            ]
        ]
    ]], vec![
        sym("routine"),
        "rt_w1d_map_put_child_slow",
        vec![
            vec![sym("m"), sym("val")],
            vec![sym("k"), sym("val")],
            vec![sym("v"), sym("val")],
            vec![sym("h"), sym("i64")],
            vec![sym("r_slot"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("root"),
                    sym("val"),
                    vec![
                        sym("load"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                        16
                    ]
                ],
                vec![
                    sym("el"),
                    sym("val"),
                    vec![
                        sym("loadx"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("root")], 5]],
                        sym("r_slot"),
                        8,
                        16
                    ]
                ]
            ],
            vec![
                sym("let-mv"),
                vec![vec![sym("nc"), sym("val")], vec![sym("added"), sym("i64")]],
                vec![
                    sym("call"),
                    "rt_w1d_hnode_put",
                    sym("el"),
                    vec![sym("shr"), sym("h"), 5],
                    5,
                    sym("k"),
                    sym("v")
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("nc")], vec![sym("val->i64"), sym("el")]],
                    vec![sym("ret"), sym("m")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("root2"),
                            sym("val"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                                16
                            ]
                        ],
                        vec![
                            sym("nroot"),
                            sym("val"),
                            vec![sym("call"), "rt_w1d_hnode_replace", sym("root2"), sym("r_slot"), sym("nc")]
                        ],
                        vec![
                            sym("cnt"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                                8
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_map_alloc", vec![sym("+"), sym("cnt"), sym("added")], sym("nroot")]
                ]
            ]
        ]
    ], vec![sym("routine"), "rt_w1d_map_put_lvl2_upd", vec![
        vec![sym("m"), sym("val")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("slots"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![
            sym("rw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
            ]
        ],
        vec![
            sym("cw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![
                    sym("loadx"),
                    sym("val"),
                    vec![sym("i64->ptr"), sym("rw")],
                    vec![sym("and"), sym("slots"), 255],
                    8,
                    11
                ]
            ]
        ],
        vec![
            sym("need"),
            sym("i64"),
            vec![
                sym("+"),
                vec![
                    sym("+"),
                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 8],
                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], -5], 8]
                ],
                48
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("u>"), vec![sym("+"), vec![sym("hp-get")], sym("need")], vec![sym("hl-get")]],
        vec![sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
    ], vec![sym("let*"), vec![
        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
    ], vec![sym("hp-set"), vec![sym("+"), sym("cur"), sym("need")]], vec![sym("store"), sym("i64"), sym("pp"), 0, 6152], vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")], vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")], vec![
        sym("let*"),
        vec![
            vec![sym("ch_p"), sym("i64"), vec![sym("+"), sym("cur"), 24]],
            vec![
                sym("c_src"),
                sym("i64"),
                vec![
                    sym("-"),
                    vec![
                        sym("val->i64"),
                        vec![
                            sym("loadx"),
                            sym("val"),
                            vec![
                                sym("i64->ptr"),
                                vec![
                                    sym("val->i64"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                                ]
                            ],
                            vec![sym("and"), sym("slots"), 255],
                            8,
                            11
                        ]
                    ],
                    5
                ]
            ],
            vec![
                sym("c_totb"),
                sym("i64"),
                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c_src")], 0], 8]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("cd"), sym("ptr"), vec![sym("i64->ptr"), sym("ch_p")]],
                vec![sym("cs"), sym("ptr"), vec![sym("i64->ptr"), sym("c_src")]]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("c_totb"), 32],
                vec![
                    sym("let"),
                    vec![vec![sym("rem"), sym("i64"), sym("c_totb")]],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("rem"), 32],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("cd"),
                            0,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("cd"),
                            16,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 16]
                        ],
                        vec![sym("set!"), sym("cd"), vec![sym("ptr+"), sym("cd"), 32]],
                        vec![sym("set!"), sym("cs"), vec![sym("ptr+"), sym("cs"), 32]],
                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 32]]
                    ],
                    vec![
                        sym("vstore"),
                        vec![sym("vec"), sym("i8"), 16],
                        vec![sym("i64->ptr"), sym("ch_p")],
                        vec![sym("-"), sym("c_totb"), 32],
                        vec![
                            sym("vload"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("c_src")],
                            vec![sym("-"), sym("c_totb"), 32]
                        ]
                    ],
                    vec![
                        sym("vstore"),
                        vec![sym("vec"), sym("i8"), 16],
                        vec![sym("i64->ptr"), sym("ch_p")],
                        vec![sym("-"), sym("c_totb"), 16],
                        vec![
                            sym("vload"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("c_src")],
                            vec![sym("-"), sym("c_totb"), 16]
                        ]
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("vstore"),
                        vec![sym("vec"), sym("i8"), 16],
                        sym("cd"),
                        0,
                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                    ],
                    vec![
                        sym("vstore"),
                        vec![sym("vec"), sym("i8"), 16],
                        sym("cd"),
                        vec![sym("-"), sym("c_totb"), 16],
                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("c_totb"), 16]]
                    ]
                ]
            ]
        ],
        vec![
            sym("storex"),
            sym("val"),
            vec![sym("i64->ptr"), sym("ch_p")],
            vec![sym("shr"), sym("slots"), 8],
            8,
            16,
            vec![sym("i64->val"), vec![sym("-"), sym("ch_p"), 23]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("rt_p"), sym("i64"), vec![sym("+"), sym("ch_p"), sym("c_totb")]],
                vec![
                    sym("r_src"),
                    sym("i64"),
                    vec![
                        sym("-"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                        ],
                        5
                    ]
                ],
                vec![
                    sym("r_totb"),
                    sym("i64"),
                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r_src")], 0], 8]
                ],
                vec![sym("mp_new"), sym("i64"), vec![sym("+"), sym("rt_p"), sym("r_totb")]],
                vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("mp_new")]]
            ],
            vec![sym("store"), sym("i64"), sym("np"), 0, 6312],
            vec![
                sym("store"),
                sym("i64"),
                sym("np"),
                8,
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 3]
            ],
            vec![sym("store"), sym("val"), sym("np"), 16, vec![sym("i64->val"), vec![sym("+"), sym("rt_p"), 5]]],
            vec![
                sym("let"),
                vec![
                    vec![sym("rd"), sym("ptr"), vec![sym("i64->ptr"), sym("rt_p")]],
                    vec![sym("rs"), sym("ptr"), vec![sym("i64->ptr"), sym("r_src")]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("r_totb"), 32],
                    vec![
                        sym("let"),
                        vec![vec![sym("end32"), sym("i64"), vec![sym("-"), sym("mp_new"), 32]]],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("end32")],
                            0,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), vec![sym("-"), sym("r_totb"), 32]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("end32")],
                            16,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), vec![sym("-"), sym("r_totb"), 16]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), vec![sym("ptr->i64"), sym("rd")], sym("end32")],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("rd"),
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), 0]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("rd"),
                                16,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), 16]
                            ],
                            vec![sym("set!"), sym("rd"), vec![sym("ptr+"), sym("rd"), 32]],
                            vec![sym("set!"), sym("rs"), vec![sym("ptr+"), sym("rs"), 32]]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("rd"),
                            0,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), 0]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("rd"),
                            vec![sym("-"), sym("r_totb"), 16],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), vec![sym("-"), sym("r_totb"), 16]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("storex"),
                sym("val"),
                vec![sym("i64->ptr"), sym("rt_p")],
                vec![sym("and"), sym("slots"), 255],
                8,
                16,
                vec![sym("i64->val"), vec![sym("+"), sym("ch_p"), 5]]
            ],
            vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("mp_new"), 5]]]
        ]
    ]]]]]
}

/// Part 19 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_lvl2_ins`, verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_19() -> Val {
    vec![vec![sym("routine"), "rt_w1d_map_put_lvl2_ins", vec![
        vec![sym("m"), sym("val")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("slots"), sym("i64")],
        vec![sym("nbmap"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![
            sym("rw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
            ]
        ],
        vec![
            sym("cw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![
                    sym("loadx"),
                    sym("val"),
                    vec![sym("i64->ptr"), sym("rw")],
                    vec![sym("and"), sym("slots"), 255],
                    8,
                    11
                ]
            ]
        ],
        vec![
            sym("need"),
            sym("i64"),
            vec![
                sym("+"),
                vec![
                    sym("+"),
                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 8],
                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], -5], 8]
                ],
                56
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("u>"), vec![sym("+"), vec![sym("hp-get")], sym("need")], vec![sym("hl-get")]],
        vec![sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
    ], vec![sym("let*"), vec![
        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
    ], vec![sym("hp-set"), vec![sym("+"), sym("cur"), sym("need")]], vec![sym("store"), sym("i64"), sym("pp"), 0, 6152], vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")], vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")], vec![sym("store"), sym("i64"), sym("pp"), 32, sym("nbmap")], vec![
        sym("let*"),
        vec![
            vec![sym("ch_p"), sym("i64"), vec![sym("+"), sym("cur"), 24]],
            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("ch_p")]],
            vec![
                sym("c_src"),
                sym("i64"),
                vec![
                    sym("-"),
                    vec![
                        sym("val->i64"),
                        vec![
                            sym("loadx"),
                            sym("val"),
                            vec![
                                sym("i64->ptr"),
                                vec![
                                    sym("val->i64"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                                ]
                            ],
                            vec![sym("and"), sym("slots"), 255],
                            8,
                            11
                        ]
                    ],
                    5
                ]
            ],
            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("c_src")]],
            vec![sym("c_old"), sym("i64"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("sp"), 0], 8]],
            vec![sym("pre_b"), sym("i64"), vec![sym("shl"), vec![sym("shr"), sym("slots"), 8], 3]]
        ],
        vec![
            sym("store"),
            sym("i64"),
            sym("dp"),
            0,
            vec![sym("or"), vec![sym("shl"), vec![sym("+"), sym("c_old"), 8], 8], 232]
        ],
        vec![
            sym("store"),
            sym("val"),
            sym("dp"),
            vec![sym("+"), 16, sym("pre_b")],
            vec![sym("i64->val"), vec![sym("-"), sym("ch_p"), 23]]
        ],
        vec![
            sym("if"),
            vec![sym(">"), sym("pre_b"), 0],
            vec![
                sym("if"),
                vec![sym(">"), sym("pre_b"), 32],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cd"), sym("ptr"), vec![sym("ptr+"), sym("dp"), 16]],
                        vec![sym("cs"), sym("ptr"), vec![sym("ptr+"), sym("sp"), 16]],
                        vec![sym("rem"), sym("i64"), sym("pre_b")]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("rem"), 32],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("cd"),
                            0,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("cd"),
                            16,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 16]
                        ],
                        vec![sym("set!"), sym("cd"), vec![sym("ptr+"), sym("cd"), 32]],
                        vec![sym("set!"), sym("cs"), vec![sym("ptr+"), sym("cs"), 32]],
                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 32]]
                    ],
                    vec![
                        sym("vstore"),
                        vec![sym("vec"), sym("i8"), 16],
                        sym("dp"),
                        vec![sym("-"), sym("pre_b"), 16],
                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("pre_b"), 16]]
                    ],
                    vec![
                        sym("vstore"),
                        vec![sym("vec"), sym("i8"), 16],
                        sym("dp"),
                        sym("pre_b"),
                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("pre_b"), 16],
                    vec![
                        sym("progn"),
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
                            sym("pre_b"),
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("sp"), 16]]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("tail_b"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("c_old"), 16], sym("pre_b")]]],
            vec![
                sym("if"),
                vec![sym(">"), sym("tail_b"), 0],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("tail_b"), 32],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cd"), sym("ptr"), vec![sym("ptr+"), sym("dp"), vec![sym("+"), 24, sym("pre_b")]]],
                            vec![sym("cs"), sym("ptr"), vec![sym("ptr+"), sym("sp"), vec![sym("+"), 16, sym("pre_b")]]],
                            vec![sym("rem"), sym("i64"), sym("tail_b")]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("rem"), 32],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                16,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 16]
                            ],
                            vec![sym("set!"), sym("cd"), vec![sym("ptr+"), sym("cd"), 32]],
                            vec![sym("set!"), sym("cs"), vec![sym("ptr+"), sym("cs"), 32]],
                            vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 32]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            vec![sym("-"), sym("c_old"), 24],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("c_old"), 32]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            vec![sym("-"), sym("c_old"), 8],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("c_old"), 16]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("tail_b"), 16],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("cd"), sym("ptr"), vec![sym("ptr+"), sym("dp"), vec![sym("+"), 24, sym("pre_b")]]],
                                vec![sym("cs"), sym("ptr"), vec![sym("ptr+"), sym("sp"), vec![sym("+"), 16, sym("pre_b")]]]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                vec![sym("-"), sym("tail_b"), 16],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("tail_b"), 16]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("dp"),
                            vec![sym("+"), 24, sym("pre_b")],
                            vec![sym("load"), sym("i64"), sym("sp"), vec![sym("+"), 16, sym("pre_b")]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("rt_p"), sym("i64"), vec![sym("+"), sym("ch_p"), vec![sym("+"), sym("c_old"), 8]]],
                vec![
                    sym("r_src"),
                    sym("i64"),
                    vec![
                        sym("-"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                        ],
                        5
                    ]
                ],
                vec![
                    sym("r_totb"),
                    sym("i64"),
                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r_src")], 0], 8]
                ],
                vec![sym("mp_new"), sym("i64"), vec![sym("+"), sym("rt_p"), sym("r_totb")]],
                vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("mp_new")]]
            ],
            vec![sym("store"), sym("i64"), sym("np"), 0, 6312],
            vec![
                sym("store"),
                sym("i64"),
                sym("np"),
                8,
                vec![
                    sym("+"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 3],
                    1
                ]
            ],
            vec![sym("store"), sym("val"), sym("np"), 16, vec![sym("i64->val"), vec![sym("+"), sym("rt_p"), 5]]],
            vec![
                sym("let"),
                vec![
                    vec![sym("rd"), sym("ptr"), vec![sym("i64->ptr"), sym("rt_p")]],
                    vec![sym("rs"), sym("ptr"), vec![sym("i64->ptr"), sym("r_src")]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("r_totb"), 32],
                    vec![
                        sym("let"),
                        vec![vec![sym("end32"), sym("i64"), vec![sym("-"), sym("mp_new"), 32]]],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("end32")],
                            0,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), vec![sym("-"), sym("r_totb"), 32]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("end32")],
                            16,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), vec![sym("-"), sym("r_totb"), 16]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), vec![sym("ptr->i64"), sym("rd")], sym("end32")],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("rd"),
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), 0]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("rd"),
                                16,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), 16]
                            ],
                            vec![sym("set!"), sym("rd"), vec![sym("ptr+"), sym("rd"), 32]],
                            vec![sym("set!"), sym("rs"), vec![sym("ptr+"), sym("rs"), 32]]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("rd"),
                            0,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), 0]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("rd"),
                            vec![sym("-"), sym("r_totb"), 16],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), vec![sym("-"), sym("r_totb"), 16]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("storex"),
                sym("val"),
                vec![sym("i64->ptr"), sym("rt_p")],
                vec![sym("and"), sym("slots"), 255],
                8,
                16,
                vec![sym("i64->val"), vec![sym("+"), sym("ch_p"), 5]]
            ],
            vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("mp_new"), 5]]]
        ]
    ]]]]]
}

/// Part 20 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_lvl2_split_do` .. `rt_w1d_map_put_lvl2_split` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_20() -> Val {
    vec![vec![sym("routine"), "rt_w1d_map_put_lvl2_split_do", vec![
        vec![sym("m"), sym("val")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("slots"), sym("i64")],
        vec![sym("i01"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![
            sym("rw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
            ]
        ],
        vec![
            sym("cw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![
                    sym("loadx"),
                    sym("val"),
                    vec![sym("i64->ptr"), sym("rw")],
                    vec![sym("and"), sym("slots"), 255],
                    8,
                    11
                ]
            ]
        ],
        vec![
            sym("need"),
            sym("i64"),
            vec![
                sym("+"),
                vec![
                    sym("+"),
                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 8],
                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], -5], 8]
                ],
                80
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("u>"), vec![sym("+"), vec![sym("hp-get")], sym("need")], vec![sym("hl-get")]],
        vec![sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
    ], vec![sym("let*"), vec![
        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
    ], vec![sym("hp-set"), vec![sym("+"), sym("cur"), sym("need")]], vec![sym("store"), sym("i64"), sym("pp"), 0, 6152], vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")], vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")], vec![
        sym("let*"),
        vec![
            vec![sym("i0"), sym("i64"), vec![sym("and"), sym("i01"), 31]],
            vec![sym("i1"), sym("i64"), vec![sym("shr"), sym("i01"), 8]],
            vec![
                sym("bt"),
                sym("ptr"),
                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
            ],
            vec![
                sym("cbm"),
                sym("i64"),
                vec![
                    sym("or"),
                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("bt"), sym("i0"), 4, 0]],
                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("bt"), sym("i1"), 4, 0]]
                ]
            ],
            vec![
                sym("r_src"),
                sym("i64"),
                vec![
                    sym("-"),
                    vec![
                        sym("val->i64"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                    ],
                    5
                ]
            ],
            vec![
                sym("c_src"),
                sym("i64"),
                vec![
                    sym("-"),
                    vec![
                        sym("val->i64"),
                        vec![
                            sym("loadx"),
                            sym("val"),
                            vec![sym("i64->ptr"), sym("r_src")],
                            vec![sym("and"), sym("slots"), 255],
                            8,
                            16
                        ]
                    ],
                    5
                ]
            ],
            vec![
                sym("old_cel"),
                sym("val"),
                vec![
                    sym("loadx"),
                    sym("val"),
                    vec![sym("i64->ptr"), sym("c_src")],
                    vec![sym("shr"), sym("slots"), 8],
                    8,
                    16
                ]
            ],
            vec![sym("new_pr"), sym("val"), vec![sym("i64->val"), vec![sym("+"), sym("cur"), 1]]]
        ],
        vec![sym("store"), sym("i64"), sym("pp"), 24, 8424],
        vec![sym("store"), sym("i64"), sym("pp"), 32, sym("cbm")],
        vec![
            sym("if"),
            vec![sym("<"), sym("i0"), sym("i1")],
            vec![
                sym("progn"),
                vec![sym("store"), sym("val"), sym("pp"), 40, sym("old_cel")],
                vec![sym("store"), sym("val"), sym("pp"), 48, sym("new_pr")]
            ],
            vec![
                sym("progn"),
                vec![sym("store"), sym("val"), sym("pp"), 40, sym("new_pr")],
                vec![sym("store"), sym("val"), sym("pp"), 48, sym("old_cel")]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("ch_p"), sym("i64"), vec![sym("+"), sym("cur"), 56]],
                vec![
                    sym("c_totb"),
                    sym("i64"),
                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c_src")], 0], 8]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("cd"), sym("ptr"), vec![sym("i64->ptr"), sym("ch_p")]],
                    vec![sym("cs"), sym("ptr"), vec![sym("i64->ptr"), sym("c_src")]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("c_totb"), 32],
                    vec![
                        sym("let"),
                        vec![vec![sym("end32"), sym("i64"), vec![sym("+"), sym("ch_p"), vec![sym("-"), sym("c_totb"), 32]]]],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("end32")],
                            0,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("c_totb"), 32]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("i64->ptr"), sym("end32")],
                            16,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("c_totb"), 16]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), vec![sym("ptr->i64"), sym("cd")], sym("end32")],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("cd"),
                                16,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 16]
                            ],
                            vec![sym("set!"), sym("cd"), vec![sym("ptr+"), sym("cd"), 32]],
                            vec![sym("set!"), sym("cs"), vec![sym("ptr+"), sym("cs"), 32]]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("cd"),
                            0,
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), 0]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("cd"),
                            vec![sym("-"), sym("c_totb"), 16],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("c_totb"), 16]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("storex"),
                sym("val"),
                vec![sym("i64->ptr"), sym("ch_p")],
                vec![sym("shr"), sym("slots"), 8],
                8,
                16,
                vec![sym("i64->val"), vec![sym("+"), sym("cur"), 29]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rt_p"), sym("i64"), vec![sym("+"), sym("ch_p"), sym("c_totb")]],
                    vec![
                        sym("r_totb"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("r_src")], 0], 8]
                    ],
                    vec![sym("mp_new"), sym("i64"), vec![sym("+"), sym("rt_p"), sym("r_totb")]],
                    vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("mp_new")]]
                ],
                vec![sym("store"), sym("i64"), sym("np"), 0, 6312],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("np"),
                    8,
                    vec![
                        sym("+"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 3],
                        1
                    ]
                ],
                vec![sym("store"), sym("val"), sym("np"), 16, vec![sym("i64->val"), vec![sym("+"), sym("rt_p"), 5]]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("rd"), sym("ptr"), vec![sym("i64->ptr"), sym("rt_p")]],
                        vec![sym("rs"), sym("ptr"), vec![sym("i64->ptr"), sym("r_src")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("r_totb"), 32],
                        vec![
                            sym("let"),
                            vec![vec![sym("end32"), sym("i64"), vec![sym("-"), sym("mp_new"), 32]]],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                vec![sym("i64->ptr"), sym("end32")],
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), vec![sym("-"), sym("r_totb"), 32]]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                vec![sym("i64->ptr"), sym("end32")],
                                16,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), vec![sym("-"), sym("r_totb"), 16]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("u<"), vec![sym("ptr->i64"), sym("rd")], sym("end32")],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("rd"),
                                    0,
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), 0]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("rd"),
                                    16,
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), 16]
                                ],
                                vec![sym("set!"), sym("rd"), vec![sym("ptr+"), sym("rd"), 32]],
                                vec![sym("set!"), sym("rs"), vec![sym("ptr+"), sym("rs"), 32]]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("rd"),
                                0,
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), 0]
                            ],
                            vec![
                                sym("vstore"),
                                vec![sym("vec"), sym("i8"), 16],
                                sym("rd"),
                                vec![sym("-"), sym("r_totb"), 16],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("rs"), vec![sym("-"), sym("r_totb"), 16]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("storex"),
                    sym("val"),
                    vec![sym("i64->ptr"), sym("rt_p")],
                    vec![sym("and"), sym("slots"), 255],
                    8,
                    16,
                    vec![sym("i64->val"), vec![sym("+"), sym("ch_p"), 5]]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("mp_new"), 5]]]
            ]
        ]
    ]]]], vec![sym("routine"), "rt_w1d_map_put_lvl2_split", vec![
        vec![sym("m"), sym("val")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("h"), sym("i64")],
        vec![sym("sflag"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![sym("r_slot"), sym("i64"), vec![sym("and"), sym("sflag"), 255]],
        vec![sym("c_slot"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("sflag"), 8], 255]],
        vec![sym("fbip"), sym("i64"), vec![sym("and"), sym("sflag"), 65536]],
        vec![
            sym("rw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
            ]
        ],
        vec![
            sym("cw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("rw")], sym("r_slot"), 8, 11]
            ]
        ],
        vec![
            sym("cel"),
            sym("val"),
            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cw")], sym("c_slot"), 8, 11]
        ],
        vec![
            sym("pkw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("cel")]], 7]
            ]
        ],
        vec![sym("ptg"), sym("i64"), vec![sym("and"), sym("pkw"), 7]],
        vec![sym("h0"), sym("i64"), 0]
    ], vec![sym("if"), vec![sym("=="), sym("ptg"), 2], vec![
        sym("let"),
        vec![vec![sym("plen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6]]],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("u>"), sym("plen"), 32]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("fbip"), 0],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
                vec![
                    sym("tailcall"),
                    "rt_w1d_map_put_child_slow",
                    sym("m"),
                    sym("k"),
                    sym("v"),
                    sym("h"),
                    sym("r_slot")
                ]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("seed"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                ],
                vec![
                    sym("sn"),
                    sym("i64"),
                    vec![sym("*"), vec![sym("xor"), sym("seed"), sym("plen")], -1800455987208640293]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("plen"), 8],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("plen"), 16],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("a"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 14], sym("seed")]
                            ],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("plen"), 1, 6],
                                    sym("sn")
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h0"),
                            vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("a0"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 14], sym("seed")]
                            ],
                            vec![
                                sym("b0"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 22], sym("sn")]
                            ],
                            vec![
                                sym("h1"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("*"), sym("a0"), sym("b0")], vec![sym("umulh"), sym("a0"), sym("b0")]]
                            ],
                            vec![
                                sym("a1"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("plen"), 1, -2],
                                    sym("h1")
                                ]
                            ],
                            vec![
                                sym("b1"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("plen"), 1, 6],
                                    sym("sn")
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h0"),
                            vec![sym("xor"), vec![sym("*"), sym("a1"), sym("b1")], vec![sym("umulh"), sym("a1"), sym("b1")]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("plen"), 4],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("a"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], 14]],
                                    sym("seed")
                                ]
                            ],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], sym("plen"), 1, 10]
                                    ],
                                    sym("sn")
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h0"),
                            vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("plen"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("w"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], 14]],
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("shl"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], vec![sym("shr"), sym("plen"), 1], 1, 14]
                                                ],
                                                8
                                            ],
                                            vec![
                                                sym("shl"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("plen"), 1, 13]
                                                ],
                                                16
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("a"), sym("i64"), vec![sym("xor"), sym("w"), sym("seed")]]
                            ],
                            vec![
                                sym("set!"),
                                sym("h0"),
                                vec![sym("xor"), vec![sym("*"), sym("a"), sym("sn")], vec![sym("umulh"), sym("a"), sym("sn")]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h0"),
                            vec![sym("xor"), vec![sym("*"), sym("seed"), sym("sn")], vec![sym("umulh"), sym("seed"), sym("sn")]]
                        ]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("ptg"), 3],
        vec![sym("set!"), sym("h0"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 13]],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("ptg"), 0], vec![sym("=="), sym("ptg"), 7]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("seed"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                    ],
                    vec![sym("x"), sym("i64"), vec![sym("xor"), sym("pkw"), sym("seed")]],
                    vec![
                        sym("y"),
                        sym("i64"),
                        vec![sym("*"), vec![sym("xor"), sym("x"), vec![sym("shr"), sym("x"), 30]], -4658895280553007687]
                    ],
                    vec![
                        sym("z"),
                        sym("i64"),
                        vec![sym("*"), vec![sym("xor"), sym("y"), vec![sym("shr"), sym("y"), 27]], -7723592293110705685]
                    ]
                ],
                vec![sym("set!"), sym("h0"), vec![sym("xor"), sym("z"), vec![sym("shr"), sym("z"), 31]]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("fbip"), 0],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
                vec![
                    sym("tailcall"),
                    "rt_w1d_map_put_child_slow",
                    sym("m"),
                    sym("k"),
                    sym("v"),
                    sym("h"),
                    sym("r_slot")
                ]
            ]
        ]
    ]], vec![
        sym("let"),
        vec![
            vec![sym("i0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("h0"), 10], 31]],
            vec![sym("i1"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("h"), 10], 31]]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("i0"), sym("i1")],
            vec![
                sym("if"),
                vec![sym("!="), sym("fbip"), 0],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
                vec![
                    sym("tailcall"),
                    "rt_w1d_map_put_child_slow",
                    sym("m"),
                    sym("k"),
                    sym("v"),
                    sym("h"),
                    sym("r_slot")
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("fbip"), 0],
            vec![
                sym("tailcall"),
                "rt_w1d_fbip_map_put_lvl2_split_do",
                sym("m"),
                sym("k"),
                sym("v"),
                vec![sym("and"), sym("sflag"), 65535],
                vec![sym("or"), sym("i0"), vec![sym("shl"), sym("i1"), 8]]
            ],
            vec![
                sym("tailcall"),
                "rt_w1d_map_put_lvl2_split_do",
                sym("m"),
                sym("k"),
                sym("v"),
                vec![sym("and"), sym("sflag"), 65535],
                vec![sym("or"), sym("i0"), vec![sym("shl"), sym("i1"), 8]]
            ]
        ]
    ]]]]
}

/// Part 21 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_lvl2` .. `rt_w1d_map_put_str_lvl2` (6 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_21() -> Val {
    vec![vec![
        sym("routine"),
        "rt_w1d_map_put_lvl2",
        vec![
            vec![sym("m"), sym("val")],
            vec![sym("k"), sym("val")],
            vec![sym("v"), sym("val")],
            vec![sym("h"), sym("i64")],
            vec![sym("r_slot"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("root"),
                    sym("val"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                ],
                vec![
                    sym("el"),
                    sym("val"),
                    vec![
                        sym("loadx"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), sym("root")]],
                        sym("r_slot"),
                        8,
                        11
                    ]
                ],
                vec![
                    sym("cp"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el")], 5]]
                ],
                vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                vec![
                    sym("bit"),
                    sym("i64"),
                    vec![sym("shl"), 1, vec![sym("and"), vec![sym("shr"), sym("h"), 5], 31]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("c_slot"),
                            sym("i64"),
                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                        ]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_map_put_lvl2_ins",
                        sym("m"),
                        sym("k"),
                        sym("v"),
                        vec![sym("or"), sym("r_slot"), vec![sym("shl"), sym("c_slot"), 8]],
                        vec![sym("or"), sym("bm"), sym("bit")]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("c_slot"),
                        sym("i64"),
                        vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                    ],
                    vec![sym("cel"), sym("val"), vec![sym("loadx"), sym("val"), sym("cp"), sym("c_slot"), 8, 16]],
                    vec![sym("cew"), sym("i64"), vec![sym("val->i64"), sym("cel")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("cew"), 4], 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cew")], 7]],
                            vec![sym("val->i64"), sym("k")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cew")], 15]],
                                vec![sym("val->i64"), sym("v")]
                            ],
                            vec![sym("ret"), sym("m")],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_put_lvl2_upd",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                vec![sym("or"), sym("r_slot"), vec![sym("shl"), sym("c_slot"), 8]]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_map_put_lvl2_split",
                            sym("m"),
                            sym("k"),
                            sym("v"),
                            sym("h"),
                            vec![sym("or"), sym("r_slot"), vec![sym("shl"), sym("c_slot"), 8]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("tailcall"),
                "rt_w1d_map_put_child_slow",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("h"),
                sym("r_slot")
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_w1d_map_put_empty_slow",
        vec![vec![sym("h"), sym("i64")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("pr"), sym("val"), vec![sym("call"), "rt_b_cons", sym("k"), sym("v")]],
                vec![
                    sym("hn"),
                    sym("val"),
                    vec![
                        sym("call"),
                        "rt_w1d_hnode_mk1",
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("loadx"),
                                sym("i32"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]],
                                vec![sym("and"), sym("h"), 31],
                                4,
                                0
                            ]
                        ],
                        sym("pr")
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_w1d_map_alloc", 1, sym("hn")]
        ]
    ], vec![
        sym("routine"),
        "rt_w1d_map_put_h",
        vec![
            vec![sym("m"), sym("val")],
            vec![sym("k"), sym("val")],
            vec![sym("v"), sym("val")],
            vec![sym("h"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("root"),
                    sym("val"),
                    vec![
                        sym("load"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                        16
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("root")], 7],
                vec![sym("tailcall"), "rt_w1d_map_put_empty_slow", sym("h"), sym("k"), sym("v")]
            ],
            vec![
                sym("let-mv"),
                vec![vec![sym("nroot"), sym("val")], vec![sym("added"), sym("i64")]],
                vec![sym("call"), "rt_w1d_hnode_put", sym("root"), sym("h"), 0, sym("k"), sym("v")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("nroot")], vec![sym("val->i64"), sym("root")]],
                    vec![sym("ret"), sym("m")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cnt"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                                8
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_map_alloc", vec![sym("+"), sym("cnt"), sym("added")], sym("nroot")]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_w1d_map_put_slow",
        vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("h"), sym("i64"), vec![sym("call"), "rt_val_hash", sym("k")]]],
            vec![sym("tailcall"), "rt_w1d_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
        ]
    ], vec![sym("routine"), "rt_w1d_map_put_str_leaf_lvl2", vec![
        vec![sym("m"), sym("val")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("h"), sym("i64")],
        vec![sym("sflag"), sym("i64")],
        vec![sym("cel"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![sym("cew"), sym("i64"), vec![sym("val->i64"), sym("cel")]],
        vec![
            sym("pkw"),
            sym("i64"),
            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cew")], 7]]
        ],
        vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
        vec![sym("fbip"), sym("i64"), vec![sym("and"), sym("sflag"), 65536]]
    ], vec![sym("if"), vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("let"), vec![vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2],
        vec![
            sym("tailcall"),
            "rt_w1d_map_put_lvl2_split",
            sym("m"),
            sym("k"),
            sym("v"),
            sym("h"),
            sym("sflag")
        ]
    ], vec![sym("if"), vec![sym("u<="), sym("slen"), 32], vec![sym("progn"), vec![
        sym("if"),
        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("slen")],
        vec![
            sym("tailcall"),
            "rt_w1d_map_put_lvl2_split",
            sym("m"),
            sym("k"),
            sym("v"),
            sym("h"),
            sym("sflag")
        ]
    ], vec![
        sym("let"),
        vec![vec![sym("eq"), sym("i64"), 0]],
        vec![
            sym("if"),
            vec![sym(">="), sym("slen"), 8],
            vec![
                sym("if"),
                vec![sym("<="), sym("slen"), 16],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("or"),
                            vec![
                                sym("xor"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 14],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 14]
                            ],
                            vec![
                                sym("xor"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 6],
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6]
                            ]
                        ],
                        0
                    ],
                    vec![sym("set!"), sym("eq"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![
                                sym("or"),
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 14],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 14]
                                ],
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 22],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 22]
                                ]
                            ],
                            0
                        ],
                        vec![
                            sym("=="),
                            vec![
                                sym("or"),
                                vec![
                                    sym("xor"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, -2],
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, -2]
                                ],
                                vec![
                                    sym("xor"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 6],
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6]
                                ]
                            ],
                            0
                        ]
                    ],
                    vec![sym("set!"), sym("eq"), 1]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("slen"), 4],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("or"),
                            vec![
                                sym("xor"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], 14]],
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], 14]]
                            ],
                            vec![
                                sym("xor"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 10]
                                ],
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 10]
                                ]
                            ]
                        ],
                        0
                    ],
                    vec![sym("set!"), sym("eq"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("slen"), 0],
                        vec![
                            sym("=="),
                            vec![
                                sym("or"),
                                vec![
                                    sym("xor"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], 14]],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], 14]]
                                ],
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 13]],
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]]
                                    ],
                                    vec![
                                        sym("xor"),
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], vec![sym("shr"), sym("slen"), 1], 1, 14]],
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], vec![sym("shr"), sym("slen"), 1], 1, 14]]
                                    ]
                                ]
                            ],
                            0
                        ]
                    ],
                    vec![sym("set!"), sym("eq"), 1]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("eq"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cew")], 15]],
                        vec![sym("val->i64"), sym("v")]
                    ],
                    vec![sym("ret"), sym("m")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("fbip"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cel_i"), sym("i64"), vec![sym("-"), sym("cew"), 1]],
                            vec![sym("own_lo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 4]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u>="), sym("cel_i"), sym("own_lo")],
                                vec![sym("u<"), sym("cel_i"), vec![sym("tc-load"), sym("nursery-end")]]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("cel_i")], 8, sym("k")],
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("cel_i")], 16, sym("v")],
                                vec![sym("ret"), sym("m")]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_fbip_map_put_lvl2_upd",
                            sym("m"),
                            sym("k"),
                            sym("v"),
                            vec![sym("and"), sym("sflag"), 65535]
                        ]
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1d_map_put_lvl2_upd",
                    sym("m"),
                    sym("k"),
                    sym("v"),
                    vec![sym("and"), sym("sflag"), 65535]
                ]
            ],
            vec![
                sym("tailcall"),
                "rt_w1d_map_put_lvl2_split",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("h"),
                sym("sflag")
            ]
        ]
    ]]]]], vec![
        sym("if"),
        vec![sym("!="), sym("fbip"), 0],
        vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
        vec![
            sym("tailcall"),
            "rt_w1d_map_put_child_slow",
            sym("m"),
            sym("k"),
            sym("v"),
            sym("h"),
            vec![sym("and"), sym("sflag"), 255]
        ]
    ]]], vec![
        sym("routine"),
        "rt_w1d_map_put_str_lvl2",
        vec![
            vec![sym("m"), sym("val")],
            vec![sym("k"), sym("val")],
            vec![sym("v"), sym("val")],
            vec![sym("h"), sym("i64")],
            vec![sym("r_slot"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("root"),
                    sym("val"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                ],
                vec![
                    sym("el"),
                    sym("val"),
                    vec![
                        sym("loadx"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), sym("root")]],
                        sym("r_slot"),
                        8,
                        11
                    ]
                ],
                vec![
                    sym("cp"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el")], 5]]
                ],
                vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                vec![
                    sym("bit"),
                    sym("i64"),
                    vec![sym("shl"), 1, vec![sym("and"), vec![sym("shr"), sym("h"), 5], 31]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("c_slot"),
                            sym("i64"),
                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                        ]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_map_put_lvl2_ins",
                        sym("m"),
                        sym("k"),
                        sym("v"),
                        vec![sym("or"), sym("r_slot"), vec![sym("shl"), sym("c_slot"), 8]],
                        vec![sym("or"), sym("bm"), sym("bit")]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("c_slot"),
                        sym("i64"),
                        vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                    ],
                    vec![sym("cel"), sym("val"), vec![sym("loadx"), sym("val"), sym("cp"), sym("c_slot"), 8, 16]],
                    vec![sym("cew"), sym("i64"), vec![sym("val->i64"), sym("cel")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("cew"), 4], 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cew")], 7]],
                            vec![sym("val->i64"), sym("k")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cew")], 15]],
                                vec![sym("val->i64"), sym("v")]
                            ],
                            vec![sym("ret"), sym("m")],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_put_lvl2_upd",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                vec![sym("or"), sym("r_slot"), vec![sym("shl"), sym("c_slot"), 8]]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_map_put_str_leaf_lvl2",
                            sym("m"),
                            sym("k"),
                            sym("v"),
                            sym("h"),
                            vec![sym("or"), sym("r_slot"), vec![sym("shl"), sym("c_slot"), 8]],
                            sym("cel")
                        ]
                    ]
                ]
            ],
            vec![
                sym("tailcall"),
                "rt_w1d_map_put_child_slow",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("h"),
                sym("r_slot")
            ]
        ]
    ]]
}

/// Part 22 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_str_leaf_root` .. `rt_w1d_map_put_str_mid` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_22() -> Val {
    vec![vec![sym("routine"), "rt_w1d_map_put_str_leaf_root", vec![
        vec![sym("m"), sym("val")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("h"), sym("i64")],
        vec![sym("sflag"), sym("i64")],
        vec![sym("el"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]],
        vec![
            sym("pkw"),
            sym("i64"),
            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]]
        ],
        vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
        vec![sym("fbip"), sym("i64"), vec![sym("and"), sym("sflag"), 65536]]
    ], vec![sym("if"), vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2], vec![sym("let"), vec![vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2],
        vec![
            sym("tailcall"),
            "rt_w1d_map_put_root_split",
            sym("m"),
            sym("k"),
            sym("v"),
            sym("h"),
            sym("sflag")
        ]
    ], vec![sym("if"), vec![sym("u<="), sym("slen"), 32], vec![sym("progn"), vec![
        sym("if"),
        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("slen")],
        vec![
            sym("tailcall"),
            "rt_w1d_map_put_root_split",
            sym("m"),
            sym("k"),
            sym("v"),
            sym("h"),
            sym("sflag")
        ]
    ], vec![
        sym("let"),
        vec![vec![sym("eq"), sym("i64"), 0]],
        vec![
            sym("if"),
            vec![sym(">="), sym("slen"), 8],
            vec![
                sym("if"),
                vec![sym("<="), sym("slen"), 16],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("or"),
                            vec![
                                sym("xor"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 14],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 14]
                            ],
                            vec![
                                sym("xor"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 6],
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6]
                            ]
                        ],
                        0
                    ],
                    vec![sym("set!"), sym("eq"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![
                                sym("or"),
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 14],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 14]
                                ],
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 22],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 22]
                                ]
                            ],
                            0
                        ],
                        vec![
                            sym("=="),
                            vec![
                                sym("or"),
                                vec![
                                    sym("xor"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, -2],
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, -2]
                                ],
                                vec![
                                    sym("xor"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 6],
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6]
                                ]
                            ],
                            0
                        ]
                    ],
                    vec![sym("set!"), sym("eq"), 1]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("slen"), 4],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("or"),
                            vec![
                                sym("xor"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], 14]],
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], 14]]
                            ],
                            vec![
                                sym("xor"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 10]
                                ],
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 10]
                                ]
                            ]
                        ],
                        0
                    ],
                    vec![sym("set!"), sym("eq"), 1]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("slen"), 0],
                        vec![
                            sym("=="),
                            vec![
                                sym("or"),
                                vec![
                                    sym("xor"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], 14]],
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], 14]]
                                ],
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 13]],
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]]
                                    ],
                                    vec![
                                        sym("xor"),
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], vec![sym("shr"), sym("slen"), 1], 1, 14]],
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], vec![sym("shr"), sym("slen"), 1], 1, 14]]
                                    ]
                                ]
                            ],
                            0
                        ]
                    ],
                    vec![sym("set!"), sym("eq"), 1]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("eq"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]],
                        vec![sym("val->i64"), sym("v")]
                    ],
                    vec![sym("ret"), sym("m")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("fbip"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("el_i"), sym("i64"), vec![sym("-"), sym("ew"), 1]],
                            vec![sym("own_lo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 4]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u>="), sym("el_i"), sym("own_lo")],
                                vec![sym("u<"), sym("el_i"), vec![sym("tc-load"), sym("nursery-end")]]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("el_i")], 8, sym("k")],
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("el_i")], 16, sym("v")],
                                vec![sym("ret"), sym("m")]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_fbip_map_put_root_upd",
                            sym("m"),
                            sym("k"),
                            sym("v"),
                            vec![sym("and"), sym("sflag"), 31]
                        ]
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1d_map_put_root_upd",
                    sym("m"),
                    sym("k"),
                    sym("v"),
                    vec![sym("and"), sym("sflag"), 31]
                ]
            ],
            vec![
                sym("tailcall"),
                "rt_w1d_map_put_root_split",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("h"),
                sym("sflag")
            ]
        ]
    ]]]]], vec![
        sym("if"),
        vec![sym("!="), sym("fbip"), 0],
        vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
        vec![sym("tailcall"), "rt_w1d_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
    ]]], vec![
        sym("routine"),
        "rt_w1d_map_put_str_h",
        vec![
            vec![sym("m"), sym("val")],
            vec![sym("k"), sym("val")],
            vec![sym("v"), sym("val")],
            vec![sym("h"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("root"),
                    sym("val"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("bt"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("root")], 7],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 72]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
                            vec![
                                sym("progn"),
                                vec![sym("hp-set"), sym("nxt")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("p0"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                                    vec![sym("store"), sym("i64"), sym("p0"), 0, 6152],
                                    vec![sym("store"), sym("val"), sym("p0"), 8, sym("k")],
                                    vec![sym("store"), sym("val"), sym("p0"), 16, sym("v")],
                                    vec![sym("store"), sym("i64"), sym("p0"), 24, 6376],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("p0"),
                                        32,
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                        ]
                                    ],
                                    vec![sym("store"), sym("val"), sym("p0"), 40, vec![sym("i64->val"), vec![sym("or"), sym("cur"), 1]]],
                                    vec![sym("store"), sym("i64"), sym("p0"), 48, 6312],
                                    vec![sym("store"), sym("i64"), sym("p0"), 56, 1],
                                    vec![
                                        sym("store"),
                                        sym("val"),
                                        sym("p0"),
                                        64,
                                        vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("cur"), 24], 5]]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("cur"), 48], 5]]]
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_map_put_empty_slow", sym("h"), sym("k"), sym("v")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("cp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("root")], 5]]
                        ],
                        vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                        vec![
                            sym("bit"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                            ]
                        ],
                        vec![
                            sym("slot_idx"),
                            sym("i64"),
                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_map_put_root_ins",
                            sym("m"),
                            sym("k"),
                            sym("v"),
                            sym("slot_idx"),
                            vec![sym("or"), sym("bm"), sym("bit")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("el"), sym("val"), vec![sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8, 16]],
                            vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_put_str_lvl2",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                sym("h"),
                                sym("slot_idx")
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                vec![sym("val->i64"), sym("k")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]],
                                    vec![sym("val->i64"), sym("v")]
                                ],
                                vec![sym("ret"), sym("m")],
                                vec![sym("tailcall"), "rt_w1d_map_put_root_upd", sym("m"), sym("k"), sym("v"), sym("slot_idx")]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_put_str_leaf_root",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                sym("h"),
                                sym("slot_idx"),
                                sym("el")
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_w1d_map_put_str_long",
        vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                vec![
                    sym("h"),
                    sym("i64"),
                    vec![
                        sym("call"),
                        "rt_w1d_hash_bytes",
                        vec![sym("+"), sym("kw"), 14],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_w1d_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
        ]
    ], vec![
        sym("routine"),
        "rt_w1d_map_put_str_mid",
        vec![
            vec![sym("m"), sym("val")],
            vec![sym("k"), sym("val")],
            vec![sym("v"), sym("val")],
            vec![sym("slen"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                vec![
                    sym("seed"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                ],
                vec![
                    sym("sn"),
                    sym("i64"),
                    vec![sym("*"), vec![sym("xor"), sym("seed"), sym("slen")], -1800455987208640293]
                ],
                vec![
                    sym("a0"),
                    sym("i64"),
                    vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 14], sym("seed")]
                ],
                vec![
                    sym("b0"),
                    sym("i64"),
                    vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 22], sym("sn")]
                ],
                vec![
                    sym("h0"),
                    sym("i64"),
                    vec![sym("xor"), vec![sym("*"), sym("a0"), sym("b0")], vec![sym("umulh"), sym("a0"), sym("b0")]]
                ],
                vec![
                    sym("a1"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, -2],
                        sym("h0")
                    ]
                ],
                vec![
                    sym("b1"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6],
                        sym("sn")
                    ]
                ],
                vec![
                    sym("h"),
                    sym("i64"),
                    vec![sym("xor"), vec![sym("*"), sym("a1"), sym("b1")], vec![sym("umulh"), sym("a1"), sym("b1")]]
                ]
            ],
            vec![sym("tailcall"), "rt_w1d_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
        ]
    ]]
}

/// Part 23 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_map_put_str` .. `rt_w1d_map_put_unchecked` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_23() -> Val {
    vec![vec![
        sym("routine"),
        "rt_w1d_map_put_str",
        vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
            vec![sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]
            ],
            vec![
                sym("if"),
                vec![sym("u>"), sym("slen"), 16],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("slen"), 32],
                    vec![sym("tailcall"), "rt_w1d_map_put_str_mid", sym("m"), sym("k"), sym("v"), sym("slen")],
                    vec![sym("tailcall"), "rt_w1d_map_put_str_long", sym("m"), sym("k"), sym("v")]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("seed"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                    ],
                    vec![
                        sym("sn"),
                        sym("i64"),
                        vec![sym("*"), vec![sym("xor"), sym("seed"), sym("slen")], -1800455987208640293]
                    ],
                    vec![sym("h"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("slen"), 8],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("a"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 14], sym("seed")]
                            ],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6],
                                    sym("sn")
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("slen"), 4],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("a"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], 14]],
                                        sym("seed")
                                    ]
                                ],
                                vec![
                                    sym("b"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 10]
                                        ],
                                        sym("sn")
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("h"),
                                vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("slen"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("w"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], 14]],
                                            vec![
                                                sym("or"),
                                                vec![
                                                    sym("shl"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("loadx"),
                                                            sym("i8"),
                                                            vec![sym("i64->ptr"), sym("kw")],
                                                            vec![sym("shr"), sym("slen"), 1],
                                                            1,
                                                            14
                                                        ]
                                                    ],
                                                    8
                                                ],
                                                vec![
                                                    sym("shl"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("a"), sym("i64"), vec![sym("xor"), sym("w"), sym("seed")]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("h"),
                                    vec![sym("xor"), vec![sym("*"), sym("a"), sym("sn")], vec![sym("umulh"), sym("a"), sym("sn")]]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("h"),
                                vec![sym("xor"), vec![sym("*"), sym("seed"), sym("sn")], vec![sym("umulh"), sym("seed"), sym("sn")]]
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
            ]
        ]
    ], vec![sym("routine"), "rt_w1d_map_put_unchecked", vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![
        sym("let*"),
        vec![
            vec![
                sym("mp"),
                sym("ptr"),
                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]]
            ],
            vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
            vec![sym("tg"), sym("i64"), vec![sym("and"), sym("kw"), 7]],
            vec![sym("h"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 2],
            vec![sym("tailcall"), "rt_w1d_map_put_str", sym("m"), sym("k"), sym("v")]
        ],
        vec![
            sym("let"),
            vec![vec![sym("root"), sym("val"), vec![sym("load"), sym("val"), sym("mp"), 16]]],
            vec![
                sym("if"),
                vec![sym("u<="), vec![sym("and"), vec![sym("+"), sym("kw"), 1], 7], 1],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("seed"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                        ],
                        vec![sym("x"), sym("i64"), vec![sym("xor"), sym("kw"), sym("seed")]],
                        vec![
                            sym("y"),
                            sym("i64"),
                            vec![sym("*"), vec![sym("xor"), sym("x"), vec![sym("shr"), sym("x"), 30]], -4658895280553007687]
                        ],
                        vec![
                            sym("z"),
                            sym("i64"),
                            vec![sym("*"), vec![sym("xor"), sym("y"), vec![sym("shr"), sym("y"), 27]], -7723592293110705685]
                        ]
                    ],
                    vec![sym("set!"), sym("h"), vec![sym("xor"), sym("z"), vec![sym("shr"), sym("z"), 31]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 3],
                    vec![sym("set!"), sym("h"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 13]],
                    vec![sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("bt"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("root")], 7],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 72]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
                            vec![
                                sym("progn"),
                                vec![sym("hp-set"), sym("nxt")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("p0"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                                    vec![sym("store"), sym("i64"), sym("p0"), 0, 6152],
                                    vec![sym("store"), sym("val"), sym("p0"), 8, sym("k")],
                                    vec![sym("store"), sym("val"), sym("p0"), 16, sym("v")],
                                    vec![sym("store"), sym("i64"), sym("p0"), 24, 6376],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("p0"),
                                        32,
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                        ]
                                    ],
                                    vec![sym("store"), sym("val"), sym("p0"), 40, vec![sym("i64->val"), vec![sym("or"), sym("cur"), 1]]],
                                    vec![sym("store"), sym("i64"), sym("p0"), 48, 6312],
                                    vec![sym("store"), sym("i64"), sym("p0"), 56, 1],
                                    vec![
                                        sym("store"),
                                        sym("val"),
                                        sym("p0"),
                                        64,
                                        vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("cur"), 24], 5]]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("cur"), 48], 5]]]
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_map_put_empty_slow", sym("h"), sym("k"), sym("v")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("cp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("root")], 5]]
                        ],
                        vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                        vec![
                            sym("bit"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                            ]
                        ],
                        vec![
                            sym("slot_idx"),
                            sym("i64"),
                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_map_put_root_ins",
                            sym("m"),
                            sym("k"),
                            sym("v"),
                            sym("slot_idx"),
                            vec![sym("or"), sym("bm"), sym("bit")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("el"), sym("val"), vec![sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8, 16]],
                            vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_put_lvl2",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                sym("h"),
                                sym("slot_idx")
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                sym("kw")
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]],
                                    vec![sym("val->i64"), sym("v")]
                                ],
                                vec![sym("ret"), sym("m")],
                                vec![sym("tailcall"), "rt_w1d_map_put_root_upd", sym("m"), sym("k"), sym("v"), sym("slot_idx")]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_put_root_split",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                sym("h"),
                                sym("slot_idx")
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]
}

/// Part 24 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_b_map_put`, verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_24() -> Val {
    vec![vec![sym("routine"), "rt_b_map_put", vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("m")]]], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
        vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
    ], vec![sym("let"), vec![vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]]], vec![
        sym("if"),
        vec![sym("!="), vec![sym("load"), sym("i64"), sym("mp"), 0], 6312],
        vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
            vec![sym("tg"), sym("i64"), vec![sym("and"), sym("kw"), 7]],
            vec![sym("h"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 2],
            vec![sym("tailcall"), "rt_w1d_map_put_str", sym("m"), sym("k"), sym("v")]
        ],
        vec![
            sym("let"),
            vec![vec![sym("root"), sym("val"), vec![sym("load"), sym("val"), sym("mp"), 16]]],
            vec![
                sym("if"),
                vec![sym("u<="), vec![sym("and"), vec![sym("+"), sym("kw"), 1], 7], 1],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("seed"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                        ],
                        vec![sym("x"), sym("i64"), vec![sym("xor"), sym("kw"), sym("seed")]],
                        vec![
                            sym("y"),
                            sym("i64"),
                            vec![sym("*"), vec![sym("xor"), sym("x"), vec![sym("shr"), sym("x"), 30]], -4658895280553007687]
                        ],
                        vec![
                            sym("z"),
                            sym("i64"),
                            vec![sym("*"), vec![sym("xor"), sym("y"), vec![sym("shr"), sym("y"), 27]], -7723592293110705685]
                        ]
                    ],
                    vec![sym("set!"), sym("h"), vec![sym("xor"), sym("z"), vec![sym("shr"), sym("z"), 31]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 3],
                    vec![sym("set!"), sym("h"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 13]],
                    vec![sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("bt"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("root")], 7],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 72]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
                            vec![
                                sym("progn"),
                                vec![sym("hp-set"), sym("nxt")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("p0"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                                    vec![sym("store"), sym("i64"), sym("p0"), 0, 6152],
                                    vec![sym("store"), sym("val"), sym("p0"), 8, sym("k")],
                                    vec![sym("store"), sym("val"), sym("p0"), 16, sym("v")],
                                    vec![sym("store"), sym("i64"), sym("p0"), 24, 6376],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("p0"),
                                        32,
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                        ]
                                    ],
                                    vec![sym("store"), sym("val"), sym("p0"), 40, vec![sym("i64->val"), vec![sym("or"), sym("cur"), 1]]],
                                    vec![sym("store"), sym("i64"), sym("p0"), 48, 6312],
                                    vec![sym("store"), sym("i64"), sym("p0"), 56, 1],
                                    vec![
                                        sym("store"),
                                        sym("val"),
                                        sym("p0"),
                                        64,
                                        vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("cur"), 24], 5]]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("cur"), 48], 5]]]
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_map_put_empty_slow", sym("h"), sym("k"), sym("v")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("cp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("root")], 5]]
                        ],
                        vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                        vec![
                            sym("bit"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                            ]
                        ],
                        vec![
                            sym("slot_idx"),
                            sym("i64"),
                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_map_put_root_ins",
                            sym("m"),
                            sym("k"),
                            sym("v"),
                            sym("slot_idx"),
                            vec![sym("or"), sym("bm"), sym("bit")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("el"), sym("val"), vec![sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8, 16]],
                            vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_put_lvl2",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                sym("h"),
                                sym("slot_idx")
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                sym("kw")
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]],
                                    vec![sym("val->i64"), sym("v")]
                                ],
                                vec![sym("ret"), sym("m")],
                                vec![sym("tailcall"), "rt_w1d_map_put_root_upd", sym("m"), sym("k"), sym("v"), sym("slot_idx")]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_put_root_split",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                sym("h"),
                                sym("slot_idx")
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]]]
}

/// Cold collision-bucket helper for `rt_w1d_fbip_hnode_put` (depth 65), kept out of the hot trie-node frame.
// local
fn xa_air_rt_w1d_fbip_hnode_put_coll_form() -> Val {
    vec![
        sym("routine"),
        "rt_w1d_fbip_hnode_put_coll",
        vec![
            vec![sym("hn"), sym("val")],
            vec![sym("k"), sym("val")],
            vec![sym("v"), sym("val")],
            vec![sym("own_lo"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val"), sym("i64")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("hdr"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                        0
                    ]
                ],
                vec![
                    sym("ns"),
                    sym("i64"),
                    vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 16], 3]
                ],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("ns")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("pr"),
                            sym("val"),
                            vec![
                                sym("loadx"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                sym("i"),
                                8,
                                16
                            ]
                        ],
                        vec![
                            sym("pk"),
                            sym("val"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pr")], 1]],
                                8
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_w1d_key_eq", sym("pk"), sym("k")], 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("pv"),
                                    sym("val"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pr")], 1]],
                                        16
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("val->i64"), sym("pv")], vec![sym("val->i64"), sym("v")]],
                                vec![sym("ret"), sym("hn"), 0]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("ns0"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                                    vec![sym("ab0"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                                    vec![sym("ne0"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                                    vec![
                                        sym("lo0a"),
                                        sym("i64"),
                                        vec![sym("select"), vec![sym("u<"), sym("ns0"), sym("ab0")], sym("ab0"), sym("ns0")]
                                    ],
                                    vec![
                                        sym("lo0"),
                                        sym("i64"),
                                        vec![sym("select"), vec![sym("u<"), sym("lo0a"), sym("own_lo")], sym("own_lo"), sym("lo0a")]
                                    ],
                                    vec![sym("pr_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("pr")], 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>="), sym("pr_i"), sym("lo0")],
                                        vec![sym("u<"), sym("pr_i"), sym("ne0")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("val->i64"), sym("pk")], vec![sym("val->i64"), sym("k")]],
                                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("pr_i")], 8, sym("k")]
                                        ],
                                        vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("pr_i")], 16, sym("v")],
                                        vec![sym("ret"), sym("hn"), 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("npr"), sym("val"), vec![sym("call"), "rt_b_cons", sym("k"), sym("v")]],
                                    vec![sym("ns1"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                                    vec![sym("ab1"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                                    vec![sym("ne1"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                                    vec![
                                        sym("lo1a"),
                                        sym("i64"),
                                        vec![sym("select"), vec![sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
                                    ],
                                    vec![
                                        sym("lo1"),
                                        sym("i64"),
                                        vec![sym("select"), vec![sym("u<"), sym("lo1a"), sym("own_lo")], sym("own_lo"), sym("lo1a")]
                                    ],
                                    vec![sym("hn_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>="), sym("hn_i"), sym("lo1")],
                                        vec![sym("u<"), sym("hn_i"), sym("ne1")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("storex"), sym("val"), vec![sym("i64->ptr"), sym("hn_i")], sym("i"), 8, 16, sym("npr")],
                                        vec![sym("ret"), sym("hn"), 0]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("nhn"),
                                            sym("val"),
                                            vec![sym("call"), "rt_w1d_hnode_replace", sym("hn"), sym("i"), sym("npr")]
                                        ]
                                    ],
                                    vec![sym("ret"), sym("nhn"), 0]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("nhn"),
                        sym("val"),
                        vec![sym("call"), "rt_w1d_hnode_insert_kv", sym("hn"), sym("ns"), 4294967296, sym("k"), sym("v")]
                    ]
                ],
                vec![sym("ret"), sym("nhn"), 1]
            ]
        ]
    ]
}

/// Hot trie-node routine `rt_w1d_fbip_hnode_put` for depth >= 2 and non-owned FBIP updates (under 150 LOC cap).
// local
fn xa_air_rt_w1d_fbip_hnode_put_form() -> Val {
    vec![sym("routine"), "rt_w1d_fbip_hnode_put", vec![
        vec![sym("hn"), sym("val")],
        vec![sym("h_rem"), sym("i64")],
        vec![sym("depth"), sym("i64")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("own_lo"), sym("i64")]
    ], sym("->"), vec![sym("val"), sym("i64")], vec![sym("let"), vec![
        vec![
            sym("bm"),
            sym("i64"),
            vec![
                sym("load"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                8
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
        vec![sym("tailcall"), "rt_w1d_fbip_hnode_put_coll", sym("hn"), sym("k"), sym("v"), sym("own_lo")]
    ], vec![sym("let*"), vec![
        vec![
            sym("bit"),
            sym("i64"),
            vec![
                sym("zext"),
                sym("i64"),
                vec![
                    sym("loadx"),
                    sym("i32"),
                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]],
                    vec![sym("and"), sym("h_rem"), 31],
                    4,
                    0
                ]
            ]
        ],
        vec![
            sym("slot_idx"),
            sym("i64"),
            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("nhn"),
                    sym("val"),
                    vec![
                        sym("call"),
                        "rt_w1d_hnode_insert_kv",
                        sym("hn"),
                        sym("slot_idx"),
                        vec![sym("or"), sym("bm"), sym("bit")],
                        sym("k"),
                        sym("v")
                    ]
                ]
            ],
            vec![sym("ret"), sym("nhn"), 1]
        ]
    ], vec![sym("let*"), vec![
        vec![
            sym("el"),
            sym("val"),
            vec![
                sym("loadx"),
                sym("val"),
                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                sym("slot_idx"),
                8,
                16
            ]
        ],
        vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
        vec![
            sym("let-mv"),
            vec![vec![sym("nc"), sym("val")], vec![sym("added"), sym("i64")]],
            vec![
                sym("call"),
                "rt_w1d_fbip_hnode_put",
                sym("el"),
                vec![sym("shr"), sym("h_rem"), 5],
                vec![sym("+"), sym("depth"), 5],
                sym("k"),
                sym("v"),
                sym("own_lo")
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("nc")], vec![sym("val->i64"), sym("el")]],
                vec![sym("ret"), sym("hn"), sym("added")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ns1"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ab1"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                    vec![sym("ne1"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![
                        sym("lo1a"),
                        sym("i64"),
                        vec![sym("select"), vec![sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
                    ],
                    vec![
                        sym("lo1"),
                        sym("i64"),
                        vec![sym("select"), vec![sym("u<"), sym("lo1a"), sym("own_lo")], sym("own_lo"), sym("lo1a")]
                    ],
                    vec![sym("hn_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u>="), sym("hn_i"), sym("lo1")],
                        vec![sym("u<"), sym("hn_i"), sym("ne1")]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("storex"),
                            sym("val"),
                            vec![sym("i64->ptr"), sym("hn_i")],
                            sym("slot_idx"),
                            8,
                            16,
                            sym("nc")
                        ],
                        vec![sym("ret"), sym("hn"), sym("added")]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("nhn"),
                        sym("val"),
                        vec![sym("call"), "rt_w1d_hnode_replace", sym("hn"), sym("slot_idx"), sym("nc")]
                    ]
                ],
                vec![sym("ret"), sym("nhn"), sym("added")]
            ]
        ]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("pk"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
            vec![sym("pkw"), sym("i64"), vec![sym("val->i64"), sym("pk")]],
            vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
            vec![sym("ktg"), sym("i64"), vec![sym("and"), sym("kw"), 7]],
            vec![sym("matched"), sym("i64"), 0],
            vec![sym("h_old"), sym("i64"), 0],
            vec![sym("have_h"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("=="), sym("ktg"), 3],
                vec![sym("=="), sym("ktg"), 0],
                vec![sym("=="), sym("ktg"), 7]
            ],
            vec![sym("if"), vec![sym("=="), sym("pkw"), sym("kw")], vec![sym("set!"), sym("matched"), 1]],
            vec![
                sym("if"),
                vec![sym("=="), sym("ktg"), 2],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("pkw"), sym("kw")],
                    vec![sym("set!"), sym("matched"), 1],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("pkw"), 7], 2],
                        vec![
                            sym("let"),
                            vec![vec![sym("kl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                vec![
                                    sym("set!"),
                                    sym("matched"),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_eq_bytes_raw",
                                        vec![sym("+"), sym("pkw"), 14],
                                        sym("kl"),
                                        vec![sym("+"), sym("kw"), 14],
                                        sym("kl")
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("matched"),
                    vec![sym("call"), "rt_w1d_key_eq_rem", sym("pk"), sym("k"), 1025, -1]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("matched"), 1],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("pv"),
                        sym("val"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el")], 1]],
                            16
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("pv")], vec![sym("val->i64"), sym("v")]],
                    vec![sym("ret"), sym("hn"), 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ns0"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                        vec![sym("ab0"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                        vec![sym("ne0"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                        vec![
                            sym("lo0a"),
                            sym("i64"),
                            vec![sym("select"), vec![sym("u<"), sym("ns0"), sym("ab0")], sym("ab0"), sym("ns0")]
                        ],
                        vec![
                            sym("lo0"),
                            sym("i64"),
                            vec![sym("select"), vec![sym("u<"), sym("lo0a"), sym("own_lo")], sym("own_lo"), sym("lo0a")]
                        ],
                        vec![sym("el_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("el")], 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u>="), sym("el_i"), sym("lo0")],
                            vec![sym("u<"), sym("el_i"), sym("ne0")]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("val->i64"), sym("pk")], vec![sym("val->i64"), sym("k")]],
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("el_i")], 8, sym("k")]
                            ],
                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("el_i")], 16, sym("v")],
                            vec![sym("ret"), sym("hn"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("npr"), sym("val"), vec![sym("call"), "rt_b_cons", sym("k"), sym("v")]],
                        vec![sym("ns1"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                        vec![sym("ab1"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                        vec![sym("ne1"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                        vec![
                            sym("lo1a"),
                            sym("i64"),
                            vec![sym("select"), vec![sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
                        ],
                        vec![
                            sym("lo1"),
                            sym("i64"),
                            vec![sym("select"), vec![sym("u<"), sym("lo1a"), sym("own_lo")], sym("own_lo"), sym("lo1a")]
                        ],
                        vec![sym("hn_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u>="), sym("hn_i"), sym("lo1")],
                            vec![sym("u<"), sym("hn_i"), sym("ne1")]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("storex"),
                                sym("val"),
                                vec![sym("i64->ptr"), sym("hn_i")],
                                sym("slot_idx"),
                                8,
                                16,
                                sym("npr")
                            ],
                            vec![sym("ret"), sym("hn"), 0]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nhn"),
                                sym("val"),
                                vec![sym("call"), "rt_w1d_hnode_replace", sym("hn"), sym("slot_idx"), sym("npr")]
                            ]
                        ],
                        vec![sym("ret"), sym("nhn"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("matched"), 2],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("h_old"), vec![sym("call"), "rt_val_hash", sym("pk")]],
                vec![sym("set!"), sym("have_h"), 1],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("if"), vec![sym("<"), sym("depth"), 64], vec![sym("shr"), sym("h_old"), sym("depth")], 0],
                        sym("h_rem")
                    ],
                    vec![sym("call-void"), "rt_err_depth"]
                ]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("npr"), sym("val"), vec![sym("call"), "rt_b_cons", sym("k"), sym("v")]],
                vec![
                    sym("pk2"),
                    sym("val"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("el")]], 7]
                ],
                vec![sym("pk2w"), sym("i64"), vec![sym("val->i64"), sym("pk2")]],
                vec![sym("pk2t"), sym("i64"), vec![sym("and"), sym("pk2w"), 7]],
                vec![sym("h0"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("have_h"), 0],
                vec![sym("set!"), sym("h0"), sym("h_old")],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("pk2t"), 3],
                    vec![sym("set!"), sym("h0"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pk2w")], 13]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("pk2t"), 0], vec![sym("=="), sym("pk2t"), 7]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("seed"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                                ],
                                vec![sym("x"), sym("i64"), vec![sym("xor"), sym("pk2w"), sym("seed")]],
                                vec![
                                    sym("y"),
                                    sym("i64"),
                                    vec![sym("*"), vec![sym("xor"), sym("x"), vec![sym("shr"), sym("x"), 30]], -4658895280553007687]
                                ],
                                vec![
                                    sym("z"),
                                    sym("i64"),
                                    vec![sym("*"), vec![sym("xor"), sym("y"), vec![sym("shr"), sym("y"), 27]], -7723592293110705685]
                                ]
                            ],
                            vec![sym("set!"), sym("h0"), vec![sym("xor"), sym("z"), vec![sym("shr"), sym("z"), 31]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("pk2t"), 2],
                            vec![
                                sym("set!"),
                                sym("h0"),
                                vec![
                                    sym("call"),
                                    "rt_w1d_hash_bytes_raw",
                                    vec![sym("+"), sym("pk2w"), 14],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pk2w")], 6]
                                ]
                            ],
                            vec![sym("set!"), sym("h0"), vec![sym("call"), "rt_val_hash", sym("pk2")]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ndepth"), sym("i64"), vec![sym("+"), sym("depth"), 5]],
                    vec![
                        sym("h0_next"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("ndepth"), 64], vec![sym("shr"), sym("h0"), sym("ndepth")], 0]
                    ],
                    vec![
                        sym("sub"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_w1d_hnode_merge2",
                            sym("el"),
                            sym("npr"),
                            sym("h0_next"),
                            vec![sym("shr"), sym("h_rem"), 5],
                            sym("ndepth")
                        ]
                    ],
                    vec![sym("ns1"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ab1"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                    vec![sym("ne1"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![
                        sym("lo1a"),
                        sym("i64"),
                        vec![sym("select"), vec![sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
                    ],
                    vec![
                        sym("lo1"),
                        sym("i64"),
                        vec![sym("select"), vec![sym("u<"), sym("lo1a"), sym("own_lo")], sym("own_lo"), sym("lo1a")]
                    ],
                    vec![sym("hn_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u>="), sym("hn_i"), sym("lo1")],
                        vec![sym("u<"), sym("hn_i"), sym("ne1")]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("storex"),
                            sym("val"),
                            vec![sym("i64->ptr"), sym("hn_i")],
                            sym("slot_idx"),
                            8,
                            16,
                            sym("sub")
                        ],
                        vec![sym("ret"), sym("hn"), 1]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("nhn"),
                            sym("val"),
                            vec![sym("call"), "rt_w1d_hnode_replace", sym("hn"), sym("slot_idx"), sym("sub")]
                        ]
                    ],
                    vec![sym("ret"), sym("nhn"), 1]
                ]
            ]
        ]
    ]]]]]
}

/// Part 25a of the Group B HAMT map routine bundle: frameless FBIP single-bump root insert/update/split helpers.
// local
fn xa_air_rt_w1d_hamt_part_25a() -> Val {
    vec![vec![sym("routine"), "rt_w1d_fbip_map_put_root_ins", vec![
        vec![sym("m"), sym("val")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("slot_idx"), sym("i64")],
        vec![sym("nbmap"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![
            sym("rw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
            ]
        ],
        vec![
            sym("need"),
            sym("i64"),
            vec![
                sym("+"),
                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], -5], 8],
                32
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("u>"), vec![sym("+"), vec![sym("hp-get")], sym("need")], vec![sym("hl-get")]],
        vec![sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
        ],
        vec![sym("hp-set"), vec![sym("+"), sym("cur"), sym("need")]],
        vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
        vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")],
        vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")],
        vec![sym("store"), sym("i64"), sym("pp"), 32, sym("nbmap")],
        vec![
            sym("let*"),
            vec![
                vec![sym("hn_p"), sym("i64"), vec![sym("+"), sym("cur"), 24]],
                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("hn_p")]],
                vec![sym("new_totb"), sym("i64"), vec![sym("-"), sym("need"), 24]],
                vec![sym("pre_b"), sym("i64"), vec![sym("shl"), sym("slot_idx"), 3]],
                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("rw"), 5]]]
            ],
            vec![
                sym("store"),
                sym("i64"),
                sym("dp"),
                0,
                vec![sym("or"), vec![sym("shl"), sym("new_totb"), 8], 232]
            ],
            vec![
                sym("store"),
                sym("val"),
                sym("dp"),
                vec![sym("+"), 16, sym("pre_b")],
                vec![sym("i64->val"), vec![sym("+"), sym("cur"), 1]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("mp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("mp"),
                    8,
                    vec![sym("+"), vec![sym("load"), sym("i64"), sym("mp"), 8], 1]
                ],
                vec![sym("store"), sym("val"), sym("mp"), 16, vec![sym("i64->val"), vec![sym("+"), sym("hn_p"), 5]]]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("pre_b"), 0],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("pre_b"), 32],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), 16]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("off"), vec![sym("-"), sym("pre_b"), 16]],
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
                            vec![sym("-"), sym("pre_b"), 16],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("pre_b"), 16]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            sym("pre_b"),
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("pre_b"), 16],
                        vec![
                            sym("progn"),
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
                                sym("pre_b"),
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("sp"), 16]]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tail_b"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("new_totb"), 24], sym("pre_b")]]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("tail_b"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("dt"), sym("ptr"), vec![sym("ptr+"), sym("dp"), vec![sym("+"), 24, sym("pre_b")]]],
                            vec![sym("st"), sym("ptr"), vec![sym("ptr+"), sym("sp"), vec![sym("+"), 16, sym("pre_b")]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("tail_b"), 32],
                            vec![
                                sym("let"),
                                vec![vec![sym("off"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("off"), vec![sym("-"), sym("tail_b"), 32]],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dt"),
                                        sym("off"),
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), sym("off")]
                                    ],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dt"),
                                        vec![sym("+"), sym("off"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), vec![sym("+"), sym("off"), 16]]
                                    ],
                                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 32]]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dt"),
                                    vec![sym("-"), sym("tail_b"), 32],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), vec![sym("-"), sym("tail_b"), 32]]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dt"),
                                    vec![sym("-"), sym("tail_b"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), vec![sym("-"), sym("tail_b"), 16]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("tail_b"), 16],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dt"),
                                        0,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), 0]
                                    ],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dt"),
                                        vec![sym("-"), sym("tail_b"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), vec![sym("-"), sym("tail_b"), 16]]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("dt"), 0, vec![sym("load"), sym("i64"), sym("st"), 0]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), sym("m")]
        ]
    ]]], vec![
        sym("routine"),
        "rt_w1d_fbip_map_put_root_upd",
        vec![
            vec![sym("m"), sym("val")],
            vec![sym("k"), sym("val")],
            vec![sym("v"), sym("val")],
            vec![sym("slot_idx"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("r_src"),
                    sym("i64"),
                    vec![
                        sym("-"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                        ],
                        5
                    ]
                ],
                vec![sym("own_lo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 4]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("u<"), sym("r_src"), sym("own_lo")],
                    vec![sym("u>="), sym("r_src"), vec![sym("tc-load"), sym("nursery-end")]]
                ],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 24]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                    vec![sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
                ],
                vec![sym("hp-set"), sym("nxt")],
                vec![
                    sym("let"),
                    vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                    vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")],
                    vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")],
                    vec![
                        sym("storex"),
                        sym("val"),
                        vec![sym("i64->ptr"), sym("r_src")],
                        sym("slot_idx"),
                        8,
                        16,
                        vec![sym("i64->val"), vec![sym("+"), sym("cur"), 1]]
                    ],
                    vec![sym("ret"), sym("m")]
                ]
            ]
        ]
    ]]
}

/// Part 25b of the Group B HAMT map routine bundle: frameless FBIP root/lvl2 split and lvl2 insert helpers.
// local
fn xa_air_rt_w1d_hamt_part_25b() -> Val {
    vec![vec![
        sym("routine"),
        "rt_w1d_fbip_map_put_root_split_do",
        vec![
            vec![sym("m"), sym("val")],
            vec![sym("k"), sym("val")],
            vec![sym("v"), sym("val")],
            vec![sym("slot_idx"), sym("i64")],
            vec![sym("i01"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("r_src"),
                    sym("i64"),
                    vec![
                        sym("-"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                        ],
                        5
                    ]
                ],
                vec![sym("own_lo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 4]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("u<"), sym("r_src"), sym("own_lo")],
                    vec![sym("u>="), sym("r_src"), vec![sym("tc-load"), sym("nursery-end")]]
                ],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 56]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                    vec![sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
                ],
                vec![sym("hp-set"), sym("nxt")],
                vec![
                    sym("let"),
                    vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                    vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")],
                    vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")],
                    vec![sym("store"), sym("i64"), sym("pp"), 24, 8424],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("i0"), sym("i64"), vec![sym("and"), sym("i01"), 31]],
                            vec![sym("i1"), sym("i64"), vec![sym("shr"), sym("i01"), 8]],
                            vec![
                                sym("bt"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("pp"),
                            32,
                            vec![
                                sym("or"),
                                vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("bt"), sym("i0"), 4, 0]],
                                vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("bt"), sym("i1"), 4, 0]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("old_el"),
                                    sym("val"),
                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("r_src")], sym("slot_idx"), 8, 16]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("i0"), sym("i1")],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("val"), sym("pp"), 40, sym("old_el")],
                                    vec![sym("store"), sym("val"), sym("pp"), 48, vec![sym("i64->val"), vec![sym("+"), sym("cur"), 1]]]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("val"), sym("pp"), 40, vec![sym("i64->val"), vec![sym("+"), sym("cur"), 1]]],
                                    vec![sym("store"), sym("val"), sym("pp"), 48, sym("old_el")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("storex"),
                        sym("val"),
                        vec![sym("i64->ptr"), sym("r_src")],
                        sym("slot_idx"),
                        8,
                        16,
                        vec![sym("i64->val"), vec![sym("+"), sym("cur"), 29]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]],
                        3,
                        vec![
                            sym("+"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 3],
                            1
                        ]
                    ],
                    vec![sym("ret"), sym("m")]
                ]
            ]
        ]
    ], vec![sym("routine"), "rt_w1d_fbip_map_put_lvl2_ins", vec![
        vec![sym("m"), sym("val")],
        vec![sym("k"), sym("val")],
        vec![sym("v"), sym("val")],
        vec![sym("slots"), sym("i64")],
        vec![sym("nbmap"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![
        vec![
            sym("rw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
            ]
        ],
        vec![
            sym("cw"),
            sym("i64"),
            vec![
                sym("val->i64"),
                vec![
                    sym("loadx"),
                    sym("val"),
                    vec![sym("i64->ptr"), sym("rw")],
                    vec![sym("and"), sym("slots"), 255],
                    8,
                    11
                ]
            ]
        ],
        vec![
            sym("need"),
            sym("i64"),
            vec![
                sym("+"),
                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cw")], -5], 8],
                32
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("u>"), vec![sym("+"), vec![sym("hp-get")], sym("need")], vec![sym("hl-get")]],
        vec![sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
    ], vec![sym("let*"), vec![
        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
    ], vec![sym("hp-set"), vec![sym("+"), sym("cur"), sym("need")]], vec![sym("store"), sym("i64"), sym("pp"), 0, 6152], vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")], vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")], vec![sym("store"), sym("i64"), sym("pp"), 32, sym("nbmap")], vec![
        sym("let*"),
        vec![
            vec![sym("ch_p"), sym("i64"), vec![sym("+"), sym("cur"), 24]],
            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("ch_p")]],
            vec![sym("new_totb"), sym("i64"), vec![sym("-"), sym("need"), 24]],
            vec![
                sym("r_src"),
                sym("i64"),
                vec![
                    sym("-"),
                    vec![
                        sym("val->i64"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                    ],
                    5
                ]
            ],
            vec![
                sym("sp"),
                sym("ptr"),
                vec![
                    sym("i64->ptr"),
                    vec![
                        sym("-"),
                        vec![
                            sym("val->i64"),
                            vec![
                                sym("loadx"),
                                sym("val"),
                                vec![sym("i64->ptr"), sym("r_src")],
                                vec![sym("and"), sym("slots"), 255],
                                8,
                                16
                            ]
                        ],
                        5
                    ]
                ]
            ]
        ],
        vec![
            sym("store"),
            sym("i64"),
            sym("dp"),
            0,
            vec![sym("or"), vec![sym("shl"), sym("new_totb"), 8], 232]
        ],
        vec![
            sym("storex"),
            sym("val"),
            vec![sym("i64->ptr"), sym("r_src")],
            vec![sym("and"), sym("slots"), 255],
            8,
            16,
            vec![sym("i64->val"), vec![sym("+"), sym("ch_p"), 5]]
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]],
            3,
            vec![
                sym("+"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 3],
                1
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("pre_b"), sym("i64"), vec![sym("shl"), vec![sym("shr"), sym("slots"), 8], 3]]],
            vec![
                sym("store"),
                sym("val"),
                sym("dp"),
                vec![sym("+"), 16, sym("pre_b")],
                vec![sym("i64->val"), vec![sym("-"), sym("ch_p"), 23]]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("pre_b"), 0],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("pre_b"), 32],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), 16]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("off"), vec![sym("-"), sym("pre_b"), 16]],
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
                            vec![sym("-"), sym("pre_b"), 16],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("pre_b"), 16]]
                        ],
                        vec![
                            sym("vstore"),
                            vec![sym("vec"), sym("i8"), 16],
                            sym("dp"),
                            sym("pre_b"),
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("pre_b"), 16],
                        vec![
                            sym("progn"),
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
                                sym("pre_b"),
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("sp"), 16]]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tail_b"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("new_totb"), 24], sym("pre_b")]]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("tail_b"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("dt"), sym("ptr"), vec![sym("ptr+"), sym("dp"), vec![sym("+"), 24, sym("pre_b")]]],
                            vec![sym("st"), sym("ptr"), vec![sym("ptr+"), sym("sp"), vec![sym("+"), 16, sym("pre_b")]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("tail_b"), 32],
                            vec![
                                sym("let"),
                                vec![vec![sym("off"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("off"), vec![sym("-"), sym("tail_b"), 32]],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dt"),
                                        sym("off"),
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), sym("off")]
                                    ],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dt"),
                                        vec![sym("+"), sym("off"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), vec![sym("+"), sym("off"), 16]]
                                    ],
                                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 32]]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dt"),
                                    vec![sym("-"), sym("tail_b"), 32],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), vec![sym("-"), sym("tail_b"), 32]]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    sym("dt"),
                                    vec![sym("-"), sym("tail_b"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), vec![sym("-"), sym("tail_b"), 16]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("tail_b"), 16],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dt"),
                                        0,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), 0]
                                    ],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dt"),
                                        vec![sym("-"), sym("tail_b"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("st"), vec![sym("-"), sym("tail_b"), 16]]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("dt"), 0, vec![sym("load"), sym("i64"), sym("st"), 0]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![sym("ret"), sym("m")]
    ]]]]]
}

/// Part 25c of the Group B HAMT map routine bundle: frameless FBIP lvl2 split-do & lvl2 probes.
// local
fn xa_air_rt_w1d_hamt_part_25c() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_fbip_map_put_lvl2_split_do",
            vec![
                vec![sym("m"), sym("val")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("slots"), sym("i64")],
                vec![sym("i01"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("rw"),
                        sym("i64"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                        ]
                    ],
                    vec![
                        sym("c_src"),
                        sym("i64"),
                        vec![
                            sym("-"),
                            vec![
                                sym("val->i64"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), sym("rw")],
                                    vec![sym("and"), sym("slots"), 255],
                                    8,
                                    11
                                ]
                            ],
                            5
                        ]
                    ],
                    vec![sym("own_lo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 4]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("c_src"), sym("own_lo")],
                        vec![sym("u>="), sym("c_src"), vec![sym("tc-load"), sym("nursery-end")]]
                    ],
                    vec![sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 56]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                        vec![sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
                    ],
                    vec![sym("hp-set"), sym("nxt")],
                    vec![
                        sym("let"),
                        vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                        vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")],
                        vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")],
                        vec![sym("store"), sym("i64"), sym("pp"), 24, 8424],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("i0"), sym("i64"), vec![sym("and"), sym("i01"), 31]],
                                vec![sym("i1"), sym("i64"), vec![sym("shr"), sym("i01"), 8]],
                                vec![
                                    sym("bt"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("pp"),
                                32,
                                vec![
                                    sym("or"),
                                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("bt"), sym("i0"), 4, 0]],
                                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("bt"), sym("i1"), 4, 0]]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("c_slot"), sym("i64"), vec![sym("shr"), sym("slots"), 8]],
                                    vec![
                                        sym("old_cel"),
                                        sym("val"),
                                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("c_src")], sym("c_slot"), 8, 16]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("i0"), sym("i1")],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("val"), sym("pp"), 40, sym("old_cel")],
                                        vec![sym("store"), sym("val"), sym("pp"), 48, vec![sym("i64->val"), vec![sym("+"), sym("cur"), 1]]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("val"), sym("pp"), 40, vec![sym("i64->val"), vec![sym("+"), sym("cur"), 1]]],
                                        vec![sym("store"), sym("val"), sym("pp"), 48, sym("old_cel")]
                                    ]
                                ],
                                vec![
                                    sym("storex"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), sym("c_src")],
                                    sym("c_slot"),
                                    8,
                                    16,
                                    vec![sym("i64->val"), vec![sym("+"), sym("cur"), 29]]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]],
                            3,
                            vec![
                                sym("+"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 3],
                                1
                            ]
                        ],
                        vec![sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_fbip_map_put_lvl2_upd",
            vec![
                vec![sym("m"), sym("val")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("slots"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("rw"),
                        sym("i64"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                        ]
                    ],
                    vec![
                        sym("c_src"),
                        sym("i64"),
                        vec![
                            sym("-"),
                            vec![
                                sym("val->i64"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), sym("rw")],
                                    vec![sym("and"), sym("slots"), 255],
                                    8,
                                    11
                                ]
                            ],
                            5
                        ]
                    ],
                    vec![sym("own_lo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 4]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("c_src"), sym("own_lo")],
                        vec![sym("u>="), sym("c_src"), vec![sym("tc-load"), sym("nursery-end")]]
                    ],
                    vec![sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 24]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]],
                        vec![sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
                    ],
                    vec![sym("hp-set"), sym("nxt")],
                    vec![
                        sym("let"),
                        vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                        vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")],
                        vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")],
                        vec![
                            sym("storex"),
                            sym("val"),
                            vec![sym("i64->ptr"), sym("c_src")],
                            vec![sym("shr"), sym("slots"), 8],
                            8,
                            16,
                            vec![sym("i64->val"), vec![sym("+"), sym("cur"), 1]]
                        ],
                        vec![sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_fbip_map_put_lvl2",
            vec![
                vec![sym("m"), sym("val")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("h"), sym("i64")],
                vec![sym("r_slot"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("c_src"),
                        sym("i64"),
                        vec![
                            sym("-"),
                            vec![
                                sym("val->i64"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![
                                            sym("val->i64"),
                                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                                        ]
                                    ],
                                    sym("r_slot"),
                                    8,
                                    11
                                ]
                            ],
                            5
                        ]
                    ],
                    vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c_src")], 8]],
                    vec![
                        sym("bit"),
                        sym("i64"),
                        vec![sym("shl"), 1, vec![sym("and"), vec![sym("shr"), sym("h"), 5], 31]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("r_src"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![
                                        sym("val->i64"),
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                                    ],
                                    5
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u>="), sym("r_src"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 4]],
                                vec![sym("u<"), sym("r_src"), vec![sym("tc-load"), sym("nursery-end")]]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_fbip_map_put_lvl2_ins",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                vec![
                                    sym("or"),
                                    sym("r_slot"),
                                    vec![sym("shl"), vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]], 8]
                                ],
                                vec![sym("or"), sym("bm"), sym("bit")]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("c_slot"),
                            sym("i64"),
                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                        ],
                        vec![
                            sym("cel"),
                            sym("val"),
                            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("c_src")], sym("c_slot"), 8, 16]
                        ],
                        vec![sym("cew"), sym("i64"), vec![sym("val->i64"), sym("cel")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("cew"), 4], 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cew")], 7]],
                                vec![sym("val->i64"), sym("k")]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cew")], 15]],
                                        vec![sym("val->i64"), sym("v")]
                                    ],
                                    vec![sym("ret"), sym("m")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("cel_i"), sym("i64"), vec![sym("-"), sym("cew"), 1]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("u>="), sym("cel_i"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 4]],
                                            vec![sym("u<"), sym("cel_i"), vec![sym("tc-load"), sym("nursery-end")]]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("cel_i")], 16, sym("v")],
                                            vec![sym("ret"), sym("m")]
                                        ]
                                    ],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_fbip_map_put_lvl2_upd",
                                        sym("m"),
                                        sym("k"),
                                        sym("v"),
                                        vec![sym("or"), sym("r_slot"), vec![sym("shl"), sym("c_slot"), 8]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_put_lvl2_split",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                sym("h"),
                                vec![sym("or"), vec![sym("or"), sym("r_slot"), vec![sym("shl"), sym("c_slot"), 8]], 65536]
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_fbip_map_put_str_lvl2",
            vec![
                vec![sym("m"), sym("val")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("h"), sym("i64")],
                vec![sym("r_slot"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("c_src"),
                        sym("i64"),
                        vec![
                            sym("-"),
                            vec![
                                sym("val->i64"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![
                                            sym("val->i64"),
                                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                                        ]
                                    ],
                                    sym("r_slot"),
                                    8,
                                    11
                                ]
                            ],
                            5
                        ]
                    ],
                    vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c_src")], 8]],
                    vec![
                        sym("bit"),
                        sym("i64"),
                        vec![sym("shl"), 1, vec![sym("and"), vec![sym("shr"), sym("h"), 5], 31]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("r_src"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![
                                        sym("val->i64"),
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                                    ],
                                    5
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u>="), sym("r_src"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 4]],
                                vec![sym("u<"), sym("r_src"), vec![sym("tc-load"), sym("nursery-end")]]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_fbip_map_put_lvl2_ins",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                vec![
                                    sym("or"),
                                    sym("r_slot"),
                                    vec![sym("shl"), vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]], 8]
                                ],
                                vec![sym("or"), sym("bm"), sym("bit")]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("c_slot"),
                            sym("i64"),
                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                        ],
                        vec![
                            sym("cel"),
                            sym("val"),
                            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("c_src")], sym("c_slot"), 8, 16]
                        ],
                        vec![sym("cew"), sym("i64"), vec![sym("val->i64"), sym("cel")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("cew"), 4], 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cew")], 7]],
                                vec![sym("val->i64"), sym("k")]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cew")], 15]],
                                        vec![sym("val->i64"), sym("v")]
                                    ],
                                    vec![sym("ret"), sym("m")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("cel_i"), sym("i64"), vec![sym("-"), sym("cew"), 1]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("u>="), sym("cel_i"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 4]],
                                            vec![sym("u<"), sym("cel_i"), vec![sym("tc-load"), sym("nursery-end")]]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("cel_i")], 16, sym("v")],
                                            vec![sym("ret"), sym("m")]
                                        ]
                                    ],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_fbip_map_put_lvl2_upd",
                                        sym("m"),
                                        sym("k"),
                                        sym("v"),
                                        vec![sym("or"), sym("r_slot"), vec![sym("shl"), sym("c_slot"), 8]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_put_str_leaf_lvl2",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                sym("h"),
                                vec![sym("or"), vec![sym("or"), sym("r_slot"), vec![sym("shl"), sym("c_slot"), 8]], 65536],
                                sym("cel")
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
            ]
        ]
    ]
}

/// Part 25 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_fbip_map_put_h` .. `rt_w1d_fbip_map_put_str_long` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_25() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_fbip_map_put_h",
            vec![
                vec![sym("m"), sym("val")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("h"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("root"),
                        sym("val"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                            16
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("root")], 7],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("pr"), sym("val"), vec![sym("call"), "rt_b_cons", sym("k"), sym("v")]],
                            vec![
                                sym("hn"),
                                sym("val"),
                                vec![
                                    sym("call"),
                                    "rt_w1d_hnode_mk1",
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![
                                            sym("loadx"),
                                            sym("i32"),
                                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]],
                                            vec![sym("and"), sym("h"), 31],
                                            4,
                                            0
                                        ]
                                    ],
                                    sym("pr")
                                ]
                            ],
                            vec![sym("ns1"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                            vec![sym("ab1"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                            vec![sym("ne1"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                            vec![
                                sym("lo1"),
                                sym("i64"),
                                vec![sym("select"), vec![sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
                            ],
                            vec![sym("m_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("u>="), sym("m_i"), sym("lo1")], vec![sym("u<"), sym("m_i"), sym("ne1")]],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m_i")], 8, 1],
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("m_i")], 16, sym("hn")],
                                vec![sym("ret"), sym("m")]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_map_alloc", 1, sym("hn")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("own_lo"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5], 1]
                        ]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("nroot"), sym("val")], vec![sym("added"), sym("i64")]],
                        vec![
                            sym("call"),
                            "rt_w1d_fbip_hnode_put",
                            sym("root"),
                            sym("h"),
                            0,
                            sym("k"),
                            sym("v"),
                            sym("own_lo")
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("val->i64"), sym("nroot")], vec![sym("val->i64"), sym("root")]],
                                vec![sym("=="), sym("added"), 0]
                            ],
                            vec![sym("ret"), sym("m")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("m_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                                vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m_i")], 8]],
                                vec![sym("ns1"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                                vec![sym("ab1"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                                vec![sym("ne1"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                                vec![
                                    sym("lo1"),
                                    sym("i64"),
                                    vec![sym("select"), vec![sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("u>="), sym("m_i"), sym("lo1")], vec![sym("u<"), sym("m_i"), sym("ne1")]],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("m_i")],
                                        8,
                                        vec![sym("+"), sym("cnt"), sym("added")]
                                    ],
                                    vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("m_i")], 16, sym("nroot")],
                                    vec![sym("ret"), sym("m")]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w1d_map_alloc", vec![sym("+"), sym("cnt"), sym("added")], sym("nroot")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_fbip_map_put_slow",
            vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("h"), sym("i64"), vec![sym("call"), "rt_val_hash", sym("k")]]],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_fbip_map_put_str_h",
            vec![
                vec![sym("m"), sym("val")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("h"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("root"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                    ],
                    vec![
                        sym("bt"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("root")], 7],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 48]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
                            vec![
                                sym("progn"),
                                vec![sym("hp-set"), sym("nxt")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("p0"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]],
                                        vec![
                                            sym("mp"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("p0"), 0, 6152],
                                    vec![sym("store"), sym("val"), sym("p0"), 8, sym("k")],
                                    vec![sym("store"), sym("val"), sym("p0"), 16, sym("v")],
                                    vec![sym("store"), sym("i64"), sym("p0"), 24, 6376],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("p0"),
                                        32,
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                        ]
                                    ],
                                    vec![sym("store"), sym("val"), sym("p0"), 40, vec![sym("i64->val"), vec![sym("+"), sym("cur"), 1]]],
                                    vec![sym("store"), sym("i64"), sym("mp"), 8, 1],
                                    vec![sym("store"), sym("val"), sym("mp"), 16, vec![sym("i64->val"), vec![sym("+"), sym("cur"), 29]]],
                                    vec![sym("ret"), sym("m")]
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("cp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("root")], 5]]
                        ],
                        vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                        vec![
                            sym("bit"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                            ]
                        ],
                        vec![
                            sym("slot_idx"),
                            sym("i64"),
                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_fbip_map_put_root_ins",
                            sym("m"),
                            sym("k"),
                            sym("v"),
                            sym("slot_idx"),
                            vec![sym("or"), sym("bm"), sym("bit")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("el"), sym("val"), vec![sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8, 16]],
                            vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_fbip_map_put_str_lvl2",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                sym("h"),
                                sym("slot_idx")
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                vec![sym("val->i64"), sym("k")]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]],
                                        vec![sym("val->i64"), sym("v")]
                                    ],
                                    vec![sym("ret"), sym("m")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("el_i"), sym("i64"), vec![sym("-"), sym("ew"), 1]],
                                        vec![sym("own_lo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 4]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("u>="), sym("el_i"), sym("own_lo")],
                                            vec![sym("u<"), sym("el_i"), vec![sym("tc-load"), sym("nursery-end")]]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("el_i")], 16, sym("v")],
                                            vec![sym("ret"), sym("m")]
                                        ]
                                    ],
                                    vec![sym("tailcall"), "rt_w1d_fbip_map_put_root_upd", sym("m"), sym("k"), sym("v"), sym("slot_idx")]
                                ]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_put_str_leaf_root",
                                sym("m"),
                                sym("k"),
                                sym("v"),
                                sym("h"),
                                vec![sym("or"), sym("slot_idx"), 65536],
                                sym("el")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_fbip_map_put_str_long",
            vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                    vec![
                        sym("h"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_w1d_hash_bytes_raw",
                            vec![sym("+"), sym("kw"), 14],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
            ]
        ]
    ]
}

/// Part 26a of the Group B HAMT map routine bundle: `rt_w1d_fbip_map_put_str_mid` and `rt_w1d_fbip_map_put_str`.
// local
fn xa_air_rt_w1d_hamt_part_26a() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_fbip_map_put_str_mid",
            vec![
                vec![sym("m"), sym("val")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("slen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                    vec![
                        sym("seed"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                    ],
                    vec![
                        sym("sn"),
                        sym("i64"),
                        vec![sym("*"), vec![sym("xor"), sym("seed"), sym("slen")], -1800455987208640293]
                    ],
                    vec![
                        sym("a0"),
                        sym("i64"),
                        vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 14], sym("seed")]
                    ],
                    vec![
                        sym("b0"),
                        sym("i64"),
                        vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 22], sym("sn")]
                    ],
                    vec![
                        sym("h0"),
                        sym("i64"),
                        vec![sym("xor"), vec![sym("*"), sym("a0"), sym("b0")], vec![sym("umulh"), sym("a0"), sym("b0")]]
                    ],
                    vec![
                        sym("a1"),
                        sym("i64"),
                        vec![
                            sym("xor"),
                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, -2],
                            sym("h0")
                        ]
                    ],
                    vec![
                        sym("b1"),
                        sym("i64"),
                        vec![
                            sym("xor"),
                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6],
                            sym("sn")
                        ]
                    ],
                    vec![
                        sym("h"),
                        sym("i64"),
                        vec![sym("xor"), vec![sym("*"), sym("a1"), sym("b1")], vec![sym("umulh"), sym("a1"), sym("b1")]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_fbip_map_put_str",
            vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("slen"), 16],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("slen"), 32],
                        vec![sym("tailcall"), "rt_w1d_fbip_map_put_str_mid", sym("m"), sym("k"), sym("v"), sym("slen")],
                        vec![sym("tailcall"), "rt_w1d_fbip_map_put_str_long", sym("m"), sym("k"), sym("v")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("seed"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                        ],
                        vec![
                            sym("sn"),
                            sym("i64"),
                            vec![sym("*"), vec![sym("xor"), sym("seed"), sym("slen")], -1800455987208640293]
                        ],
                        vec![sym("h"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("slen"), 8],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("a"),
                                    sym("i64"),
                                    vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 14], sym("seed")]
                                ],
                                vec![
                                    sym("b"),
                                    sym("i64"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6],
                                        sym("sn")
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("h"),
                                vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("slen"), 4],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("a"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], 14]],
                                            sym("seed")
                                        ]
                                    ],
                                    vec![
                                        sym("b"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 10]
                                            ],
                                            sym("sn")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("h"),
                                    vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("slen"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("w"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], 14]],
                                                vec![
                                                    sym("or"),
                                                    vec![
                                                        sym("shl"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("loadx"),
                                                                sym("i8"),
                                                                vec![sym("i64->ptr"), sym("kw")],
                                                                vec![sym("shr"), sym("slen"), 1],
                                                                1,
                                                                14
                                                            ]
                                                        ],
                                                        8
                                                    ],
                                                    vec![
                                                        sym("shl"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]
                                                        ],
                                                        16
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("a"), sym("i64"), vec![sym("xor"), sym("w"), sym("seed")]]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("h"),
                                        vec![sym("xor"), vec![sym("*"), sym("a"), sym("sn")], vec![sym("umulh"), sym("a"), sym("sn")]]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("h"),
                                    vec![sym("xor"), vec![sym("*"), sym("seed"), sym("sn")], vec![sym("umulh"), sym("seed"), sym("sn")]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_fbip_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
                ]
            ]
        ]
    ]
}

/// Part 26 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_fbip_map_put`, verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_26() -> Val {
    vec![vec![sym("routine"), "rt_fbip_map_put", vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")], vec![sym("v"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![
        sym("if"),
        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
        vec![sym("tailcall"), "rt_b_map_put", sym("m"), sym("k"), sym("v")]
    ], vec![sym("let"), vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("m")]]], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
        vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 6312],
        vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
            vec![sym("ab"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
            vec![
                sym("lo"),
                sym("i64"),
                vec![sym("select"), vec![sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("u<"), vec![sym("-"), sym("w"), 5], sym("lo")],
                vec![sym("u>="), vec![sym("-"), sym("w"), 5], vec![sym("tc-load"), sym("nursery-end")]]
            ],
            vec![sym("tailcall"), "rt_b_map_put", sym("m"), sym("k"), sym("v")]
        ]
    ], vec![sym("let*"), vec![
        vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
        vec![sym("tg"), sym("i64"), vec![sym("and"), sym("kw"), 7]],
        vec![sym("h"), sym("i64"), 0]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("tg"), 2],
        vec![sym("tailcall"), "rt_w1d_fbip_map_put_str", sym("m"), sym("k"), sym("v")]
    ], vec![
        sym("let"),
        vec![vec![sym("root"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("w")], 11]]],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 3],
            vec![sym("set!"), sym("h"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 13]],
            vec![
                sym("if"),
                vec![sym("u<="), vec![sym("and"), vec![sym("+"), sym("kw"), 1], 7], 1],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("seed"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                        ],
                        vec![sym("x"), sym("i64"), vec![sym("xor"), sym("kw"), sym("seed")]],
                        vec![
                            sym("y"),
                            sym("i64"),
                            vec![sym("*"), vec![sym("xor"), sym("x"), vec![sym("shr"), sym("x"), 30]], -4658895280553007687]
                        ],
                        vec![
                            sym("z"),
                            sym("i64"),
                            vec![sym("*"), vec![sym("xor"), sym("y"), vec![sym("shr"), sym("y"), 27]], -7723592293110705685]
                        ]
                    ],
                    vec![sym("set!"), sym("h"), vec![sym("xor"), sym("z"), vec![sym("shr"), sym("z"), 31]]]
                ],
                vec![sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("bt"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("root")], 7],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 48]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
                        vec![
                            sym("progn"),
                            vec![sym("hp-set"), sym("nxt")],
                            vec![
                                sym("let"),
                                vec![vec![sym("p0"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                                vec![sym("store"), sym("i64"), sym("p0"), 0, 6152],
                                vec![sym("store"), sym("val"), sym("p0"), 8, sym("k")],
                                vec![sym("store"), sym("val"), sym("p0"), 16, sym("v")],
                                vec![sym("store"), sym("i64"), sym("p0"), 24, 6376],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("p0"),
                                    32,
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                    ]
                                ],
                                vec![sym("store"), sym("val"), sym("p0"), 40, vec![sym("i64->val"), vec![sym("+"), sym("cur"), 1]]],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 3, 1],
                                vec![
                                    sym("store"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), sym("w")],
                                    11,
                                    vec![sym("i64->val"), vec![sym("+"), sym("cur"), 29]]
                                ],
                                vec![sym("ret"), sym("m")]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("cp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("root")], 5]]
                    ],
                    vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                    vec![
                        sym("bit"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                        ]
                    ],
                    vec![
                        sym("slot_idx"),
                        sym("i64"),
                        vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_fbip_map_put_root_ins",
                        sym("m"),
                        sym("k"),
                        sym("v"),
                        sym("slot_idx"),
                        vec![sym("or"), sym("bm"), sym("bit")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("el"), sym("val"), vec![sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8, 16]],
                        vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_fbip_map_put_lvl2",
                            sym("m"),
                            sym("k"),
                            sym("v"),
                            sym("h"),
                            sym("slot_idx")
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                            sym("kw")
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]],
                                    vec![sym("val->i64"), sym("v")]
                                ],
                                vec![sym("ret"), sym("m")]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("el_i"), sym("i64"), vec![sym("-"), sym("ew"), 1]],
                                    vec![sym("own_lo"), sym("i64"), vec![sym("-"), sym("w"), 4]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>="), sym("el_i"), sym("own_lo")],
                                        vec![sym("u<"), sym("el_i"), vec![sym("tc-load"), sym("nursery-end")]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("el_i")], 16, sym("v")],
                                        vec![sym("ret"), sym("m")]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1d_fbip_map_put_root_upd", sym("m"), sym("k"), sym("v"), sym("slot_idx")]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_map_put_root_split",
                            sym("m"),
                            sym("k"),
                            sym("v"),
                            sym("h"),
                            vec![sym("or"), sym("slot_idx"), 65536]
                        ]
                    ]
                ]
            ]
        ]
    ]]]]]
}

/// Part 27 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_hnode_del` .. `rt_b_map_del` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_27() -> Val {
    vec![vec![sym("routine"), "rt_w1d_hnode_del", vec![
        vec![sym("hn"), sym("val")],
        vec![sym("h_rem"), sym("i64")],
        vec![sym("depth"), sym("i64")],
        vec![sym("k"), sym("val")]
    ], sym("->"), vec![sym("val"), sym("i64")], vec![sym("let"), vec![
        vec![
            sym("bm"),
            sym("i64"),
            vec![
                sym("load"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                8
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("hdr"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                        0
                    ]
                ],
                vec![
                    sym("ns"),
                    sym("i64"),
                    vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 16], 3]
                ],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("ns")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("pr"),
                            sym("val"),
                            vec![
                                sym("loadx"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                sym("i"),
                                8,
                                16
                            ]
                        ],
                        vec![
                            sym("pk"),
                            sym("val"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pr")], 1]],
                                8
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_w1d_key_eq", sym("pk"), sym("k")], 0],
                        vec![
                            sym("progn"),
                            vec![sym("if"), vec![sym("<="), sym("ns"), 1], vec![sym("ret"), vec![None], 1]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ns"), 2],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("other_idx"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("i"), 0], 1, 0]]],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("loadx"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                            sym("other_idx"),
                                            8,
                                            16
                                        ],
                                        1
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("nhn"),
                                        sym("val"),
                                        vec![sym("call"), "rt_w1d_hnode_remove", sym("hn"), sym("i"), 4294967296]
                                    ]
                                ],
                                vec![sym("ret"), sym("nhn"), 1]
                            ]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ],
            vec![sym("ret"), sym("hn"), 0]
        ]
    ], vec![sym("let"), vec![
        vec![
            sym("bit"),
            sym("i64"),
            vec![
                sym("zext"),
                sym("i64"),
                vec![
                    sym("loadx"),
                    sym("i32"),
                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]],
                    vec![sym("and"), sym("h_rem"), 31],
                    4,
                    0
                ]
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
        vec![sym("ret"), sym("hn"), 0]
    ], vec![
        sym("let*"),
        vec![
            vec![
                sym("slot_idx"),
                sym("i64"),
                vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
            ],
            vec![
                sym("hdr"),
                sym("i64"),
                vec![
                    sym("load"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                    0
                ]
            ],
            vec![
                sym("ns"),
                sym("i64"),
                vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 16], 3]
            ],
            vec![
                sym("el"),
                sym("val"),
                vec![
                    sym("loadx"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                    sym("slot_idx"),
                    8,
                    16
                ]
            ],
            vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
        ],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pk"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                    vec![sym("pkw"), sym("i64"), vec![sym("val->i64"), sym("pk")]],
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                    vec![sym("ktg"), sym("i64"), vec![sym("and"), sym("kw"), 7]],
                    vec![sym("matched"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("ktg"), 3],
                        vec![sym("=="), sym("ktg"), 0],
                        vec![sym("=="), sym("ktg"), 7]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("pkw"), sym("kw")], vec![sym("set!"), sym("matched"), 1]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("ktg"), 2],
                            vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("pkw"), sym("kw")],
                            vec![sym("set!"), sym("matched"), 1],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("pkw"), 7], 2],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("kl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                        vec![
                                            sym("set!"),
                                            sym("matched"),
                                            vec![
                                                sym("call"),
                                                "rt_w1d_eq_bytes_raw",
                                                vec![sym("+"), sym("pkw"), 14],
                                                sym("kl"),
                                                vec![sym("+"), sym("kw"), 14],
                                                sym("kl")
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("matched"),
                            vec![sym("call"), "rt_w1d_key_eq_rem", sym("pk"), sym("k"), 1025, -1]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("matched"), 1],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("<="), sym("ns"), 1], vec![sym("ret"), vec![None], 1]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ns"), 2],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("other_idx"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("slot_idx"), 0], 1, 0]],
                                    vec![
                                        sym("rem"),
                                        sym("val"),
                                        vec![
                                            sym("loadx"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                            sym("other_idx"),
                                            8,
                                            16
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("rem")], 7], 1],
                                    vec![sym("ret"), sym("rem"), 1]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("nhn"),
                                    sym("val"),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_hnode_remove",
                                        sym("hn"),
                                        sym("slot_idx"),
                                        vec![sym("xor"), sym("bm"), sym("bit")]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("nhn"), 1]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("matched"), 2],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("depth"), 64],
                                vec![sym("shr"), vec![sym("call"), "rt_val_hash", sym("pk")], sym("depth")],
                                0
                            ],
                            sym("h_rem")
                        ],
                        vec![sym("call-void"), "rt_err_depth"]
                    ]
                ],
                vec![sym("ret"), sym("hn"), 0]
            ]
        ],
        vec![
            sym("let-mv"),
            vec![vec![sym("nc"), sym("val")], vec![sym("deld"), sym("i64")]],
            vec![
                sym("call"),
                "rt_w1d_hnode_del",
                sym("el"),
                vec![sym("shr"), sym("h_rem"), 5],
                vec![sym("+"), sym("depth"), 5],
                sym("k")
            ],
            vec![sym("if"), vec![sym("=="), sym("deld"), 0], vec![sym("ret"), sym("hn"), 0]],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("nc")], 7],
                vec![
                    sym("progn"),
                    vec![sym("if"), vec![sym("<="), sym("ns"), 1], vec![sym("ret"), vec![None], 1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ns"), 2],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("other_idx"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("slot_idx"), 0], 1, 0]],
                                vec![
                                    sym("rem"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                        sym("other_idx"),
                                        8,
                                        16
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("rem")], 7], 1],
                                vec![sym("ret"), sym("rem"), 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nhn"),
                                sym("val"),
                                vec![
                                    sym("call"),
                                    "rt_w1d_hnode_remove",
                                    sym("hn"),
                                    sym("slot_idx"),
                                    vec![sym("xor"), sym("bm"), sym("bit")]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("nhn"), 1]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("ns"), 1],
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("nc")], 7], 1]
                ],
                vec![sym("ret"), sym("nc"), 1]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("nhn"),
                        sym("val"),
                        vec![sym("call"), "rt_w1d_hnode_replace", sym("hn"), sym("slot_idx"), sym("nc")]
                    ]
                ],
                vec![sym("ret"), sym("nhn"), 1]
            ]
        ]
    ]]]], vec![
        sym("routine"),
        "rt_w1d_map_del_h",
        vec![vec![sym("m"), sym("val")], vec![sym("h"), sym("i64")], vec![sym("k"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("root"),
                    sym("val"),
                    vec![
                        sym("load"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                        16
                    ]
                ]
            ],
            vec![
                sym("let-mv"),
                vec![vec![sym("nroot"), sym("val")], vec![sym("deld"), sym("i64")]],
                vec![sym("call"), "rt_w1d_hnode_del", sym("root"), sym("h"), 0, sym("k")],
                vec![sym("if"), vec![sym("=="), sym("deld"), 0], vec![sym("ret"), sym("m")]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("nroot")], 7],
                    vec![sym("tailcall"), "rt_b_make_map"]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("nroot")], 7], 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("hk"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_val_hash",
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("nroot")], 1]],
                                        8
                                    ]
                                ]
                            ],
                            vec![
                                sym("wrapped"),
                                sym("val"),
                                vec![
                                    sym("call"),
                                    "rt_w1d_hnode_mk1",
                                    vec![sym("shl"), 1, vec![sym("and"), sym("hk"), 31]],
                                    sym("nroot")
                                ]
                            ],
                            vec![
                                sym("cnt"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                                    8
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_map_alloc", vec![sym("-"), sym("cnt"), 1], sym("wrapped")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cnt"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                                8
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_map_alloc", vec![sym("-"), sym("cnt"), 1], sym("nroot")]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_w1d_map_del_slow",
        vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("h"), sym("i64"), vec![sym("call"), "rt_val_hash", sym("k")]]],
            vec![sym("tailcall"), "rt_w1d_map_del_h", sym("m"), sym("h"), sym("k")]
        ]
    ], vec![sym("routine"), "rt_b_map_del", vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("m")]]], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
        vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
    ], vec![sym("let"), vec![vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]]], vec![
        sym("if"),
        vec![sym("!="), vec![sym("load"), sym("i64"), sym("mp"), 0], 6312],
        vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
    ], vec![sym("let"), vec![vec![sym("root"), sym("val"), vec![sym("load"), sym("val"), sym("mp"), 16]]], vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("root")], 7], vec![sym("ret"), sym("m")]], vec![
        sym("let*"),
        vec![
            vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
            vec![sym("tg"), sym("i64"), vec![sym("and"), sym("kw"), 7]],
            vec![sym("h"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 3],
            vec![sym("set!"), sym("h"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 13]],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("tg"), 7]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("seed"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                        ],
                        vec![sym("x"), sym("i64"), vec![sym("xor"), sym("kw"), sym("seed")]],
                        vec![
                            sym("y"),
                            sym("i64"),
                            vec![sym("*"), vec![sym("xor"), sym("x"), vec![sym("shr"), sym("x"), 30]], -4658895280553007687]
                        ],
                        vec![
                            sym("z"),
                            sym("i64"),
                            vec![sym("*"), vec![sym("xor"), sym("y"), vec![sym("shr"), sym("y"), 27]], -7723592293110705685]
                        ]
                    ],
                    vec![sym("set!"), sym("h"), vec![sym("xor"), sym("z"), vec![sym("shr"), sym("z"), 31]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("tg"), 2],
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("slen"), 16],
                            vec![sym("tailcall"), "rt_w1d_map_del_slow", sym("m"), sym("k")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("seed"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                                ],
                                vec![
                                    sym("sn"),
                                    sym("i64"),
                                    vec![sym("*"), vec![sym("xor"), sym("seed"), sym("slen")], -1800455987208640293]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("slen"), 8],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("a"),
                                            sym("i64"),
                                            vec![sym("xor"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 14], sym("seed")]
                                        ],
                                        vec![
                                            sym("b"),
                                            sym("i64"),
                                            vec![
                                                sym("xor"),
                                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6],
                                                sym("sn")
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("h"),
                                        vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("slen"), 4],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("a"),
                                                sym("i64"),
                                                vec![sym("xor"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], 14]], sym("seed")]
                                            ],
                                            vec![
                                                sym("b"),
                                                sym("i64"),
                                                vec![sym("xor"), vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 10]], sym("sn")]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("h"),
                                            vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("slen"), 0],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("wv"), sym("i64"), vec![sym("or"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], 14]], vec![sym("or"), vec![sym("shl"), vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], vec![sym("shr"), sym("slen"), 1], 1, 14]], 8], vec![sym("shl"), vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]], 16]]]],
                                                vec![sym("a"), sym("i64"), vec![sym("xor"), sym("wv"), sym("seed")]]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("h"),
                                                vec![sym("xor"), vec![sym("*"), sym("a"), sym("sn")], vec![sym("umulh"), sym("a"), sym("sn")]]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("h"),
                                            vec![sym("xor"), vec![sym("*"), sym("seed"), sym("sn")], vec![sym("umulh"), sym("seed"), sym("sn")]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_map_del_slow", sym("m"), sym("k")]
                ]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("cp"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("root")], 5]]
                ],
                vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                vec![
                    sym("bit"),
                    sym("i64"),
                    vec![
                        sym("zext"),
                        sym("i64"),
                        vec![
                            sym("loadx"),
                            sym("i32"),
                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]],
                            vec![sym("and"), sym("h"), 31],
                            4,
                            0
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                vec![sym("ret"), sym("m")]
            ],
            vec![sym("tailcall"), "rt_w1d_map_del_h", sym("m"), sym("h"), sym("k")]
        ]
    ]]]]]]
}

/// Part 28 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_key_rank` .. `rt_w1d_cmp_f64` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_28() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_key_rank",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("tg"), 6]],
                    vec![sym("ret"), 0]
                ],
                vec![sym("if"), vec![sym("=="), sym("tg"), 2], vec![sym("ret"), 2]],
                vec![sym("if"), vec![sym("=="), sym("tg"), 3], vec![sym("ret"), 3]],
                vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), 4]],
                vec![sym("if"), vec![sym("=="), sym("tg"), 1], vec![sym("ret"), 5]],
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
                        vec![sym("if"), vec![sym("=="), sym("sub"), 216], vec![sym("ret"), 1]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![sym("=="), sym("sub"), 120],
                                vec![sym("=="), sym("sub"), 152]
                            ],
                            vec![sym("ret"), 6]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("sub"), 168], vec![sym("ret"), 7]],
                        vec![sym("if"), vec![sym("=="), sym("sub"), 200], vec![sym("ret"), 8]],
                        vec![sym("if"), vec![sym("=="), sym("sub"), 136], vec![sym("ret"), 9]],
                        vec![sym("if"), vec![sym("=="), sym("sub"), 56], vec![sym("ret"), 11]],
                        vec![sym("if"), vec![sym("=="), sym("sub"), 88], vec![sym("ret"), 12]],
                        vec![sym("if"), vec![sym("=="), sym("sub"), 184], vec![sym("ret"), 13]],
                        vec![sym("if"), vec![sym("=="), sym("sub"), 248], vec![sym("ret"), 14]]
                    ]
                ],
                vec![sym("ret"), 10]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_cmp_i64",
            vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("<"), sym("a"), sym("b")],
                    -1,
                    vec![sym("if"), vec![sym(">"), sym("a"), sym("b")], 1, 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_cmp_num",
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
                    vec![sym("and"), vec![sym("=="), sym("ta"), 0], vec![sym("=="), sym("tb"), 0]],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_cmp_i64",
                        vec![sym("sar"), sym("wa"), 3],
                        vec![sym("sar"), sym("wb"), 3]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("sa"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ta"), 0],
                                vec![sym("if"), vec![sym("<"), sym("wa"), 0], -1, 1],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 6]], 8]
                            ]
                        ],
                        vec![
                            sym("sb"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tb"), 0],
                                vec![sym("if"), vec![sym("<"), sym("wb"), 0], -1, 1],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 6]], 8]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("sa"), sym("sb")], vec![sym("ret"), -1]],
                    vec![sym("if"), vec![sym(">"), sym("sa"), sym("sb")], vec![sym("ret"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ta"), 0],
                        vec![sym("ret"), vec![sym("if"), vec![sym(">"), sym("sa"), 0], -1, 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tb"), 0],
                        vec![sym("ret"), vec![sym("if"), vec![sym(">"), sym("sa"), 0], 1, -1]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 6]]],
                            vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 6]]],
                            vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), sym("pa"), 16]],
                            vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), sym("pb"), 16]],
                            vec![sym("mag_cmp"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("la"), sym("lb")],
                            vec![sym("set!"), sym("mag_cmp"), -1],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("la"), sym("lb")],
                                vec![sym("set!"), sym("mag_cmp"), 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("i"), sym("i64"), vec![sym("-"), sym("la"), 1]]],
                                    vec![
                                        sym("while"),
                                        vec![sym(">="), sym("i"), 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("da"),
                                                    sym("i64"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("pa"), sym("i"), 4, 24]]
                                                ],
                                                vec![
                                                    sym("db"),
                                                    sym("i64"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("pb"), sym("i"), 4, 24]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u<"), sym("da"), sym("db")],
                                                vec![sym("progn"), vec![sym("set!"), sym("mag_cmp"), -1], vec![sym("break")]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u>"), sym("da"), sym("db")],
                                                vec![sym("progn"), vec![sym("set!"), sym("mag_cmp"), 1], vec![sym("break")]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("if"), vec![sym("<"), sym("sa"), 0], vec![sym("-"), 0, sym("mag_cmp")], sym("mag_cmp")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_cmp_f64",
            vec![vec![sym("a"), sym("f64")], vec![sym("b"), sym("f64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("f<"), sym("a"), sym("b")], vec![sym("ret"), -1]],
            vec![sym("if"), vec![sym("f>"), sym("a"), sym("b")], vec![sym("ret"), 1]],
            vec![
                sym("if"),
                vec![sym("f=="), sym("a"), sym("b")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ba"), sym("i64"), vec![sym("f64->bits"), sym("a")]],
                        vec![sym("bb"), sym("i64"), vec![sym("f64->bits"), sym("b")]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("ba"), sym("bb")], vec![sym("ret"), -1]],
                    vec![sym("if"), vec![sym(">"), sym("ba"), sym("bb")], vec![sym("ret"), 1]],
                    vec![sym("ret"), 0]
                ]
            ],
            vec![sym("if"), vec![sym("f-ord"), sym("a"), sym("a")], vec![sym("ret"), -1]],
            vec![sym("if"), vec![sym("f-ord"), sym("b"), sym("b")], vec![sym("ret"), 1]],
            vec![sym("ret"), 0]
        ]
    ]
}

/// Part 29 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_cmp_str` .. `rt_w1d_key_cache_sync` (9 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_29() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_cmp_str",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("oa"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 2]],
                    vec![sym("ob"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 2]],
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oa")], 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob")], 8]],
                    vec![
                        sym("m"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("la"), sym("lb")], sym("la"), sym("lb")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym(">="), sym("m"), 64]
                    ],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("shr"), sym("m"), 6]]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1d_cmp_bytes",
                    vec![sym("+"), sym("oa"), 16],
                    sym("la"),
                    vec![sym("+"), sym("ob"), 16],
                    sym("lb")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_key_cmp_push",
            vec![
                vec![sym("a"), sym("val")],
                vec![sym("b"), sym("val")],
                vec![sym("index"), sym("i64")],
                vec![sym("pending"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("a")], vec![sym("val->i64"), sym("b")]],
                vec![sym("ret"), sym("pending")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pair"), sym("val"), vec![sym("call"), "rt_b_cons", sym("a"), sym("b")]],
                    vec![
                        sym("entry"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_b_cons",
                            sym("pair"),
                            vec![sym("fix-word"), vec![sym("shl"), sym("index"), 3]]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_b_cons", sym("entry"), sym("pending")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_key_cmp_map_push",
            vec![
                vec![sym("maps"), sym("val")],
                vec![sym("ka"), sym("val")],
                vec![sym("kb"), sym("val")],
                vec![sym("pending"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("ka")], 7],
                vec![sym("ret"), sym("pending")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("keys"), sym("val"), vec![sym("call"), "rt_b_cons", sym("ka"), sym("kb")]],
                    vec![sym("payload"), sym("val"), vec![sym("call"), "rt_b_cons", sym("maps"), sym("keys")]],
                    vec![
                        sym("entry"),
                        sym("val"),
                        vec![sym("call"), "rt_b_cons", sym("payload"), vec![sym("fix-word"), -8]]
                    ]
                ],
                vec![sym("tailcall"), "rt_b_cons", sym("entry"), sym("pending")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_key_cache_new",
            None,
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cache"), sym("val"), vec![sym("call"), "rt_w1d_alloc_nil_vec", 4]],
                    vec![sym("table"), sym("val"), vec![sym("call"), "rt_w1d_alloc_nil_vec", 8]],
                    vec![sym("meta"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("cache")], 5]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("meta")], 24, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("meta")], 40, 0],
                vec![sym("call-void"), "rt_w1d_key_store", vec![sym("+"), sym("meta"), 16], sym("table")],
                vec![sym("call-void"), "rt_w1d_key_cache_reindex", sym("cache"), sym("table")],
                vec![sym("ret"), sym("cache")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_key_store",
            vec![vec![sym("addr"), sym("i64")], vec![sym("v"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_rem_slot", sym("addr"), vec![sym("val->i64"), sym("v")]]
        ],
        vec![
            sym("routine"),
            "rt_w1d_key_bucket",
            vec![vec![sym("table"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("word"), sym("i64"), vec![sym("shr"), vec![sym("val->i64"), sym("v")], 3]],
                    vec![sym("p"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("table")], 5]],
                    vec![
                        sym("mask"),
                        sym("i64"),
                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8], 1]
                    ],
                    vec![
                        sym("slot"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![
                                sym("*"),
                                vec![sym("xor"), sym("word"), vec![sym("shr"), sym("word"), 17]],
                                -7046029254386353131
                            ],
                            sym("mask")
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("+"), sym("p"), vec![sym("+"), 16, vec![sym("shl"), sym("slot"), 3]]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_key_bucket_insert",
            vec![vec![sym("table"), sym("val")], vec![sym("record"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("record")], 5]],
                    vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("p")], 16]],
                    vec![sym("bucket"), sym("i64"), vec![sym("call"), "rt_w1d_key_bucket", sym("table"), sym("v")]],
                    vec![
                        sym("next"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("bucket")], 0]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_key_store", vec![sym("+"), sym("p"), 32], sym("next")],
                vec![sym("call-void"), "rt_w1d_key_store", sym("bucket"), sym("record")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_key_cache_reindex",
            vec![vec![sym("cache"), sym("val")], vec![sym("table"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tp"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("table")], 5]],
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 8]],
                    vec![sym("mask"), sym("i64"), vec![sym("-"), sym("cap"), 1]],
                    vec![sym("p"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("cache")], 5]],
                    vec![
                        sym("count"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 24], 3]
                    ],
                    vec![sym("cur"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("p")], 40]],
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("nsz"), sym("i64"), vec![sym("-"), vec![sym("tc-load"), sym("nursery-end")], sym("ns")]],
                    vec![sym("adepth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]],
                    vec![
                        sym("tbl_in_nurs"),
                        sym("b1"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("adepth"), 0],
                            vec![sym("u<"), vec![sym("-"), sym("tp"), sym("ns")], sym("nsz")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), sym("cap"), sym("count")], 6]]
                    ]
                ],
                vec![
                    sym("memset"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tp"), 16]],
                    vec![sym("trunc"), sym("i8"), 0],
                    vec![sym("shl"), sym("cap"), 3]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("p")],
                    32,
                    vec![
                        sym("shl"),
                        vec![sym("+"), vec![sym("tc-load"), sym("gc-major-cnt")], vec![sym("tc-load"), sym("gc-minor-cnt")]],
                        3
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("val->i64"), sym("cur")], 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("cur")]],
                            vec![sym("cp"), sym("i64"), vec![sym("-"), sym("cw"), 5]],
                            vec![sym("vw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 16]],
                            vec![sym("word"), sym("i64"), vec![sym("shr"), sym("vw"), 3]],
                            vec![
                                sym("slot"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("*"),
                                        vec![sym("xor"), sym("word"), vec![sym("shr"), sym("word"), 17]],
                                        -7046029254386353131
                                    ],
                                    sym("mask")
                                ]
                            ],
                            vec![
                                sym("bucket"),
                                sym("i64"),
                                vec![sym("+"), sym("tp"), vec![sym("+"), 16, vec![sym("shl"), sym("slot"), 3]]]
                            ],
                            vec![
                                sym("next"),
                                sym("val"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("bucket")], 0]
                            ],
                            vec![sym("nw"), sym("i64"), vec![sym("val->i64"), sym("next")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("adepth"), 0],
                                vec![
                                    sym("or"),
                                    vec![sym("u<"), vec![sym("-"), sym("cp"), sym("ns")], sym("nsz")],
                                    vec![sym("=="), sym("nw"), 0],
                                    vec![sym("u>="), vec![sym("-"), vec![sym("-"), sym("nw"), 5], sym("ns")], sym("nsz")]
                                ]
                            ],
                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("cp")], 32, sym("next")],
                            vec![sym("call-void"), "rt_rem_slot", vec![sym("+"), sym("cp"), 32], sym("nw")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                sym("tbl_in_nurs"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("adepth"), 0],
                                    vec![sym("u>="), vec![sym("-"), sym("cp"), sym("ns")], sym("nsz")]
                                ]
                            ],
                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("bucket")], 0, sym("cur")],
                            vec![sym("call-void"), "rt_rem_slot", sym("bucket"), sym("cw")]
                        ],
                        vec![sym("set!"), sym("cur"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cp")], 40]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_key_cache_sync",
            vec![vec![sym("cache"), sym("val")], vec![sym("table"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cache")], 5]],
                        32
                    ],
                    vec![
                        sym("shl"),
                        vec![sym("+"), vec![sym("tc-load"), sym("gc-major-cnt")], vec![sym("tc-load"), sym("gc-minor-cnt")]],
                        3
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_key_cache_reindex", sym("cache"), sym("table")]
            ]
        ]
    ]
}

/// Part 30 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_key_cache_visit` .. `rt_w1d_key_prepare_push` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_30() -> Val {
    vec![vec![sym("routine"), "rt_w1d_key_cache_visit", vec![vec![sym("cache"), sym("val")], vec![sym("v"), sym("val")]], sym("->"), vec![sym("val"), sym("i64")], vec![
        sym("let*"),
        vec![
            vec![sym("mp0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("cache")], 5]],
            vec![sym("table"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("mp0")], 16]],
            vec![
                sym("epoch"),
                sym("i64"),
                vec![
                    sym("shl"),
                    vec![sym("+"), vec![sym("tc-load"), sym("gc-major-cnt")], vec![sym("tc-load"), sym("gc-minor-cnt")]],
                    3
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mp0")], 32], sym("epoch")],
            vec![sym("call-void"), "rt_w1d_key_cache_reindex", sym("cache"), sym("table")]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("tp0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("table")], 5]],
                vec![sym("cap0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tp0")], 8]],
                vec![sym("word0"), sym("i64"), vec![sym("shr"), vec![sym("val->i64"), sym("v")], 3]],
                vec![
                    sym("slot0"),
                    sym("i64"),
                    vec![
                        sym("and"),
                        vec![
                            sym("*"),
                            vec![sym("xor"), sym("word0"), vec![sym("shr"), sym("word0"), 17]],
                            -7046029254386353131
                        ],
                        vec![sym("-"), sym("cap0"), 1]
                    ]
                ],
                vec![
                    sym("bucket0"),
                    sym("i64"),
                    vec![sym("+"), sym("tp0"), vec![sym("+"), 16, vec![sym("shl"), sym("slot0"), 3]]]
                ],
                vec![
                    sym("cur"),
                    sym("val"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("bucket0")], 0]
                ],
                vec![sym("steps"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("!="), vec![sym("val->i64"), sym("cur")], 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("p"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 5]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("p"), 16], vec![sym("val->i64"), sym("v")]],
                        vec![sym("ret"), sym("cur"), 0]
                    ],
                    vec![sym("set!"), sym("cur"), vec![sym("load"), sym("val"), sym("p"), 32]]
                ],
                vec![sym("set!"), sym("steps"), vec![sym("+"), sym("steps"), 1]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("steps"), 64],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", 1]
                        ],
                        vec![sym("set!"), sym("steps"), 0]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("count0"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mp0")], 24], 3]
                    ],
                    vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), 48]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("<"), sym("count0"), sym("cap0")],
                        vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                        vec![sym("u>="), sym("nxt"), sym("hp0")],
                        vec![sym("u<="), sym("nxt"), sym("lim")]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]],
                                vec![sym("record"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("hp0"), 5]]],
                                vec![sym("head"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("mp0")], 40]],
                                vec![
                                    sym("bnext"),
                                    sym("val"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("bucket0")], 0]
                                ],
                                vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                                vec![sym("nsz"), sym("i64"), vec![sym("-"), vec![sym("tc-load"), sym("nursery-end")], sym("ns")]]
                            ],
                            vec![sym("store"), sym("i64"), sym("rp"), 0, 12392],
                            vec![sym("store"), sym("i64"), sym("rp"), 8, 4],
                            vec![sym("store"), sym("val"), sym("rp"), 16, sym("v")],
                            vec![sym("store"), sym("val"), sym("rp"), 24, vec![None]],
                            vec![sym("store"), sym("val"), sym("rp"), 32, sym("bnext")],
                            vec![sym("store"), sym("val"), sym("rp"), 40, sym("head")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("mp0")],
                                24,
                                vec![sym("shl"), vec![sym("+"), sym("count0"), 1], 3]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<"), vec![sym("-"), sym("mp0"), sym("ns")], sym("nsz")],
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("mp0")], 40, sym("record")],
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![sym("+"), sym("mp0"), 40],
                                    vec![sym("val->i64"), sym("record")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<"), vec![sym("-"), sym("tp0"), sym("ns")], sym("nsz")],
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("bucket0")], 0, sym("record")],
                                vec![sym("call-void"), "rt_rem_slot", sym("bucket0"), vec![sym("val->i64"), sym("record")]]
                            ],
                            vec![sym("ret"), sym("record"), 1]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("record"), sym("val"), vec![sym("call"), "rt_w1d_alloc_nil_vec", 4]],
                vec![
                    sym("count"),
                    sym("i64"),
                    vec![
                        sym("shr"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cache")], 5]],
                            24
                        ],
                        3
                    ]
                ],
                vec![
                    sym("cap"),
                    sym("i64"),
                    vec![
                        sym("load"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("table")], 5]],
                        8
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("=="), sym("count"), sym("cap")], vec![sym("<"), sym("cap"), 16777216]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ncap"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("<="), sym("cap"), 4194304], vec![sym("shl"), sym("cap"), 2], 16777216]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("ncap"), 6]]]
                    ],
                    vec![sym("set!"), sym("table"), vec![sym("call"), "rt_w1d_alloc_nil_vec", sym("ncap")]],
                    vec![
                        sym("call-void"),
                        "rt_w1d_key_store",
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("cache")], 5], 16],
                        sym("table")
                    ],
                    vec![sym("call-void"), "rt_w1d_key_cache_reindex", sym("cache"), sym("table")]
                ],
                vec![sym("call-void"), "rt_w1d_key_cache_sync", sym("cache"), sym("table")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mp"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("cache")], 5]],
                    vec![sym("p"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("record")], 5]],
                    vec![sym("head"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("mp")], 40]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("mp")],
                    24,
                    vec![sym("shl"), vec![sym("+"), sym("count"), 1], 3]
                ],
                vec![sym("call-void"), "rt_w1d_key_store", vec![sym("+"), sym("p"), 16], sym("v")],
                vec![sym("call-void"), "rt_w1d_key_store", vec![sym("+"), sym("p"), 40], sym("head")],
                vec![sym("call-void"), "rt_w1d_key_store", vec![sym("+"), sym("mp"), 40], sym("record")],
                vec![sym("call-void"), "rt_w1d_key_bucket_insert", sym("table"), sym("record")]
            ],
            vec![sym("ret"), sym("record"), 1]
        ]
    ]], vec![
        sym("routine"),
        "rt_w1d_key_prepare_push",
        vec![vec![sym("v"), sym("val")], vec![sym("pending"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("tg"), 1],
                vec![sym("tailcall"), "rt_b_cons", sym("v"), sym("pending")]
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
                        vec![sym("or"), vec![sym("=="), sym("sub"), 104], vec![sym("=="), sym("sub"), 168]],
                        vec![sym("tailcall"), "rt_b_cons", sym("v"), sym("pending")]
                    ]
                ]
            ],
            vec![sym("ret"), sym("pending")]
        ]
    ]]
}

/// Part 31 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_key_prepare`, verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_31() -> Val {
    vec![vec![sym("routine"), "rt_w1d_key_prepare", vec![vec![sym("m"), sym("val")], vec![sym("cache"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("let-mv"), vec![vec![sym("root"), sym("val")], vec![sym("fresh"), sym("i64")]], vec![sym("call"), "rt_w1d_key_cache_visit", sym("cache"), sym("m")], vec![sym("if"), vec![sym("=="), sym("fresh"), 0], vec![sym("ret"), sym("root")]], vec![sym("let"), vec![
        vec![sym("pending"), sym("val"), vec![None]],
        vec![sym("cur"), sym("val"), sym("m")],
        vec![sym("has_cur"), sym("i64"), 1],
        vec![sym("is_root"), sym("i64"), 1]
    ], vec![sym("while"), vec![
        sym("or"),
        vec![sym("!="), sym("has_cur"), 0],
        vec![sym("!="), vec![sym("val->i64"), sym("pending")], 7]
    ], vec![
        sym("if"),
        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
        vec![sym("call-void"), "rt_w1d_sb_charge", 1]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("has_cur"), 0],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("top"),
                    sym("val"),
                    vec![
                        sym("load"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pending")], 1]],
                        8
                    ]
                ]
            ],
            vec![
                sym("set!"),
                sym("pending"),
                vec![
                    sym("load"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pending")], 1]],
                    16
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("top")], 8],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("record"),
                            sym("val"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pending")], 1]],
                                8
                            ]
                        ],
                        vec![
                            sym("p1"),
                            sym("val"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pending")], 1]],
                                16
                            ]
                        ],
                        vec![
                            sym("raw"),
                            sym("val"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("p1")], 1]],
                                8
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("pending"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("p1")], 1]],
                            16
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("map_val"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("record")], 5]],
                                    16
                                ]
                            ],
                            vec![
                                sym("n"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("map_val")], 5]],
                                    8
                                ]
                            ],
                            vec![
                                sym("sorted"),
                                sym("val"),
                                vec![sym("call"), "rt_w1d_sort_keys", sym("raw"), sym("n"), sym("cache")]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_key_store",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("record")], 5], 24],
                            sym("sorted")
                        ]
                    ],
                    vec![sym("continue")]
                ],
                vec![sym("progn"), vec![sym("set!"), sym("cur"), sym("top")], vec![sym("set!"), sym("has_cur"), 1]]
            ]
        ]
    ], vec![sym("set!"), sym("has_cur"), 0], vec![sym("let"), vec![vec![sym("memo"), sym("val"), sym("root")]], vec![
        sym("if"),
        vec![sym("=="), sym("is_root"), 0],
        vec![
            sym("let-mv"),
            vec![vec![sym("record"), sym("val")], vec![sym("added"), sym("i64")]],
            vec![sym("call"), "rt_w1d_key_cache_visit", sym("cache"), sym("cur")],
            vec![sym("if"), vec![sym("=="), sym("added"), 0], vec![sym("continue")]],
            vec![sym("set!"), sym("memo"), sym("record")]
        ],
        vec![sym("set!"), sym("is_root"), 0]
    ], vec![sym("let*"), vec![
        vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("cur")]],
        vec![sym("tg"), sym("i64"), vec![sym("and"), sym("cw"), 7]]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("tg"), 1],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("a"),
                    sym("val"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cw"), 1]], 8]
                ],
                vec![
                    sym("b"),
                    sym("val"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("cw"), 1]], 16]
                ],
                vec![sym("aw"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                vec![sym("atg"), sym("i64"), vec![sym("and"), sym("aw"), 7]],
                vec![sym("bw"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                vec![sym("btg"), sym("i64"), vec![sym("and"), sym("bw"), 7]],
                vec![sym("a_cont"), sym("i64"), 0],
                vec![sym("b_cont"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("atg"), 1],
                vec![sym("set!"), sym("a_cont"), 1],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("atg"), 5],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sub"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("aw"), 5]], 0],
                                    248
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("sub"), 104], vec![sym("=="), sym("sub"), 168]],
                            vec![sym("set!"), sym("a_cont"), 1]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("btg"), 1],
                vec![sym("set!"), sym("b_cont"), 1],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("btg"), 5],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sub"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("bw"), 5]], 0],
                                    248
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("sub"), 104], vec![sym("=="), sym("sub"), 168]],
                            vec![sym("set!"), sym("b_cont"), 1]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("a_cont"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("b_cont"), 0],
                        vec![sym("set!"), sym("pending"), vec![sym("call"), "rt_b_cons", sym("b"), sym("pending")]]
                    ],
                    vec![sym("set!"), sym("cur"), sym("a")],
                    vec![sym("set!"), sym("has_cur"), 1]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("b_cont"), 0],
                    vec![sym("progn"), vec![sym("set!"), sym("cur"), sym("b")], vec![sym("set!"), sym("has_cur"), 1]]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("=="),
                vec![
                    sym("and"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cw"), 5]], 0],
                    248
                ],
                104
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("vnode"), sym("val"), sym("cur")],
                    vec![
                        sym("i"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("cw"), 5]], 8]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("i"), 0],
                    vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("item"),
                                sym("val"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("vnode")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            vec![sym("iw"), sym("i64"), vec![sym("val->i64"), sym("item")]],
                            vec![sym("itg"), sym("i64"), vec![sym("and"), sym("iw"), 7]],
                            vec![sym("ic"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("itg"), 1],
                            vec![sym("set!"), sym("ic"), 1],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("itg"), 5],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("sub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("iw"), 5]], 0], 248]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("=="), sym("sub"), 104], vec![sym("=="), sym("sub"), 168]],
                                        vec![sym("set!"), sym("ic"), 1]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("ic"), 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("has_cur"), 0],
                                vec![sym("progn"), vec![sym("set!"), sym("cur"), sym("item")], vec![sym("set!"), sym("has_cur"), 1]],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("pending"), vec![sym("call"), "rt_b_cons", sym("cur"), sym("pending")]],
                                    vec![sym("set!"), sym("cur"), sym("item")]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("raw"), sym("val"), vec![sym("call"), "rt_w1d_map_keys_raw", sym("cur")]],
                    vec![sym("mcur"), sym("val"), sym("raw")],
                    vec![sym("mval"), sym("val"), sym("cur")]
                ],
                vec![sym("set!"), sym("pending"), vec![sym("call"), "rt_b_cons", sym("raw"), sym("pending")]],
                vec![sym("set!"), sym("pending"), vec![sym("call"), "rt_b_cons", sym("memo"), sym("pending")]],
                vec![
                    sym("set!"),
                    sym("pending"),
                    vec![sym("call"), "rt_b_cons", vec![sym("fix-word"), 8], sym("pending")]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("val->i64"), sym("mcur")], 7],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("k"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("mcur")], 1]],
                                    8
                                ]
                            ],
                            vec![sym("value"), sym("val"), vec![sym("call"), "rt_b_map_get_raw", sym("mval"), sym("k")]]
                        ],
                        vec![
                            sym("set!"),
                            sym("pending"),
                            vec![sym("call"), "rt_w1d_key_prepare_push", sym("value"), sym("pending")]
                        ],
                        vec![
                            sym("set!"),
                            sym("pending"),
                            vec![sym("call"), "rt_w1d_key_prepare_push", sym("k"), sym("pending")]
                        ],
                        vec![
                            sym("set!"),
                            sym("mcur"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("mcur")], 1]],
                                16
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]]]], vec![sym("ret"), sym("root")]]]]]
}

/// Part 32 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_key_cmp` .. `rt_w1d_key_cmp_charge` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_32() -> Val {
    vec![vec![sym("routine"), "rt_w1d_key_cmp", vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("initial"), sym("val")]], sym("->"), vec![sym("i64")], vec![sym("let"), vec![
        vec![sym("left"), sym("val"), sym("a")],
        vec![sym("right"), sym("val"), sym("b")],
        vec![sym("pending"), sym("val"), vec![None]],
        vec![sym("cache"), sym("val"), sym("initial")]
    ], vec![sym("while"), vec![sym("=="), 1, 1], vec![
        sym("if"),
        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
        vec![sym("call-void"), "rt_w1d_sb_charge", 1]
    ], vec![sym("if"), vec![sym("!="), vec![sym("val->i64"), sym("left")], vec![sym("val->i64"), sym("right")]], vec![
        sym("let"),
        vec![
            vec![sym("ra"), sym("i64"), vec![sym("call"), "rt_w1d_key_rank", sym("left")]],
            vec![sym("rb"), sym("i64"), vec![sym("call"), "rt_w1d_key_rank", sym("right")]]
        ],
        vec![sym("if"), vec![sym("<"), sym("ra"), sym("rb")], vec![sym("ret"), -1]],
        vec![sym("if"), vec![sym(">"), sym("ra"), sym("rb")], vec![sym("ret"), 1]],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 5],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("lt"),
                        sym("val"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("left")], 1]],
                            16
                        ]
                    ],
                    vec![
                        sym("rt"),
                        sym("val"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("right")], 1]],
                            16
                        ]
                    ],
                    vec![
                        sym("lh"),
                        sym("val"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("left")], 1]],
                            8
                        ]
                    ],
                    vec![
                        sym("rh"),
                        sym("val"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("right")], 1]],
                            8
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("lh")], vec![sym("val->i64"), sym("rh")]],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("left"), sym("lt")],
                        vec![sym("set!"), sym("right"), sym("rt")]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("set!"),
                            sym("pending"),
                            vec![sym("call"), "rt_w1d_key_cmp_push", sym("lt"), sym("rt"), 0, sym("pending")]
                        ],
                        vec![sym("set!"), sym("left"), sym("lh")],
                        vec![sym("set!"), sym("right"), sym("rh")]
                    ]
                ],
                vec![sym("continue")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("ra"), 6], vec![sym("=="), sym("ra"), 7]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("la"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ra"), 6],
                            vec![sym("sar"), vec![sym("val->i64"), vec![sym("call"), "rt_b_vec_len", sym("left")]], 3],
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("left")], 5]],
                                8
                            ]
                        ]
                    ],
                    vec![
                        sym("lb"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ra"), 6],
                            vec![sym("sar"), vec![sym("val->i64"), vec![sym("call"), "rt_b_vec_len", sym("right")]], 3],
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("right")], 5]],
                                8
                            ]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("la"), sym("lb")], vec![sym("ret"), -1]],
                vec![sym("if"), vec![sym(">"), sym("la"), sym("lb")], vec![sym("ret"), 1]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("la"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ra"), 6],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("la"), 1],
                                vec![
                                    sym("set!"),
                                    sym("pending"),
                                    vec![sym("call"), "rt_w1d_key_cmp_push", sym("left"), sym("right"), 1, sym("pending")]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("left"),
                                vec![sym("call"), "rt_b_vec_ref", sym("left"), vec![sym("fix-word"), 0]]
                            ],
                            vec![
                                sym("set!"),
                                sym("right"),
                                vec![sym("call"), "rt_b_vec_ref", sym("right"), vec![sym("fix-word"), 0]]
                            ],
                            vec![sym("continue")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("ka"), sym("val"), vec![None]], vec![sym("kb"), sym("val"), vec![None]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("la"), 1],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("ka"), vec![sym("call"), "rt_w1d_map_keys_raw", sym("left")]],
                                    vec![sym("set!"), sym("kb"), vec![sym("call"), "rt_w1d_map_keys_raw", sym("right")]]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("val->i64"), sym("cache")], 7],
                                        vec![sym("set!"), sym("cache"), vec![sym("call"), "rt_w1d_key_cache_new"]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("a_record"),
                                                sym("val"),
                                                vec![sym("call"), "rt_w1d_key_prepare", sym("left"), sym("cache")]
                                            ],
                                            vec![
                                                sym("b_record"),
                                                sym("val"),
                                                vec![sym("call"), "rt_w1d_key_prepare", sym("right"), sym("cache")]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("ka"),
                                            vec![
                                                sym("load"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a_record")], 5]],
                                                24
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("kb"),
                                            vec![
                                                sym("load"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b_record")], 5]],
                                                24
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("maps"), sym("val"), vec![sym("call"), "rt_b_cons", sym("left"), sym("right")]]],
                                vec![
                                    sym("set!"),
                                    sym("pending"),
                                    vec![sym("call"), "rt_w1d_key_cmp_map_push", sym("maps"), sym("ka"), sym("kb"), sym("pending")]
                                ]
                            ],
                            vec![sym("set!"), sym("left"), sym("ka")],
                            vec![sym("set!"), sym("right"), sym("kb")],
                            vec![sym("continue")]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("c"),
                        sym("i64"),
                        vec![sym("call"), "rt_w1d_key_cmp_atom", sym("left"), sym("right"), sym("ra")]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("c"), 0], vec![sym("ret"), sym("c")]]
            ]
        ]
    ]], vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("pending")], 7], vec![sym("ret"), 0]], vec![
        sym("let*"),
        vec![
            vec![
                sym("p"),
                sym("ptr"),
                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pending")], 1]]
            ],
            vec![sym("item"), sym("val"), vec![sym("load"), sym("val"), sym("p"), 8]],
            vec![
                sym("ip"),
                sym("ptr"),
                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("item")], 1]]
            ],
            vec![sym("pair"), sym("val"), vec![sym("load"), sym("val"), sym("ip"), 8]],
            vec![sym("index"), sym("i64"), vec![sym("sar"), vec![sym("load"), sym("i64"), sym("ip"), 16], 3]],
            vec![
                sym("values_ptr"),
                sym("ptr"),
                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pair")], 1]]
            ]
        ],
        vec![sym("set!"), sym("pending"), vec![sym("load"), sym("val"), sym("p"), 16]],
        vec![
            sym("if"),
            vec![sym("<"), sym("index"), 0],
            vec![
                sym("let*"),
                vec![
                    vec![sym("maps"), sym("val"), vec![sym("load"), sym("val"), sym("values_ptr"), 8]],
                    vec![sym("keys"), sym("val"), vec![sym("load"), sym("val"), sym("values_ptr"), 16]],
                    vec![
                        sym("kp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("keys")], 1]]
                    ],
                    vec![sym("ka"), sym("val"), vec![sym("load"), sym("val"), sym("kp"), 8]],
                    vec![sym("kb"), sym("val"), vec![sym("load"), sym("val"), sym("kp"), 16]],
                    vec![
                        sym("ap"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("ka")], 1]]
                    ],
                    vec![
                        sym("bp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("kb")], 1]]
                    ],
                    vec![sym("k_a"), sym("val"), vec![sym("load"), sym("val"), sym("ap"), 8]],
                    vec![sym("k_b"), sym("val"), vec![sym("load"), sym("val"), sym("bp"), 8]],
                    vec![sym("next_a"), sym("val"), vec![sym("load"), sym("val"), sym("ap"), 16]],
                    vec![sym("next_b"), sym("val"), vec![sym("load"), sym("val"), sym("bp"), 16]]
                ],
                vec![
                    sym("set!"),
                    sym("left"),
                    vec![
                        sym("call"),
                        "rt_b_map_get_raw",
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("maps")], 1]],
                            8
                        ],
                        sym("k_a")
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("right"),
                    vec![
                        sym("call"),
                        "rt_b_map_get_raw",
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("maps")], 1]],
                            16
                        ],
                        sym("k_b")
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("pending"),
                    vec![
                        sym("call"),
                        "rt_w1d_key_cmp_map_push",
                        sym("maps"),
                        sym("next_a"),
                        sym("next_b"),
                        sym("pending")
                    ]
                ]
            ],
            vec![
                sym("progn"),
                vec![sym("set!"), sym("left"), vec![sym("load"), sym("val"), sym("values_ptr"), 8]],
                vec![sym("set!"), sym("right"), vec![sym("load"), sym("val"), sym("values_ptr"), 16]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("index"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("n"),
                                sym("i64"),
                                vec![sym("sar"), vec![sym("val->i64"), vec![sym("call"), "rt_b_vec_len", sym("left")]], 3]
                            ],
                            vec![sym("idx"), sym("val"), vec![sym("fix-word"), vec![sym("shl"), sym("index"), 3]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("+"), sym("index"), 1], sym("n")],
                            vec![
                                sym("set!"),
                                sym("pending"),
                                vec![
                                    sym("call"),
                                    "rt_w1d_key_cmp_push",
                                    sym("left"),
                                    sym("right"),
                                    vec![sym("+"), sym("index"), 1],
                                    sym("pending")
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("left"), vec![sym("call"), "rt_b_vec_ref", sym("left"), sym("idx")]],
                        vec![sym("set!"), sym("right"), vec![sym("call"), "rt_b_vec_ref", sym("right"), sym("idx")]]
                    ]
                ]
            ]
        ]
    ]], vec![sym("ret"), 0]]], vec![
        sym("routine"),
        "rt_w1d_key_cmp_charge",
        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("ra"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                vec![sym("sh"), sym("i64"), -1],
                vec![sym("m"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("ra"), 0],
                    vec![sym("=="), vec![sym("and"), sym("wa"), 7], 6],
                    vec![sym("=="), vec![sym("and"), sym("wb"), 7], 6]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("na"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 6]], 16]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            sym("na"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 6]], 16]
                        ],
                        vec![sym("set!"), sym("m"), vec![sym("shl"), sym("na"), 2]]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("ra"), 8],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("la"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]], 24]
                        ],
                        vec![
                            sym("lb"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 24]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("m"),
                        vec![sym("if"), vec![sym("<"), sym("la"), sym("lb")], sym("la"), sym("lb")]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("ra"), 9], vec![sym("=="), sym("ra"), 11]],
                vec![sym("set!"), sym("sh"), 3]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("ra"), 12], vec![sym("=="), sym("ra"), 13]],
                vec![sym("set!"), sym("sh"), 2]
            ],
            vec![sym("if"), vec![sym("=="), sym("ra"), 14], vec![sym("set!"), sym("sh"), 0]],
            vec![
                sym("if"),
                vec![sym(">="), sym("sh"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("na"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            sym("na"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 8]
                        ],
                        vec![sym("set!"), sym("m"), vec![sym("shl"), sym("na"), sym("sh")]]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("m"), 64],
                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("shr"), sym("m"), 6]]
            ],
            vec![sym("ret")]
        ]
    ]]
}

/// Part 33 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_key_cmp_atom` .. `rt_w1d_alloc_nil_vec` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_33() -> Val {
    vec![vec![
        sym("routine"),
        "rt_w1d_key_cmp_atom",
        vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("ra"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![
            sym("if"),
            vec![
                sym("and"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("or"), vec![sym("=="), sym("ra"), 0], vec![sym(">="), sym("ra"), 8]]
            ],
            vec![sym("call-void"), "rt_w1d_key_cmp_charge", sym("a"), sym("b"), sym("ra")]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 0],
            vec![sym("tailcall"), "rt_w1d_cmp_num", sym("a"), sym("b")]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 1],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("fa"),
                        sym("f64"),
                        vec![
                            sym("load"),
                            sym("f64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]],
                            8
                        ]
                    ],
                    vec![
                        sym("fb"),
                        sym("f64"),
                        vec![
                            sym("load"),
                            sym("f64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5]],
                            8
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_cmp_f64", sym("fa"), sym("fb")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 2],
            vec![sym("tailcall"), "rt_w1d_cmp_str", sym("a"), sym("b")]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 3],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sa"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("a")]], 5]
                    ],
                    vec![
                        sym("sb"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 5]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_cmp_str", sym("sa"), sym("sb")]
            ]
        ],
        vec![sym("if"), vec![sym("=="), sym("ra"), 4], vec![sym("ret"), 0]],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 8],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("oa"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]]
                    ],
                    vec![
                        sym("ob"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5]]
                    ],
                    vec![sym("sa"), sym("val"), vec![sym("load"), sym("val"), sym("oa"), 8]],
                    vec![sym("sb"), sym("val"), vec![sym("load"), sym("val"), sym("ob"), 8]]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1d_cmp_bytes",
                    vec![
                        sym("+"),
                        vec![sym("-"), vec![sym("val->i64"), sym("sa")], 2],
                        vec![sym("+"), 16, vec![sym("load"), sym("i64"), sym("oa"), 16]]
                    ],
                    vec![sym("load"), sym("i64"), sym("oa"), 24],
                    vec![
                        sym("+"),
                        vec![sym("-"), vec![sym("val->i64"), sym("sb")], 2],
                        vec![sym("+"), 16, vec![sym("load"), sym("i64"), sym("ob"), 16]]
                    ],
                    vec![sym("load"), sym("i64"), sym("ob"), 24]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 9],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("oa"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]]
                    ],
                    vec![
                        sym("ob"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5]]
                    ],
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), sym("oa"), 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), sym("ob"), 8]]
                ],
                vec![sym("if"), vec![sym("<"), sym("la"), sym("lb")], vec![sym("ret"), -1]],
                vec![sym("if"), vec![sym(">"), sym("la"), sym("lb")], vec![sym("ret"), 1]],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("la")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("va"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("oa"), sym("i"), 8, 16]],
                                vec![sym("vb"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("ob"), sym("i"), 8, 16]]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("va"), sym("vb")], vec![sym("ret"), -1]],
                            vec![sym("if"), vec![sym(">"), sym("va"), sym("vb")], vec![sym("ret"), 1]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 11],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("oa"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]]
                    ],
                    vec![
                        sym("ob"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5]]
                    ],
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), sym("oa"), 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), sym("ob"), 8]]
                ],
                vec![sym("if"), vec![sym("<"), sym("la"), sym("lb")], vec![sym("ret"), -1]],
                vec![sym("if"), vec![sym(">"), sym("la"), sym("lb")], vec![sym("ret"), 1]],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("la")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("fa"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("oa"), sym("i"), 8, 16]],
                                vec![sym("fb"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("ob"), sym("i"), 8, 16]],
                                vec![sym("cf"), sym("i64"), vec![sym("call"), "rt_w1d_cmp_f64", sym("fa"), sym("fb")]]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("cf"), 0], vec![sym("ret"), sym("cf")]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 12],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("oa"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]]
                    ],
                    vec![
                        sym("ob"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5]]
                    ],
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), sym("oa"), 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), sym("ob"), 8]]
                ],
                vec![sym("if"), vec![sym("<"), sym("la"), sym("lb")], vec![sym("ret"), -1]],
                vec![sym("if"), vec![sym(">"), sym("la"), sym("lb")], vec![sym("ret"), 1]],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("la")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("fa"),
                                    sym("f64"),
                                    vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("oa"), sym("i"), 4, 16]]
                                ],
                                vec![
                                    sym("fb"),
                                    sym("f64"),
                                    vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("ob"), sym("i"), 4, 16]]
                                ],
                                vec![sym("cf"), sym("i64"), vec![sym("call"), "rt_w1d_cmp_f64", sym("fa"), sym("fb")]]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("cf"), 0], vec![sym("ret"), sym("cf")]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 13],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("oa"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]]
                    ],
                    vec![
                        sym("ob"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5]]
                    ],
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), sym("oa"), 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), sym("ob"), 8]]
                ],
                vec![sym("if"), vec![sym("<"), sym("la"), sym("lb")], vec![sym("ret"), -1]],
                vec![sym("if"), vec![sym(">"), sym("la"), sym("lb")], vec![sym("ret"), 1]],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("la")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("va"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("oa"), sym("i"), 4, 16]]
                                ],
                                vec![
                                    sym("vb"),
                                    sym("i64"),
                                    vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("ob"), sym("i"), 4, 16]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("va"), sym("vb")], vec![sym("ret"), -1]],
                            vec![sym("if"), vec![sym(">"), sym("va"), sym("vb")], vec![sym("ret"), 1]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ra"), 14],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("oa"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("a")], 5]]
                    ],
                    vec![
                        sym("ob"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("b")], 5]]
                    ],
                    vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), sym("oa"), 8]],
                    vec![sym("lb"), sym("i64"), vec![sym("load"), sym("i64"), sym("ob"), 8]]
                ],
                vec![sym("if"), vec![sym("<"), sym("la"), sym("lb")], vec![sym("ret"), -1]],
                vec![sym("if"), vec![sym(">"), sym("la"), sym("lb")], vec![sym("ret"), 1]],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("la")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("va"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("oa"), sym("i"), 1, 16]]
                                ],
                                vec![
                                    sym("vb"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("ob"), sym("i"), 1, 16]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("va"), sym("vb")], vec![sym("ret"), -1]],
                            vec![sym("if"), vec![sym(">"), sym("va"), sym("vb")], vec![sym("ret"), 1]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("sa"), sym("val"), vec![sym("call"), "rt_b_str", sym("a")]],
                vec![sym("sb"), sym("val"), vec![sym("call"), "rt_b_str", sym("b")]]
            ],
            vec![sym("tailcall"), "rt_w1d_cmp_str", sym("sa"), sym("sb")]
        ]
    ], vec![
        sym("routine"),
        "rt_w1d_alloc_nil_vec",
        vec![vec![sym("n"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("*"), sym("n"), 8]]],
                vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]],
            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("n")],
                vec![sym("storex"), sym("val"), sym("pp"), sym("i"), 8, 16, vec![None]],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ],
            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
        ]
    ]]
}

/// Part 34a of the Group B HAMT map routine bundle: `rt_w1d_hnode_fill_keys`, `rt_w1d_sort_keys_vec`, `rt_w1d_sort_keys`.
// local
fn xa_air_rt_w1d_hamt_part_34a() -> Val {
    vec![vec![
        sym("routine"),
        "rt_w1d_hnode_fill_keys",
        vec![vec![sym("hn"), sym("val")], vec![sym("dst"), sym("val")], vec![sym("idx"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("hp"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                ],
                vec![
                    sym("ns"),
                    sym("i64"),
                    vec![
                        sym("shr"),
                        vec![sym("-"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("hp"), 0], 8], 16],
                        3
                    ]
                ],
                vec![
                    sym("dp"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("dst")], 5]]
                ],
                vec![sym("lim"), sym("i64"), vec![sym("load"), sym("i64"), sym("dp"), 8]],
                vec![sym("pos"), sym("i64"), sym("idx")],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("ns")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("el"), sym("val"), vec![sym("loadx"), sym("val"), sym("hp"), sym("i"), 8, 16]],
                        vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("pos"), sym("lim")],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("storex"),
                                    sym("val"),
                                    sym("dp"),
                                    sym("pos"),
                                    8,
                                    16,
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("pos"),
                            vec![sym("call"), "rt_w1d_hnode_fill_keys", sym("el"), sym("dst"), sym("pos")]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ],
            vec![sym("ret"), sym("pos")]
        ]
    ], vec![sym("routine"), "rt_w1d_sort_keys_vec", vec![
        vec![sym("v0"), sym("val")],
        vec![sym("v1"), sym("val")],
        vec![sym("n"), sym("i64")],
        vec![sym("cache"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("let"), vec![
        vec![sym("src"), sym("val"), sym("v0")],
        vec![sym("dst"), sym("val"), sym("v1")],
        vec![sym("width"), sym("i64"), 1],
        vec![sym("is_sb"), sym("b1"), vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]]
    ], vec![sym("while"), vec![sym("<"), sym("width"), sym("n")], vec![
        sym("let"),
        vec![vec![sym("lo"), sym("i64"), 0]],
        vec![
            sym("while"),
            vec![sym("<"), sym("lo"), sym("n")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mid"), sym("i64"), vec![sym("+"), sym("lo"), sym("width")]],
                    vec![sym("hi"), sym("i64"), vec![sym("+"), sym("mid"), sym("width")]]
                ],
                vec![sym("if"), vec![sym(">"), sym("mid"), sym("n")], vec![sym("set!"), sym("mid"), sym("n")]],
                vec![sym("if"), vec![sym(">"), sym("hi"), sym("n")], vec![sym("set!"), sym("hi"), sym("n")]],
                vec![
                    sym("if"),
                    sym("is_sb"),
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("-"), sym("hi"), sym("lo")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("il"), sym("i64"), sym("lo")],
                        vec![sym("ir"), sym("i64"), sym("mid")],
                        vec![sym("ok"), sym("i64"), sym("lo")]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("and"), vec![sym("<"), sym("il"), sym("mid")], vec![sym("<"), sym("ir"), sym("hi")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("el"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("src")], 5]],
                                        sym("il"),
                                        8,
                                        16
                                    ]
                                ],
                                vec![
                                    sym("er"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("src")], 5]],
                                        sym("ir"),
                                        8,
                                        16
                                    ]
                                ],
                                vec![sym("wl"), sym("i64"), vec![sym("val->i64"), sym("el")]],
                                vec![sym("wr"), sym("i64"), vec![sym("val->i64"), sym("er")]],
                                vec![sym("c"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                sym("is_sb"),
                                vec![sym("set!"), sym("c"), vec![sym("call"), "rt_w1d_key_cmp", sym("el"), sym("er"), sym("cache")]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("wl"), sym("wr")], 7], 0],
                                    vec![sym("set!"), sym("c"), vec![sym("if"), vec![sym("<="), sym("wl"), sym("wr")], 0, 1]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), vec![sym("and"), sym("wl"), 7], 2],
                                            vec![sym("=="), vec![sym("and"), sym("wr"), 7], 2]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("wl"), sym("wr")],
                                            vec![
                                                sym("set!"),
                                                sym("c"),
                                                vec![
                                                    sym("call"),
                                                    "rt_w1d_cmp_bytes",
                                                    vec![sym("+"), sym("wl"), 14],
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wl")], 6],
                                                    vec![sym("+"), sym("wr"), 14],
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wr")], 6]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("c"), vec![sym("call"), "rt_w1d_key_cmp", sym("el"), sym("er"), sym("cache")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("c"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("storex"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("dst")], 5]],
                                        sym("ok"),
                                        8,
                                        16,
                                        sym("el")
                                    ],
                                    vec![sym("set!"), sym("il"), vec![sym("+"), sym("il"), 1]]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("storex"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("dst")], 5]],
                                        sym("ok"),
                                        8,
                                        16,
                                        sym("er")
                                    ],
                                    vec![sym("set!"), sym("ir"), vec![sym("+"), sym("ir"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("ok"), vec![sym("+"), sym("ok"), 1]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("src")], 5]]
                            ],
                            vec![
                                sym("dp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("dst")], 5]]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("il"), sym("mid")],
                            vec![
                                sym("storex"),
                                sym("val"),
                                sym("dp"),
                                sym("ok"),
                                8,
                                16,
                                vec![sym("loadx"), sym("val"), sym("sp"), sym("il"), 8, 16]
                            ],
                            vec![sym("set!"), sym("il"), vec![sym("+"), sym("il"), 1]],
                            vec![sym("set!"), sym("ok"), vec![sym("+"), sym("ok"), 1]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("ir"), sym("hi")],
                            vec![
                                sym("storex"),
                                sym("val"),
                                sym("dp"),
                                sym("ok"),
                                8,
                                16,
                                vec![sym("loadx"), sym("val"), sym("sp"), sym("ir"), 8, 16]
                            ],
                            vec![sym("set!"), sym("ir"), vec![sym("+"), sym("ir"), 1]],
                            vec![sym("set!"), sym("ok"), vec![sym("+"), sym("ok"), 1]]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("lo"), vec![sym("+"), sym("lo"), vec![sym("shl"), sym("width"), 1]]]
            ]
        ]
    ], vec![
        sym("let"),
        vec![vec![sym("tmp"), sym("val"), sym("src")]],
        vec![sym("set!"), sym("src"), sym("dst")],
        vec![sym("set!"), sym("dst"), sym("tmp")]
    ], vec![sym("set!"), sym("width"), vec![sym("shl"), sym("width"), 1]]], vec![
        sym("let*"),
        vec![
            vec![
                sym("totc"),
                sym("i64"),
                vec![sym("+"), vec![sym("shl"), sym("n"), 4], vec![sym("shl"), sym("n"), 3]]
            ],
            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totc")]]
        ],
        vec![
            sym("if"),
            vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]],
            vec![
                sym("progn"),
                vec![sym("hp-set"), sym("nxt")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("src")], 5]]
                        ],
                        vec![sym("out"), sym("val"), vec![None]],
                        vec![sym("p"), sym("i64"), sym("cur")],
                        vec![sym("j"), sym("i64"), vec![sym("-"), sym("n"), 1]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">="), sym("j"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]],
                            vec![sym("store"), sym("i64"), sym("cp"), 0, 6152],
                            vec![
                                sym("store"),
                                sym("val"),
                                sym("cp"),
                                8,
                                vec![sym("loadx"), sym("val"), sym("sp"), sym("j"), 8, 16]
                            ],
                            vec![sym("store"), sym("val"), sym("cp"), 16, sym("out")],
                            vec![sym("set!"), sym("out"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 1]]],
                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 24]],
                            vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]]
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("out"), sym("val"), vec![None]],
                vec![sym("j"), sym("i64"), vec![sym("-"), sym("n"), 1]]
            ],
            vec![
                sym("while"),
                vec![sym(">="), sym("j"), 0],
                vec![
                    sym("set!"),
                    sym("out"),
                    vec![
                        sym("call"),
                        "rt_b_cons",
                        vec![
                            sym("loadx"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("src")], 5]],
                            sym("j"),
                            8,
                            16
                        ],
                        sym("out")
                    ]
                ],
                vec![sym("set!"), sym("j"), vec![sym("-"), sym("j"), 1]]
            ],
            vec![sym("ret"), sym("out")]
        ]
    ]]], vec![
        sym("routine"),
        "rt_w1d_sort_keys",
        vec![vec![sym("ks"), sym("val")], vec![sym("n"), sym("i64")], vec![sym("cache"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("if"), vec![sym("<="), sym("n"), 1], vec![sym("ret"), sym("ks")]],
        vec![
            sym("let*"),
            vec![
                vec![sym("v0"), sym("val"), vec![sym("call"), "rt_w1d_alloc_nil_vec", sym("n")]],
                vec![sym("v1"), sym("val"), vec![sym("call"), "rt_w1d_alloc_nil_vec", sym("n")]],
                vec![sym("cur"), sym("val"), sym("ks")],
                vec![sym("idx"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("idx"), sym("n")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("k"),
                            sym("val"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                8
                            ]
                        ]
                    ],
                    vec![
                        sym("storex"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v0")], 5]],
                        sym("idx"),
                        8,
                        16,
                        sym("k")
                    ],
                    vec![
                        sym("set!"),
                        sym("cur"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                            16
                        ]
                    ],
                    vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]]
                ]
            ],
            vec![sym("tailcall"), "rt_w1d_sort_keys_vec", sym("v0"), sym("v1"), sym("n"), sym("cache")]
        ]
    ]]
}

/// Part 34 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_hnode_keys` .. `rt_w1d_hnode_merge_into` (6 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_34() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hnode_keys",
            vec![vec![sym("hn"), sym("val")], vec![sym("acc"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ns"),
                        sym("i64"),
                        vec![
                            sym("shr"),
                            vec![
                                sym("-"),
                                vec![
                                    sym("shr"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                        0
                                    ],
                                    8
                                ],
                                16
                            ],
                            3
                        ]
                    ],
                    vec![sym("cur"), sym("val"), sym("acc")],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("ns")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("el"),
                                sym("val"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("ew"), 7], 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("k"),
                                        sym("val"),
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew"), 1]], 8]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur"), vec![sym("call"), "rt_b_cons", sym("k"), sym("cur")]]
                            ],
                            vec![sym("set!"), sym("cur"), vec![sym("call"), "rt_w1d_hnode_keys", sym("el"), sym("cur")]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("cur")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_keys_raw",
            vec![vec![sym("m"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("root"),
                        sym("val"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                            16
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("root")], 7],
                    vec![sym("ret"), vec![None]]
                ],
                vec![sym("tailcall"), "rt_w1d_hnode_keys", sym("root"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_map_keys",
            vec![vec![sym("m"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("m")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_map"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 6312],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_map"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 3]]],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("cnt"), 1],
                        vec![sym("tailcall"), "rt_w1d_map_keys_raw", sym("m")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("v0"), sym("val"), vec![sym("call"), "rt_w1d_alloc_nil_vec", sym("cnt")]],
                            vec![sym("v1"), sym("val"), vec![sym("call"), "rt_w1d_alloc_nil_vec", sym("cnt")]],
                            vec![
                                sym("root"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("m")], 5]],
                                    16
                                ]
                            ],
                            vec![sym("_n"), sym("i64"), vec![sym("call"), "rt_w1d_hnode_fill_keys", sym("root"), sym("v0"), 0]]
                        ],
                        vec![sym("tailcall"), "rt_w1d_sort_keys_vec", sym("v0"), sym("v1"), sym("cnt"), vec![None]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_map_new",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("argc"), 1], 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_map_odd"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]],
                    vec![sym("acc"), sym("val"), vec![sym("call"), "rt_b_make_map"]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("k"),
                                sym("val"),
                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("i"), 8, 0]
                            ],
                            vec![
                                sym("v"),
                                sym("val"),
                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], vec![sym("+"), sym("i"), 1], 8, 0]
                            ]
                        ],
                        vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_fbip_map_put", sym("acc"), sym("k"), sym("v")]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 2]]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_map_from_pairs",
            vec![vec![sym("pairs"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("val"), sym("pairs")],
                    vec![sym("acc"), sym("val"), vec![sym("call"), "rt_b_make_map"]]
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
                            vec![sym("pr"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 8]],
                            vec![sym("tl"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 16]],
                            vec![sym("pw"), sym("i64"), vec![sym("val->i64"), sym("pr")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("pw"), 7], 1],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_pair"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("pk"),
                                    sym("val"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("pw"), 1]], 8]
                                ],
                                vec![
                                    sym("pv"),
                                    sym("val"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("pw"), 1]], 16]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("acc"),
                                vec![sym("call"), "rt_fbip_map_put", sym("acc"), sym("pk"), sym("pv")]
                            ],
                            vec![sym("set!"), sym("cur"), sym("tl")]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_merge_into",
            vec![vec![sym("hn"), sym("val")], vec![sym("m"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ns"),
                        sym("i64"),
                        vec![
                            sym("shr"),
                            vec![
                                sym("-"),
                                vec![
                                    sym("shr"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                        0
                                    ],
                                    8
                                ],
                                16
                            ],
                            3
                        ]
                    ],
                    vec![sym("acc"), sym("val"), sym("m")],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("ns")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("el"),
                                sym("val"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("pk"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                    vec![sym("pv"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("acc"),
                                    vec![sym("call"), "rt_fbip_map_put", sym("acc"), sym("pk"), sym("pv")]
                                ]
                            ],
                            vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_w1d_hnode_merge_into", sym("el"), sym("acc")]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ]
    ]
}

/// Part 35 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_b_map_merge` .. `rt_map_get_str_range` (3 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_35() -> Val {
    vec![vec![
        sym("routine"),
        "rt_b_map_merge",
        vec![vec![sym("m1"), sym("val")], vec![sym("m2"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("w1"), sym("i64"), vec![sym("val->i64"), sym("m1")]],
                vec![sym("w2"), sym("i64"), vec![sym("val->i64"), sym("m2")]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("w1"), 7], 5],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_map"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w1")], -5], 6312],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_map"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("w2"), 7], 5],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_map"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w2")], -5], 6312],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_not_map"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("r1"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("w1")], 11]]],
                vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("r1")], 7], vec![sym("ret"), sym("m2")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("r2"),
                            sym("val"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m2")]], 11]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("r2")], 7], vec![sym("ret"), sym("m1")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cnt1"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m1")]], 3]
                            ],
                            vec![sym("acc"), sym("val"), vec![sym("call"), "rt_w1d_map_alloc", sym("cnt1"), sym("r1")]],
                            vec![
                                sym("r2b"),
                                sym("val"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m2")]], 11]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_hnode_merge_into", sym("r2b"), sym("acc")]
                    ]
                ]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_w1d_slice_eq_range",
        vec![vec![sym("sl"), sym("val")], vec![sym("b2"), sym("i64")], vec![sym("len2"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("sl")]]],
            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("sw"), 7], 5], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("sw"), 5]]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("sp"), 0], 248], 200],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), sym("sp"), 24], sym("len2")],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bstr"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 8]],
                        vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                        vec![
                            sym("b1"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bstr")], 2], 16],
                                sym("off")
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("b1"), sym("b2")], vec![sym("ret"), 1]],
                    vec![sym("tailcall"), "rt_w1d_eq_bytes_raw", sym("b1"), sym("len2"), sym("b2"), sym("len2")]
                ]
            ]
        ]
    ], vec![sym("routine"), "rt_map_get_str_range", vec![
        vec![sym("m"), sym("val")],
        vec![sym("s"), sym("val")],
        vec![sym("i"), sym("val")],
        vec![sym("j"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![
        vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("i")]],
        vec![sym("wj"), sym("i64"), vec![sym("val->i64"), sym("j")]]
    ], vec![
        sym("if"),
        vec![
            sym("or"),
            vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
            vec![sym("!="), vec![sym("and"), sym("wj"), 7], 0]
        ],
        vec![sym("tailcall"), "rt_prim_oob_val"]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("si"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
            vec![sym("sj"), sym("i64"), vec![sym("sar"), sym("wj"), 3]],
            vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
            vec![sym("ts"), sym("i64"), vec![sym("and"), sym("ws"), 7]],
            vec![sym("base"), sym("i64"), 0],
            vec![sym("slen"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("ts"), 2],
            vec![
                sym("let"),
                vec![vec![sym("os"), sym("i64"), vec![sym("-"), sym("ws"), 2]]],
                vec![sym("set!"), sym("slen"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]],
                vec![sym("set!"), sym("base"), vec![sym("+"), sym("os"), 16]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), sym("ts"), 5],
                    vec![
                        sym("=="),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]], 0],
                            248
                        ],
                        200
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]]],
                        vec![sym("bstr"), sym("val"), vec![sym("load"), sym("val"), sym("sp"), 8]],
                        vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]]
                    ],
                    vec![sym("set!"), sym("slen"), vec![sym("load"), sym("i64"), sym("sp"), 24]],
                    vec![
                        sym("set!"),
                        sym("base"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bstr")], 2], 16],
                            sym("off")
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("<"), sym("si"), 0],
                vec![sym(">"), sym("si"), sym("sj")],
                vec![sym(">"), sym("sj"), sym("slen")]
            ],
            vec![sym("tailcall"), "rt_prim_oob_val"]
        ],
        vec![
            sym("let"),
            vec![vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("m")]]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("wm"), 7], 5],
                vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("and"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wm"), 5]], 0],
                        248
                    ],
                    168
                ],
                vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("cur"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("wm"), 5]], 16]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), vec![sym("val->i64"), sym("cur")], 7], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("rptr"), sym("i64"), vec![sym("+"), sym("base"), sym("si")]],
                        vec![sym("rlen"), sym("i64"), vec![sym("-"), sym("sj"), sym("si")]],
                        vec![sym("h"), sym("i64"), vec![sym("call"), "rt_w1d_hash_bytes", sym("rptr"), sym("rlen")]]
                    ],
                    vec![sym("call-void"), "rt_w1d_sb_fuel_chk"],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("cp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 5]]
                                ],
                                vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                                        vec![
                                            sym("ns"),
                                            sym("i64"),
                                            vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 16], 3]
                                        ],
                                        vec![sym("idx"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("idx"), sym("ns")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("pr"), sym("val"), vec![sym("loadx"), sym("val"), sym("cp"), sym("idx"), 8, 16]],
                                                vec![
                                                    sym("pk"),
                                                    sym("val"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pr")], 1]],
                                                        8
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("call"), "rt_w1d_slice_eq_range", sym("pk"), sym("rptr"), sym("rlen")], 0],
                                                vec![
                                                    sym("ret"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pr")], 1]],
                                                        16
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]]
                                    ],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("bit"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![
                                                sym("loadx"),
                                                sym("i32"),
                                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]],
                                                vec![sym("and"), sym("h"), 31],
                                                4,
                                                0
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                                    vec![sym("ret"), vec![None]]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("slot_idx"),
                                            sym("i64"),
                                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                        ],
                                        vec![sym("el"), sym("val"), vec![sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8, 16]],
                                        vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("ew"), 7], 1],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("pk"),
                                                    sym("val"),
                                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew"), 1]], 8]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("call"), "rt_w1d_slice_eq_range", sym("pk"), sym("rptr"), sym("rlen")], 0],
                                                vec![
                                                    sym("ret"),
                                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew"), 1]], 16]
                                                ],
                                                vec![sym("ret"), vec![None]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur"), sym("el")],
                                    vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ]
    ]]]]
}

/// Part 36 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
/// `rt_w1d_hnode_fold` and `rt_b_map_fold` (unordered zero-allocation HAMT traversal).
// local
fn xa_air_rt_w1d_hamt_part_36() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hnode_fold",
            vec![vec![sym("hn"), sym("val")], vec![sym("fn"), sym("val")], vec![sym("acc"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ns"),
                        sym("i64"),
                        vec![
                            sym("shr"),
                            vec![
                                sym("-"),
                                vec![
                                    sym("shr"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                        0
                                    ],
                                    8
                                ],
                                16
                            ],
                            3
                        ]
                    ],
                    vec![sym("cur"), sym("val"), sym("acc")],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("ns"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("ns")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("el"),
                                sym("val"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("ew"), 7], 1],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew"), 1]]],
                                    vec![sym("k"), sym("val"), vec![sym("load"), sym("val"), sym("pp"), 8]],
                                    vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), sym("pp"), 16]]
                                ],
                                vec![sym("set!"), sym("cur"), vec![sym("call-clo"), sym("fn"), sym("cur"), sym("k"), sym("v")]]
                            ],
                            vec![
                                sym("set!"),
                                sym("cur"),
                                vec![sym("call"), "rt_w1d_hnode_fold", sym("el"), sym("fn"), sym("cur")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("cur")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_map_fold",
            vec![vec![sym("fn"), sym("val")], vec![sym("init"), sym("val")], vec![sym("m"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fn")], 7], 4],
                vec![sym("progn"), vec![sym("call-void"), "rt_err_notfn"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("m")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wm"), 7], 5],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_map"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("wm"), 5]]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("mp"), 0], 248], 168],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_map"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("root"), sym("val"), vec![sym("load"), sym("val"), sym("mp"), 16]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("val->i64"), sym("root")], 7],
                            vec![sym("ret"), sym("init")]
                        ],
                        vec![sym("tailcall"), "rt_w1d_hnode_fold", sym("root"), sym("fn"), sym("init")]
                    ]
                ]
            ]
        ]
    ]
}

/// Returns Wave 1 Data persistent 32-way HAMT map routines, structural hashing,
/// FBIP in-place map updates, and total-order key sorting/range-lookup primitives.
pub fn xa_air_rt_w1d_map_routines() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            xa_air_rt_w1d_hamt_a_routines(),
            xa_air_rt_w1d_hamt_part_17(),
            xa_air_rt_w1d_hamt_part_18(),
            xa_air_rt_w1d_hamt_part_19(),
            xa_air_rt_w1d_hamt_part_20(),
            xa_air_rt_w1d_hamt_part_21(),
            xa_air_rt_w1d_hamt_part_22(),
            xa_air_rt_w1d_hamt_part_23(),
            xa_air_rt_w1d_hamt_part_24(),
            vec![xa_air_rt_w1d_fbip_hnode_put_coll_form(), xa_air_rt_w1d_fbip_hnode_put_form()],
            xa_air_rt_w1d_hamt_part_25a(),
            xa_air_rt_w1d_hamt_part_25b(),
            xa_air_rt_w1d_hamt_part_25c(),
            xa_air_rt_w1d_hamt_part_25(),
            xa_air_rt_w1d_hamt_part_26a(),
            xa_air_rt_w1d_hamt_part_26(),
            xa_air_rt_w1d_hamt_part_27(),
            xa_air_rt_w1d_hamt_part_28(),
            vec![xa_air_rt_w1d_cmp_bytes_routine(), xa_air_rt_w1d_eq_bytes_raw_routine()],
            xa_air_rt_w1d_hamt_part_29(),
            xa_air_rt_w1d_hamt_part_30(),
            xa_air_rt_w1d_hamt_part_31(),
            xa_air_rt_w1d_hamt_part_32(),
            xa_air_rt_w1d_hamt_part_33(),
            xa_air_rt_w1d_hamt_part_34a(),
            xa_air_rt_w1d_hamt_part_34(),
            xa_air_rt_w1d_hamt_part_35(),
            xa_air_rt_w1d_hamt_part_36()
        ]
    )
}

