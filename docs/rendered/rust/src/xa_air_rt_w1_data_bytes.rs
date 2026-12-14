// [Alien pure view (rust) | 37 fns, 0 structs | 0 effectful]
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }

/// Instantiate checked `bytes-*-at` string-load routines from `((name width body) ...)`.
// local
fn xa_air_rt_w1d_bytes_at_rows(rows: Val) -> Val {
    xa_air_rt_sub_rows(
        vec![
            sym("routine"),
            sym("__nm__"),
            vec![vec![sym("s"), sym("val")], vec![sym("off"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("off")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wo"), 7], 0],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("o"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("o"), 0],
                            vec![sym(">"), sym("o"), vec![sym("-"), sym("slen"), sym("__sz__")]]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    sym("__body__")
                ]
            ]
        ],
        vec![sym("__nm__"), sym("__sz__"), sym("__body__")],
        rows,
        None
    )
}

/// Expand shared bytes/strbuf boilerplate shorthands across the Group E routine bundle.
// local
fn xa_air_rt_w1d_bytes_expand(forms: Val) -> Val {
    let cpy_cnt = vec![
        sym("if"),
        vec![sym(">="), sym("count"), 16],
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
                vec![sym("-"), sym("count"), 16],
                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("src"), vec![sym("-"), sym("count"), 16]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym(">="), sym("count"), 8],
            vec![
                sym("progn"),
                vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("src"), 0]],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("dst"),
                    vec![sym("-"), sym("count"), 8],
                    vec![sym("load"), sym("i64"), sym("src"), vec![sym("-"), sym("count"), 8]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">="), sym("count"), 4],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("load"), sym("i32"), sym("src"), 0]],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("dst"),
                        vec![sym("-"), sym("count"), 4],
                        vec![sym("load"), sym("i32"), sym("src"), vec![sym("-"), sym("count"), 4]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("count"), 2],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i16"), sym("dst"), 0, vec![sym("load"), sym("i16"), sym("src"), 0]],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("dst"),
                            vec![sym("-"), sym("count"), 1],
                            vec![sym("load"), sym("i8"), sym("src"), vec![sym("-"), sym("count"), 1]]
                        ]
                    ],
                    vec![sym("store"), sym("i8"), sym("dst"), 0, vec![sym("load"), sym("i8"), sym("src"), 0]]
                ]
            ]
        ]
    ];
    let fbip0 = xa_air_rt_pal_ffi_sub(
        vec![
            sym("let"),
            vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("wb")]]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                vec![sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), 0, sym("count"), 1]
            ],
            vec![sym("if"), vec![sym("=="), sym("count"), 0], vec![sym("ret"), sym("sb")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("-"), sym("wb"), 5]],
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("arena-base")]],
                        vec![
                            sym("u>="),
                            vec![sym("-"), sym("obj"), sym("ns")],
                            vec![sym("-"), vec![sym("tc-load"), sym("nursery-end")], sym("ns")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("not"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("tc-load"), sym("arena-base")], 0],
                                vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 0],
                                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 3]
                                ],
                                vec![sym("u>="), sym("obj"), vec![sym("tc-load"), sym("old-start")]],
                                vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("old-bump")]]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), 0, sym("count"), 1]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]],
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 11]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("n"), sym("count")], sym("cap")],
                    vec![sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), 0, sym("count"), 1]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("count"), 32],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_strbuf_copy_long",
                        sym("sb"),
                        vec![sym("+"), sym("ws"), 14],
                        vec![sym("+"), sym("wb"), vec![sym("+"), sym("n"), 19]],
                        sym("count"),
                        vec![sym("+"), sym("n"), sym("count")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("src"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]]],
                        vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), sym("n"), 19]]]
                    ],
                    sym("__cpy16_cnt__"),
                    vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("count")]],
                    vec![sym("ret"), sym("sb")]
                ]
            ]
        ],
        vec![cons(sym("__cpy16_cnt__"), cpy_cnt)]
    );
    xa_air_rt_pal_ffi_sub(
        forms,
        cons(
            cons(sym("__fbip_body0__"), fbip0),
            cons(
                cons(sym("__cpy16_cnt__"), cpy_cnt),
                vec![
                    vec![
                        sym("__cpy16_n__"),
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
                    ],
                    vec![
                        sym("__lut4_eq__"),
                        sym("while"),
                        vec![sym("<"), sym("pos"), sym("lim4")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("c0"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c0")]],
                                    0
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("c1"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), sym("sp"), vec![sym("+"), sym("pos"), 1]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c1")]],
                                    0
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), 1], 3]]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("c2"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), sym("sp"), vec![sym("+"), sym("pos"), 2]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c2")]],
                                    0
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), 2], 3]]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("c3"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), sym("sp"), vec![sym("+"), sym("pos"), 3]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c3")]],
                                    0
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), 3], 3]]]
                            ]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 4]]
                    ],
                    vec![
                        sym("__swar_fb__"),
                        sym("let*"),
                        vec![
                            vec![sym("pos"), sym("i64"), sym("start")],
                            vec![sym("lim"), sym("i64"), vec![sym("-"), sym("slen"), 8]],
                            vec![sym("ones"), sym("i64"), 72340172838076673],
                            vec![sym("highs"), sym("i64"), -9187201950435737472],
                            vec![sym("pat"), sym("i64"), vec![sym("*"), sym("target"), sym("ones")]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<="), sym("pos"), sym("lim")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("x"),
                                        sym("i64"),
                                        vec![sym("xor"), vec![sym("load"), sym("i64"), sym("sp"), sym("pos")], sym("pat")]
                                    ],
                                    vec![
                                        sym("hz"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![sym("and"), vec![sym("-"), sym("x"), sym("ones")], vec![sym("xor"), sym("x"), -1]],
                                            sym("highs")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("hz"), 0],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("fix-word"),
                                            vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("shr"), vec![sym("ctz"), sym("hz")], 3]], 3]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 8]]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("pos"), sym("slen")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                    sym("target")
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), -8]]
                    ]
                ]
            )
        )
    )
}

/// Part 1 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_bytes_byte_slow` .. `rt_b_bytes_i64_at` (11 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_bytes_part_01() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            vec![
                vec![
                    sym("routine"),
                    "rt_w1d_bytes_byte_slow",
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                            vec![
                                sym("n"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                                    vec![sym("sar"), sym("w"), 3],
                                    vec![sym("call"), "rt_w1d_val_to_low_u64", sym("x")]
                                ]
                            ],
                            vec![sym("b"), sym("i64"), vec![sym("and"), sym("n"), 255]],
                            vec![sym("tbl"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_byte_strs"]]]
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("tbl"), vec![sym("*"), sym("b"), 24]], 2]]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_byte",
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("w"), 7], 0],
                            vec![sym("tailcall"), "rt_w1d_bytes_byte_slow", sym("x")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("b"), sym("i64"), vec![sym("and"), vec![sym("sar"), sym("w"), 3], 255]],
                                vec![sym("tbl"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_byte_strs"]]]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("tbl"), vec![sym("*"), sym("b"), 24]], 2]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_bytes_u32_slow",
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                            vec![
                                sym("v"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                                    vec![sym("sar"), sym("w"), 3],
                                    vec![sym("call"), "rt_w1d_val_to_low_u64", sym("x")]
                                ]
                            ],
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 24]],
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, 6160],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, 4],
                        vec![sym("store"), sym("i64"), sym("pp"), 16, vec![sym("and"), sym("v"), 4294967295]],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 2]]]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_u32",
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("w"), 7], 0],
                            vec![sym("tailcall"), "rt_w1d_bytes_u32_slow", sym("x")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                                vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                                vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 24]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("u<"), sym("nxt"), sym("cur")], vec![sym("u>"), sym("nxt"), sym("lim")]],
                                vec![sym("tailcall"), "rt_w1d_bytes_u32_slow", sym("x")]
                            ],
                            vec![sym("hp-set"), sym("nxt")],
                            vec![
                                sym("let"),
                                vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                                vec![sym("store"), sym("i64"), sym("pp"), 0, 6160],
                                vec![sym("store"), sym("i64"), sym("pp"), 8, 4],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("pp"),
                                    16,
                                    vec![sym("and"), vec![sym("sar"), sym("w"), 3], 4294967295]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_bytes_u64_slow",
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                            vec![
                                sym("v"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                                    vec![sym("sar"), sym("w"), 3],
                                    vec![sym("call"), "rt_w1d_val_to_low_u64", sym("x")]
                                ]
                            ],
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 32]],
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, 8208],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, 8],
                        vec![sym("store"), sym("i64"), sym("pp"), 16, sym("v")],
                        vec![sym("store"), sym("i64"), sym("pp"), 24, 0],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 2]]]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_u64",
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("w"), 7], 0],
                            vec![sym("tailcall"), "rt_w1d_bytes_u64_slow", sym("x")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                                vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                                vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 32]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("u<"), sym("nxt"), sym("cur")], vec![sym("u>"), sym("nxt"), sym("lim")]],
                                vec![sym("tailcall"), "rt_w1d_bytes_u64_slow", sym("x")]
                            ],
                            vec![sym("hp-set"), sym("nxt")],
                            vec![
                                sym("let"),
                                vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                                vec![sym("store"), sym("i64"), sym("pp"), 0, 8208],
                                vec![sym("store"), sym("i64"), sym("pp"), 8, 8],
                                vec![sym("store"), sym("i64"), sym("pp"), 16, vec![sym("sar"), sym("w"), 3]],
                                vec![sym("store"), sym("i64"), sym("pp"), 24, 0],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_concat",
                    vec![vec![sym("lst"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("tailcall"), "rt_w1d_string_join_sb", sym("lst"), vec![sym("data"), "rt_d_empty"]]
                    ],
                    vec![sym("tailcall"), "rt_w1d_join_nosep", sym("lst")]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_find_non_ascii",
                    vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                            vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("start")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                            vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                                vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                                vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                                vec![sym("mask"), sym("i64"), -9187201950435737472]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("pos"), 0], vec![sym(">"), sym("pos"), sym("n")]],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("pos"), sym("n")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("end"), sym("i64"), sym("n")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sb"), 2],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                                            vec![
                                                sym("if"),
                                                vec![sym("u>"), vec![sym("-"), sym("n"), sym("pos")], 64],
                                                vec![sym("set!"), sym("end"), vec![sym("+"), sym("pos"), 64]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("p"),
                                                sym("ptr"),
                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("s")], 14]]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("u>="), vec![sym("-"), sym("end"), sym("pos")], 32],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("q"), sym("ptr"), vec![sym("ptr+"), sym("p"), sym("pos")]],
                                                    vec![
                                                        sym("a"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("load"), sym("i64"), sym("q"), 0],
                                                            vec![sym("load"), sym("i64"), sym("q"), 8]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("b"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("load"), sym("i64"), sym("q"), 16],
                                                            vec![sym("load"), sym("i64"), sym("q"), 24]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("a"), sym("b")], sym("mask")], 0],
                                                    vec![sym("break")]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 32]]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("u>="), vec![sym("-"), sym("end"), sym("pos")], 8],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("load"), sym("i64"), vec![sym("ptr+"), sym("p"), sym("pos")], 0],
                                                        sym("mask")
                                                    ],
                                                    0
                                                ],
                                                vec![sym("break")]
                                            ],
                                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 8]]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("pos"), sym("end")],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("u>="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("pos")]],
                                                    128
                                                ],
                                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                            ],
                                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                        ]
                    ]
                ]
            ],
            xa_air_rt_w1d_bytes_at_rows(vec![
                vec![
                    sym("routine"),
                    "rt_b_bytes_u32_at",
                    4,
                    vec![
                        sym("ret"),
                        vec![
                            sym("fix-word"),
                            vec![
                                sym("shl"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("o")]], 14]
                                ],
                                3
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_u64_at",
                    8,
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("u"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("o")]], 14]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("shr"), sym("u"), 60], 0],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("u"), 3]]]
                        ],
                        vec![sym("tailcall"), "rt_w1d_alloc_big2", 1, sym("u")]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_i64_at",
                    8,
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("v"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("o")]], 14]
                            ],
                            vec![sym("sv"), sym("i64"), vec![sym("shl"), sym("v"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("sar"), sym("sv"), 3], sym("v")],
                            vec![sym("ret"), vec![sym("fix-word"), sym("sv")]]
                        ],
                        vec![sym("tailcall"), "rt_w1d_i64_to_val", sym("v")]
                    ]
                ]
            ])
        ]
    )
}

/// Part 2 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_bytes_patch_u32_slow` .. `rt_b_bytes_patch_u32` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_bytes_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_bytes_patch_u32_slow",
            vec![vec![sym("s"), sym("val")], vec![sym("o"), sym("i64")], vec![sym("val_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("s")]], 6]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("slen"), 6]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("val_v")]],
                        vec![
                            sym("uv"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("wv"), 7], 0],
                                vec![sym("sar"), sym("wv"), 3],
                                vec![sym("call"), "rt_w1d_val_to_low_u64", sym("val_v")]
                            ]
                        ],
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc_any", sym("slen")]],
                        vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                        vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("oo"), 16]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]],
                        sym("slen")
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("oo"), 16], sym("o")]],
                        0,
                        vec![sym("trunc"), sym("i32"), sym("uv")]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_bytes_patch_copy_long",
            vec![
                vec![sym("cur"), sym("i64")],
                vec![sym("ws"), sym("i64")],
                vec![sym("slen"), sym("i64")],
                vec![sym("o"), sym("i64")],
                vec![sym("uv"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]],
                vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]],
                sym("slen")
            ],
            vec![
                sym("store"),
                sym("i32"),
                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("cur"), 16], sym("o")]],
                0,
                vec![sym("trunc"), sym("i32"), sym("uv")]
            ],
            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
        ],
        vec![
            sym("routine"),
            "rt_w1d_bytes_patch_fill",
            vec![
                vec![sym("cur"), sym("i64")],
                vec![sym("ws"), sym("i64")],
                vec![sym("slen"), sym("i64")],
                vec![sym("o"), sym("i64")],
                vec![sym("uv"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]]],
                    vec![sym("rem"), sym("i64"), sym("slen")]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("rem"), 8],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("dp"),
                            vec![sym("-"), sym("rem"), 8],
                            vec![sym("load"), sym("i64"), sym("sp"), vec![sym("-"), sym("rem"), 8]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("rem"), 8],
                            vec![sym("store"), sym("i64"), sym("dp"), 0, vec![sym("load"), sym("i64"), sym("sp"), 0]],
                            vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 8]],
                            vec![sym("set!"), sym("sp"), vec![sym("ptr+"), sym("sp"), 8]],
                            vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 8]]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i32"), sym("dp"), 0, vec![sym("load"), sym("i32"), sym("sp"), 0]],
                        vec![
                            sym("store"),
                            sym("i32"),
                            sym("dp"),
                            vec![sym("-"), sym("rem"), 4],
                            vec![sym("load"), sym("i32"), sym("sp"), vec![sym("-"), sym("rem"), 4]]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("cur"), 16], sym("o")]],
                    0,
                    vec![sym("trunc"), sym("i32"), sym("uv")]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_patch_u32",
            vec![vec![sym("s"), sym("val")], vec![sym("off"), sym("val")], vec![sym("val_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("off")]],
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("val_v")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wo"), 7], 0],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("o"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("o"), 0],
                            vec![sym(">"), sym("o"), vec![sym("-"), sym("slen"), 4]]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wv"), 7], 0],
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_bytes_patch_u32_slow",
                            vec![sym("i64->val"), sym("ws")],
                            sym("o"),
                            vec![sym("i64->val"), sym("wv")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("slen"), 24], -8]],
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
                                "rt_w1d_bytes_patch_u32_slow",
                                vec![sym("i64->val"), sym("ws")],
                                sym("o"),
                                vec![sym("i64->val"), sym("wv")]
                            ]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let"),
                            vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("slen")],
                            vec![
                                sym("store"),
                                sym("i8"),
                                sym("pp"),
                                vec![sym("+"), 16, sym("slen")],
                                vec![sym("trunc"), sym("i8"), 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("slen"), 64],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_bytes_patch_copy_long",
                                sym("cur"),
                                sym("ws"),
                                sym("slen"),
                                sym("o"),
                                vec![sym("sar"), sym("wv"), 3]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_bytes_patch_fill",
                            sym("cur"),
                            sym("ws"),
                            sym("slen"),
                            sym("o"),
                            vec![sym("sar"), sym("wv"), 3]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Fixnum word loads and integer appends: little-endian u16/u56 and big-endian u16/u32 string loads, and the
/// low 2, 4, 7 or 8 bytes of an exact integer appended to a strbuf with strbuf-push-byte! ownership semantics.
// local
fn xa_air_rt_w1d_bytes_word() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            xa_air_rt_w1d_bytes_at_rows(vec![
                vec![
                    sym("routine"),
                    "rt_b_bytes_u16_at",
                    2,
                    vec![
                        sym("ret"),
                        vec![
                            sym("fix-word"),
                            vec![
                                sym("shl"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("o")]], 14]
                                ],
                                3
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_u56_at",
                    7,
                    vec![
                        sym("ret"),
                        vec![
                            sym("fix-word"),
                            vec![
                                sym("shl"),
                                vec![
                                    sym("shr"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("o")]], 13],
                                    8
                                ],
                                3
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_u16be_at",
                    2,
                    vec![
                        sym("ret"),
                        vec![
                            sym("fix-word"),
                            vec![
                                sym("shl"),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![
                                            sym("bswap32"),
                                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("o")]], 12]
                                        ]
                                    ],
                                    65535
                                ],
                                3
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_u32be_at",
                    4,
                    vec![
                        sym("ret"),
                        vec![
                            sym("fix-word"),
                            vec![
                                sym("shl"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![
                                        sym("bswap32"),
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("o")]], 14]
                                    ]
                                ],
                                3
                            ]
                        ]
                    ]
                ]
            ]),
            vec![
                vec![
                    sym("routine"),
                    "rt_w1d_strbuf_word_commit",
                    vec![
                        vec![sym("out"), sym("val")],
                        vec![sym("v"), sym("i64")],
                        vec![sym("k"), sym("i64")],
                        vec![sym("n"), sym("i64")]
                    ],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("out")]]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("k"), 8],
                            vec![sym("store"), sym("i64"), sym("p"), vec![sym("+"), sym("n"), 19], sym("v")],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("k"), 7],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("p"),
                                        vec![sym("+"), sym("n"), 19],
                                        vec![sym("trunc"), sym("i32"), sym("v")]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("p"),
                                        vec![sym("+"), sym("n"), 22],
                                        vec![sym("trunc"), sym("i32"), vec![sym("shr"), sym("v"), 24]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("k"), 4],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("p"),
                                        vec![sym("+"), sym("n"), 19],
                                        vec![sym("trunc"), sym("i32"), sym("v")]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i16"),
                                        sym("p"),
                                        vec![sym("+"), sym("n"), 19],
                                        vec![sym("trunc"), sym("i16"), sym("v")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("k")]],
                        vec![sym("ret"), sym("out")]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_strbuf_push_word",
                    vec![
                        vec![sym("sb"), sym("val")],
                        vec![sym("x"), sym("val")],
                        vec![sym("k"), sym("i64")],
                        vec![sym("unique"), sym("i64")]
                    ],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![vec![sym("v"), sym("i64"), vec![sym("call"), "rt_w1d_val_to_low_u64", sym("x")]]],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("out"), sym("val")], vec![sym("n"), sym("i64")]],
                            vec![sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("k"), sym("unique")],
                            vec![sym("tailcall"), "rt_w1d_strbuf_word_commit", sym("out"), sym("v"), sym("k"), sym("n")]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_strbuf_push_word_fbip",
                    vec![vec![sym("sb"), sym("val")], vec![sym("x"), sym("val")], vec![sym("k"), sym("i64")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("wx"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                            vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sb")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("wx"), 7], 0],
                                vec![sym("!="), vec![sym("and"), sym("ws"), 7], 5],
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                            ],
                            vec![sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), sym("k"), 1]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("ws")]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                                vec![sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), sym("k"), 1]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), vec![sym("+"), sym("n"), sym("k")], vec![sym("load"), sym("i64"), sym("p"), 11]],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                                    ],
                                    vec![sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), sym("k"), 1]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_strbuf_word_commit",
                                    sym("sb"),
                                    vec![sym("sar"), sym("wx"), 3],
                                    sym("k"),
                                    sym("n")
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                vec![
                    sym("routine"),
                    sym("__nm__"),
                    vec![vec![sym("sb"), sym("val")], vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    sym("__body__")
                ],
                vec![sym("__nm__"), sym("__body__")],
                vec![
                    vec![
                        "rt_b_strbuf_push_u16",
                        vec![sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), 2, 0]
                    ],
                    vec![
                        "rt_fbip_strbuf_push_u16",
                        vec![sym("tailcall"), "rt_w1d_strbuf_push_word_fbip", sym("sb"), sym("x"), 2]
                    ],
                    vec![
                        "rt_b_strbuf_push_u32",
                        vec![sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), 4, 0]
                    ],
                    vec![
                        "rt_fbip_strbuf_push_u32",
                        vec![sym("tailcall"), "rt_w1d_strbuf_push_word_fbip", sym("sb"), sym("x"), 4]
                    ],
                    vec![
                        "rt_b_strbuf_push_u56",
                        vec![sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), 7, 0]
                    ],
                    vec![
                        "rt_fbip_strbuf_push_u56",
                        vec![sym("tailcall"), "rt_w1d_strbuf_push_word_fbip", sym("sb"), sym("x"), 7]
                    ],
                    vec![
                        "rt_b_strbuf_push_u64",
                        vec![sym("tailcall"), "rt_w1d_strbuf_push_word", sym("sb"), sym("x"), 8, 0]
                    ],
                    vec![
                        "rt_fbip_strbuf_push_u64",
                        vec![sym("tailcall"), "rt_w1d_strbuf_push_word_fbip", sym("sb"), sym("x"), 8]
                    ]
                ],
                None
            )
        ]
    )
}

/// Part 3 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_find_byte_words` .. `rt_w1d_find_byte_short` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_bytes_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_find_byte_words",
            vec![
                vec![sym("sp"), sym("ptr")],
                vec![sym("start"), sym("i64")],
                vec![sym("slen"), sym("i64")],
                vec![sym("target"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym(">="), vec![sym("-"), sym("slen"), sym("start")], 64],
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                0
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1x_find_byte_avx", sym("sp"), sym("start"), sym("slen"), sym("target")]
                    ],
                    vec![sym("tailcall"), "rt_w1x_find_byte_sse", sym("sp"), sym("start"), sym("slen"), sym("target")]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("if"),
                        vec![sym(">="), vec![sym("-"), sym("slen"), sym("start")], 16],
                        vec![sym("tailcall"), "rt_w1x_find_byte_sse", sym("sp"), sym("start"), sym("slen"), sym("target")]
                    ],
                    sym("__swar_fb__")
                ],
                vec![sym("portable"), sym("__swar_fb__")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_find_byte_short",
            vec![
                vec![sym("sp"), sym("ptr")],
                vec![sym("p1"), sym("i64")],
                vec![sym("slen"), sym("i64")],
                vec![sym("target"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("+"), sym("p1"), 16], sym("slen")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("vt"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], sym("target")]
                                ],
                                vec![
                                    sym("m0"),
                                    sym("i64"),
                                    vec![
                                        sym("vmask"),
                                        vec![
                                            sym("veq"),
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("p1")],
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
                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("p1"), vec![sym("ctz"), sym("m0")]], 3]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("pos"), sym("i64"), vec![sym("+"), sym("p1"), 16]],
                                    vec![sym("cap"), sym("i64"), vec![sym("+"), sym("p1"), 144]]
                                ],
                                vec![sym("if"), vec![sym(">"), sym("cap"), sym("slen")], vec![sym("set!"), sym("cap"), sym("slen")]],
                                vec![
                                    sym("while"),
                                    vec![sym("<="), vec![sym("+"), sym("pos"), 32], sym("cap")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("v0"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![
                                                    sym("veq"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")],
                                                    sym("vt")
                                                ]
                                            ],
                                            vec![
                                                sym("v1"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![
                                                    sym("veq"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("+"), sym("pos"), 16]],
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
                                                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("ma")]], 3]]
                                                    ],
                                                    vec![
                                                        sym("ret"),
                                                        vec![
                                                            sym("fix-word"),
                                                            vec![
                                                                sym("shl"),
                                                                vec![sym("+"), vec![sym("+"), sym("pos"), 16], vec![sym("ctz"), vec![sym("vmask"), sym("v1")]]],
                                                                3
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 32]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("cap")],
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
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")],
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
                                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m1")]], 3]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("pos"), sym("slen"), sym("target")]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p1"), sym("slen"), sym("target")]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("+"), sym("p1"), 16], sym("slen")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("vt"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], sym("target")]
                                ],
                                vec![
                                    sym("e0"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![
                                        sym("veq"),
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], vec![sym("ptr+"), sym("sp"), sym("p1")], 0],
                                        sym("vt")
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("vred"), sym("min"), sym("e0")], 0],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("fix-word"),
                                        vec![sym("shl"), vec![sym("+"), sym("p1"), vec![sym("ctz"), vec![sym("vmask"), sym("e0")]]], 3]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("p2"), sym("i64"), vec![sym("+"), sym("p1"), 16]]],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("p2"), 16], sym("slen")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("e1"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![
                                                    sym("veq"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], vec![sym("ptr+"), sym("sp"), sym("p2")], 0],
                                                    sym("vt")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("vred"), sym("min"), sym("e1")], 0],
                                            vec![
                                                sym("ret"),
                                                vec![
                                                    sym("fix-word"),
                                                    vec![sym("shl"), vec![sym("+"), sym("p2"), vec![sym("ctz"), vec![sym("vmask"), sym("e1")]]], 3]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1d_find_byte_words",
                                            sym("sp"),
                                            vec![sym("+"), sym("p2"), 16],
                                            sym("slen"),
                                            sym("target")
                                        ]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p2"), sym("slen"), sym("target")]
                            ]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p1"), sym("slen"), sym("target")]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![sym(">"), vec![sym("+"), sym("p1"), 8], sym("slen")],
                        vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p1"), sym("slen"), sym("target")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ones"), sym("i64"), 72340172838076673],
                            vec![sym("pat"), sym("i64"), vec![sym("*"), sym("target"), sym("ones")]],
                            vec![
                                sym("x0"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), sym("sp"), sym("p1")], sym("pat")]
                            ],
                            vec![
                                sym("hz0"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("and"), vec![sym("-"), sym("x0"), sym("ones")], vec![sym("xor"), sym("x0"), -1]],
                                    -9187201950435737472
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("hz0"), 0],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("fix-word"),
                                    vec![sym("shl"), vec![sym("+"), sym("p1"), vec![sym("shr"), vec![sym("ctz"), sym("hz0")], 3]], 3]
                                ]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_find_byte_words",
                            sym("sp"),
                            vec![sym("+"), sym("p1"), 8],
                            sym("slen"),
                            sym("target")
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 4 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_b_bytes_find_byte` .. `rt_b_bytes_skip_ws` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_bytes_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_bytes_find_byte",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")], vec![sym("byte_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wstart"), sym("i64"), vec![sym("val->i64"), sym("start")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("byte_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("+"), sym("ws"), 6], vec![sym("or"), sym("wstart"), sym("wb")]],
                                7
                            ],
                            0
                        ],
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_bytes_find_byte_full",
                        vec![sym("i64->val"), sym("ws")],
                        vec![sym("i64->val"), sym("wstart")],
                        vec![sym("i64->val"), sym("wb")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wstart"), 3]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("pos"), sym("slen")],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("pos"), 0],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_bytes_find_byte_full",
                                vec![sym("i64->val"), sym("ws")],
                                vec![sym("i64->val"), sym("wstart")],
                                vec![sym("i64->val"), sym("wb")]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]]],
                            vec![sym("target"), sym("i64"), vec![sym("and"), vec![sym("sar"), sym("wb"), 3], 255]]
                        ],
                        vec![
                            sym("impl"),
                            vec![
                                sym("x86-64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("slen"), 16],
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
                                            vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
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
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")],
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
                                                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m0")]], 3]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![sym("p"), sym("i64"), vec![sym("+"), sym("pos"), 16]],
                                                        vec![sym("cap"), sym("i64"), vec![sym("+"), sym("pos"), 144]]
                                                    ],
                                                    vec![sym("if"), vec![sym(">"), sym("cap"), sym("slen")], vec![sym("set!"), sym("cap"), sym("slen")]],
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
                                                    vec![sym("if"), vec![sym("=="), sym("p"), sym("slen")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("<"), vec![sym("-"), sym("slen"), sym("p")], 16],
                                                        vec![
                                                            sym("let*"),
                                                            vec![
                                                                vec![sym("last"), sym("i64"), vec![sym("-"), sym("slen"), 16]],
                                                                vec![
                                                                    sym("mt"),
                                                                    sym("i64"),
                                                                    vec![
                                                                        sym("shr"),
                                                                        vec![
                                                                            sym("vmask"),
                                                                            vec![
                                                                                sym("veq"),
                                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("last")],
                                                                                sym("vt")
                                                                            ]
                                                                        ],
                                                                        vec![sym("-"), sym("p"), sym("last")]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("ret"),
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("!="), sym("mt"), 0],
                                                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("p"), vec![sym("ctz"), sym("mt")]], 3]],
                                                                    vec![sym("i64->val"), -8]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p"), sym("slen"), sym("target")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("last"), sym("i64"), vec![sym("-"), sym("slen"), 16]],
                                                vec![
                                                    sym("mt"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("shr"),
                                                        vec![
                                                            sym("vmask"),
                                                            vec![
                                                                sym("veq"),
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("last")],
                                                                sym("vt")
                                                            ]
                                                        ],
                                                        vec![sym("-"), sym("pos"), sym("last")]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("ret"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("mt"), 0],
                                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("mt")]], 3]],
                                                    vec![sym("i64->val"), -8]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), vec![sym("-"), sym("slen"), sym("pos")], 8],
                                    vec![sym("tailcall"), "rt_w1x_find_byte_sse", sym("sp"), sym("pos"), sym("slen"), sym("target")]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("pos"), sym("slen")],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                            sym("target")
                                        ],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), -8]]
                            ],
                            vec![
                                sym("portable"),
                                vec![sym("tailcall"), "rt_w1d_find_byte_short", sym("sp"), sym("pos"), sym("slen"), sym("target")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_skip_ws",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wstart"), sym("i64"), vec![sym("val->i64"), sym("start")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("or"), vec![sym("+"), sym("ws"), 6], sym("wstart")], 7],
                            0
                        ],
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_bytes_skip_ws_full",
                        vec![sym("i64->val"), sym("ws")],
                        vec![sym("i64->val"), sym("wstart")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wstart"), 3]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("pos"), sym("slen")],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("pos"), 0],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_bytes_skip_ws_full",
                                vec![sym("i64->val"), sym("ws")],
                                vec![sym("i64->val"), sym("wstart")]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b0"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ws")], vec![sym("+"), sym("pos"), 14]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("b0"), 32],
                            vec![sym("ret"), vec![sym("i64->val"), sym("wstart")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("b0"), 32],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("b0"), 10],
                                    vec![sym("and"), vec![sym("!="), sym("b0"), 9], vec![sym("!="), sym("b0"), 13]]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), sym("wstart")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("pos1"), sym("i64"), vec![sym("+"), sym("pos"), 1]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("pos1"), sym("slen")],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("b1"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ws")], vec![sym("+"), sym("pos"), 15]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("b1"), 32],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("wstart"), 8]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("b1"), 32],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("b1"), 10],
                                        vec![sym("and"), vec![sym("!="), sym("b1"), 9], vec![sym("!="), sym("b1"), 13]]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("wstart"), 8]]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("pos2"), sym("i64"), vec![sym("+"), sym("pos"), 2]]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("pos2"), sym("slen")],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                            ],
                            vec![
                                sym("impl"),
                                vec![
                                    sym("x86-64"),
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("<="), vec![sym("+"), sym("pos2"), 16], sym("slen")],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("vsp"),
                                                        vec![sym("vec"), sym("i8"), 16],
                                                        vec![
                                                            sym("vload"),
                                                            vec![sym("vec"), sym("i8"), 16],
                                                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_simd_ws"]]],
                                                            96
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("m"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("xor"),
                                                            vec![
                                                                sym("vmask"),
                                                                vec![
                                                                    sym("veq"),
                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos2")],
                                                                    sym("vsp")
                                                                ]
                                                            ],
                                                            65535
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("m"), 0],
                                                    vec![
                                                        sym("let*"),
                                                        vec![
                                                            vec![sym("p0"), sym("i64"), vec![sym("+"), sym("pos2"), vec![sym("ctz"), sym("m")]]],
                                                            vec![
                                                                sym("b"),
                                                                sym("i64"),
                                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("p0")]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("u>"), sym("b"), 32],
                                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("p0"), 3]]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("!="), sym("b"), 10],
                                                                vec![sym("and"), vec![sym("!="), sym("b"), 9], vec![sym("!="), sym("b"), 13]]
                                                            ],
                                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("p0"), 3]]]
                                                        ],
                                                        vec![
                                                            sym("tailcall"),
                                                            "rt_w1d_skip_ws_rest",
                                                            vec![sym("+"), sym("ws"), 14],
                                                            vec![sym("+"), sym("p0"), 1],
                                                            sym("slen")
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("tailcall"),
                                                    "rt_w1d_skip_ws_rest",
                                                    vec![sym("+"), sym("ws"), 14],
                                                    vec![sym("+"), sym("pos2"), 16],
                                                    sym("slen")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1d_skip_ws_rest",
                                            vec![sym("+"), sym("ws"), 14],
                                            sym("pos2"),
                                            sym("slen")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_skip_ws_rest",
                                        vec![sym("+"), sym("ws"), 14],
                                        sym("pos2"),
                                        sym("slen")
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

/// Part 5 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_skip_ws_rest` .. `rt_b_bytes_scan_atom` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_bytes_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_skip_ws_rest",
            vec![vec![sym("sp_i"), sym("i64")], vec![sym("pos"), sym("i64")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("sp_i")]]],
                vec![
                    sym("impl"),
                    vec![
                        sym("x86-64"),
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("vsp"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![
                                            sym("vload"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_simd_ws"]]],
                                            96
                                        ]
                                    ],
                                    vec![
                                        sym("m0"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            vec![
                                                sym("vmask"),
                                                vec![
                                                    sym("veq"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")],
                                                    sym("vsp")
                                                ]
                                            ],
                                            65535
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("m0"), 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("p0"), sym("i64"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m0")]]],
                                            vec![
                                                sym("b0"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("p0")]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("u>"), sym("b0"), 32],
                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("p0"), 3]]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("b0"), 10],
                                                vec![sym("and"), vec![sym("!="), sym("b0"), 9], vec![sym("!="), sym("b0"), 13]]
                                            ],
                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("p0"), 3]]]
                                        ],
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("p0"), 1]]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("nonsp"), sym("i64"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![sym("=="), 1, 1],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("m"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("xor"),
                                                            vec![
                                                                sym("vmask"),
                                                                vec![
                                                                    sym("veq"),
                                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")],
                                                                    sym("vsp")
                                                                ]
                                                            ],
                                                            65535
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("m"), 0],
                                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m")]]],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("b"),
                                                                    sym("i64"),
                                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("u>"), sym("b"), 32],
                                                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![
                                                                    sym("and"),
                                                                    vec![sym("!="), sym("b"), 10],
                                                                    vec![sym("and"), vec![sym("!="), sym("b"), 9], vec![sym("!="), sym("b"), 13]]
                                                                ],
                                                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                                            ],
                                                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                                                            vec![sym("set!"), sym("nonsp"), vec![sym("+"), sym("nonsp"), 1]],
                                                            vec![
                                                                sym("if"),
                                                                vec![
                                                                    sym("and"),
                                                                    vec![sym(">="), sym("nonsp"), 2],
                                                                    vec![sym(">="), vec![sym("-"), sym("slen"), sym("pos")], 32],
                                                                    vec![
                                                                        sym("!="),
                                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                                                        0
                                                                    ]
                                                                ],
                                                                vec![sym("tailcall"), "rt_w1x_skip_ws_avx", sym("sp"), sym("pos"), sym("slen")]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym(">"), vec![sym("+"), sym("pos"), 16], sym("slen")], vec![sym("break")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("pos"), sym("slen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("b"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("b"), 32],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("b"), 32],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("b"), 10],
                                            vec![sym("and"), vec![sym("!="), sym("b"), 9], vec![sym("!="), sym("b"), 13]]
                                        ],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                    ],
                    vec![
                        sym("aarch64"),
                        vec![
                            sym("if"),
                            vec![sym(">="), vec![sym("-"), sym("slen"), sym("pos")], 16],
                            vec![sym("tailcall"), "rt_w1x_skip_ws_avx", sym("sp"), sym("pos"), sym("slen")]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("lut"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lut_ws"]]]
                        ],
                        vec![sym("lim8"), sym("i64"), vec![sym("-"), sym("slen"), 7]],
                        vec![sym("lim4"), sym("i64"), vec![sym("-"), sym("slen"), 3]]
                    ],
                    vec![
                        sym("while"),
                        vec![
                            sym("and"),
                            vec![sym("<"), sym("pos"), sym("lim8")],
                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), sym("pos")], 2314885530818453536]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 8]]
                    ],
                    sym("__lut4_eq__"),
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("pos"), sym("slen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("c"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c")]],
                                    0
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                            ]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_scan_atom",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wstart"), sym("i64"), vec![sym("val->i64"), sym("start")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("or"), vec![sym("+"), sym("ws"), 6], sym("wstart")], 7],
                            0
                        ],
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_bytes_scan_atom_full",
                        vec![sym("i64->val"), sym("ws")],
                        vec![sym("i64->val"), sym("wstart")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 14]]],
                        vec![sym("w"), sym("i64"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wstart"), 3]]],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("pos"), sym("slen")],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("wstart"), 0],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_bytes_scan_atom_full",
                                    vec![sym("i64->val"), sym("ws")],
                                    vec![sym("i64->val"), sym("wstart")]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), vec![sym("+"), sym("pos"), 8], sym("slen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("lut"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lut_delim"]]]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("pos"), sym("slen")],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("i8"),
                                                    sym("lut"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                                ]
                                            ],
                                            0
                                        ],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                            ]
                        ],
                        vec![sym("set!"), sym("w"), vec![sym("load"), sym("i64"), sym("sp"), sym("pos")]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("or"), sym("w"), vec![sym("-"), sym("w"), 3255307777713450285]]]],
                        vec![
                            sym("let"),
                            vec![vec![sym("x1"), sym("i64"), vec![sym("xor"), sym("w"), 4268070197446523707]]],
                            vec![
                                sym("set!"),
                                sym("m"),
                                vec![
                                    sym("or"),
                                    sym("m"),
                                    vec![sym("and"), vec![sym("-"), sym("x1"), 72340172838076673], vec![sym("xor"), sym("x1"), -1]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("x2"), sym("i64"), vec![sym("xor"), sym("w"), 6944656592455360608]]],
                            vec![
                                sym("set!"),
                                sym("m"),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("or"),
                                        sym("m"),
                                        vec![sym("and"), vec![sym("-"), sym("x2"), 72340172838076673], vec![sym("xor"), sym("x2"), -1]]
                                    ],
                                    -9187201950435737472
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("m"), 0],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_scan_atom_rest",
                                sym("sp"),
                                vec![sym("+"), vec![sym("sar"), sym("wstart"), 3], 8],
                                sym("slen")
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("k8"), sym("i64"), vec![sym("and"), vec![sym("ctz"), sym("m")], 56]],
                                vec![sym("b"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), sym("k8")], 255]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u>="), sym("b"), 64],
                                    vec![sym("=="), vec![sym("and"), vec![sym("shr"), 576482214255011328, sym("b")], 1], 0]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("b"), 96],
                                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("wstart"), sym("k8")]]]
                                    ],
                                    vec![sym("set!"), sym("m"), vec![sym("and"), sym("m"), vec![sym("-"), sym("m"), 1]]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("lut"),
                                                sym("ptr"),
                                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lut_delim"]]]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("!="), sym("m"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("k2"), sym("i64"), vec![sym("and"), vec![sym("ctz"), sym("m")], 56]]],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("!="),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("load"),
                                                                sym("i8"),
                                                                sym("lut"),
                                                                vec![sym("and"), vec![sym("shr"), sym("w"), sym("k2")], 255]
                                                            ]
                                                        ],
                                                        0
                                                    ],
                                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("wstart"), sym("k2")]]]
                                                ],
                                                vec![sym("set!"), sym("m"), vec![sym("and"), sym("m"), vec![sym("-"), sym("m"), 1]]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_scan_atom_rest",
                                        sym("sp"),
                                        vec![sym("+"), vec![sym("sar"), sym("wstart"), 3], 8],
                                        sym("slen")
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("wstart"), sym("k8")]]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 6 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_scan_atom_rest` .. `rt_w1d_json_special` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_bytes_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_scan_atom_rest",
            vec![vec![sym("sp"), sym("ptr")], vec![sym("pos"), sym("i64")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("ak"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_simd_atom_k"]]]
                                ],
                                vec![
                                    sym("k211"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("ak"), 0]
                                ],
                                vec![
                                    sym("k59"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("ak"), 32]
                                ],
                                vec![
                                    sym("k96"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("ak"), 64]
                                ],
                                vec![
                                    sym("v0"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                ],
                                vec![
                                    sym("m0"),
                                    sym("i64"),
                                    vec![
                                        sym("vmask"),
                                        vec![
                                            sym("vor"),
                                            vec![sym("vor"), vec![sym("vadd"), sym("v0"), sym("k211")], sym("v0")],
                                            vec![sym("vor"), vec![sym("veq"), sym("v0"), sym("k59")], vec![sym("veq"), sym("v0"), sym("k96")]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("m0"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("lut"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lut_delim"]]]
                                        ],
                                        vec![sym("idx0"), sym("i64"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m0")]]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("i8"),
                                                    sym("lut"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("idx0")]]
                                                ]
                                            ],
                                            0
                                        ],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("idx0"), 3]]]
                                    ],
                                    vec![sym("set!"), sym("m0"), vec![sym("and"), sym("m0"), vec![sym("-"), sym("m0"), 1]]],
                                    vec![
                                        sym("while"),
                                        vec![sym("!="), sym("m0"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("idx"), sym("i64"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m0")]]]],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("load"),
                                                            sym("i8"),
                                                            sym("lut"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                        ]
                                                    ],
                                                    0
                                                ],
                                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("idx"), 3]]]
                                            ],
                                            vec![sym("set!"), sym("m0"), vec![sym("and"), sym("m0"), vec![sym("-"), sym("m0"), 1]]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]],
                            vec![
                                sym("if"),
                                vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("v1"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                        ],
                                        vec![
                                            sym("m1"),
                                            sym("i64"),
                                            vec![
                                                sym("vmask"),
                                                vec![
                                                    sym("vor"),
                                                    vec![sym("vor"), vec![sym("vadd"), sym("v1"), sym("k211")], sym("v1")],
                                                    vec![sym("vor"), vec![sym("veq"), sym("v1"), sym("k59")], vec![sym("veq"), sym("v1"), sym("k96")]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("m1"), 0],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("lut"),
                                                    sym("ptr"),
                                                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lut_delim"]]]
                                                ],
                                                vec![sym("idx1"), sym("i64"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m1")]]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("load"),
                                                            sym("i8"),
                                                            sym("lut"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("idx1")]]
                                                        ]
                                                    ],
                                                    0
                                                ],
                                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("idx1"), 3]]]
                                            ],
                                            vec![sym("set!"), sym("m1"), vec![sym("and"), sym("m1"), vec![sym("-"), sym("m1"), 1]]],
                                            vec![
                                                sym("while"),
                                                vec![sym("!="), sym("m1"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("idx"), sym("i64"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m1")]]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("!="),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![
                                                                    sym("load"),
                                                                    sym("i8"),
                                                                    sym("lut"),
                                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                                ]
                                                            ],
                                                            0
                                                        ],
                                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("idx"), 3]]]
                                                    ],
                                                    vec![sym("set!"), sym("m1"), vec![sym("and"), sym("m1"), vec![sym("-"), sym("m1"), 1]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), vec![sym("-"), sym("slen"), sym("pos")], 32],
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1x_scan_atom_avx", sym("sp"), sym("pos"), sym("slen")]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("v"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                        ],
                                        vec![
                                            sym("m"),
                                            sym("i64"),
                                            vec![
                                                sym("vmask"),
                                                vec![
                                                    sym("vor"),
                                                    vec![sym("vor"), vec![sym("vadd"), sym("v"), sym("k211")], sym("v")],
                                                    vec![sym("vor"), vec![sym("veq"), sym("v"), sym("k59")], vec![sym("veq"), sym("v"), sym("k96")]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("m"), 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("lut"),
                                                    sym("ptr"),
                                                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lut_delim"]]]
                                                ]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("!="), sym("m"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("idx"), sym("i64"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m")]]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("!="),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![
                                                                    sym("load"),
                                                                    sym("i8"),
                                                                    sym("lut"),
                                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                                ]
                                                            ],
                                                            0
                                                        ],
                                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("idx"), 3]]]
                                                    ],
                                                    vec![sym("set!"), sym("m"), vec![sym("and"), sym("m"), vec![sym("-"), sym("m"), 1]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
                        vec![sym("tailcall"), "rt_w1x_scan_atom_avx", sym("sp"), sym("pos"), sym("slen")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("c01"), sym("i64"), 72340172838076673],
                            vec![
                                sym("lut"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lut_delim"]]]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("pos"), 8], sym("slen")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), sym("pos")]],
                                    vec![sym("m"), sym("i64"), vec![sym("or"), sym("w"), vec![sym("-"), sym("w"), 3255307777713450285]]],
                                    vec![sym("x"), sym("i64"), vec![sym("xor"), sym("w"), 4268070197446523707]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("m"),
                                    vec![
                                        sym("or"),
                                        sym("m"),
                                        vec![sym("and"), vec![sym("-"), sym("x"), sym("c01")], vec![sym("xor"), sym("x"), -1]]
                                    ]
                                ],
                                vec![sym("set!"), sym("x"), vec![sym("xor"), sym("w"), 6944656592455360608]],
                                vec![
                                    sym("set!"),
                                    sym("m"),
                                    vec![
                                        sym("and"),
                                        vec![
                                            sym("or"),
                                            sym("m"),
                                            vec![sym("and"), vec![sym("-"), sym("x"), sym("c01")], vec![sym("xor"), sym("x"), -1]]
                                        ],
                                        -9187201950435737472
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("m"), 0],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 8]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("idx"),
                                                sym("i64"),
                                                vec![sym("+"), sym("pos"), vec![sym("shr"), vec![sym("ctz"), sym("m")], 3]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("load"),
                                                        sym("i8"),
                                                        sym("lut"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("idx")]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("idx"), 3]]]
                                        ],
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("idx"), 1]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("lut"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lut_delim"]]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("pos"), sym("slen")],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i8"),
                                    sym("lut"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                ]
                            ],
                            0
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                    ],
                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                ],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_json_special",
            vec![vec![sym("sp_i"), sym("i64")], vec![sym("pos"), sym("i64")], vec![sym("lim"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("sp_i")]]],
                vec![
                    sym("impl"),
                    vec![
                        sym("x86-64"),
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("lim")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("v32"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 32]
                                    ],
                                    vec![
                                        sym("quote_v"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 34]
                                    ],
                                    vec![
                                        sym("slash_v"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 92]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("lim")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("w"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                            ],
                                            vec![
                                                sym("hit"),
                                                sym("i64"),
                                                vec![
                                                    sym("vmask"),
                                                    vec![
                                                        sym("vor"),
                                                        vec![sym("vgt"), sym("v32"), sym("w")],
                                                        vec![
                                                            sym("vor"),
                                                            vec![sym("veq"), sym("w"), sym("quote_v")],
                                                            vec![sym("veq"), sym("w"), sym("slash_v")]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("hit"), 0],
                                            vec![
                                                sym("ret"),
                                                vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("hit")]], 3]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("aarch64"),
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("lim")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("v32"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 32]
                                    ],
                                    vec![
                                        sym("quote_v"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 34]
                                    ],
                                    vec![
                                        sym("slash_v"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 92]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("lim")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("w"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                            ],
                                            vec![
                                                sym("acc"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![
                                                    sym("vor"),
                                                    vec![sym("vgt"), sym("v32"), sym("w")],
                                                    vec![
                                                        sym("vor"),
                                                        vec![sym("veq"), sym("w"), sym("quote_v")],
                                                        vec![sym("veq"), sym("w"), sym("slash_v")]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), vec![sym("vred"), sym("min"), sym("acc")], 0],
                                            vec![
                                                sym("ret"),
                                                vec![
                                                    sym("fix-word"),
                                                    vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), vec![sym("vmask"), sym("acc")]]], 3]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("pos"), 8], sym("lim")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), sym("pos")]],
                                    vec![sym("q"), sym("i64"), vec![sym("xor"), sym("w"), 2459565876494606882]],
                                    vec![sym("b"), sym("i64"), vec![sym("xor"), sym("w"), 6655295901103053916]],
                                    vec![
                                        sym("low"),
                                        sym("i64"),
                                        vec![sym("or"), sym("w"), vec![sym("-"), sym("w"), 2314885530818453536]]
                                    ],
                                    vec![
                                        sym("m"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            sym("low"),
                                            vec![
                                                sym("or"),
                                                vec![sym("and"), vec![sym("-"), sym("q"), 72340172838076673], vec![sym("xor"), sym("q"), -1]],
                                                vec![sym("and"), vec![sym("-"), sym("b"), 72340172838076673], vec![sym("xor"), sym("b"), -1]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("hit"), sym("i64"), vec![sym("and"), sym("m"), -9187201950435737472]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("hit"), 0],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("fix-word"),
                                            vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("shr"), vec![sym("ctz"), sym("hit")], 3]], 3]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 8]]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("pos"), sym("lim")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("b"), 32],
                                vec![sym(">="), sym("b"), 128],
                                vec![sym("=="), sym("b"), 34],
                                vec![sym("=="), sym("b"), 92]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                        ]
                    ],
                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                ],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("lim"), 3]]]
            ]
        ]
    ]
}

/// Part 7b of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_b_bytes_find_json_special` .. `rt_b_strbufp` (4 routines).
// local
fn xa_air_rt_w1d_bytes_part_07b() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_bytes_find_json_special",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")], vec![sym("end"), sym("val")]],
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
                    vec![
                        sym("or"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("xor"), sym("ws"), 2], vec![sym("or"), sym("a"), sym("b")]],
                                7
                            ],
                            0
                        ],
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![sym("tailcall"), "rt_w1d_bounded_scan", sym("s"), sym("start"), sym("end"), 1, 0]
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
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("lo"), sym("hi")],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("hi"), 3]]]
                    ],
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
                                                sym("v32"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 32]
                                            ],
                                            vec![
                                                sym("qv"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 34]
                                            ],
                                            vec![
                                                sym("sv"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 92]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<="), vec![sym("+"), sym("lo"), 16], sym("hi")],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("w"),
                                                        vec![sym("vec"), sym("i8"), 16],
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("lo")]
                                                    ],
                                                    vec![
                                                        sym("hit"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("vmask"),
                                                            vec![
                                                                sym("vor"),
                                                                vec![sym("vgt"), sym("v32"), sym("w")],
                                                                vec![sym("vor"), vec![sym("veq"), sym("w"), sym("qv")], vec![sym("veq"), sym("w"), sym("sv")]]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("hit"), 0],
                                                    vec![
                                                        sym("ret"),
                                                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("lo"), vec![sym("ctz"), sym("hit")]], 3]]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("lo"), vec![sym("+"), sym("lo"), 16]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("lo"), sym("hi")],
                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("hi"), 3]]]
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
                                                    sym("w"),
                                                    vec![sym("vec"), sym("i8"), 16],
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("base")]
                                                ],
                                                vec![
                                                    sym("hit"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("shr"),
                                                        vec![
                                                            sym("vmask"),
                                                            vec![
                                                                sym("vor"),
                                                                vec![sym("vgt"), sym("v32"), sym("w")],
                                                                vec![sym("vor"), vec![sym("veq"), sym("w"), sym("qv")], vec![sym("veq"), sym("w"), sym("sv")]]
                                                            ]
                                                        ],
                                                        vec![sym("-"), sym("lo"), sym("base")]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("hit"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("idx"), sym("i64"), vec![sym("+"), sym("lo"), vec![sym("ctz"), sym("hit")]]]],
                                                    vec![
                                                        sym("ret"),
                                                        vec![
                                                            sym("fix-word"),
                                                            vec![
                                                                sym("shl"),
                                                                vec![sym("select"), vec![sym("<"), sym("idx"), sym("hi")], sym("idx"), sym("hi")],
                                                                3
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("hi"), 3]]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("aarch64"),
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("lo"), 16], sym("hi")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("v32"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 32]
                                            ],
                                            vec![
                                                sym("qv"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 34]
                                            ],
                                            vec![
                                                sym("sv"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 92]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<="), vec![sym("+"), sym("lo"), 16], sym("hi")],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("w"),
                                                        vec![sym("vec"), sym("i8"), 16],
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("lo")]
                                                    ],
                                                    vec![
                                                        sym("acc"),
                                                        vec![sym("vec"), sym("i8"), 16],
                                                        vec![
                                                            sym("vor"),
                                                            vec![sym("vgt"), sym("v32"), sym("w")],
                                                            vec![sym("vor"), vec![sym("veq"), sym("w"), sym("qv")], vec![sym("veq"), sym("w"), sym("sv")]]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("<"), vec![sym("vred"), sym("min"), sym("acc")], 0],
                                                    vec![
                                                        sym("ret"),
                                                        vec![
                                                            sym("fix-word"),
                                                            vec![sym("shl"), vec![sym("+"), sym("lo"), vec![sym("ctz"), vec![sym("vmask"), sym("acc")]]], 3]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("lo"), vec![sym("+"), sym("lo"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("if"),
                                    vec![sym(">="), vec![sym("-"), sym("hi"), sym("lo")], 16],
                                    vec![sym("tailcall"), "rt_w1d_json_special", vec![sym("+"), sym("ws"), 14], sym("lo"), sym("hi")]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("lo"), sym("hi")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("lo")]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), sym("c"), 32],
                                        vec![sym(">="), sym("c"), 128],
                                        vec![sym("=="), sym("c"), 34],
                                        vec![sym("=="), sym("c"), 92]
                                    ],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("lo"), 3]]]
                                ]
                            ],
                            vec![sym("set!"), sym("lo"), vec![sym("+"), sym("lo"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("hi"), 3]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_skip_json_ws",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")], vec![sym("end"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1d_bounded_scan", sym("s"), sym("start"), sym("end"), 2, 0]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_alloc",
            vec![vec![sym("cap"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                vec![sym("tailcall"), "rt_w1d_strbuf_alloc_arena", sym("cap"), sym("n")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("size"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("cap"), 32], -8]],
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("size")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("u<"), sym("size"), 262144],
                        vec![sym("u>="), sym("nxt"), sym("cur")],
                        vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("size"), 8], 208]],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                        vec![sym("store"), sym("i64"), sym("pp"), 16, sym("cap")],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_strbuf_alloc_slow", sym("cap"), sym("n"), sym("size")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_strbufp",
            vec![vec![sym("sb"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]]],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("w"), 7], 5], vec![sym("ret"), vec![None]]],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 248],
                            208
                        ],
                        vec![sym("true")],
                        vec![None]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 8a of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_strbuf_err` .. `rt_w1d_strbuf_reserve` (6 routines).
// local
fn xa_air_rt_w1d_bytes_part_08a() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_strbuf_err",
            vec![vec![sym("sb"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("tailcall"),
                "rt_w1d_err_expects_val",
                vec![sym("data"), "rt_d_ef_strbuf"],
                vec![sym("val->i64"), sym("sb")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_strbuf_new",
            vec![vec![sym("cap"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("cap")]],
                    vec![sym("n"), sym("i64"), vec![sym("sar"), sym("w"), 3]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 0],
                        vec![sym("u>"), sym("n"), 268435456]
                    ],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("size"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("n"), 32], 32, sym("n")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("size"), 6]]]
                    ],
                    vec![sym("tailcall"), "rt_w1d_strbuf_alloc", sym("size"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_strbuf_len",
            vec![vec![sym("sb"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 248],
                        208
                    ],
                    vec![sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("fix-word"),
                        vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 3], 3]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_writable",
            vec![vec![sym("sb"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("sb")], 5]],
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![sym("ab"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u>="), sym("obj"), sym("ns")],
                        vec![sym("u>="), sym("obj"), sym("ab")],
                        vec![sym("u<"), sym("obj"), sym("ne")]
                    ],
                    vec![sym("ret"), 1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("mode"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("and"), vec![sym("!="), sym("mode"), 0], vec![sym("!="), sym("mode"), 3]],
                            vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("old-start")]],
                            vec![sym("u>="), sym("obj"), vec![sym("tc-load"), sym("old-bump")]]
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("ab"), 0],
                            vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0]
                        ],
                        vec![sym("ret"), 1]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("obj")]],
                            vec![sym("totb"), sym("i64"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("p"), 0], 8]],
                            vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 16]],
                            vec![sym("ep"), sym("i64"), vec![sym("tc-load"), sym("arena-epoch")]]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("ep"), 0],
                                    vec![sym("u>="), sym("totb"), vec![sym("+"), sym("cap"), 33]],
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), vec![sym("-"), sym("totb"), 8]]],
                                            0
                                        ],
                                        sym("ep")
                                    ]
                                ],
                                1,
                                0
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_room",
            vec![vec![sym("sb"), sym("val")], vec![sym("extra"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]],
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), vec![sym("+"), sym("n"), sym("extra")], vec![sym("load"), sym("i64"), sym("p"), 11]],
                            vec![sym("=="), vec![sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                        ],
                        vec![sym("ret"), -1]
                    ],
                    vec![sym("ret"), sym("n")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_reserve",
            vec![vec![sym("sb"), sym("val")], vec![sym("extra"), sym("i64")], vec![sym("unique"), sym("i64")]],
            sym("->"),
            vec![sym("val"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 248],
                            208
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call"), "rt_w1d_strbuf_err", sym("sb")],
                        vec![sym("ret"), vec![None], 0]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("sb")]]],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]],
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 11]],
                    vec![sym("need"), sym("i64"), vec![sym("+"), sym("n"), sym("extra")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("need"), 268435456],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None], 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("extra"), 6]]]
                ],
                vec![sym("if"), vec![sym("=="), sym("extra"), 0], vec![sym("ret"), sym("sb"), sym("n")]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("unique"), 0],
                        vec![sym("<="), sym("need"), sym("cap")],
                        vec![sym("!="), vec![sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                    ],
                    vec![sym("ret"), sym("sb"), sym("n")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("next"), sym("i64"), sym("cap")]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("next"), sym("need")],
                        vec![
                            sym("set!"),
                            sym("next"),
                            vec![sym("if"), vec![sym(">"), sym("next"), 134217728], 268435456, vec![sym("shl"), sym("next"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), sym("next"), sym("n")], 6]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("out"), sym("val"), vec![sym("call"), "rt_w1d_strbuf_alloc", sym("next"), sym("n")]]],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("n"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("dst"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 19]]
                                    ],
                                    vec![
                                        sym("src"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("sb")], 19]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u>="), sym("n"), 2048],
                                    vec![sym("memcpy"), sym("dst"), sym("src"), sym("n")],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("n"), 32],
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
                                        sym("__cpy16_n__")
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("out"), sym("n")]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 8b of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_strbuf_push_byte` .. `rt_w1d_strbuf_copy_commit` (4 routines).
// local
fn xa_air_rt_w1d_bytes_part_08b() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_strbuf_push_byte",
            vec![vec![sym("sb"), sym("val")], vec![sym("b"), sym("val")], vec![sym("unique"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("b")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 0],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("out"), sym("val")], vec![sym("n"), sym("i64")]],
                    vec![sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), 1, sym("unique")],
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("out")]]]],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("p"),
                            vec![sym("+"), sym("n"), 19],
                            vec![sym("trunc"), sym("i8"), vec![sym("sar"), sym("w"), 3]]
                        ],
                        vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), 1]],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_strbuf_push_byte",
            vec![vec![sym("sb"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1d_strbuf_push_byte", sym("sb"), sym("b"), 0]
        ],
        vec![
            sym("routine"),
            "rt_fbip_strbuf_push_byte",
            vec![vec![sym("sb"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wb"), 7], 0],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sb")]],
                        vec![sym("mode"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("!="), vec![sym("and"), sym("ws"), 7], 5], vec![sym("=="), sym("mode"), 2]],
                        vec![sym("tailcall"), "rt_w1d_strbuf_push_byte", sym("sb"), sym("b"), 1]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("ws")]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                            vec![sym("tailcall"), "rt_w1d_strbuf_push_byte", sym("sb"), sym("b"), 1]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]],
                                vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 11]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>="), sym("n"), sym("cap")],
                                vec![sym("tailcall"), "rt_w1d_strbuf_push_byte", sym("sb"), sym("b"), 1]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("obj"), sym("i64"), vec![sym("-"), sym("ws"), 5]],
                                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                                    vec![sym("ab"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("and"),
                                            vec![sym("u>="), sym("obj"), sym("ns")],
                                            vec![sym("u>="), sym("obj"), sym("ab")],
                                            vec![sym("u<"), sym("obj"), sym("ne")]
                                        ],
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), sym("ab"), 0],
                                            vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                            vec![sym("or"), vec![sym("=="), sym("mode"), 0], vec![sym("=="), sym("mode"), 3]],
                                            vec![sym("u>="), sym("obj"), vec![sym("tc-load"), sym("old-start")]],
                                            vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("old-bump")]]
                                        ]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            sym("p"),
                                            vec![sym("+"), sym("n"), 19],
                                            vec![sym("trunc"), sym("i8"), vec![sym("sar"), sym("wb"), 3]]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), 1]],
                                        vec![sym("ret"), sym("sb")]
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w1d_strbuf_push_byte", sym("sb"), sym("b"), 1]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_copy_commit",
            vec![
                vec![sym("out"), sym("val")],
                vec![sym("s"), sym("val")],
                vec![sym("lo"), sym("i64")],
                vec![sym("count"), sym("i64")],
                vec![sym("n"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("count"), 0], vec![sym("ret"), sym("out")]],
            vec![
                sym("if"),
                vec![sym(">"), sym("count"), 32],
                vec![
                    sym("tailcall"),
                    "rt_w1d_strbuf_copy_long",
                    sym("out"),
                    vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("s")], 14], sym("lo")],
                    vec![sym("+"), vec![sym("val->i64"), sym("out")], vec![sym("+"), sym("n"), 19]],
                    sym("count"),
                    vec![sym("+"), sym("n"), sym("count")]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("out")]]],
                    vec![
                        sym("src"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![sym("+"), vec![sym("+"), vec![sym("val->i64"), sym("s")], 14], sym("lo")]
                        ]
                    ],
                    vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), sym("n"), 19]]]
                ],
                sym("__cpy16_cnt__"),
                vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("count")]],
                vec![sym("ret"), sym("out")]
            ]
        ]
    ]
}

/// Part 9 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_strbuf_copy_span` .. `rt_fbip_strbuf_push_slice` (7 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_bytes_part_09() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_strbuf_copy_span",
            vec![
                vec![sym("sb"), sym("val")],
                vec![sym("s"), sym("val")],
                vec![sym("lo"), sym("i64")],
                vec![sym("count"), sym("i64")],
                vec![sym("unique"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), sym("unique"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("n"), sym("i64"), vec![sym("call"), "rt_w1d_strbuf_room", sym("sb"), sym("count")]]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("n"), 0],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_strbuf_copy_commit",
                            sym("sb"),
                            sym("s"),
                            sym("lo"),
                            sym("count"),
                            sym("n")
                        ]
                    ]
                ]
            ],
            vec![
                sym("let-mv"),
                vec![vec![sym("out"), sym("val")], vec![sym("n"), sym("i64")]],
                vec![sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("count"), sym("unique")],
                vec![
                    sym("tailcall"),
                    "rt_w1d_strbuf_copy_commit",
                    sym("out"),
                    sym("s"),
                    sym("lo"),
                    sym("count"),
                    sym("n")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_push_str",
            vec![vec![sym("sb"), sym("val")], vec![sym("s"), sym("val")], vec![sym("unique"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 2],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1d_strbuf_copy_span",
                    sym("sb"),
                    sym("s"),
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 6],
                    sym("unique")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_strbuf_push_str",
            vec![vec![sym("sb"), sym("val")], vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1d_strbuf_push_str", sym("sb"), sym("s"), 0]
        ],
        vec![
            sym("routine"),
            "rt_fbip_strbuf_push_str",
            vec![vec![sym("sb"), sym("val")], vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("count"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                        vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("sb")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ],
                        vec![sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), 0, sym("count"), 1]
                    ],
                    sym("__fbip_body0__")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_push_slice",
            vec![
                vec![sym("sb"), sym("val")],
                vec![sym("s"), sym("val")],
                vec![sym("start"), sym("val")],
                vec![sym("end"), sym("val")],
                vec![sym("unique"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("a"), sym("i64"), vec![sym("val->i64"), sym("start")]],
                    vec![sym("b"), sym("i64"), vec![sym("val->i64"), sym("end")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 2],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("a"), sym("b")], 7], 0],
                    vec![sym("tailcall"), "rt_prim_oob_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("lo"), sym("i64"), vec![sym("sar"), sym("a"), 3]],
                        vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("b"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("lo"), sym("hi")],
                            vec![sym("u>"), sym("hi"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 6]]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_strbuf_copy_span",
                        sym("sb"),
                        sym("s"),
                        sym("lo"),
                        vec![sym("-"), sym("hi"), sym("lo")],
                        sym("unique")
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_strbuf_push_slice",
            vec![
                vec![sym("sb"), sym("val")],
                vec![sym("s"), sym("val")],
                vec![sym("start"), sym("val")],
                vec![sym("end"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1d_strbuf_push_slice", sym("sb"), sym("s"), sym("start"), sym("end"), 0]
        ],
        vec![
            sym("routine"),
            "rt_fbip_strbuf_push_slice",
            vec![
                vec![sym("sb"), sym("val")],
                vec![sym("s"), sym("val")],
                vec![sym("start"), sym("val")],
                vec![sym("end"), sym("val")]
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
                    sym("let"),
                    vec![
                        vec![sym("lo"), sym("i64"), vec![sym("sar"), sym("a"), 3]],
                        vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("b"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("lo"), sym("hi")],
                            vec![sym("u>"), sym("hi"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("count"), sym("i64"), vec![sym("-"), sym("hi"), sym("lo")]],
                            vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("sb")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                            ],
                            vec![sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), sym("lo"), sym("count"), 1]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("wb")]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                                vec![sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), sym("lo"), sym("count"), 1]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("count"), 0], vec![sym("ret"), sym("sb")]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("obj"), sym("i64"), vec![sym("-"), sym("wb"), 5]],
                                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("arena-base")]],
                                        vec![
                                            sym("u>="),
                                            vec![sym("-"), sym("obj"), sym("ns")],
                                            vec![sym("-"), vec![sym("tc-load"), sym("nursery-end")], sym("ns")]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("not"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), vec![sym("tc-load"), sym("arena-base")], 0],
                                                vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                                vec![
                                                    sym("or"),
                                                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 0],
                                                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 3]
                                                ],
                                                vec![sym("u>="), sym("obj"), vec![sym("tc-load"), sym("old-start")]],
                                                vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("old-bump")]]
                                            ]
                                        ],
                                        vec![sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), sym("lo"), sym("count"), 1]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]],
                                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 11]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), vec![sym("+"), sym("n"), sym("count")], sym("cap")],
                                    vec![sym("tailcall"), "rt_w1d_strbuf_copy_span", sym("sb"), sym("s"), sym("lo"), sym("count"), 1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("count"), 32],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_strbuf_copy_long",
                                        sym("sb"),
                                        vec![sym("+"), vec![sym("+"), sym("ws"), 14], sym("lo")],
                                        vec![sym("+"), sym("wb"), vec![sym("+"), sym("n"), 19]],
                                        sym("count"),
                                        vec![sym("+"), sym("n"), sym("count")]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("src"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("ws"), 14], sym("lo")]]
                                        ],
                                        vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), sym("n"), 19]]]
                                    ],
                                    sym("__cpy16_cnt__"),
                                    vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("count")]],
                                    vec![sym("ret"), sym("sb")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 10 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_strbuf_push_i64` .. `rt_b_strbuf_to_str` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_bytes_part_10() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_strbuf_push_i64",
            vec![vec![sym("sb"), sym("val")], vec![sym("value"), sym("val")], vec![sym("unique"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("x"), sym("i64"), vec![sym("call"), "rt_w1d_val_to_i64", sym("value")]],
                    vec![sym("neg"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("x"), 0], 1, 0]],
                    vec![
                        sym("m"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("x"), 0], vec![sym("-"), 0, sym("x")], sym("x")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("m"), 100000000],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("d"), sym("i64"), xa_air_rt_w1n_dlen8(sym("m"))],
                            vec![sym("count"), sym("i64"), vec![sym("+"), sym("d"), sym("neg")]]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("out"), sym("val")], vec![sym("n"), sym("i64")]],
                            vec![sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("count"), sym("unique")],
                            vec![
                                sym("let"),
                                vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("out")]]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("neg"), 0],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        sym("p"),
                                        vec![sym("+"), sym("n"), 19],
                                        vec![sym("trunc"), sym("i8"), 45]
                                    ]
                                ],
                                xa_air_rt_w1n_put_d8(
                                    vec![sym("ptr+"), sym("p"), vec![sym("+"), vec![sym("+"), sym("n"), 19], sym("neg")]],
                                    sym("m"),
                                    sym("d")
                                ),
                                vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("count")]],
                                vec![sym("ret"), sym("out")]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("m"), 10000000000000000],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("hi"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("umulh"), sym("m"), -6067343680855748867], 26]
                                ],
                                vec![sym("lo"), sym("i64"), vec![sym("-"), sym("m"), vec![sym("*"), sym("hi"), 100000000]]],
                                vec![sym("hd"), sym("i64"), xa_air_rt_w1n_dlen8(sym("hi"))],
                                vec![sym("count"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("hd"), 8], sym("neg")]]
                            ],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("out"), sym("val")], vec![sym("n"), sym("i64")]],
                                vec![sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("count"), sym("unique")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("out")]]],
                                        vec![
                                            sym("dp"),
                                            sym("ptr"),
                                            vec![
                                                sym("ptr+"),
                                                vec![sym("i64->ptr"), vec![sym("val->i64"), sym("out")]],
                                                vec![sym("+"), vec![sym("+"), sym("n"), 19], sym("neg")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("neg"), 0],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            sym("p"),
                                            vec![sym("+"), sym("n"), 19],
                                            vec![sym("trunc"), sym("i8"), 45]
                                        ]
                                    ],
                                    xa_air_rt_w1n_put_d8(sym("dp"), sym("hi"), sym("hd")),
                                    vec![
                                        sym("let*"),
                                        xa_air_rt_w1n_swar8_binds(sym("lo"), sym("dw_lo")),
                                        vec![sym("store"), sym("i64"), sym("dp"), sym("hd"), sym("dw_lo")]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("count")]],
                                    vec![sym("ret"), sym("out")]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("q1"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("umulh"), sym("m"), -6067343680855748867], 26]
                                ],
                                vec![sym("lo"), sym("i64"), vec![sym("-"), sym("m"), vec![sym("*"), sym("q1"), 100000000]]],
                                vec![
                                    sym("top"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("umulh"), sym("q1"), -6067343680855748867], 26]
                                ],
                                vec![sym("mid"), sym("i64"), vec![sym("-"), sym("q1"), vec![sym("*"), sym("top"), 100000000]]],
                                vec![
                                    sym("td"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), sym("top"), 100],
                                        vec![sym("if"), vec![sym("u<"), sym("top"), 10], 1, 2],
                                        vec![sym("if"), vec![sym("u<"), sym("top"), 1000], 3, 4]
                                    ]
                                ],
                                vec![sym("count"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("td"), 16], sym("neg")]]
                            ],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("out"), sym("val")], vec![sym("n"), sym("i64")]],
                                vec![sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("count"), sym("unique")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("out")]]],
                                        vec![
                                            sym("dp"),
                                            sym("ptr"),
                                            vec![
                                                sym("ptr+"),
                                                vec![sym("i64->ptr"), vec![sym("val->i64"), sym("out")]],
                                                vec![sym("+"), vec![sym("+"), sym("n"), 19], sym("neg")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("neg"), 0],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            sym("p"),
                                            vec![sym("+"), sym("n"), 19],
                                            vec![sym("trunc"), sym("i8"), 45]
                                        ]
                                    ],
                                    xa_air_rt_w1n_put_d8(sym("dp"), sym("top"), sym("td")),
                                    vec![
                                        sym("let*"),
                                        xa_air_rt_w1n_swar8_binds(sym("mid"), sym("dw_mid")),
                                        vec![sym("store"), sym("i64"), sym("dp"), sym("td"), sym("dw_mid")]
                                    ],
                                    vec![
                                        sym("let*"),
                                        xa_air_rt_w1n_swar8_binds(sym("lo"), sym("dw_lo")),
                                        vec![sym("store"), sym("i64"), sym("dp"), vec![sym("+"), sym("td"), 8], sym("dw_lo")]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("count")]],
                                    vec![sym("ret"), sym("out")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_strbuf_push_i64",
            vec![vec![sym("sb"), sym("val")], vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 0]
        ],
        vec![
            sym("routine"),
            "rt_fbip_strbuf_push_i64",
            vec![vec![sym("sb"), sym("val")], vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("wx"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("sb")]],
                    vec![sym("mode"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wx"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                        vec![sym("=="), sym("mode"), 2]
                    ],
                    vec![sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("wb")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                        vec![sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("obj"), sym("i64"), vec![sym("-"), sym("wb"), 5]],
                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                            vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                            vec![sym("ab"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("not"),
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>="), sym("obj"), sym("ns")],
                                        vec![sym("u>="), sym("obj"), sym("ab")],
                                        vec![sym("u<"), sym("obj"), sym("ne")]
                                    ],
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("ab"), 0],
                                        vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                        vec![sym("or"), vec![sym("=="), sym("mode"), 0], vec![sym("=="), sym("mode"), 3]],
                                        vec![sym("u>="), sym("obj"), vec![sym("tc-load"), sym("old-start")]],
                                        vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("old-bump")]]
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("v"), sym("i64"), vec![sym("sar"), sym("wx"), 3]],
                            vec![sym("neg"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("v"), 0], 1, 0]],
                            vec![
                                sym("m"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("<"), sym("v"), 0], vec![sym("-"), 0, sym("v")], sym("v")]
                            ],
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]],
                            vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 11]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("m"), 100000000],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("d"), sym("i64"), xa_air_rt_w1n_dlen8(sym("m"))],
                                    vec![sym("count"), sym("i64"), vec![sym("+"), sym("d"), sym("neg")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), vec![sym("+"), sym("n"), sym("count")], sym("cap")],
                                    vec![sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("neg"), 0],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        sym("p"),
                                        vec![sym("+"), sym("n"), 19],
                                        vec![sym("trunc"), sym("i8"), 45]
                                    ]
                                ],
                                xa_air_rt_w1n_put_d8(
                                    vec![sym("ptr+"), sym("p"), vec![sym("+"), vec![sym("+"), sym("n"), 19], sym("neg")]],
                                    sym("m"),
                                    sym("d")
                                ),
                                vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("count")]],
                                vec![sym("ret"), sym("sb")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("m"), 10000000000000000],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("hi"),
                                            sym("i64"),
                                            vec![sym("shr"), vec![sym("umulh"), sym("m"), -6067343680855748867], 26]
                                        ],
                                        vec![sym("lo"), sym("i64"), vec![sym("-"), sym("m"), vec![sym("*"), sym("hi"), 100000000]]],
                                        vec![sym("hd"), sym("i64"), xa_air_rt_w1n_dlen8(sym("hi"))],
                                        vec![sym("count"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("hd"), 8], sym("neg")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), vec![sym("+"), sym("n"), sym("count")], sym("cap")],
                                        vec![sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("dp"),
                                                sym("ptr"),
                                                vec![sym("ptr+"), sym("p"), vec![sym("+"), vec![sym("+"), sym("n"), 19], sym("neg")]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("neg"), 0],
                                            vec![
                                                sym("store"),
                                                sym("i8"),
                                                sym("p"),
                                                vec![sym("+"), sym("n"), 19],
                                                vec![sym("trunc"), sym("i8"), 45]
                                            ]
                                        ],
                                        xa_air_rt_w1n_put_d8(sym("dp"), sym("hi"), sym("hd")),
                                        vec![
                                            sym("let*"),
                                            xa_air_rt_w1n_swar8_binds(sym("lo"), sym("dw_lo")),
                                            vec![sym("store"), sym("i64"), sym("dp"), sym("hd"), sym("dw_lo")]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("count")]],
                                        vec![sym("ret"), sym("sb")]
                                    ]
                                ],
                                vec![sym("tailcall"), "rt_w1d_strbuf_push_i64", sym("sb"), sym("x"), 1]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_strbuf_to_str",
            vec![vec![sym("sb"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 248],
                        208
                    ],
                    vec![sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 3]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("tailcall"), "rt_w1d_strbuf_to_str_slow", sym("sb"), sym("n")]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), vec![sym("data"), "rt_d_empty"]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("n"), 24], -8]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("u>"), sym("n"), 65536], vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]],
                            vec![sym("tailcall"), "rt_w1d_strbuf_to_str_slow", sym("sb"), sym("n")]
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
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("n")],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("n"), 32],
                            vec![sym("tailcall"), "rt_w1d_str_fill_long", sym("cur"), vec![sym("+"), sym("w"), 19], sym("n")]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("dst"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]]],
                                vec![sym("src"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("w"), 19]]]
                            ],
                            sym("__cpy16_n__")
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 11 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_b_strbuf_clear` .. `rt_w1d_bytes_find_byte_full` (3 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_bytes_part_11() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_strbuf_clear",
            vec![vec![sym("sb"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 248],
                        208
                    ],
                    vec![sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 11]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("cap"), 6]]]
                    ],
                    vec![sym("tailcall"), "rt_w1d_strbuf_alloc", sym("cap"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_strbuf_clear",
            vec![vec![sym("sb"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                        vec![sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 5]],
                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                            vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                            vec![sym("ab"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                            vec![sym("mode"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("and"),
                                    vec![sym("u>="), sym("obj"), sym("ab")],
                                    vec![sym("u<"), vec![sym("-"), sym("obj"), sym("ns")], vec![sym("-"), sym("ne"), sym("ns")]]
                                ],
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("ab"), 0],
                                    vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                    vec![sym("or"), vec![sym("=="), sym("mode"), 0], vec![sym("=="), sym("mode"), 3]],
                                    vec![sym("u>="), sym("obj"), vec![sym("tc-load"), sym("old-start")]],
                                    vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("old-bump")]]
                                ]
                            ],
                            vec![sym("progn"), vec![sym("store"), sym("i64"), sym("p"), 3, 0], vec![sym("ret"), sym("sb")]]
                        ],
                        vec![sym("tailcall"), "rt_w1d_strbuf_clear_slow", sym("sb")]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 12 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_w1d_bytes_find_byte_full`, `rt_w1d_bytes_skip_ws_full`, `rt_w1d_bytes_scan_atom_full` (3 routines).
// local
fn xa_air_rt_w1d_bytes_part_12() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_bytes_find_byte_full",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")], vec![sym("byte_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wstart"), sym("i64"), vec![sym("val->i64"), sym("start")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("byte_v")]]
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
                        vec![sym("!="), vec![sym("and"), sym("wstart"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wb"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wstart"), 3]],
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                        ],
                        vec![sym("target"), sym("i64"), vec![sym("and"), vec![sym("sar"), sym("wb"), 3], 255]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("pos"), 0], vec![sym("set!"), sym("pos"), 0]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("pos"), sym("slen")],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), sym("ws"), 2], 16]]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                    vec![
                                        sym("f"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0]
                                    ],
                                    vec![sym("start_pos"), sym("i64"), sym("pos")],
                                    vec![sym("lim"), sym("i64"), sym("slen")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), sym("f"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                                        vec![sym("ret"), vec![sym("i64->val"), -8]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("<="), sym("f"), 1048576],
                                        vec![sym("<"), vec![sym("+"), sym("start_pos"), vec![sym("shl"), sym("f"), 6]], sym("slen")]
                                    ],
                                    vec![sym("set!"), sym("lim"), vec![sym("+"), sym("start_pos"), vec![sym("shl"), sym("f"), 6]]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("pos"), sym("lim")],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                            sym("target")
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("call-void"),
                                                "rt_w1d_sb_charge",
                                                vec![sym("+"), 1, vec![sym("shr"), vec![sym("-"), sym("pos"), sym("start_pos")], 6]]
                                            ],
                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("lim"), sym("slen")],
                                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("f"), 1]],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_sb_charge",
                                        vec![sym("+"), 1, vec![sym("shr"), vec![sym("-"), sym("slen"), sym("start_pos")], 6]]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), -8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                sym("target")
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("pos"), sym("slen")],
                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                sym("target")
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("pos"), vec![sym("-"), sym("slen"), 16]],
                            vec![sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("pos"), sym("slen"), sym("target")]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("pos"), sym("slen")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                    sym("target")
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), -8]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_bytes_skip_ws_full",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wstart"), sym("i64"), vec![sym("val->i64"), sym("start")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wstart"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wstart"), 3]],
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("pos"), 0], vec![sym("set!"), sym("pos"), 0]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("pos"), sym("slen")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("call-void"), "rt_w1d_sb_charge", 1]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), sym("ws"), 2], 16]]],
                            vec![
                                sym("lut"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lut_ws"]]]
                            ],
                            vec![sym("lim8"), sym("i64"), vec![sym("-"), sym("slen"), 7]],
                            vec![sym("lim4"), sym("i64"), vec![sym("-"), sym("slen"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                    vec![
                                        sym("f"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0]
                                    ],
                                    vec![sym("start_pos"), sym("i64"), sym("pos")],
                                    vec![sym("lim"), sym("i64"), sym("slen")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), sym("f"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("<="), sym("f"), 1048576],
                                        vec![sym("<"), vec![sym("+"), sym("start_pos"), vec![sym("shl"), sym("f"), 6]], sym("slen")]
                                    ],
                                    vec![sym("set!"), sym("lim"), vec![sym("+"), sym("start_pos"), vec![sym("shl"), sym("f"), 6]]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("pos"), sym("lim")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("c"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("=="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c")]],
                                                0
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("call-void"),
                                                    "rt_w1d_sb_charge",
                                                    vec![sym("+"), 1, vec![sym("shr"), vec![sym("-"), sym("pos"), sym("start_pos")], 6]]
                                                ],
                                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("lim"), sym("slen")],
                                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("f"), 1]],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_sb_charge",
                                        vec![sym("+"), 1, vec![sym("shr"), vec![sym("-"), sym("slen"), sym("start_pos")], 6]]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i8"),
                                        sym("lut"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                    ]
                                ],
                                0
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("pos"), sym("lim8")],
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), sym("ws"), 2], vec![sym("+"), 16, sym("pos")]]],
                                        0
                                    ],
                                    2314885530818453536
                                ]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 8]]
                        ],
                        sym("__lut4_eq__"),
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("pos"), sym("slen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c")]],
                                        0
                                    ],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                ]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_bytes_scan_atom_full",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wstart"), sym("i64"), vec![sym("val->i64"), sym("start")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wstart"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wstart"), 3]],
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("pos"), 0], vec![sym("set!"), sym("pos"), 0]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("pos"), sym("slen")],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), sym("ws"), 2], 16]]],
                            vec![
                                sym("lut"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lut_delim"]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                    vec![
                                        sym("f"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0]
                                    ],
                                    vec![sym("start_pos"), sym("i64"), sym("pos")],
                                    vec![sym("lim"), sym("i64"), sym("slen")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), sym("f"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("<="), sym("f"), 1048576],
                                        vec![sym("<"), vec![sym("+"), sym("start_pos"), vec![sym("shl"), sym("f"), 6]], sym("slen")]
                                    ],
                                    vec![sym("set!"), sym("lim"), vec![sym("+"), sym("start_pos"), vec![sym("shl"), sym("f"), 6]]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("pos"), sym("lim")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("c"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c")]],
                                                0
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("call-void"),
                                                    "rt_w1d_sb_charge",
                                                    vec![sym("+"), 1, vec![sym("shr"), vec![sym("-"), sym("pos"), sym("start_pos")], 6]]
                                                ],
                                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("lim"), sym("slen")],
                                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("f"), 1]],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_sb_charge",
                                        vec![sym("+"), 1, vec![sym("shr"), vec![sym("-"), sym("slen"), sym("start_pos")], 6]]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("lim4"), sym("i64"), vec![sym("-"), sym("slen"), 3]]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("pos"), sym("lim4")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("c0"),
                                            sym("i64"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c0")]],
                                            0
                                        ],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("c1"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), sym("sp"), vec![sym("+"), sym("pos"), 1]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c1")]],
                                            0
                                        ],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), 1], 3]]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("c2"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), sym("sp"), vec![sym("+"), sym("pos"), 2]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c2")]],
                                            0
                                        ],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), 2], 3]]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("c3"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), sym("sp"), vec![sym("+"), sym("pos"), 3]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c3")]],
                                            0
                                        ],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), 3], 3]]]
                                    ]
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 4]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("pos"), sym("slen")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("c"),
                                            sym("i64"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("lut"), sym("c")]],
                                            0
                                        ],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                    ]
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 13 of the Group E bytes routine bundle assembled by xa-air-rt-w1d-bytes-routines:
/// `rt_b_bytes_write_file`, verbatim in template order.
// local
fn xa_air_rt_w1d_bytes_part_13() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_bytes_write_file",
            vec![vec![sym("data_v"), sym("val")], vec![sym("path"), sym("val")], vec![sym("mode"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_sb_chk_cap", 4],
            vec![
                sym("let"),
                vec![vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("path")]],
                        vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("data_v")]],
                        vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("mode")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wp"), 7], 2],
                            vec![sym("!="), vec![sym("and"), sym("wd"), 7], 2]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("wm"), 7], 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("plen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 2]], 8]
                            ],
                            vec![sym("pbuf"), sym("i64"), vec![sym("+"), vec![sym("-"), sym("wp"), 2], 16]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("plen")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("pbuf")], sym("i")]
                                    ],
                                    0
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_err_nul"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("m"), sym("i64"), vec![sym("and"), vec![sym("sar"), sym("wm"), 3], 4095]],
                                vec![sym("oflags"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("sb"), 2], 526913, 524865]],
                                vec![
                                    sym("fd"),
                                    sym("i64"),
                                    vec![sym("sys"), sym("openat"), -100, sym("pbuf"), sym("oflags"), sym("m")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("fd"), 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_err_io"], vec![sym("ret"), vec![None]]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]],
                                    0,
                                    vec![sym("+"), sym("fd"), 1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sb"), 2],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("st"), sym("ptr"), vec![sym("alloca"), 48]],
                                            vec![sym("src"), sym("i64"), vec![sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("st")]],
                                            vec![
                                                sym("st_mode"),
                                                sym("i64"),
                                                vec![sym("if"), vec![sym("<"), sym("src"), 0], 0, vec![sym("load"), sym("i64"), sym("st"), 0]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("<"), sym("src"), 0],
                                                vec![sym("!="), vec![sym("and"), sym("st_mode"), 61440], 32768]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                                vec![sym("call-void"), "rt_err_io"],
                                                vec![sym("ret"), vec![None]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("dlen"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wd"), 2]], 8]
                                        ],
                                        vec![sym("dbuf"), sym("i64"), vec![sym("+"), vec![sym("-"), sym("wd"), 2], 16]],
                                        vec![sym("off"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("off"), sym("dlen")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("rc"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("sys"),
                                                        sym("write"),
                                                        sym("fd"),
                                                        vec![sym("+"), sym("dbuf"), sym("off")],
                                                        vec![sym("-"), sym("dlen"), sym("off")]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                                            vec![
                                                sym("if"),
                                                vec![sym("<="), sym("rc"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                                    vec![sym("call-void"), "rt_err_io"],
                                                    vec![sym("ret"), vec![None]]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                                        ]
                                    ],
                                    vec![sym("sys-void"), sym("fchmod"), sym("fd"), sym("m")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                    vec![sym("ret"), vec![sym("true")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Checked overlapping byte-buffer append. Geometric copies always use disjoint initialized ranges.
// local
fn xa_air_rt_w1d_bytes_backref() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_strbuf_backref_commit",
            vec![
                vec![sym("out"), sym("val")],
                vec![sym("dist"), sym("i64")],
                vec![sym("count"), sym("i64")],
                vec![sym("n"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("out")]]],
                    vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), sym("n"), 19]]],
                    vec![sym("src"), sym("ptr"), vec![sym("ptr+"), sym("dst"), vec![sym("-"), 0, sym("dist")]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("dist"), 1],
                    vec![sym("memset"), sym("dst"), vec![sym("load"), sym("i8"), sym("src"), 0], sym("count")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("made"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("<"), sym("count"), sym("dist")], sym("count"), sym("dist")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("made"), 16],
                            vec![sym("memcpy"), sym("dst"), sym("src"), sym("made")],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("made"), 8],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("src"), 0]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dst"),
                                        vec![sym("-"), sym("made"), 8],
                                        vec![sym("load"), sym("i64"), sym("src"), vec![sym("-"), sym("made"), 8]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("made"), 4],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("load"), sym("i32"), sym("src"), 0]],
                                        vec![
                                            sym("store"),
                                            sym("i32"),
                                            sym("dst"),
                                            vec![sym("-"), sym("made"), 4],
                                            vec![sym("load"), sym("i32"), sym("src"), vec![sym("-"), sym("made"), 4]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("made"), 2],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i16"), sym("dst"), 0, vec![sym("load"), sym("i16"), sym("src"), 0]],
                                            vec![
                                                sym("store"),
                                                sym("i8"),
                                                sym("dst"),
                                                vec![sym("-"), sym("made"), 1],
                                                vec![sym("load"), sym("i8"), sym("src"), vec![sym("-"), sym("made"), 1]]
                                            ]
                                        ],
                                        vec![sym("store"), sym("i8"), sym("dst"), 0, vec![sym("load"), sym("i8"), sym("src"), 0]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("made"), sym("count")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("left"), sym("i64"), vec![sym("-"), sym("count"), sym("made")]],
                                    vec![
                                        sym("take"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("<"), sym("left"), sym("made")], sym("left"), sym("made")]
                                    ]
                                ],
                                vec![sym("memcpy"), vec![sym("ptr+"), sym("dst"), sym("made")], sym("dst"), sym("take")],
                                vec![sym("set!"), sym("made"), vec![sym("+"), sym("made"), sym("take")]]
                            ]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("count")]],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_push_backref",
            vec![
                vec![sym("sb"), sym("val")],
                vec![sym("distance"), sym("val")],
                vec![sym("length"), sym("val")],
                vec![sym("unique"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]],
                    vec![sym("d"), sym("i64"), vec![sym("val->i64"), sym("distance")]],
                    vec![sym("k"), sym("i64"), vec![sym("val->i64"), sym("length")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                        vec![sym("tailcall"), "rt_w1d_strbuf_err", sym("sb")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("dist"), sym("i64"), vec![sym("sar"), sym("d"), 3]],
                            vec![sym("count"), sym("i64"), vec![sym("sar"), sym("k"), 3]],
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("d"), sym("k")], 7], 0],
                                vec![sym("<="), sym("dist"), 0],
                                vec![sym("u>"), sym("dist"), sym("n")],
                                vec![sym("<"), sym("count"), 0]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("count"), 0], vec![sym("ret"), sym("sb")]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("unique"), 0],
                                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![
                                    sym("u<="),
                                    vec![sym("+"), sym("n"), sym("count")],
                                    vec![sym("load"), sym("i64"), sym("p"), 11]
                                ],
                                vec![sym("!="), vec![sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_strbuf_backref_commit",
                                sym("sb"),
                                sym("dist"),
                                sym("count"),
                                sym("n")
                            ]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("out"), sym("val")], vec![sym("used"), sym("i64")]],
                            vec![sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("count"), sym("unique")],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_strbuf_backref_commit",
                                sym("out"),
                                sym("dist"),
                                sym("count"),
                                sym("used")
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_strbuf_push_backref",
            vec![
                vec![sym("sb"), sym("val")],
                vec![sym("distance"), sym("val")],
                vec![sym("length"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1d_strbuf_push_backref", sym("sb"), sym("distance"), sym("length"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_backref_short",
            vec![
                vec![sym("p"), sym("ptr")],
                vec![sym("dist"), sym("i64")],
                vec![sym("count"), sym("i64")],
                vec![sym("n"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), sym("n"), 19]]],
                    vec![sym("src"), sym("ptr"), vec![sym("ptr+"), sym("dst"), vec![sym("-"), 0, sym("dist")]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">="), sym("dist"), 8], vec![sym(">="), sym("count"), 8]],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("src"), 0]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("dst"),
                            vec![sym("-"), sym("count"), 8],
                            vec![sym("load"), sym("i64"), sym("src"), vec![sym("-"), sym("count"), 8]]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("load"), sym("i32"), sym("src"), 0]],
                        vec![
                            sym("store"),
                            sym("i32"),
                            sym("dst"),
                            vec![sym("-"), sym("count"), 4],
                            vec![sym("load"), sym("i32"), sym("src"), vec![sym("-"), sym("count"), 4]]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("count")]],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_strbuf_backref_wide",
            vec![
                vec![sym("p"), sym("ptr")],
                vec![sym("dist"), sym("i64")],
                vec![sym("count"), sym("i64")],
                vec![sym("n"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), sym("n"), 19]]],
                    vec![sym("src"), sym("ptr"), vec![sym("ptr+"), sym("dst"), vec![sym("-"), 0, sym("dist")]]]
                ],
                vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("src"), 0]],
                vec![sym("store"), sym("i64"), sym("dst"), 8, vec![sym("load"), sym("i64"), sym("src"), 8]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("count"), 16],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), sym("dst"), 16, vec![sym("load"), sym("i64"), sym("src"), 16]],
                        vec![sym("store"), sym("i64"), sym("dst"), 24, vec![sym("load"), sym("i64"), sym("src"), 24]]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("p"), 3, vec![sym("+"), sym("n"), sym("count")]],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_strbuf_push_backref",
            vec![
                vec![sym("sb"), sym("val")],
                vec![sym("distance"), sym("val")],
                vec![sym("length"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("sb")]],
                    vec![sym("d"), sym("i64"), vec![sym("val->i64"), sym("distance")]],
                    vec![sym("k"), sym("i64"), vec![sym("val->i64"), sym("length")]],
                    vec![sym("dist"), sym("i64"), vec![sym("sar"), sym("d"), 3]],
                    vec![sym("count"), sym("i64"), vec![sym("sar"), sym("k"), 3]],
                    vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 5]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u<="), vec![sym("-"), sym("count"), 4], 28],
                        vec![sym(">="), sym("dist"), 4],
                        vec![sym("=="), vec![sym("and"), sym("w"), 7], 5],
                        vec![sym("=="), vec![sym("and"), vec![sym("or"), sym("d"), sym("k")], 7], 0],
                        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("or"),
                            vec![
                                sym("and"),
                                vec![sym("u>="), sym("obj"), vec![sym("tc-load"), sym("nursery-start")]],
                                vec![sym("u>="), sym("obj"), vec![sym("tc-load"), sym("arena-base")]],
                                vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("nursery-end")]]
                            ],
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("tc-load"), sym("arena-base")], 0],
                                vec![sym("=="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 0],
                                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 3]
                                ],
                                vec![sym("u>="), sym("obj"), vec![sym("tc-load"), sym("old-start")]],
                                vec![sym("u<"), sym("obj"), vec![sym("tc-load"), sym("old-bump")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]],
                                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 11]],
                                    vec![sym("wide"), sym("i64"), vec![sym("if"), vec![sym("<="), sym("count"), 16], 16, 32]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("dist"), sym("n")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym(">="), sym("dist"), 16],
                                                vec![sym("u<="), vec![sym("+"), sym("n"), sym("wide")], sym("cap")]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_w1d_strbuf_backref_wide", sym("p"), sym("dist"), sym("count"), sym("n")],
                                                vec![sym("ret"), sym("sb")]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("<="), sym("count"), 16],
                                                vec![sym("or"), vec![sym(">="), sym("dist"), 8], vec![sym("<="), sym("count"), 8]],
                                                vec![sym("u<="), vec![sym("+"), sym("n"), sym("count")], sym("cap")]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_w1d_strbuf_backref_short", sym("p"), sym("dist"), sym("count"), sym("n")],
                                                vec![sym("ret"), sym("sb")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_strbuf_push_backref", sym("sb"), sym("distance"), sym("length"), 1]
            ]
        ]
    ]
}

/// Slicing-by-8 Castagnoli CRC32C and bulk bytes <-> packed typed-vector routines.
// local
fn xa_air_rt_w1d_bytes_crc_pvec() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            vec![
                vec![
                    sym("routine"),
                    "rt_b_bytes_crc32c",
                    vec![vec![sym("src"), sym("val")], vec![sym("start_v"), sym("val")], vec![sym("len_v"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("src")]],
                            vec![sym("w0"), sym("i64"), vec![sym("val->i64"), sym("start_v")]],
                            vec![sym("w1"), sym("i64"), vec![sym("val->i64"), sym("len_v")]],
                            vec![sym("tg"), sym("i64"), vec![sym("and"), sym("ws"), 7]],
                            vec![sym("slen"), sym("i64"), 0],
                            vec![sym("base"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tg"), 2],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("slen"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                                vec![sym("set!"), sym("base"), vec![sym("+"), sym("ws"), 14]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("tg"), 5],
                                    vec![
                                        sym("=="),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], -5], 248],
                                        248
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("slen"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 3]],
                                    vec![sym("set!"), sym("base"), vec![sym("+"), sym("ws"), 11]]
                                ],
                                vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("w0"), 7], 0],
                                vec![sym("!="), vec![sym("and"), sym("w1"), 7], 0]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("st"), sym("i64"), vec![sym("sar"), sym("w0"), 3]],
                                vec![sym("n"), sym("i64"), vec![sym("sar"), sym("w1"), 3]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("st"), 0],
                                    vec![sym("<"), sym("n"), 0],
                                    vec![sym(">"), sym("st"), sym("slen")],
                                    vec![sym(">"), sym("n"), vec![sym("-"), sym("slen"), sym("st")]]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("n"), 6]]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_crc32c_raw", 0, vec![sym("+"), sym("base"), sym("st")], sym("n")]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("and"), sym("c"), 4294967295], 3]]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_bytes_to_pvec",
                    vec![
                        vec![sym("src"), sym("val")],
                        vec![sym("boff_v"), sym("val")],
                        vec![sym("cnt_v"), sym("val")],
                        vec![sym("subtag"), sym("i64")],
                        vec![sym("shift"), sym("i64")],
                        vec![sym("maxc"), sym("i64")]
                    ],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ws0"), sym("i64"), vec![sym("val->i64"), sym("src")]],
                            vec![sym("w0"), sym("i64"), vec![sym("val->i64"), sym("boff_v")]],
                            vec![sym("w1"), sym("i64"), vec![sym("val->i64"), sym("cnt_v")]],
                            vec![sym("tg"), sym("i64"), vec![sym("and"), sym("ws0"), 7]],
                            vec![sym("slen"), sym("i64"), 0],
                            vec![sym("poff"), sym("i64"), 14]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tg"), 2],
                            vec![sym("set!"), sym("slen"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws0")], 6]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("tg"), 5],
                                    vec![
                                        sym("=="),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws0")], -5], 248],
                                        248
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("slen"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws0")], 3]],
                                    vec![sym("set!"), sym("poff"), 11]
                                ],
                                vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("w0"), 7], 0],
                                vec![sym("!="), vec![sym("and"), sym("w1"), 7], 0]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("boff"), sym("i64"), vec![sym("sar"), sym("w0"), 3]],
                                vec![sym("cnt"), sym("i64"), vec![sym("sar"), sym("w1"), 3]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("boff"), 0],
                                    vec![sym("<"), sym("cnt"), 0],
                                    vec![sym("u>"), sym("cnt"), sym("maxc")]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("cnt"), sym("shift")]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym(">"), sym("boff"), sym("slen")],
                                        vec![sym(">"), sym("nbytes"), vec![sym("-"), sym("slen"), sym("boff")]]
                                    ],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("nbytes"), 6]]]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("totb"),
                                            sym("i64"),
                                            vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("nbytes")], 7], -8]
                                        ],
                                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("pp"),
                                        0,
                                        vec![sym("or"), vec![sym("shl"), sym("totb"), 8], sym("subtag")]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("cnt")],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("nbytes"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("-"), sym("totb"), 8]]],
                                                0,
                                                0
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("ws1"), sym("i64"), vec![sym("val->i64"), sym("src")]]],
                                                vec![
                                                    sym("memcpy"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("ws1"), sym("poff")], sym("boff")]],
                                                    sym("nbytes")
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                vec![
                    sym("routine"),
                    sym("__nm__"),
                    vec![vec![sym("src"), sym("val")], vec![sym("boff_v"), sym("val")], vec![sym("cnt_v"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_bytes_to_pvec",
                        sym("src"),
                        sym("boff_v"),
                        sym("cnt_v"),
                        sym("__sub__"),
                        sym("__sh__"),
                        sym("__max__")
                    ]
                ],
                vec![sym("__nm__"), sym("__sub__"), sym("__sh__"), sym("__max__")],
                vec![
                    vec!["rt_b_bytes_to_i64_vec", 136, 3, 8388608],
                    vec!["rt_b_bytes_to_f64_vec", 56, 3, 8388608],
                    vec!["rt_b_bytes_to_i32_vec", 184, 2, 16777216],
                    vec!["rt_b_bytes_to_f32_vec", 88, 2, 16777216]
                ],
                None
            ),
            vec![
                vec![
                    sym("routine"),
                    "rt_b_bytes_from_tvec",
                    vec![vec![sym("v"), sym("val")], vec![sym("start_v"), sym("val")], vec![sym("cnt_v"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("wv0"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                            vec![sym("w0"), sym("i64"), vec![sym("val->i64"), sym("start_v")]],
                            vec![sym("w1"), sym("i64"), vec![sym("val->i64"), sym("cnt_v")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("wv0"), 7], 5],
                            vec![sym("tailcall"), "rt_w1d_err_len_type_val", sym("v")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sub"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv0")], -5], 248]
                                ],
                                vec![sym("sh"), sym("i64"), -1]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("sub"), 56], vec![sym("=="), sym("sub"), 136]],
                                vec![sym("set!"), sym("sh"), 3]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("sub"), 88], vec![sym("=="), sym("sub"), 184]],
                                vec![sym("set!"), sym("sh"), 2]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("sub"), 248], vec![sym("set!"), sym("sh"), 0]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("sh"), 0],
                                vec![sym("tailcall"), "rt_w1d_err_len_type_val", sym("v")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("and"), sym("w0"), 7], 0],
                                    vec![sym("!="), vec![sym("and"), sym("w1"), 7], 0]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("st"), sym("i64"), vec![sym("sar"), sym("w0"), 3]],
                                    vec![sym("cnt"), sym("i64"), vec![sym("sar"), sym("w1"), 3]],
                                    vec![sym("vlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv0")], 3]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), sym("st"), 0],
                                        vec![sym("<"), sym("cnt"), 0],
                                        vec![sym(">"), sym("st"), sym("vlen")],
                                        vec![sym(">"), sym("cnt"), vec![sym("-"), sym("vlen"), sym("st")]]
                                    ],
                                    vec![sym("tailcall"), "rt_prim_oob_val"]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("cnt"), sym("sh")]]],
                                    vec![sym("if"), vec![sym("u>"), sym("nbytes"), 67108864], vec![sym("tailcall"), "rt_prim_oob_val"]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("nbytes"), 6]]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc_any", sym("nbytes")]]],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("nbytes"), 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("wv1"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                                                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("out")]]
                                                ],
                                                vec![
                                                    sym("memcpy"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("wo"), 14]],
                                                    vec![
                                                        sym("i64->ptr"),
                                                        vec![sym("+"), vec![sym("+"), sym("wv1"), 11], vec![sym("shl"), sym("st"), sym("sh")]]
                                                    ],
                                                    sym("nbytes")
                                                ]
                                            ]
                                        ],
                                        vec![sym("ret"), sym("out")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    )
}

/// Fused AVX2 affine-scaled multiplication `a * (1 + alpha * b)`.
// local
fn xa_air_rt_w1d_pvec_fma() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_f64_vec_mul_add1",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("alpha_v"), sym("val")]],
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
                        vec![sym("!="), vec![sym("and"), sym("wa"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wa")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wb")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("alpha"), sym("f64"), vec![sym("call"), "rt_w1d_val_to_f64", sym("alpha_v")]],
                        vec![
                            sym("na"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("a")]], 3]
                        ],
                        vec![
                            sym("nb"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("b")]], 3]
                        ]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("na"), sym("nb")], vec![sym("tailcall"), "rt_prim_oob_val"]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("na"), 5]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("na"), 3]]],
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                            vec![
                                sym("pa"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("a")], 11]]
                            ],
                            vec![
                                sym("pb"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("b")], 11]]
                            ],
                            vec![sym("pd"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]]]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 56]],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, sym("na")],
                        vec![
                            sym("impl"),
                            vec![
                                sym("x86-64"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                        0
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("call-void"),
                                            "rt_w1x_f64_mul_add1_avx",
                                            sym("pa"),
                                            sym("pb"),
                                            sym("pd"),
                                            sym("na"),
                                            sym("alpha"),
                                            1.0
                                        ],
                                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("i"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("na")],
                                vec![
                                    sym("storex"),
                                    sym("f64"),
                                    sym("pd"),
                                    sym("i"),
                                    8,
                                    0,
                                    vec![
                                        sym("fmul"),
                                        vec![sym("loadx"), sym("f64"), sym("pa"), sym("i"), 8, 0],
                                        vec![
                                            sym("fadd"),
                                            1.0,
                                            vec![sym("fmul"), sym("alpha"), vec![sym("loadx"), sym("f64"), sym("pb"), sym("i"), 8, 0]]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_vec_scatter_add2",
            vec![
                vec![sym("idx"), sym("val")],
                vec![sym("va"), sym("val")],
                vec![sym("vb"), sym("val")],
                vec![sym("lo_v"), sym("val")],
                vec![sym("hi_v"), sym("val")],
                vec![sym("nb_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]],
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("va")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("vb")]],
                    vec![sym("wlo"), sym("i64"), vec![sym("val->i64"), sym("lo_v")]],
                    vec![sym("whi"), sym("i64"), vec![sym("val->i64"), sym("hi_v")]],
                    vec![sym("wnb"), sym("i64"), vec![sym("val->i64"), sym("nb_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wi"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wi")], -5], 248],
                            184
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wi")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wa"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wa")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wb")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wlo"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("whi"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wnb"), 7], 0]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ni"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wi")], 3]],
                        vec![sym("na"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 3]],
                        vec![sym("nbv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 3]],
                        vec![sym("lo"), sym("i64"), vec![sym("sar"), sym("wlo"), 3]],
                        vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("whi"), 3]],
                        vec![sym("nb"), sym("i64"), vec![sym("sar"), sym("wnb"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("lo"), 0],
                            vec![sym("<"), sym("hi"), sym("lo")],
                            vec![sym(">"), sym("hi"), sym("ni")],
                            vec![sym(">"), sym("hi"), sym("na")],
                            vec![sym(">"), sym("hi"), sym("nbv")],
                            vec![sym("<"), sym("nb"), 0],
                            vec![sym(">"), sym("nb"), 1048576]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![
                                sym("+"),
                                vec![sym("+"), 1, vec![sym("shr"), vec![sym("-"), sym("hi"), sym("lo")], 5]],
                                vec![sym("shr"), sym("nb"), 2]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("nb"), 3]]],
                            vec![sym("pa"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("pa")],
                            0,
                            vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 56]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pa")], 8, sym("nb")],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("nb"), 0],
                            vec![
                                sym("memset"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("pa"), 16]],
                                vec![sym("trunc"), sym("i8"), 0],
                                vec![sym("shl"), sym("nb"), 3]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("da_v"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("pa"), 5]]],
                                vec![sym("pb"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("pb")],
                                0,
                                vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 56]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pb")], 8, sym("nb")],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("nb"), 0],
                                vec![
                                    sym("memset"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("pb"), 16]],
                                    vec![sym("trunc"), sym("i8"), 0],
                                    vec![sym("shl"), sym("nb"), 3]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("db_v"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("pb"), 5]]],
                                    vec![
                                        sym("ip"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("idx")], 11]]
                                    ],
                                    vec![
                                        sym("vap"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("va")], 11]]
                                    ],
                                    vec![
                                        sym("vbp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("vb")], 11]]
                                    ],
                                    vec![
                                        sym("dap"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("da_v")], 11]]
                                    ],
                                    vec![
                                        sym("dbp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("db_v")], 11]]
                                    ],
                                    vec![sym("i"), sym("i64"), sym("lo")]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("hi")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("g"),
                                                sym("i64"),
                                                vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4, 0]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<"), sym("g"), sym("nb")],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("storex"),
                                                    sym("f64"),
                                                    sym("dap"),
                                                    sym("g"),
                                                    8,
                                                    0,
                                                    vec![
                                                        sym("fadd"),
                                                        vec![sym("loadx"), sym("f64"), sym("dap"), sym("g"), 8, 0],
                                                        vec![sym("loadx"), sym("f64"), sym("vap"), sym("i"), 8, 0]
                                                    ]
                                                ],
                                                vec![
                                                    sym("storex"),
                                                    sym("f64"),
                                                    sym("dbp"),
                                                    sym("g"),
                                                    8,
                                                    0,
                                                    vec![
                                                        sym("fadd"),
                                                        vec![sym("loadx"), sym("f64"), sym("dbp"), sym("g"), 8, 0],
                                                        vec![sym("loadx"), sym("f64"), sym("vbp"), sym("i"), 8, 0]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("call"), "rt_b_cons", sym("da_v"), sym("db_v")]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Branchless SelectionVector i32 range filter & indexed f64 dot product (pure, portable).
// local
fn xa_air_rt_w1d_pvec_sel2() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_i32_vec_filter_sel",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("sel"), sym("val")],
                vec![sym("mn_v"), sym("val")],
                vec![sym("mx_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sel")]],
                    vec![sym("wmn"), sym("i64"), vec![sym("val->i64"), sym("mn_v")]],
                    vec![sym("wmx"), sym("i64"), vec![sym("val->i64"), sym("mx_v")]]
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
                    vec![sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wv")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("ws"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], -5], 248],
                            184
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("ws")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wmn"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wmx"), 7], 0]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("vn"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv")], 3]],
                        vec![sym("sn"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 3]],
                        vec![sym("mn"), sym("i64"), vec![sym("sar"), sym("wmn"), 3]],
                        vec![sym("mx"), sym("i64"), vec![sym("sar"), sym("wmx"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("sn"), 5]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("sn"), 0], vec![sym(">"), sym("mn"), sym("mx")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("p0"), sym("i64"), vec![sym("call"), "rt_alloc", 16]],
                                vec![sym("pp0"), sym("ptr"), vec![sym("i64->ptr"), sym("p0")]]
                            ],
                            vec![sym("store"), sym("i64"), sym("pp0"), 0, vec![sym("or"), vec![sym("shl"), 16, 8], 184]],
                            vec![sym("store"), sym("i64"), sym("pp0"), 8, 0],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p0"), 5]]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("span"), sym("i64"), vec![sym("-"), sym("mx"), sym("mn")]]],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("sn"), 4096],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("sbuf"), sym("ptr"), vec![sym("alloca"), 16388]],
                                    vec![sym("sbuf_i"), sym("i64"), vec![sym("ptr->i64"), sym("sbuf")]],
                                    vec![
                                        sym("vp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("v")], 11]]
                                    ],
                                    vec![
                                        sym("sp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("sel")], 11]]
                                    ],
                                    vec![sym("j"), sym("i64"), 0],
                                    vec![sym("k"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), sym("sn")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("r"),
                                                sym("i64"),
                                                vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4, 0]]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("u>="), sym("r"), sym("vn")], vec![sym("tailcall"), "rt_prim_oob_val"]],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("x"),
                                                    sym("i64"),
                                                    vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("vp"), sym("r"), 4, 0]]
                                                ]
                                            ],
                                            vec![
                                                sym("storex"),
                                                sym("i32"),
                                                sym("sbuf"),
                                                sym("k"),
                                                4,
                                                0,
                                                vec![sym("trunc"), sym("i32"), sym("r")]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("k"),
                                                vec![
                                                    sym("+"),
                                                    sym("k"),
                                                    vec![sym("select"), vec![sym("u<="), vec![sym("-"), sym("x"), sym("mn")], sym("span")], 1, 0]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("nb"), sym("i64"), vec![sym("shl"), sym("k"), 2]],
                                        vec![
                                            sym("totb"),
                                            sym("i64"),
                                            vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("nb")], 7], -8]
                                        ],
                                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 184]],
                                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("k")],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("nb"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("-"), sym("totb"), 8]]],
                                                0,
                                                0
                                            ],
                                            vec![
                                                sym("memcpy"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                                                vec![sym("i64->ptr"), sym("sbuf_i")],
                                                sym("nb")
                                            ]
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vp0"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("v")], 11]]
                                    ],
                                    vec![
                                        sym("sp0"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("sel")], 11]]
                                    ],
                                    vec![sym("j"), sym("i64"), 0],
                                    vec![sym("k_tot"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), sym("sn")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("r"),
                                                sym("i64"),
                                                vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("sp0"), sym("j"), 4, 0]]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("u>="), sym("r"), sym("vn")], vec![sym("tailcall"), "rt_prim_oob_val"]],
                                        vec![
                                            sym("set!"),
                                            sym("k_tot"),
                                            vec![
                                                sym("+"),
                                                sym("k_tot"),
                                                vec![
                                                    sym("select"),
                                                    vec![
                                                        sym("u<="),
                                                        vec![
                                                            sym("-"),
                                                            vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("vp0"), sym("r"), 4, 0]],
                                                            sym("mn")
                                                        ],
                                                        sym("span")
                                                    ],
                                                    1,
                                                    0
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("k_tot"), 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("p0"), sym("i64"), vec![sym("call"), "rt_alloc", 16]],
                                            vec![sym("pp0"), sym("ptr"), vec![sym("i64->ptr"), sym("p0")]]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("pp0"), 0, vec![sym("or"), vec![sym("shl"), 16, 8], 184]],
                                        vec![sym("store"), sym("i64"), sym("pp0"), 8, 0],
                                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p0"), 5]]]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("totb"),
                                            sym("i64"),
                                            vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, vec![sym("shl"), sym("k_tot"), 2]], 7], -8]
                                        ],
                                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                                        vec![
                                            sym("vp"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("v")], 11]]
                                        ],
                                        vec![
                                            sym("sp"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("sel")], 11]]
                                        ],
                                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]]],
                                        vec![sym("k"), sym("i64"), 0]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 184]],
                                    vec![sym("store"), sym("i64"), sym("pp"), 8, sym("k_tot")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("-"), sym("totb"), 8]]],
                                        0,
                                        0
                                    ],
                                    vec![sym("set!"), sym("j"), 0],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("j"), sym("sn")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("r"),
                                                    sym("i64"),
                                                    vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4, 0]]
                                                ],
                                                vec![
                                                    sym("x"),
                                                    sym("i64"),
                                                    vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("vp"), sym("r"), 4, 0]]
                                                ]
                                            ],
                                            vec![sym("storex"), sym("i32"), sym("dp"), sym("k"), 4, 0, vec![sym("trunc"), sym("i32"), sym("r")]],
                                            vec![
                                                sym("set!"),
                                                sym("k"),
                                                vec![
                                                    sym("+"),
                                                    sym("k"),
                                                    vec![sym("select"), vec![sym("u<="), vec![sym("-"), sym("x"), sym("mn")], sym("span")], 1, 0]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("=="), sym("k"), sym("k_tot")], vec![sym("break")]]
                                        ],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_vec_dot_sel",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("sel"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sel")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wa"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wa")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wb")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("ws"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], -5], 248],
                            184
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("ws")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("na"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 3]],
                        vec![sym("nb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 3]],
                        vec![sym("sn"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("sn"), 5]]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), 11]]],
                            vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), 11]]],
                            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 11]]],
                            vec![
                                sym("lim"),
                                sym("i64"),
                                vec![sym("select"), vec![sym("<"), sym("na"), sym("nb")], sym("na"), sym("nb")]
                            ],
                            vec![sym("j"), sym("i64"), 0],
                            vec![sym("acc"), sym("f64"), 0.0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), sym("sn")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("r"),
                                        sym("i64"),
                                        vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4, 0]]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("u>="), sym("r"), sym("lim")], vec![sym("tailcall"), "rt_prim_oob_val"]],
                                vec![
                                    sym("set!"),
                                    sym("acc"),
                                    vec![
                                        sym("fadd"),
                                        sym("acc"),
                                        vec![
                                            sym("fmul"),
                                            vec![sym("loadx"), sym("f64"), sym("ap"), sym("r"), 8, 0],
                                            vec![sym("loadx"), sym("f64"), sym("bp"), sym("r"), 8, 0]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_f64_box", sym("acc")]]
                    ]
                ]
            ]
        ]
    ]
}

/// Composable packed-bitmask filter & masked dot-product kernels (1 bit/row, AVX2-accelerated, pure, portable).
// local
fn xa_air_rt_w1d_pvec_mask() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_i32_vec_mask_range",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("lo_v"), sym("val")],
                vec![sym("hi_v"), sym("val")],
                vec![sym("mn_v"), sym("val")],
                vec![sym("mx_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("wlo"), sym("i64"), vec![sym("val->i64"), sym("lo_v")]],
                    vec![sym("whi"), sym("i64"), vec![sym("val->i64"), sym("hi_v")]],
                    vec![sym("wmn"), sym("i64"), vec![sym("val->i64"), sym("mn_v")]],
                    vec![sym("wmx"), sym("i64"), vec![sym("val->i64"), sym("mx_v")]]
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
                    vec![sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wv")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wlo"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("whi"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wmn"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wmx"), 7], 0]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv")], 3]],
                        vec![sym("lo"), sym("i64"), vec![sym("sar"), sym("wlo"), 3]],
                        vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("whi"), 3]],
                        vec![sym("mn"), sym("i64"), vec![sym("sar"), sym("wmn"), 3]],
                        vec![sym("mx"), sym("i64"), vec![sym("sar"), sym("wmx"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("lo"), 0],
                            vec![sym("<"), sym("hi"), sym("lo")],
                            vec![sym(">"), sym("hi"), sym("n")]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("mn"), -2147483648],
                            vec![sym(">"), sym("mn"), 2147483647],
                            vec![sym("<"), sym("mx"), -2147483648],
                            vec![sym(">"), sym("mx"), 2147483647]
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_i32_rng_val"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cnt"), sym("i64"), vec![sym("-"), sym("hi"), sym("lo")]],
                            vec![sym("nb"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("cnt"), 7], 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("cnt"), 5]]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("totb"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("nb")], 7], -8]
                                ],
                                vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                            ],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 248]],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("nb")],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("nb"), 0],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("-"), sym("totb"), 8]]],
                                    0,
                                    0
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("cnt"), 0], vec![sym(">"), sym("mn"), sym("mx")]],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("nb"), 0],
                                        vec![
                                            sym("memset"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                                            vec![sym("trunc"), sym("i8"), 0],
                                            sym("nb")
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("vp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("v")], 11]]
                                    ],
                                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]]]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![
                                        sym("x86-64"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                                0
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("call-void"),
                                                    "rt_w1x_i32_mask_range_avx",
                                                    sym("vp"),
                                                    sym("dp"),
                                                    sym("lo"),
                                                    sym("hi"),
                                                    sym("mn"),
                                                    sym("mx")
                                                ],
                                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("span"), sym("i64"), vec![sym("-"), sym("mx"), sym("mn")]],
                                        vec![sym("bi"), sym("i64"), 0],
                                        vec![sym("off"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("off"), sym("cnt")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("b"), sym("i64"), 0],
                                                vec![sym("bit"), sym("i64"), 0],
                                                vec![
                                                    sym("lim"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("select"),
                                                        vec![sym("<"), vec![sym("+"), sym("off"), 8], sym("cnt")],
                                                        vec![sym("+"), sym("off"), 8],
                                                        sym("cnt")
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), vec![sym("+"), sym("off"), sym("bit")], sym("lim")],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("u<="),
                                                        vec![
                                                            sym("-"),
                                                            vec![
                                                                sym("sext"),
                                                                sym("i64"),
                                                                vec![
                                                                    sym("loadx"),
                                                                    sym("i32"),
                                                                    sym("vp"),
                                                                    vec![sym("+"), sym("lo"), vec![sym("+"), sym("off"), sym("bit")]],
                                                                    4,
                                                                    0
                                                                ]
                                                            ],
                                                            sym("mn")
                                                        ],
                                                        sym("span")
                                                    ],
                                                    vec![sym("set!"), sym("b"), vec![sym("or"), sym("b"), vec![sym("shl"), 1, sym("bit")]]]
                                                ],
                                                vec![sym("set!"), sym("bit"), vec![sym("+"), sym("bit"), 1]]
                                            ],
                                            vec![sym("storex"), sym("i8"), sym("dp"), sym("bi"), 1, 0, vec![sym("trunc"), sym("i8"), sym("b")]],
                                            vec![sym("set!"), sym("bi"), vec![sym("+"), sym("bi"), 1]],
                                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// 64-bit word ctz f64 mask helpers (range & lt) and public f64-vec-mask-filter dispatcher.
// local
fn xa_air_rt_w1d_pvec_mask_f64() -> Val {
    append(
        xa_air_rt_sub_rows(
            vec![
                sym("routine"),
                sym("__nm__"),
                sym("__params__"),
                sym("->"),
                None,
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("impl"),
                    vec![
                        sym("x86-64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                0
                            ],
                            sym("__avx__")
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("bi"), sym("i64"), 0], vec![sym("nb8"), sym("i64"), vec![sym("and"), sym("nb"), -8]]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("bi"), sym("nb8")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("mw"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("ptr->i64"), sym("mp")], sym("bi")]],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("mw"), 0],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("ptr->i64"), sym("dp")], sym("bi")]],
                                    0,
                                    0
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("base"), sym("i64"), vec![sym("+"), sym("lo"), vec![sym("shl"), sym("bi"), 3]]],
                                        vec![sym("ow"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("!="), sym("mw"), 0],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("tz"), sym("i64"), vec![sym("ctz"), sym("mw")]],
                                                vec![sym("idx"), sym("i64"), vec![sym("+"), sym("base"), sym("tz")]]
                                            ],
                                            vec![sym("if"), vec![sym("u>="), sym("idx"), sym("vn")], vec![sym("tailcall"), "rt_prim_oob"]],
                                            sym("__w_step__"),
                                            vec![sym("set!"), sym("mw"), vec![sym("and"), sym("mw"), vec![sym("-"), sym("mw"), 1]]]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("ptr->i64"), sym("dp")], sym("bi")]],
                                        0,
                                        sym("ow")
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("bi"), vec![sym("+"), sym("bi"), 8]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("bi"), sym("nb")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("mb"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("mp"), sym("bi"), 1, 0]]
                                ],
                                vec![sym("base"), sym("i64"), vec![sym("+"), sym("lo"), vec![sym("shl"), sym("bi"), 3]]],
                                vec![sym("ob"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("!="), sym("mb"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("tz"), sym("i64"), vec![sym("ctz"), sym("mb")]],
                                        vec![sym("idx"), sym("i64"), vec![sym("+"), sym("base"), sym("tz")]]
                                    ],
                                    vec![sym("if"), vec![sym("u>="), sym("idx"), sym("vn")], vec![sym("tailcall"), "rt_prim_oob"]],
                                    sym("__b_step__"),
                                    vec![sym("set!"), sym("mb"), vec![sym("and"), sym("mb"), vec![sym("-"), sym("mb"), 1]]]
                                ]
                            ],
                            vec![sym("storex"), sym("i8"), sym("dp"), sym("bi"), 1, 0, vec![sym("trunc"), sym("i8"), sym("ob")]]
                        ],
                        vec![sym("set!"), sym("bi"), vec![sym("+"), sym("bi"), 1]]
                    ]
                ]
            ],
            vec![sym("__nm__"), sym("__params__"), sym("__avx__"), sym("__w_step__"), sym("__b_step__")],
            vec![
                vec![
                    "rt_w1d_f64_mask_range",
                    vec![
                        vec![sym("vp"), sym("ptr")],
                        vec![sym("mp"), sym("ptr")],
                        vec![sym("dp"), sym("ptr")],
                        vec![sym("lo"), sym("i64")],
                        vec![sym("vn"), sym("i64")],
                        vec![sym("nb"), sym("i64")],
                        vec![sym("mn"), sym("f64")],
                        vec![sym("mx"), sym("f64")]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1x_f64_mask_range_avx",
                        sym("vp"),
                        sym("mp"),
                        sym("dp"),
                        sym("lo"),
                        sym("vn"),
                        sym("nb"),
                        sym("mn"),
                        sym("mx")
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("x"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0]],
                            vec![
                                sym("ok"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("select"), vec![sym("f>="), sym("x"), sym("mn")], 1, 0],
                                    vec![sym("select"), vec![sym("f<="), sym("x"), sym("mx")], 1, 0]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("ow"), vec![sym("or"), sym("ow"), vec![sym("shl"), sym("ok"), sym("tz")]]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("x"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0]]],
                        vec![
                            sym("set!"),
                            sym("ob"),
                            vec![
                                sym("or"),
                                sym("ob"),
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("and"),
                                        vec![sym("select"), vec![sym("f>="), sym("x"), sym("mn")], 1, 0],
                                        vec![sym("select"), vec![sym("f<="), sym("x"), sym("mx")], 1, 0]
                                    ],
                                    sym("tz")
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    "rt_w1d_f64_mask_lt",
                    vec![
                        vec![sym("vp"), sym("ptr")],
                        vec![sym("mp"), sym("ptr")],
                        vec![sym("dp"), sym("ptr")],
                        vec![sym("lo"), sym("i64")],
                        vec![sym("vn"), sym("i64")],
                        vec![sym("nb"), sym("i64")],
                        vec![sym("mx"), sym("f64")]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1x_f64_mask_lt_avx",
                        sym("vp"),
                        sym("mp"),
                        sym("dp"),
                        sym("lo"),
                        sym("vn"),
                        sym("nb"),
                        sym("mx")
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ok"),
                                sym("i64"),
                                vec![
                                    sym("select"),
                                    vec![sym("f<"), vec![sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0], sym("mx")],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("ow"), vec![sym("or"), sym("ow"), vec![sym("shl"), sym("ok"), sym("tz")]]]
                    ],
                    vec![
                        sym("set!"),
                        sym("ob"),
                        vec![
                            sym("or"),
                            sym("ob"),
                            vec![
                                sym("shl"),
                                vec![
                                    sym("select"),
                                    vec![sym("f<"), vec![sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0], sym("mx")],
                                    1,
                                    0
                                ],
                                sym("tz")
                            ]
                        ]
                    ]
                ]
            ],
            None
        ),
        vec![
            vec![
                sym("routine"),
                "rt_b_f64_vec_mask_filter",
                vec![
                    vec![sym("v"), sym("val")],
                    vec![sym("mask"), sym("val")],
                    vec![sym("lo_v"), sym("val")],
                    vec![sym("op_v"), sym("val")],
                    vec![sym("mn_v"), sym("val")],
                    vec![sym("mx_v"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                        vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("mask")]],
                        vec![sym("wlo"), sym("i64"), vec![sym("val->i64"), sym("lo_v")]],
                        vec![sym("wop"), sym("i64"), vec![sym("val->i64"), sym("op_v")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wv"), 7], 5],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv")], -5], 248],
                                56
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wv")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wm"), 7], 5],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wm")], -5], 248],
                                248
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("wm")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wlo"), 7], 0],
                            vec![sym("!="), vec![sym("and"), sym("wop"), 7], 0]
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("mn"), sym("f64"), vec![sym("call"), "rt_w1d_val_to_f64", sym("mn_v")]],
                            vec![sym("mx"), sym("f64"), vec![sym("call"), "rt_w1d_val_to_f64", sym("mx_v")]],
                            vec![
                                sym("vn"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("v")]], 3]
                            ],
                            vec![
                                sym("nb"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("mask")]], 3]
                            ],
                            vec![sym("lo"), sym("i64"), vec![sym("sar"), sym("wlo"), 3]],
                            vec![sym("op"), sym("i64"), vec![sym("sar"), sym("wop"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("lo"), 0],
                                vec![sym(">"), sym("lo"), sym("vn")],
                                vec![sym("<"), sym("op"), 0],
                                vec![sym(">"), sym("op"), 2]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, sym("nb")]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("totb"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("nb")], 7], -8]
                                ],
                                vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                                vec![
                                    sym("vp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("v")], 11]]
                                ],
                                vec![
                                    sym("mp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("mask")], 11]]
                                ],
                                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]]]
                            ],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 248]],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("nb")],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("nb"), 0],
                                vec![sym("memset"), sym("dp"), vec![sym("trunc"), sym("i8"), 0], vec![sym("-"), sym("totb"), 16]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("op"), 0],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_f64_mask_range",
                                    sym("vp"),
                                    sym("mp"),
                                    sym("dp"),
                                    sym("lo"),
                                    sym("vn"),
                                    sym("nb"),
                                    sym("mn"),
                                    sym("mx")
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("op"), 1],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_f64_mask_lt",
                                        sym("vp"),
                                        sym("mp"),
                                        sym("dp"),
                                        sym("lo"),
                                        sym("vn"),
                                        sym("nb"),
                                        sym("mx")
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("bi"), sym("i64"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("bi"), sym("nb")],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("mb"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("mp"), sym("bi"), 1, 0]]
                                                    ],
                                                    vec![sym("base"), sym("i64"), vec![sym("+"), sym("lo"), vec![sym("shl"), sym("bi"), 3]]],
                                                    vec![sym("ob"), sym("i64"), 0]
                                                ],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("!="), sym("mb"), 0],
                                                    vec![
                                                        sym("let*"),
                                                        vec![
                                                            vec![sym("tz"), sym("i64"), vec![sym("ctz"), sym("mb")]],
                                                            vec![sym("idx"), sym("i64"), vec![sym("+"), sym("base"), sym("tz")]]
                                                        ],
                                                        vec![sym("if"), vec![sym("u>="), sym("idx"), sym("vn")], vec![sym("tailcall"), "rt_prim_oob_val"]],
                                                        vec![
                                                            sym("set!"),
                                                            sym("ob"),
                                                            vec![
                                                                sym("or"),
                                                                sym("ob"),
                                                                vec![
                                                                    sym("shl"),
                                                                    vec![
                                                                        sym("select"),
                                                                        vec![sym("f>"), vec![sym("loadx"), sym("f64"), sym("vp"), sym("idx"), 8, 0], sym("mn")],
                                                                        1,
                                                                        0
                                                                    ],
                                                                    sym("tz")
                                                                ]
                                                            ]
                                                        ],
                                                        vec![sym("set!"), sym("mb"), vec![sym("and"), sym("mb"), vec![sym("-"), sym("mb"), 1]]]
                                                    ]
                                                ],
                                                vec![sym("storex"), sym("i8"), sym("dp"), sym("bi"), 1, 0, vec![sym("trunc"), sym("i8"), sym("ob")]]
                                            ],
                                            vec![sym("set!"), sym("bi"), vec![sym("+"), sym("bi"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                        ]
                    ]
                ]
            ]
        ]
    )
}

/// Packed-bitmask masked dot product skipping 64-row zero qwords in O(1) (pure, portable).
// local
fn xa_air_rt_w1d_pvec_mask_dot() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_f64_vec_mask_dot",
            vec![
                vec![sym("a"), sym("val")],
                vec![sym("b"), sym("val")],
                vec![sym("mask"), sym("val")],
                vec![sym("lo_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                    vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("mask")]],
                    vec![sym("wlo"), sym("i64"), vec![sym("val->i64"), sym("lo_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wa"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], -5], 248],
                            56
                        ],
                        vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wa")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wm"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wm")], -5], 248],
                            248
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("wm")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wlo"), 7], 0],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("na"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 3]],
                        vec![sym("nb_v"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 3]],
                        vec![sym("nb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wm")], 3]],
                        vec![sym("lo"), sym("i64"), vec![sym("sar"), sym("wlo"), 3]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("lo"), 0], vec![sym("tailcall"), "rt_prim_oob_val"]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, sym("nb")]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wa"), 11]]],
                            vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wb"), 11]]],
                            vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wm"), 11]]],
                            vec![
                                sym("lim"),
                                sym("i64"),
                                vec![sym("select"), vec![sym("<"), sym("na"), sym("nb_v")], sym("na"), sym("nb_v")]
                            ],
                            vec![sym("nb8"), sym("i64"), vec![sym("and"), sym("nb"), -8]],
                            vec![sym("bi"), sym("i64"), 0],
                            vec![sym("acc"), sym("f64"), 0.0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("bi"), sym("nb8")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("mw"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("ptr->i64"), sym("mp")], sym("bi")]],
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("mw"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("base"), sym("i64"), vec![sym("+"), sym("lo"), vec![sym("shl"), sym("bi"), 3]]]],
                                        vec![
                                            sym("while"),
                                            vec![sym("!="), sym("mw"), 0],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("tz"), sym("i64"), vec![sym("ctz"), sym("mw")]],
                                                    vec![sym("idx"), sym("i64"), vec![sym("+"), sym("base"), sym("tz")]]
                                                ],
                                                vec![sym("if"), vec![sym("u>="), sym("idx"), sym("lim")], vec![sym("tailcall"), "rt_prim_oob_val"]],
                                                vec![
                                                    sym("set!"),
                                                    sym("acc"),
                                                    vec![
                                                        sym("fadd"),
                                                        sym("acc"),
                                                        vec![
                                                            sym("fmul"),
                                                            vec![sym("loadx"), sym("f64"), sym("ap"), sym("idx"), 8, 0],
                                                            vec![sym("loadx"), sym("f64"), sym("bp"), sym("idx"), 8, 0]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("mw"), vec![sym("and"), sym("mw"), vec![sym("-"), sym("mw"), 1]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("bi"), vec![sym("+"), sym("bi"), 8]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("bi"), sym("nb")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("mb"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("mp"), sym("bi"), 1, 0]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("mb"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("base"), sym("i64"), vec![sym("+"), sym("lo"), vec![sym("shl"), sym("bi"), 3]]]],
                                        vec![
                                            sym("while"),
                                            vec![sym("!="), sym("mb"), 0],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("tz"), sym("i64"), vec![sym("ctz"), sym("mb")]],
                                                    vec![sym("idx"), sym("i64"), vec![sym("+"), sym("base"), sym("tz")]]
                                                ],
                                                vec![sym("if"), vec![sym("u>="), sym("idx"), sym("lim")], vec![sym("tailcall"), "rt_prim_oob_val"]],
                                                vec![
                                                    sym("set!"),
                                                    sym("acc"),
                                                    vec![
                                                        sym("fadd"),
                                                        sym("acc"),
                                                        vec![
                                                            sym("fmul"),
                                                            vec![sym("loadx"), sym("f64"), sym("ap"), sym("idx"), 8, 0],
                                                            vec![sym("loadx"), sym("f64"), sym("bp"), sym("idx"), 8, 0]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("mb"), vec![sym("and"), sym("mb"), vec![sym("-"), sym("mb"), 1]]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("bi"), vec![sym("+"), sym("bi"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_f64_box", sym("acc")]]
                    ]
                ]
            ]
        ]
    ]
}

/// Float loads and ASCII case mapping: little-endian f64 and f32 (widened) and big-endian f64 string loads boxed
/// by the runtime, and SWAR ASCII upper/lower casing that returns the input itself when no byte changes.
// local
fn xa_air_rt_w1d_bytes_word2() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            xa_air_rt_w1d_bytes_at_rows(vec![
                vec![
                    sym("routine"),
                    "rt_b_bytes_f64_at",
                    8,
                    vec![
                        sym("tailcall"),
                        "rt_f64_box",
                        vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("o")]], 14]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_f32_at",
                    4,
                    vec![
                        sym("tailcall"),
                        "rt_f64_box",
                        vec![
                            sym("f32->f64"),
                            vec![sym("load"), sym("f32"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("o")]], 14]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_b_bytes_f64be_at",
                    8,
                    vec![
                        sym("tailcall"),
                        "rt_f64_box",
                        vec![
                            sym("bits->f64"),
                            vec![
                                sym("bswap64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), sym("o")]], 14]
                            ]
                        ]
                    ]
                ]
            ]),
            vec![
                vec![
                    sym("routine"),
                    "rt_w1d_ascii_case",
                    vec![
                        vec![sym("s"), sym("val")],
                        vec![sym("first"), sym("i64")],
                        vec![sym("ca"), sym("i64")],
                        vec![sym("cz"), sym("i64")]
                    ],
                    sym("->"),
                    vec![sym("val")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("slen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("s")]], 6]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("slen"), 6]]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("s")], 14]]
                                ],
                                vec![sym("m7"), sym("i64"), 9187201950435737471],
                                vec![sym("m80"), sym("i64"), -9187201950435737472],
                                vec![sym("i"), sym("i64"), 0],
                                vec![sym("hit"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("slen")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), sym("i")]],
                                        vec![sym("lo"), sym("i64"), vec![sym("and"), sym("w"), sym("m7")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("and"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("xor"), vec![sym("+"), sym("lo"), sym("ca")], vec![sym("+"), sym("lo"), sym("cz")]],
                                                    vec![sym("xor"), sym("w"), -1]
                                                ],
                                                sym("m80")
                                            ],
                                            0
                                        ],
                                        vec![sym("progn"), vec![sym("set!"), sym("hit"), 1], vec![sym("break")]]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("hit"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("j"), sym("i64"), sym("i")]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("j"), sym("slen")],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("u<"),
                                                vec![
                                                    sym("-"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("j")]],
                                                    sym("first")
                                                ],
                                                26
                                            ],
                                            vec![sym("progn"), vec![sym("set!"), sym("hit"), 1], vec![sym("break")]]
                                        ],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("hit"), 0], vec![sym("ret"), sym("s")]],
                            vec![
                                sym("let"),
                                vec![vec![sym("out"), sym("val"), vec![None]]],
                                vec![
                                    sym("if"),
                                    vec![sym("u>="), sym("slen"), 262144],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("tb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("slen"), 24], -8]],
                                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_w1s_pfree_large_alloc", sym("tb")]],
                                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("tb"), 8], 16]],
                                        vec![sym("store"), sym("i64"), sym("pp"), 8, sym("slen")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("tb")]], -8, 0],
                                        vec![sym("set!"), sym("out"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 2]]]
                                    ],
                                    vec![sym("set!"), sym("out"), vec![sym("call"), "rt_str_alloc_any", sym("slen")]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("op"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 14]]
                                        ],
                                        vec![
                                            sym("sp2"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("s")], 14]]
                                        ],
                                        vec![sym("j"), sym("i64"), sym("i")]
                                    ],
                                    vec![sym("if"), vec![sym(">"), sym("i"), 0], vec![sym("memcpy"), sym("op"), sym("sp2"), sym("i")]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<="), vec![sym("+"), sym("j"), 8], sym("slen")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp2"), sym("j")]],
                                                vec![sym("lo"), sym("i64"), vec![sym("and"), sym("w"), sym("m7")]]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("op"),
                                                sym("j"),
                                                vec![
                                                    sym("xor"),
                                                    sym("w"),
                                                    vec![
                                                        sym("shr"),
                                                        vec![
                                                            sym("and"),
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("xor"), vec![sym("+"), sym("lo"), sym("ca")], vec![sym("+"), sym("lo"), sym("cz")]],
                                                                vec![sym("xor"), sym("w"), -1]
                                                            ],
                                                            sym("m80")
                                                        ],
                                                        2
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("j"), sym("slen")],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("slen"), 8],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("k"), sym("i64"), vec![sym("-"), sym("slen"), 8]],
                                                    vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp2"), sym("k")]],
                                                    vec![sym("lo"), sym("i64"), vec![sym("and"), sym("w"), sym("m7")]]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    sym("op"),
                                                    sym("k"),
                                                    vec![
                                                        sym("xor"),
                                                        sym("w"),
                                                        vec![
                                                            sym("shr"),
                                                            vec![
                                                                sym("and"),
                                                                vec![
                                                                    sym("and"),
                                                                    vec![sym("xor"), vec![sym("+"), sym("lo"), sym("ca")], vec![sym("+"), sym("lo"), sym("cz")]],
                                                                    vec![sym("xor"), sym("w"), -1]
                                                                ],
                                                                sym("m80")
                                                            ],
                                                            2
                                                        ]
                                                    ]
                                                ]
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
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp2"), sym("j")]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i8"),
                                                        sym("op"),
                                                        sym("j"),
                                                        vec![
                                                            sym("trunc"),
                                                            sym("i8"),
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("u<"), vec![sym("-"), sym("c"), sym("first")], 26],
                                                                vec![sym("xor"), sym("c"), 32],
                                                                sym("c")
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("ret"), sym("out")]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                vec![
                    sym("routine"),
                    sym("__nm__"),
                    vec![vec![sym("s"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("s")], 7], 2],
                        vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                    ],
                    vec![sym("tailcall"), "rt_w1d_ascii_case", sym("s"), sym("__f__"), sym("__ca__"), sym("__cz__")]
                ],
                vec![sym("__nm__"), sym("__f__"), sym("__ca__"), sym("__cz__")],
                vec![
                    vec![sym("routine"), "rt_b_bytes_ascii_upcase", 97, 2242545357980376863, 361700864190383365],
                    vec![sym("routine"), "rt_b_bytes_ascii_downcase", 65, 4557430888798830399, 2676586395008836901]
                ],
                None
            )
        ]
    )
}

/// Canonical scalar gather-dot of dim f32 lanes at qp and rp (hosts without AVX2+FMA, portable targets).
// local
fn xa_air_rt_w1d_f32_dot_scalar() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_f32_dot32_sc",
            vec![vec![sym("qp"), sym("i64")], vec![sym("rp"), sym("i64")], vec![sym("dim"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("acc"), sym("ptr"), vec![sym("alloca"), 128]],
                    vec![sym("pq"), sym("ptr"), vec![sym("i64->ptr"), sym("qp")]],
                    vec![sym("pr"), sym("ptr"), vec![sym("i64->ptr"), sym("rp")]],
                    vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("dim"), -16]],
                    vec![sym("j"), sym("i64"), 0],
                    vec![sym("k"), sym("i64"), 0],
                    vec![sym("d"), sym("f64"), vec![sym("f"), 0.0]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), 16],
                    vec![sym("storex"), sym("f64"), sym("acc"), sym("j"), 8, 0, vec![sym("f"), 0.0]],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("k"), sym("lim16")],
                    vec![sym("set!"), sym("j"), 0],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), 16],
                        vec![
                            sym("storex"),
                            sym("f64"),
                            sym("acc"),
                            sym("j"),
                            8,
                            0,
                            vec![
                                sym("f32->f64"),
                                vec![
                                    sym("f64->f32"),
                                    vec![
                                        sym("fma"),
                                        vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("pq"), sym("j"), 4, 0]],
                                        vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("pr"), sym("j"), 4, 0]],
                                        vec![sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 0]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                    ],
                    vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 64]],
                    vec![sym("set!"), sym("pr"), vec![sym("ptr+"), sym("pr"), 64]],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("dim")],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("j"), 0],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), 8],
                            vec![
                                sym("storex"),
                                sym("f64"),
                                sym("acc"),
                                sym("j"),
                                8,
                                0,
                                vec![
                                    sym("f32->f64"),
                                    vec![
                                        sym("f64->f32"),
                                        vec![
                                            sym("fma"),
                                            vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("pq"), sym("j"), 4, 0]],
                                            vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("pr"), sym("j"), 4, 0]],
                                            vec![sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 32]],
                        vec![sym("set!"), sym("pr"), vec![sym("ptr+"), sym("pr"), 32]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                    ]
                ],
                vec![sym("set!"), sym("j"), 0],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), 8],
                    vec![
                        sym("storex"),
                        sym("f64"),
                        sym("acc"),
                        sym("j"),
                        8,
                        0,
                        vec![
                            sym("f32->f64"),
                            vec![
                                sym("f64->f32"),
                                vec![
                                    sym("fadd"),
                                    vec![sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 0],
                                    vec![sym("loadx"), sym("f64"), sym("acc"), sym("j"), 8, 64]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![
                    sym("set!"),
                    sym("d"),
                    vec![
                        sym("fadd"),
                        vec![
                            sym("fadd"),
                            vec![
                                sym("fadd"),
                                vec![sym("load"), sym("f64"), sym("acc"), 0],
                                vec![sym("load"), sym("f64"), sym("acc"), 32]
                            ],
                            vec![
                                sym("fadd"),
                                vec![sym("load"), sym("f64"), sym("acc"), 16],
                                vec![sym("load"), sym("f64"), sym("acc"), 48]
                            ]
                        ],
                        vec![
                            sym("fadd"),
                            vec![
                                sym("fadd"),
                                vec![sym("load"), sym("f64"), sym("acc"), 8],
                                vec![sym("load"), sym("f64"), sym("acc"), 40]
                            ],
                            vec![
                                sym("fadd"),
                                vec![sym("load"), sym("f64"), sym("acc"), 24],
                                vec![sym("load"), sym("f64"), sym("acc"), 56]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("k"), sym("dim")],
                    vec![
                        sym("set!"),
                        sym("d"),
                        vec![
                            sym("fadd"),
                            sym("d"),
                            vec![
                                sym("fmul"),
                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pq"), 0]],
                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pr"), 0]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 4]],
                    vec![sym("set!"), sym("pr"), vec![sym("ptr+"), sym("pr"), 4]],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                ],
                vec![sym("ret"), sym("d")]
            ]
        ]
    ]
}

/// Statement setting dst to the f64 total of one row's two 8-lane f32 accumulators (lanes 0..7 and 8..15) in the
/// canonical order (x86-64 form), emitting `vzeroupper` before 128-bit SSE `vadd`/`fadd` to avoid AVX-SSE stalls.
pub fn xa_air_rt_w1d_f32_red_x64(lo: Val, hi: Val, dst: Val) -> Val {
    vec![
        sym("let*"),
        vec![
            vec![sym("sv"), vec![sym("vec"), sym("f32"), 8], vec![sym("vadd"), lo, hi]],
            vec![
                sym("wv"),
                vec![sym("vec"), sym("f64"), 4],
                vec![
                    sym("vadd"),
                    vec![
                        sym("vwiden"),
                        vec![sym("vec"), sym("f64"), 4],
                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 4], sym("sv"), 0]
                    ],
                    vec![
                        sym("vwiden"),
                        vec![sym("vec"), sym("f64"), 4],
                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 4], sym("sv"), 1]
                    ]
                ]
            ],
            vec![
                sym("lo2"),
                vec![sym("vec"), sym("f64"), 2],
                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 0]
            ],
            vec![
                sym("hi2"),
                vec![sym("vec"), sym("f64"), 2],
                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 1]
            ]
        ],
        vec![sym("vzeroupper")],
        vec![
            sym("let"),
            vec![vec![sym("hv"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("lo2"), sym("hi2")]]],
            vec![
                sym("set!"),
                dst,
                vec![
                    sym("fadd"),
                    vec![sym("vget"), sym("f64"), sym("hv"), 0],
                    vec![sym("vget"), sym("f64"), sym("hv"), 1]
                ]
            ]
        ]
    ]
}

/// x86-64 AVX2+FMA gather-dot driver: contiguous scans (`idp == 0`) dispatch to 1-row sequential `rt_w1d_f32_dots_seq_x64`
/// to saturate L3/DRAM hardware stream prefetchers; random gathers (`idp != 0`) run 4 rows simultaneously with one
/// hoisted `vzeroupper` before all four 128-bit reductions (zero AVX-SSE transitions).
// local
fn xa_air_rt_w1d_f32_dots_x64() -> Val {
    vec![
        sym("x86-64"),
        vec![
            sym("let"),
            vec![
                vec![
                    sym("has"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                ],
                vec![sym("rb4"), sym("i64"), vec![sym("shl"), sym("rs"), 2]],
                vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("dim"), -16]],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("has"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("cnt")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("r"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("idp"), 0],
                                        vec![sym("+"), sym("start"), sym("i")],
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("storex"),
                                sym("f64"),
                                vec![sym("i64->ptr"), sym("op")],
                                sym("i"),
                                8,
                                0,
                                vec![
                                    sym("call"),
                                    "rt_w1d_f32_dot32_sc",
                                    sym("qp"),
                                    vec![sym("+"), sym("fp"), vec![sym("*"), sym("r"), sym("rb4")]],
                                    sym("dim")
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("idp"), 0],
                vec![
                    sym("tailcall"),
                    "rt_w1d_f32_dots_seq_x64",
                    sym("qp"),
                    vec![sym("+"), sym("fp"), vec![sym("*"), sym("start"), sym("rb4")]],
                    sym("dim"),
                    sym("rb4"),
                    sym("cnt"),
                    sym("op")
                ]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("cnt")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("i1"),
                            sym("i64"),
                            vec![
                                sym("select"),
                                vec![sym("<"), vec![sym("+"), sym("i"), 1], sym("cnt")],
                                vec![sym("+"), sym("i"), 1],
                                sym("i")
                            ]
                        ],
                        vec![
                            sym("i2"),
                            sym("i64"),
                            vec![
                                sym("select"),
                                vec![sym("<"), vec![sym("+"), sym("i"), 2], sym("cnt")],
                                vec![sym("+"), sym("i"), 2],
                                sym("i1")
                            ]
                        ],
                        vec![
                            sym("i3"),
                            sym("i64"),
                            vec![
                                sym("select"),
                                vec![sym("<"), vec![sym("+"), sym("i"), 3], sym("cnt")],
                                vec![sym("+"), sym("i"), 3],
                                sym("i2")
                            ]
                        ],
                        vec![
                            sym("r0"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]
                            ]
                        ],
                        vec![
                            sym("r1"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("idp")], sym("i1"), 4, 0]
                            ]
                        ],
                        vec![
                            sym("r2"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("idp")], sym("i2"), 4, 0]
                            ]
                        ],
                        vec![
                            sym("r3"),
                            sym("i64"),
                            vec![
                                sym("sext"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("idp")], sym("i3"), 4, 0]
                            ]
                        ],
                        vec![
                            sym("pa"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("fp"), vec![sym("*"), sym("r0"), sym("rb4")]]]
                        ],
                        vec![
                            sym("pb"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("fp"), vec![sym("*"), sym("r1"), sym("rb4")]]]
                        ],
                        vec![
                            sym("pc"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("fp"), vec![sym("*"), sym("r2"), sym("rb4")]]]
                        ],
                        vec![
                            sym("pd"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("fp"), vec![sym("*"), sym("r3"), sym("rb4")]]]
                        ],
                        vec![sym("pq"), sym("ptr"), vec![sym("i64->ptr"), sym("qp")]],
                        vec![
                            sym("a0"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![
                            sym("a1"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![
                            sym("b0"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![
                            sym("b1"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![
                            sym("c0"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![
                            sym("c1"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![
                            sym("d0"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![
                            sym("d1"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![sym("k"), sym("i64"), 0],
                        vec![sym("da"), sym("f64"), vec![sym("f"), 0.0]],
                        vec![sym("db"), sym("f64"), vec![sym("f"), 0.0]],
                        vec![sym("dc"), sym("f64"), vec![sym("f"), 0.0]],
                        vec![sym("dd"), sym("f64"), vec![sym("f"), 0.0]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("lim16")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("q0"),
                                    vec![sym("vec"), sym("f32"), 8],
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 0]
                                ],
                                vec![
                                    sym("q1"),
                                    vec![sym("vec"), sym("f32"), 8],
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 32]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("a0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                    sym("q0"),
                                    sym("a0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("a1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                    sym("q1"),
                                    sym("a1")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                    sym("q0"),
                                    sym("b0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                    sym("q1"),
                                    sym("b1")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("c0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pc"), 0],
                                    sym("q0"),
                                    sym("c0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("c1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pc"), 32],
                                    sym("q1"),
                                    sym("c1")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("d0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pd"), 0],
                                    sym("q0"),
                                    sym("d0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("d1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pd"), 32],
                                    sym("q1"),
                                    sym("d1")
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 64]],
                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                        vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 64]],
                        vec![sym("set!"), sym("pc"), vec![sym("ptr+"), sym("pc"), 64]],
                        vec![sym("set!"), sym("pd"), vec![sym("ptr+"), sym("pd"), 64]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("dim")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("q0"),
                                    vec![sym("vec"), sym("f32"), 8],
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 0]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("a0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                    sym("q0"),
                                    sym("a0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("b0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                    sym("q0"),
                                    sym("b0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("c0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pc"), 0],
                                    sym("q0"),
                                    sym("c0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("d0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pd"), 0],
                                    sym("q0"),
                                    sym("d0")
                                ]
                            ],
                            vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 32]],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 32]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 32]],
                            vec![sym("set!"), sym("pc"), vec![sym("ptr+"), sym("pc"), 32]],
                            vec![sym("set!"), sym("pd"), vec![sym("ptr+"), sym("pd"), 32]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sa"), vec![sym("vec"), sym("f32"), 8], vec![sym("vadd"), sym("a0"), sym("a1")]],
                            vec![
                                sym("wa"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![
                                    sym("vadd"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 4], sym("sa"), 0]
                                    ],
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 4], sym("sa"), 1]
                                    ]
                                ]
                            ],
                            vec![
                                sym("la"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wa"), 0]
                            ],
                            vec![
                                sym("ha"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wa"), 1]
                            ],
                            vec![sym("sb"), vec![sym("vec"), sym("f32"), 8], vec![sym("vadd"), sym("b0"), sym("b1")]],
                            vec![
                                sym("wb"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![
                                    sym("vadd"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 4], sym("sb"), 0]
                                    ],
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 4], sym("sb"), 1]
                                    ]
                                ]
                            ],
                            vec![
                                sym("lb"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wb"), 0]
                            ],
                            vec![
                                sym("hb"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wb"), 1]
                            ],
                            vec![sym("sc"), vec![sym("vec"), sym("f32"), 8], vec![sym("vadd"), sym("c0"), sym("c1")]],
                            vec![
                                sym("wc"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![
                                    sym("vadd"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 4], sym("sc"), 0]
                                    ],
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 4], sym("sc"), 1]
                                    ]
                                ]
                            ],
                            vec![
                                sym("lc"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wc"), 0]
                            ],
                            vec![
                                sym("hc"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wc"), 1]
                            ],
                            vec![sym("sd"), vec![sym("vec"), sym("f32"), 8], vec![sym("vadd"), sym("d0"), sym("d1")]],
                            vec![
                                sym("wd"),
                                vec![sym("vec"), sym("f64"), 4],
                                vec![
                                    sym("vadd"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 4], sym("sd"), 0]
                                    ],
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 4],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 4], sym("sd"), 1]
                                    ]
                                ]
                            ],
                            vec![
                                sym("ld"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wd"), 0]
                            ],
                            vec![
                                sym("hd"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wd"), 1]
                            ]
                        ],
                        vec![sym("vzeroupper")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("hva"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("la"), sym("ha")]],
                                vec![sym("hvb"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("lb"), sym("hb")]],
                                vec![sym("hvc"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("lc"), sym("hc")]],
                                vec![sym("hvd"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("ld"), sym("hd")]]
                            ],
                            vec![
                                sym("set!"),
                                sym("da"),
                                vec![
                                    sym("fadd"),
                                    vec![sym("vget"), sym("f64"), sym("hva"), 0],
                                    vec![sym("vget"), sym("f64"), sym("hva"), 1]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("db"),
                                vec![
                                    sym("fadd"),
                                    vec![sym("vget"), sym("f64"), sym("hvb"), 0],
                                    vec![sym("vget"), sym("f64"), sym("hvb"), 1]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("dc"),
                                vec![
                                    sym("fadd"),
                                    vec![sym("vget"), sym("f64"), sym("hvc"), 0],
                                    vec![sym("vget"), sym("f64"), sym("hvc"), 1]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("dd"),
                                vec![
                                    sym("fadd"),
                                    vec![sym("vget"), sym("f64"), sym("hvd"), 0],
                                    vec![sym("vget"), sym("f64"), sym("hvd"), 1]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("dim")],
                        vec![
                            sym("let"),
                            vec![vec![sym("qv"), sym("f64"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pq"), 0]]]],
                            vec![
                                sym("set!"),
                                sym("da"),
                                vec![
                                    sym("fadd"),
                                    sym("da"),
                                    vec![sym("fmul"), sym("qv"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]]]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("db"),
                                vec![
                                    sym("fadd"),
                                    sym("db"),
                                    vec![sym("fmul"), sym("qv"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 0]]]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("dc"),
                                vec![
                                    sym("fadd"),
                                    sym("dc"),
                                    vec![sym("fmul"), sym("qv"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pc"), 0]]]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("dd"),
                                vec![
                                    sym("fadd"),
                                    sym("dd"),
                                    vec![sym("fmul"), sym("qv"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pd"), 0]]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 4]],
                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                        vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 4]],
                        vec![sym("set!"), sym("pc"), vec![sym("ptr+"), sym("pc"), 4]],
                        vec![sym("set!"), sym("pd"), vec![sym("ptr+"), sym("pd"), 4]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("storex"), sym("f64"), vec![sym("i64->ptr"), sym("op")], sym("i3"), 8, 0, sym("dd")],
                    vec![sym("storex"), sym("f64"), vec![sym("i64->ptr"), sym("op")], sym("i2"), 8, 0, sym("dc")],
                    vec![sym("storex"), sym("f64"), vec![sym("i64->ptr"), sym("op")], sym("i1"), 8, 0, sym("db")],
                    vec![sym("storex"), sym("f64"), vec![sym("i64->ptr"), sym("op")], sym("i"), 8, 0, sym("da")],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 4]]
                ]
            ],
            vec![sym("ret")]
        ]
    ]
}

/// AArch64 NEON one-row gather-dot loop of rt_w1d_f32_dots (4 q accumulators = the 16 canonical lanes).
// local
fn xa_air_rt_w1d_f32_dots_a64() -> Val {
    vec![
        sym("aarch64"),
        vec![
            sym("let"),
            vec![
                vec![sym("rb4"), sym("i64"), vec![sym("shl"), sym("rs"), 2]],
                vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("dim"), -16]],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("cnt")],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("r"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("idp"), 0],
                                vec![sym("+"), sym("start"), sym("i")],
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("pa"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("fp"), vec![sym("*"), sym("r"), sym("rb4")]]]
                        ],
                        vec![sym("pq"), sym("ptr"), vec![sym("i64->ptr"), sym("qp")]],
                        vec![
                            sym("n0"),
                            vec![sym("vec"), sym("f32"), 4],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 4]]
                        ],
                        vec![
                            sym("n1"),
                            vec![sym("vec"), sym("f32"), 4],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 4]]
                        ],
                        vec![
                            sym("n2"),
                            vec![sym("vec"), sym("f32"), 4],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 4]]
                        ],
                        vec![
                            sym("n3"),
                            vec![sym("vec"), sym("f32"), 4],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 4]]
                        ],
                        vec![sym("k"), sym("i64"), 0],
                        vec![sym("d"), sym("f64"), vec![sym("f"), 0.0]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("lim16")],
                        vec![
                            sym("set!"),
                            sym("n0"),
                            vec![
                                sym("vfma"),
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 0],
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pq"), 0],
                                sym("n0")
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("n1"),
                            vec![
                                sym("vfma"),
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 16],
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pq"), 16],
                                sym("n1")
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("n2"),
                            vec![
                                sym("vfma"),
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 32],
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pq"), 32],
                                sym("n2")
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("n3"),
                            vec![
                                sym("vfma"),
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 48],
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pq"), 48],
                                sym("n3")
                            ]
                        ],
                        vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 64]],
                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("dim")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("set!"),
                                sym("n0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pq"), 0],
                                    sym("n0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("n1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pq"), 16],
                                    sym("n1")
                                ]
                            ],
                            vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 32]],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 32]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("lo"), vec![sym("vec"), sym("f32"), 4], vec![sym("vadd"), sym("n0"), sym("n2")]],
                            vec![sym("hi"), vec![sym("vec"), sym("f32"), 4], vec![sym("vadd"), sym("n1"), sym("n3")]],
                            vec![
                                sym("w01"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![
                                    sym("vadd"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 2], sym("lo"), 0]
                                    ],
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 2], sym("hi"), 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("w23"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![
                                    sym("vadd"),
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 2], sym("lo"), 1]
                                    ],
                                    vec![
                                        sym("vwiden"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vget"), vec![sym("vec"), sym("f32"), 2], sym("hi"), 1]
                                    ]
                                ]
                            ],
                            vec![sym("h"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("w01"), sym("w23")]]
                        ],
                        vec![
                            sym("set!"),
                            sym("d"),
                            vec![
                                sym("fadd"),
                                vec![sym("vget"), sym("f64"), sym("h"), 0],
                                vec![sym("vget"), sym("f64"), sym("h"), 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("dim")],
                        vec![
                            sym("set!"),
                            sym("d"),
                            vec![
                                sym("fadd"),
                                sym("d"),
                                vec![
                                    sym("fmul"),
                                    vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pq"), 0]],
                                    vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 4]],
                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("storex"), sym("f64"), vec![sym("i64->ptr"), sym("op")], sym("i"), 8, 0, sym("d")],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ],
            vec![sym("ret")]
        ]
    ]
}

/// Raw gather-dot driver: out[i] (f64 at op) = dot(q, row_i) over dim lanes for i < cnt, where row_i starts at
/// fp + 4*rs*r with r = start + i (idp = 0) or the i32 lane idp[i]. Callers validate every row; it never allocates.
// local
fn xa_air_rt_w1d_f32_dots() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_f32_dots",
            vec![
                vec![sym("qp"), sym("i64")],
                vec![sym("fp"), sym("i64")],
                vec![sym("dim"), sym("i64")],
                vec![sym("rs"), sym("i64")],
                vec![sym("idp"), sym("i64")],
                vec![sym("start"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                xa_air_rt_w1d_f32_dots_x64(),
                xa_air_rt_w1d_f32_dots_win(),
                xa_air_rt_w1d_f32_dots_a64(),
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("rb4"), sym("i64"), vec![sym("shl"), sym("rs"), 2]], vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("cnt")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("r"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("idp"), 0],
                                            vec![sym("+"), sym("start"), sym("i")],
                                            vec![
                                                sym("sext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("storex"),
                                    sym("f64"),
                                    vec![sym("i64->ptr"), sym("op")],
                                    sym("i"),
                                    8,
                                    0,
                                    vec![
                                        sym("call"),
                                        "rt_w1d_f32_dot32_sc",
                                        sym("qp"),
                                        vec![sym("+"), sym("fp"), vec![sym("*"), sym("r"), sym("rb4")]],
                                        sym("dim")
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("ret")]
                    ]
                ]
            ]
        ]
    ]
}

/// Argument checks shared by the f32 gather-dot builtins (1 = valid; otherwise the type or bounds error is raised).
// local
fn xa_air_rt_w1d_f32_dots_chk() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_f32_dots_chk",
            vec![
                vec![sym("q"), sym("val")],
                vec![sym("fl"), sym("val")],
                vec![sym("dim_v"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("out"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wq"), sym("i64"), vec![sym("val->i64"), sym("q")]],
                    vec![sym("wf"), sym("i64"), vec![sym("val->i64"), sym("fl")]],
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("dim_v")]],
                    vec![sym("wr"), sym("i64"), vec![sym("val->i64"), sym("rs_v")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("cnt_v")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("out")]]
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
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f32v", sym("wq")], vec![sym("ret"), 0]]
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
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f32v", sym("wf")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wo"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wo")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f64v", sym("wo")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("or"), sym("wd"), vec![sym("or"), sym("wr"), sym("wc")]], 7],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("dim"), sym("i64"), vec![sym("sar"), sym("wd"), 3]],
                        vec![sym("rs"), sym("i64"), vec![sym("sar"), sym("wr"), 3]],
                        vec![sym("cnt"), sym("i64"), vec![sym("sar"), sym("wc"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("dim"), 0],
                            vec![sym(">"), sym("dim"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wq")], 3]],
                            vec![sym("<"), sym("rs"), 0],
                            vec![sym(">"), sym("rs"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wf")], 3]],
                            vec![sym("<"), sym("cnt"), 0],
                            vec![sym(">"), sym("cnt"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wo")], 3]]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![sym("+"), 1, vec![sym("*"), sym("cnt"), vec![sym("+"), sym("dim"), 1]]]
                        ]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_f32_dot_ids_chk",
            vec![
                vec![sym("fl"), sym("val")],
                vec![sym("dim_v"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("ids"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("ids")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("off_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wi"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wi")], -5], 248],
                            184
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_i32v", sym("wi")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wo"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("dim"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("dim_v")], 3]],
                        vec![sym("rs"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3]],
                        vec![sym("cnt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3]],
                        vec![sym("off"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![
                            sym("flen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("fl")]], 3]
                        ],
                        vec![sym("ip"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wi"), 11]]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("off"), 0],
                            vec![sym(">"), sym("off"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wi")], 3]],
                            vec![
                                sym(">"),
                                vec![sym("+"), sym("off"), sym("cnt")],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wi")], 3]
                            ]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("cnt")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("id"),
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
                                    vec![sym("<"), sym("id"), 0],
                                    vec![sym(">"), vec![sym("+"), vec![sym("*"), sym("id"), sym("rs")], sym("dim")], sym("flen")]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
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
            "rt_w1d_f32_dot_rows_chk",
            vec![
                vec![sym("fl"), sym("val")],
                vec![sym("dim_v"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("start_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("start_v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("dim"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("dim_v")], 3]],
                        vec![sym("rs"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3]],
                        vec![sym("cnt"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3]],
                        vec![sym("start"), sym("i64"), vec![sym("sar"), sym("ws"), 3]],
                        vec![
                            sym("flen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("fl")]], 3]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("start"), 0],
                            vec![sym(">"), sym("start"), sym("flen")],
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("cnt"), 0],
                                vec![
                                    sym(">"),
                                    vec![
                                        sym("+"),
                                        vec![sym("*"), vec![sym("-"), vec![sym("+"), sym("start"), sym("cnt")], 1], sym("rs")],
                                        sym("dim")
                                    ],
                                    sym("flen")
                                ]
                            ]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ]
    ]
}

/// Public f32 gather-dot builtins: copying (rt_b_*) and in-place FBIP (rt_fbip_*, unique out) forms.
// local
fn xa_air_rt_w1d_f32_dots_pub() -> Val {
    append(
        xa_air_rt_w1d_concat(
            xa_air_rt_sub_rows(
                vec![
                    vec![
                        sym("routine"),
                        sym("__bnm__"),
                        sym("__params__"),
                        sym("->"),
                        vec![sym("val")],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![
                                    sym("call"),
                                    "rt_w1d_f32_dots_chk",
                                    sym("q"),
                                    sym("fl"),
                                    sym("dim_v"),
                                    sym("rs_v"),
                                    sym("cnt_v"),
                                    sym("out")
                                ],
                                0
                            ],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("__chk2__"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("n"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("out")]], 3]
                                ],
                                vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), 3]]],
                                vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), sym("p")],
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 5]],
                                sym("totb")
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("p")],
                                0,
                                vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 56]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1d_f32_dots",
                                vec![sym("+"), vec![sym("val->i64"), sym("q")], 11],
                                vec![sym("+"), vec![sym("val->i64"), sym("fl")], 11],
                                vec![sym("sar"), vec![sym("val->i64"), sym("dim_v")], 3],
                                vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3],
                                sym("__idp__"),
                                sym("__st__"),
                                vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                                vec![sym("+"), sym("p"), 16]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                        ]
                    ],
                    vec![
                        sym("routine"),
                        sym("__fnm__"),
                        sym("__params__"),
                        sym("->"),
                        vec![sym("val")],
                        vec![
                            sym("let"),
                            vec![vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("out")]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0],
                                sym("__fcall__")
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_f32_dots_chk",
                                        sym("q"),
                                        sym("fl"),
                                        sym("dim_v"),
                                        sym("rs_v"),
                                        sym("cnt_v"),
                                        sym("out")
                                    ],
                                    0
                                ],
                                vec![sym("ret"), vec![None]]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("__chk2__"), 0], vec![sym("ret"), vec![None]]],
                            vec![
                                sym("call-void"),
                                "rt_w1d_f32_dots",
                                vec![sym("+"), vec![sym("val->i64"), sym("q")], 11],
                                vec![sym("+"), vec![sym("val->i64"), sym("fl")], 11],
                                vec![sym("sar"), vec![sym("val->i64"), sym("dim_v")], 3],
                                vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3],
                                sym("__idp__"),
                                sym("__st__"),
                                vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                                vec![sym("+"), sym("wo"), 11]
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ],
                vec![
                    sym("__bnm__"),
                    sym("__fnm__"),
                    sym("__params__"),
                    sym("__chk2__"),
                    sym("__idp__"),
                    sym("__st__"),
                    sym("__fcall__")
                ],
                vec![
                    vec![
                        sym("routine"),
                        "rt_b_f32_vec_dot_batch",
                        "rt_fbip_f32_vec_dot_batch",
                        vec![
                            vec![sym("q"), sym("val")],
                            vec![sym("fl"), sym("val")],
                            vec![sym("dim_v"), sym("val")],
                            vec![sym("rs_v"), sym("val")],
                            vec![sym("ids"), sym("val")],
                            vec![sym("off_v"), sym("val")],
                            vec![sym("cnt_v"), sym("val")],
                            vec![sym("out"), sym("val")]
                        ],
                        vec![
                            sym("call"),
                            "rt_w1d_f32_dot_ids_chk",
                            sym("fl"),
                            sym("dim_v"),
                            sym("rs_v"),
                            sym("ids"),
                            sym("off_v"),
                            sym("cnt_v")
                        ],
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("val->i64"), sym("ids")], 11],
                            vec![sym("shl"), vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3], 2]
                        ],
                        0,
                        vec![
                            sym("tailcall"),
                            "rt_b_f32_vec_dot_batch",
                            sym("q"),
                            sym("fl"),
                            sym("dim_v"),
                            sym("rs_v"),
                            sym("ids"),
                            sym("off_v"),
                            sym("cnt_v"),
                            sym("out")
                        ]
                    ],
                    vec![
                        sym("routine"),
                        "rt_b_f32_vec_dot_rows",
                        "rt_fbip_f32_vec_dot_rows",
                        vec![
                            vec![sym("q"), sym("val")],
                            vec![sym("fl"), sym("val")],
                            vec![sym("dim_v"), sym("val")],
                            vec![sym("rs_v"), sym("val")],
                            vec![sym("start_v"), sym("val")],
                            vec![sym("cnt_v"), sym("val")],
                            vec![sym("out"), sym("val")]
                        ],
                        vec![
                            sym("call"),
                            "rt_w1d_f32_dot_rows_chk",
                            sym("fl"),
                            sym("dim_v"),
                            sym("rs_v"),
                            sym("start_v"),
                            sym("cnt_v")
                        ],
                        0,
                        vec![sym("sar"), vec![sym("val->i64"), sym("start_v")], 3],
                        vec![
                            sym("tailcall"),
                            "rt_b_f32_vec_dot_rows",
                            sym("q"),
                            sym("fl"),
                            sym("dim_v"),
                            sym("rs_v"),
                            sym("start_v"),
                            sym("cnt_v"),
                            sym("out")
                        ]
                    ]
                ],
                None
            )
        ),
        vec![
            vec![
                sym("routine"),
                "rt_b_f32_vec_dot_at",
                vec![
                    vec![sym("a"), sym("val")],
                    vec![sym("ao_v"), sym("val")],
                    vec![sym("b"), sym("val")],
                    vec![sym("bo_v"), sym("val")],
                    vec![sym("dim_v"), sym("val")]
                ],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                        vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                        vec![sym("wao"), sym("i64"), vec![sym("val->i64"), sym("ao_v")]],
                        vec![sym("wbo"), sym("i64"), vec![sym("val->i64"), sym("bo_v")]],
                        vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("dim_v")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wa"), 7], 5],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], -5], 248],
                                88
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("wa")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                            vec![
                                sym("!="),
                                vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], -5], 248],
                                88
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("wb")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("or"), sym("wao"), vec![sym("or"), sym("wbo"), sym("wd")]], 7],
                            0
                        ],
                        vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ao"), sym("i64"), vec![sym("sar"), sym("wao"), 3]],
                            vec![sym("bo"), sym("i64"), vec![sym("sar"), sym("wbo"), 3]],
                            vec![sym("dim"), sym("i64"), vec![sym("sar"), sym("wd"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("ao"), 0],
                                vec![sym("<"), sym("bo"), 0],
                                vec![sym("<"), sym("dim"), 0],
                                vec![sym(">"), sym("ao"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 3]],
                                vec![sym(">"), sym("bo"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 3]],
                                vec![
                                    sym(">"),
                                    vec![sym("+"), sym("ao"), sym("dim")],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 3]
                                ],
                                vec![
                                    sym(">"),
                                    vec![sym("+"), sym("bo"), sym("dim")],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 3]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("dim"), 1]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("ys"), sym("ptr"), vec![sym("alloca"), 8]]],
                            vec![
                                sym("call-void"),
                                "rt_w1d_f32_dots",
                                vec![sym("+"), vec![sym("+"), sym("wa"), 11], vec![sym("shl"), sym("ao"), 2]],
                                vec![sym("+"), vec![sym("+"), sym("wb"), 11], vec![sym("shl"), sym("bo"), 2]],
                                sym("dim"),
                                sym("dim"),
                                0,
                                0,
                                1,
                                vec![sym("ptr->i64"), sym("ys")]
                            ],
                            vec![sym("tailcall"), "rt_f64_box", vec![sym("load"), sym("f64"), sym("ys"), 0]]
                        ]
                    ]
                ]
            ]
        ]
    )
}

/// The f32 gather-dot routine bundle (kernels, checks and public builtins).
// local
fn xa_air_rt_w1d_f32_gather() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            xa_air_rt_w1d_f32_dot_scalar(),
            xa_air_rt_w1d_f32_dots(),
            xa_air_rt_w1d_f32_dots_chk(),
            xa_air_rt_w1d_f32_dots_pub()
        ]
    )
}

/// Float appends: the 8 little-endian IEEE-754 bytes of a number as f64, or the 4 of its single rounding, appended
/// with strbuf-push-byte! ownership semantics (the shared form copies the builder, the rt_fbip_ form extends a
/// writable unique builder in place).
// local
fn xa_air_rt_w1d_bytes_pushf() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            vec![
                vec![
                    sym("routine"),
                    "rt_w1d_strbuf_push_raw",
                    vec![
                        vec![sym("sb"), sym("val")],
                        vec![sym("v"), sym("i64")],
                        vec![sym("k"), sym("i64")],
                        vec![sym("unique"), sym("i64")]
                    ],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("out"), sym("val")], vec![sym("n"), sym("i64")]],
                        vec![sym("call"), "rt_w1d_strbuf_reserve", sym("sb"), sym("k"), sym("unique")],
                        vec![sym("tailcall"), "rt_w1d_strbuf_word_commit", sym("out"), sym("v"), sym("k"), sym("n")]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_strbuf_push_raw_fbip",
                    vec![vec![sym("sb"), sym("val")], vec![sym("v"), sym("i64")], vec![sym("k"), sym("i64")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sb")]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("ws"), 7], 5],
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                            ],
                            vec![sym("tailcall"), "rt_w1d_strbuf_push_raw", sym("sb"), sym("v"), sym("k"), 1]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("ws")]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), -5], 248], 208],
                                vec![sym("tailcall"), "rt_w1d_strbuf_push_raw", sym("sb"), sym("v"), sym("k"), 1]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 3]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), vec![sym("+"), sym("n"), sym("k")], vec![sym("load"), sym("i64"), sym("p"), 11]],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0]
                                    ],
                                    vec![sym("tailcall"), "rt_w1d_strbuf_push_raw", sym("sb"), sym("v"), sym("k"), 1]
                                ],
                                vec![sym("tailcall"), "rt_w1d_strbuf_word_commit", sym("sb"), sym("v"), sym("k"), sym("n")]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                vec![
                    sym("routine"),
                    sym("__nm__"),
                    vec![vec![sym("sb"), sym("val")], vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    sym("__body__")
                ],
                vec![sym("__nm__"), sym("__body__")],
                vec![
                    vec![
                        "rt_b_strbuf_push_f64",
                        vec![
                            sym("tailcall"),
                            "rt_w1d_strbuf_push_raw",
                            sym("sb"),
                            vec![sym("f64->bits"), vec![sym("call"), "rt_w1d_val_to_f64", sym("x")]],
                            8,
                            0
                        ]
                    ],
                    vec![
                        "rt_fbip_strbuf_push_f64",
                        vec![
                            sym("tailcall"),
                            "rt_w1d_strbuf_push_raw_fbip",
                            sym("sb"),
                            vec![sym("f64->bits"), vec![sym("call"), "rt_w1d_val_to_f64", sym("x")]],
                            8
                        ]
                    ]
                ],
                None
            ),
            vec![
                vec![
                    sym("routine"),
                    "rt_w1d_f32_push_bits",
                    vec![vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![vec![sym("tg"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("x")], 7]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("tg"), 6]],
                            vec![
                                sym("ret"),
                                vec![sym("zext"), sym("i64"), vec![sym("call"), "rt_w1d_val_to_f32_bits", sym("x")]]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("f32->bits"), vec![sym("f64->f32"), vec![sym("call"), "rt_w1d_val_to_f64", sym("x")]]]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                vec![
                    sym("routine"),
                    sym("__nm__"),
                    vec![vec![sym("sb"), sym("val")], vec![sym("x"), sym("val")]],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    sym("__body__")
                ],
                vec![sym("__nm__"), sym("__body__")],
                vec![
                    vec![
                        "rt_b_strbuf_push_f32",
                        vec![
                            sym("tailcall"),
                            "rt_w1d_strbuf_push_raw",
                            sym("sb"),
                            vec![sym("call"), "rt_w1d_f32_push_bits", sym("x")],
                            4,
                            0
                        ]
                    ],
                    vec![
                        "rt_fbip_strbuf_push_f32",
                        vec![
                            sym("tailcall"),
                            "rt_w1d_strbuf_push_raw_fbip",
                            sym("sb"),
                            vec![sym("call"), "rt_w1d_f32_push_bits", sym("x")],
                            4
                        ]
                    ]
                ],
                None
            )
        ]
    )
}

/// XXH32 and XXH64 of a checked string range: the shared entry checks and the XXH32 stripe loop over untagged
/// 32-bit words (no tagging or allocation inside the loop, the same code on every target).
// local
fn xa_air_rt_w1d_bytes_xxh32() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            vec![
                vec![
                    sym("routine"),
                    "rt_w1d_xxh_entry",
                    vec![
                        vec![sym("s"), sym("val")],
                        vec![sym("start"), sym("val")],
                        vec![sym("end"), sym("val")],
                        vec![sym("seed"), sym("val")],
                        vec![sym("mode"), sym("i64")]
                    ],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                            vec![sym("ta"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("start")], 7]],
                            vec![sym("tb"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("end")], 7]],
                            vec![sym("tk"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("seed")], 7]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                            vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("or"),
                                    vec![sym("and"), vec![sym("!="), sym("ta"), 0], vec![sym("!="), sym("ta"), 6]],
                                    vec![sym("and"), vec![sym("!="), sym("tb"), 0], vec![sym("!="), sym("tb"), 6]]
                                ],
                                vec![sym("and"), vec![sym("!="), sym("tk"), 0], vec![sym("!="), sym("tk"), 6]]
                            ],
                            vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("or"), sym("ta"), sym("tb")], 0],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("lo"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("start")], 3]],
                                vec![sym("hi"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("end")], 3]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("or"), vec![sym("<"), sym("lo"), 0], vec![sym("<"), sym("hi"), sym("lo")]],
                                    vec![sym(">"), sym("hi"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                                ],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("k"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("tk"), 0],
                                            vec![sym("sar"), vec![sym("val->i64"), sym("seed")], 3],
                                            vec![sym("call"), "rt_w1d_val_to_low_u64", sym("seed")]
                                        ]
                                    ]
                                ],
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
                                    vec![
                                        vec![
                                            sym("p"),
                                            sym("ptr"),
                                            vec![
                                                sym("i64->ptr"),
                                                vec![sym("+"), vec![sym("val->i64"), sym("s")], vec![sym("+"), sym("lo"), 14]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("mode"), 0],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("fix-word"),
                                                vec![
                                                    sym("shl"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_w1d_xxh32_core",
                                                        sym("p"),
                                                        vec![sym("-"), sym("hi"), sym("lo")],
                                                        vec![sym("and"), sym("k"), 4294967295]
                                                    ],
                                                    3
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("h"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_w1d_xxh64_core",
                                                    sym("p"),
                                                    vec![sym("-"), sym("hi"), sym("lo")],
                                                    sym("k"),
                                                    -7046029288634856825,
                                                    -4417276706812531889
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("mode"), 2],
                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), vec![sym("and"), sym("h"), 4294967295], 3]]]
                                        ],
                                        vec![sym("tailcall"), "rt_w1d_u64_to_val", sym("h")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            xa_air_rt_sub_rows(
                vec![
                    sym("routine"),
                    sym("__nm__"),
                    vec![
                        vec![sym("s"), sym("val")],
                        vec![sym("start"), sym("val")],
                        vec![sym("end"), sym("val")],
                        vec![sym("seed"), sym("val")]
                    ],
                    sym("->"),
                    vec![sym("val")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_xxh_entry",
                        sym("s"),
                        sym("start"),
                        sym("end"),
                        sym("seed"),
                        sym("__mode__")
                    ]
                ],
                vec![sym("__nm__"), sym("__mode__")],
                vec![
                    vec![sym("routine"), "rt_b_bytes_xxh32", 0],
                    vec![sym("routine"), "rt_b_bytes_xxh64", 1],
                    vec![sym("routine"), "rt_b_bytes_xxh64_low", 2]
                ],
                None
            ),
            vec![
                vec![
                    sym("routine"),
                    "rt_w1d_xxh32_core",
                    vec![vec![sym("p"), sym("ptr")], vec![sym("n"), sym("i64")], vec![sym("k"), sym("i64")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("attrs"), sym("noguard")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("h"), sym("i64"), vec![sym("+"), sym("k"), 374761393]],
                            vec![sym("q"), sym("ptr"), sym("p")],
                            vec![sym("m"), sym("i64"), sym("n")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("n"), 16],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("v1"), sym("i64"), vec![sym("+"), sym("k"), 606290984]],
                                    vec![sym("v2"), sym("i64"), vec![sym("+"), sym("k"), 2246822519]],
                                    vec![sym("v3"), sym("i64"), sym("k")],
                                    vec![sym("v4"), sym("i64"), vec![sym("+"), sym("k"), 1640531535]],
                                    vec![sym("c"), sym("i64"), vec![sym("shr"), sym("n"), 4]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym(">"), sym("c"), 0],
                                    vec![
                                        sym("set!"),
                                        sym("v1"),
                                        vec![
                                            sym("*"),
                                            vec![
                                                sym("rotr32"),
                                                vec![
                                                    sym("+"),
                                                    sym("v1"),
                                                    vec![
                                                        sym("*"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("q"), 0]],
                                                        -2048144777
                                                    ]
                                                ],
                                                19
                                            ],
                                            -1640531535
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("v2"),
                                        vec![
                                            sym("*"),
                                            vec![
                                                sym("rotr32"),
                                                vec![
                                                    sym("+"),
                                                    sym("v2"),
                                                    vec![
                                                        sym("*"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("q"), 4]],
                                                        -2048144777
                                                    ]
                                                ],
                                                19
                                            ],
                                            -1640531535
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("v3"),
                                        vec![
                                            sym("*"),
                                            vec![
                                                sym("rotr32"),
                                                vec![
                                                    sym("+"),
                                                    sym("v3"),
                                                    vec![
                                                        sym("*"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("q"), 8]],
                                                        -2048144777
                                                    ]
                                                ],
                                                19
                                            ],
                                            -1640531535
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("v4"),
                                        vec![
                                            sym("*"),
                                            vec![
                                                sym("rotr32"),
                                                vec![
                                                    sym("+"),
                                                    sym("v4"),
                                                    vec![
                                                        sym("*"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("q"), 12]],
                                                        -2048144777
                                                    ]
                                                ],
                                                19
                                            ],
                                            -1640531535
                                        ]
                                    ],
                                    vec![sym("set!"), sym("q"), vec![sym("ptr+"), sym("q"), 16]],
                                    vec![sym("set!"), sym("c"), vec![sym("-"), sym("c"), 1]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("h"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("rotr32"), sym("v1"), 31], vec![sym("rotr32"), sym("v2"), 25]],
                                        vec![sym("+"), vec![sym("rotr32"), sym("v3"), 20], vec![sym("rotr32"), sym("v4"), 14]]
                                    ]
                                ],
                                vec![sym("set!"), sym("m"), vec![sym("and"), sym("n"), 15]]
                            ]
                        ],
                        vec![sym("set!"), sym("h"), vec![sym("+"), sym("h"), sym("n")]],
                        vec![
                            sym("while"),
                            vec![sym(">="), sym("m"), 4],
                            vec![
                                sym("set!"),
                                sym("h"),
                                vec![
                                    sym("*"),
                                    vec![
                                        sym("rotr32"),
                                        vec![
                                            sym("+"),
                                            sym("h"),
                                            vec![
                                                sym("*"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("q"), 0]],
                                                -1028477379
                                            ]
                                        ],
                                        15
                                    ],
                                    668265263
                                ]
                            ],
                            vec![sym("set!"), sym("q"), vec![sym("ptr+"), sym("q"), 4]],
                            vec![sym("set!"), sym("m"), vec![sym("-"), sym("m"), 4]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("m"), 0],
                            vec![
                                sym("set!"),
                                sym("h"),
                                vec![
                                    sym("*"),
                                    vec![
                                        sym("rotr32"),
                                        vec![
                                            sym("+"),
                                            sym("h"),
                                            vec![sym("*"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("q"), 0]], 374761393]
                                        ],
                                        21
                                    ],
                                    -1640531535
                                ]
                            ],
                            vec![sym("set!"), sym("q"), vec![sym("ptr+"), sym("q"), 1]],
                            vec![sym("set!"), sym("m"), vec![sym("-"), sym("m"), 1]]
                        ],
                        vec![sym("set!"), sym("h"), vec![sym("and"), sym("h"), 4294967295]],
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![
                                sym("and"),
                                vec![sym("*"), vec![sym("xor"), sym("h"), vec![sym("shr"), sym("h"), 15]], -2048144777],
                                4294967295
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![
                                sym("and"),
                                vec![sym("*"), vec![sym("xor"), sym("h"), vec![sym("shr"), sym("h"), 13]], -1028477379],
                                4294967295
                            ]
                        ],
                        vec![sym("ret"), vec![sym("xor"), sym("h"), vec![sym("shr"), sym("h"), 16]]]
                    ]
                ]
            ]
        ]
    )
}

/// XXH64 stripe loop over untagged 64-bit words (wrapping multiplies and rotates, no allocation or call).
// local
fn xa_air_rt_w1d_bytes_xxh64() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_xxh64_core",
            vec![
                vec![sym("p"), sym("ptr")],
                vec![sym("n"), sym("i64")],
                vec![sym("k"), sym("i64")],
                vec![sym("p1"), sym("i64")],
                vec![sym("p2"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("h"), sym("i64"), vec![sym("+"), sym("k"), 2870177450012600261]],
                    vec![sym("q"), sym("ptr"), sym("p")],
                    vec![sym("m"), sym("i64"), sym("n")]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("n"), 32],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("v1"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("k"), sym("p1")], sym("p2")]],
                            vec![sym("v2"), sym("i64"), vec![sym("+"), sym("k"), sym("p2")]],
                            vec![sym("v3"), sym("i64"), sym("k")],
                            vec![sym("v4"), sym("i64"), vec![sym("-"), sym("k"), sym("p1")]],
                            vec![sym("c"), sym("i64"), vec![sym("shr"), sym("n"), 6]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("c"), 0],
                            vec![
                                sym("set!"),
                                sym("v1"),
                                vec![sym("+"), sym("v1"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 0], sym("p2")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![true, sym("i64"), vec![sym("shr"), sym("v1"), 33]]],
                                vec![
                                    sym("set!"),
                                    sym("v1"),
                                    vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v1"), 31], true], sym("p1")]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("v2"),
                                vec![sym("+"), sym("v2"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 8], sym("p2")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![true, sym("i64"), vec![sym("shr"), sym("v2"), 33]]],
                                vec![
                                    sym("set!"),
                                    sym("v2"),
                                    vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v2"), 31], true], sym("p1")]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("v3"),
                                vec![sym("+"), sym("v3"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 16], sym("p2")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![true, sym("i64"), vec![sym("shr"), sym("v3"), 33]]],
                                vec![
                                    sym("set!"),
                                    sym("v3"),
                                    vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v3"), 31], true], sym("p1")]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("v4"),
                                vec![sym("+"), sym("v4"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 24], sym("p2")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![true, sym("i64"), vec![sym("shr"), sym("v4"), 33]]],
                                vec![
                                    sym("set!"),
                                    sym("v4"),
                                    vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v4"), 31], true], sym("p1")]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("v1"),
                                vec![sym("+"), sym("v1"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 32], sym("p2")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![true, sym("i64"), vec![sym("shr"), sym("v1"), 33]]],
                                vec![
                                    sym("set!"),
                                    sym("v1"),
                                    vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v1"), 31], true], sym("p1")]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("v2"),
                                vec![sym("+"), sym("v2"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 40], sym("p2")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![true, sym("i64"), vec![sym("shr"), sym("v2"), 33]]],
                                vec![
                                    sym("set!"),
                                    sym("v2"),
                                    vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v2"), 31], true], sym("p1")]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("v3"),
                                vec![sym("+"), sym("v3"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 48], sym("p2")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![true, sym("i64"), vec![sym("shr"), sym("v3"), 33]]],
                                vec![
                                    sym("set!"),
                                    sym("v3"),
                                    vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v3"), 31], true], sym("p1")]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("v4"),
                                vec![sym("+"), sym("v4"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 56], sym("p2")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![true, sym("i64"), vec![sym("shr"), sym("v4"), 33]]],
                                vec![
                                    sym("set!"),
                                    sym("v4"),
                                    vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v4"), 31], true], sym("p1")]
                                ]
                            ],
                            vec![sym("set!"), sym("q"), vec![sym("ptr+"), sym("q"), 64]],
                            vec![sym("set!"), sym("c"), vec![sym("-"), sym("c"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("n"), 32], 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("v1"),
                                    vec![sym("+"), sym("v1"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 0], sym("p2")]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![true, sym("i64"), vec![sym("shr"), sym("v1"), 33]]],
                                    vec![
                                        sym("set!"),
                                        sym("v1"),
                                        vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v1"), 31], true], sym("p1")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("v2"),
                                    vec![sym("+"), sym("v2"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 8], sym("p2")]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![true, sym("i64"), vec![sym("shr"), sym("v2"), 33]]],
                                    vec![
                                        sym("set!"),
                                        sym("v2"),
                                        vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v2"), 31], true], sym("p1")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("v3"),
                                    vec![sym("+"), sym("v3"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 16], sym("p2")]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![true, sym("i64"), vec![sym("shr"), sym("v3"), 33]]],
                                    vec![
                                        sym("set!"),
                                        sym("v3"),
                                        vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v3"), 31], true], sym("p1")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("v4"),
                                    vec![sym("+"), sym("v4"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 24], sym("p2")]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![true, sym("i64"), vec![sym("shr"), sym("v4"), 33]]],
                                    vec![
                                        sym("set!"),
                                        sym("v4"),
                                        vec![sym("*"), vec![sym("or"), vec![sym("shl"), sym("v4"), 31], true], sym("p1")]
                                    ]
                                ],
                                vec![sym("set!"), sym("q"), vec![sym("ptr+"), sym("q"), 32]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("+"),
                                    vec![sym("or"), vec![sym("shl"), sym("v1"), 1], vec![sym("shr"), sym("v1"), 63]],
                                    vec![sym("or"), vec![sym("shl"), sym("v2"), 7], vec![sym("shr"), sym("v2"), 57]]
                                ],
                                vec![
                                    sym("+"),
                                    vec![sym("or"), vec![sym("shl"), sym("v3"), 12], vec![sym("shr"), sym("v3"), 52]],
                                    vec![sym("or"), vec![sym("shl"), sym("v4"), 18], vec![sym("shr"), sym("v4"), 46]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("v1"), vec![sym("*"), sym("v1"), sym("p2")]],
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("*"),
                                    vec![
                                        sym("xor"),
                                        sym("h"),
                                        vec![
                                            sym("*"),
                                            vec![sym("or"), vec![sym("shl"), sym("v1"), 31], vec![sym("shr"), sym("v1"), 33]],
                                            sym("p1")
                                        ]
                                    ],
                                    sym("p1")
                                ],
                                -8796714831421723037
                            ]
                        ],
                        vec![sym("set!"), sym("v2"), vec![sym("*"), sym("v2"), sym("p2")]],
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("*"),
                                    vec![
                                        sym("xor"),
                                        sym("h"),
                                        vec![
                                            sym("*"),
                                            vec![sym("or"), vec![sym("shl"), sym("v2"), 31], vec![sym("shr"), sym("v2"), 33]],
                                            sym("p1")
                                        ]
                                    ],
                                    sym("p1")
                                ],
                                -8796714831421723037
                            ]
                        ],
                        vec![sym("set!"), sym("v3"), vec![sym("*"), sym("v3"), sym("p2")]],
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("*"),
                                    vec![
                                        sym("xor"),
                                        sym("h"),
                                        vec![
                                            sym("*"),
                                            vec![sym("or"), vec![sym("shl"), sym("v3"), 31], vec![sym("shr"), sym("v3"), 33]],
                                            sym("p1")
                                        ]
                                    ],
                                    sym("p1")
                                ],
                                -8796714831421723037
                            ]
                        ],
                        vec![sym("set!"), sym("v4"), vec![sym("*"), sym("v4"), sym("p2")]],
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("*"),
                                    vec![
                                        sym("xor"),
                                        sym("h"),
                                        vec![
                                            sym("*"),
                                            vec![sym("or"), vec![sym("shl"), sym("v4"), 31], vec![sym("shr"), sym("v4"), 33]],
                                            sym("p1")
                                        ]
                                    ],
                                    sym("p1")
                                ],
                                -8796714831421723037
                            ]
                        ],
                        vec![sym("set!"), sym("m"), vec![sym("and"), sym("n"), 31]]
                    ]
                ],
                vec![sym("set!"), sym("h"), vec![sym("+"), sym("h"), sym("n")]],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("m"), 8],
                    vec![
                        sym("let"),
                        vec![vec![sym("w"), sym("i64"), vec![sym("*"), vec![sym("load"), sym("i64"), sym("q"), 0], sym("p2")]]],
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![
                                sym("xor"),
                                sym("h"),
                                vec![
                                    sym("*"),
                                    vec![sym("or"), vec![sym("shl"), sym("w"), 31], vec![sym("shr"), sym("w"), 33]],
                                    sym("p1")
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("*"),
                                    vec![sym("or"), vec![sym("shl"), sym("h"), 27], vec![sym("shr"), sym("h"), 37]],
                                    sym("p1")
                                ],
                                -8796714831421723037
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("q"), vec![sym("ptr+"), sym("q"), 8]],
                    vec![sym("set!"), sym("m"), vec![sym("-"), sym("m"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("m"), 4],
                    vec![
                        sym("progn"),
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![
                                sym("xor"),
                                sym("h"),
                                vec![sym("*"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("q"), 0]], sym("p1")]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("*"),
                                    vec![sym("or"), vec![sym("shl"), sym("h"), 23], vec![sym("shr"), sym("h"), 41]],
                                    sym("p2")
                                ],
                                1609587929392839161
                            ]
                        ],
                        vec![sym("set!"), sym("q"), vec![sym("ptr+"), sym("q"), 4]],
                        vec![sym("set!"), sym("m"), vec![sym("-"), sym("m"), 4]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("m"), 0],
                    vec![
                        sym("set!"),
                        sym("h"),
                        vec![
                            sym("xor"),
                            sym("h"),
                            vec![
                                sym("*"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("q"), 0]],
                                2870177450012600261
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("h"),
                        vec![
                            sym("*"),
                            vec![sym("or"), vec![sym("shl"), sym("h"), 11], vec![sym("shr"), sym("h"), 53]],
                            sym("p1")
                        ]
                    ],
                    vec![sym("set!"), sym("q"), vec![sym("ptr+"), sym("q"), 1]],
                    vec![sym("set!"), sym("m"), vec![sym("-"), sym("m"), 1]]
                ],
                vec![
                    sym("set!"),
                    sym("h"),
                    vec![sym("*"), vec![sym("xor"), sym("h"), vec![sym("shr"), sym("h"), 33]], sym("p2")]
                ],
                vec![
                    sym("set!"),
                    sym("h"),
                    vec![sym("*"), vec![sym("xor"), sym("h"), vec![sym("shr"), sym("h"), 29]], 1609587929392839161]
                ],
                vec![sym("ret"), vec![sym("xor"), sym("h"), vec![sym("shr"), sym("h"), 32]]]
            ]
        ]
    ]
}

/// Returns Wave 1 Data raw byte-buffer routines for little-endian integer packing/patching,
/// word-at-a-time byte scanning, whitespace/atom skipping, and binary file output.
pub fn xa_air_rt_w1d_bytes_routines() -> Val {
    xa_air_rt_w1d_bytes_expand(xa_air_rt_w1d_concat(
        vec![
            xa_air_rt_w1d_bytes_part_01(),
            xa_air_rt_w1d_bytes_part_02(),
            xa_air_rt_w1d_bytes_word(),
            xa_air_rt_w1d_bytes_word2(),
            xa_air_rt_w1d_bytes_xxh32(),
            xa_air_rt_w1d_bytes_xxh64(),
            xa_air_rt_w1d_bytes_pushf(),
            xa_air_rt_w1d_bytes_part_03(),
            xa_air_rt_w1d_bytes_part_04(),
            xa_air_rt_w1d_bytes_part_05(),
            xa_air_rt_w1d_bytes_part_06(),
            xa_air_rt_w1d_bytes_part_07b(),
            xa_air_rt_w1d_bytes_part_08a(),
            xa_air_rt_w1d_bytes_part_08b(),
            xa_air_rt_w1d_bytes_part_09(),
            xa_air_rt_w1d_bytes_part_10(),
            xa_air_rt_w1d_bytes_part_11(),
            xa_air_rt_w1d_bytes_part_12(),
            xa_air_rt_w1d_bytes_part_13(),
            xa_air_rt_w1d_bytes_backref(),
            xa_air_rt_w1d_bytes_crc_pvec(),
            xa_air_rt_w1d_pvec_fma(),
            xa_air_rt_w1d_pvec_sel2(),
            xa_air_rt_w1d_pvec_mask(),
            xa_air_rt_w1d_pvec_mask_f64(),
            xa_air_rt_w1d_pvec_mask_dot(),
            xa_air_rt_w1d_f32_gather()
        ]
    ))
}

