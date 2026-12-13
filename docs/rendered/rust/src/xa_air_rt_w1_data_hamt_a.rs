// [Alien pure view (rust) | 29 fns, 0 structs | 0 effectful]

/// Typed Alien-S unsigned lexicographic byte comparator (`rt_w1d_cmp_bytes`, 4-i64 flattened slice ABI, noguard).
/// Compares 8 bytes per step (little-endian words: the lowest differing byte is the first difference), then
/// one overlapping word ending at `lim` (ranked by its first differing byte); shorter slices use the byte loop; `tie`
/// (the length order) is computed first so the lengths are dead in the loops. Every `at`/`load-u64`
/// is checked, and the bounds facts (`lim <= len`, loop conditions, `i >= 0`) let the expander drop all checks.
pub fn xa_air_rt_w1d_cmp_bytes_routine() -> Val {
    xa_air_rt_s_expand(
        vec![
            sym("def"),
            sym("rt_w1d_cmp_bytes"),
            vec![vec![sym("a"), vec![sym("slice"), sym("u8")]], vec![sym("b"), vec![sym("slice"), sym("u8")]]],
            sym("->"),
            sym("i64"),
            vec![
                sym("let*"),
                vec![
                    vec![sym("la"), sym("i64"), vec![sym("len"), sym("a")]],
                    vec![sym("lb"), sym("i64"), vec![sym("len"), sym("b")]],
                    vec![
                        sym("lim"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("la"), sym("lb")], sym("la"), sym("lb")]
                    ],
                    vec![
                        sym("tie"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("la"), sym("lb")],
                            -1,
                            vec![sym("if"), vec![sym(">"), sym("la"), sym("lb")], 1, 0]
                        ]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("lim"), 8],
                    vec![
                        sym("let*"),
                        vec![vec![sym("last"), sym("i64"), vec![sym("-"), sym("lim"), 8]]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("last")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![sym("load-u64"), sym("a"), sym("i")],
                                    vec![sym("load-u64"), sym("b"), sym("i")]
                                ],
                                vec![sym("break")]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                        ],
                        vec![sym("if"), vec![sym(">"), sym("i"), sym("last")], vec![sym("set!"), sym("i"), sym("last")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("wa"), sym("i64"), vec![sym("load-u64"), sym("a"), sym("i")]],
                                vec![sym("wb"), sym("i64"), vec![sym("load-u64"), sym("b"), sym("i")]],
                                vec![sym("x"), sym("i64"), vec![sym("bit-xor"), sym("wa"), sym("wb")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("x"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("low7"), sym("i64"), 9187201950435737471],
                                        vec![
                                            sym("y"),
                                            sym("i64"),
                                            vec![
                                                sym("bit-and"),
                                                vec![
                                                    sym("bit-or"),
                                                    vec![sym("+"), vec![sym("bit-and"), sym("x"), sym("low7")], sym("low7")],
                                                    sym("x")
                                                ],
                                                vec![sym("bit-xor"), sym("low7"), -1]
                                            ]
                                        ],
                                        vec![sym("f"), sym("i64"), vec![sym("bit-and"), sym("y"), vec![sym("-"), 0, sym("y")]]],
                                        vec![sym("m"), sym("i64"), vec![sym("-"), vec![sym("shl"), sym("f"), 1], 1]]
                                    ],
                                    vec![
                                        sym("return"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("u<"),
                                                vec![sym("bit-and"), sym("wa"), sym("m")],
                                                vec![sym("bit-and"), sym("wb"), sym("m")]
                                            ],
                                            -1,
                                            1
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("return"), sym("tie")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">="), sym("lim"), 4],
                        vec![sym("="), vec![sym("load-u32"), sym("a"), 0], vec![sym("load-u32"), sym("b"), 0]]
                    ],
                    vec![sym("set!"), sym("i"), 4]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("lim")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ca"), sym("i64"), vec![sym("at"), sym("a"), sym("i")]],
                            vec![sym("cb"), sym("i64"), vec![sym("at"), sym("b"), sym("i")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("ca"), sym("cb")],
                            vec![sym("return"), vec![sym("if"), vec![sym("<"), sym("ca"), sym("cb")], -1, 1]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("return"), sym("tie")]
            ]
        ]
    )
}

/// Typed Alien-S raw byte-slice equality leaf (`rt_w1d_eq_bytes_raw`, 4-i64 flattened slice ABI, noguard).
/// Equal lengths of 8+ bytes compare 8-byte words, finishing with one overlapping word ending at `n`;
/// shorter slices use the checked byte loop. `n = (len a) = (len b)` and the loop conditions prove every access.
/// On x86-64 it tail-calls the 16-byte SSE2 compare rt_w1x_eq_bytes (same result, same read range).
pub fn xa_air_rt_w1d_eq_bytes_raw_routine() -> Val {
    xa_air_rt_w1d_with_x64_arm(xa_air_rt_w1d_eq_bytes_raw_portable(), vec![
        vec![
            sym("tailcall"),
            "rt_w1x_eq_bytes",
            sym("xa-s-base-a"),
            sym("xa-s-len-a"),
            sym("xa-s-base-b"),
            sym("xa-s-len-b")
        ]
    ])
}

/// Wraps a `(routine name params -> rets (attrs ...) stmts...)` form's statements as the portable arm of an
/// `(impl ...)` whose x86-64 arm is `x86-stmts`.
pub fn xa_air_rt_w1d_with_x64_arm(rform: Val, x86_stmts: Val) -> Val {
    append(
        vec![nth(0, rform), nth(1, rform), nth(2, rform), nth(3, rform), nth(4, rform), nth(5, rform)],
        vec![
            vec![
                sym("impl"),
                cons(sym("x86-64"), x86_stmts),
                cons(sym("portable"), tail(tail(tail(tail(tail(tail(rform)))))))
            ]
        ]
    )
}

/// The typed Alien-S portable body of `rt_w1d_eq_bytes_raw` (see xa-air-rt-w1d-eq-bytes-raw-routine).
pub fn xa_air_rt_w1d_eq_bytes_raw_portable() -> Val {
    xa_air_rt_s_expand(
        vec![
            sym("def"),
            sym("rt_w1d_eq_bytes_raw"),
            vec![vec![sym("a"), vec![sym("slice"), sym("u8")]], vec![sym("b"), vec![sym("slice"), sym("u8")]]],
            sym("->"),
            sym("i64"),
            vec![
                sym("let*"),
                vec![vec![sym("n"), sym("i64"), vec![sym("len"), sym("a")]], vec![sym("i"), sym("i64"), 0]],
                vec![sym("if"), vec![sym("!="), sym("n"), vec![sym("len"), sym("b")]], vec![sym("return"), 0]],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("n"), 8],
                    vec![
                        sym("let*"),
                        vec![vec![sym("last"), sym("i64"), vec![sym("-"), sym("n"), 8]]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("last")],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![sym("load-u64"), sym("a"), sym("i")],
                                    vec![sym("load-u64"), sym("b"), sym("i")]
                                ],
                                vec![sym("return"), 0]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                        ],
                        vec![
                            sym("return"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("="),
                                    vec![sym("load-u64"), sym("a"), sym("last")],
                                    vec![sym("load-u64"), sym("b"), sym("last")]
                                ],
                                1,
                                0
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("n"), 4],
                    vec![
                        sym("return"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("="), vec![sym("load-u32"), sym("a"), 0], vec![sym("load-u32"), sym("b"), 0]],
                                vec![
                                    sym("="),
                                    vec![sym("load-u32"), sym("a"), vec![sym("-"), sym("n"), 4]],
                                    vec![sym("load-u32"), sym("b"), vec![sym("-"), sym("n"), 4]]
                                ]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("n"), 2],
                    vec![
                        sym("return"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("="), vec![sym("load-u16"), sym("a"), 0], vec![sym("load-u16"), sym("b"), 0]],
                                vec![
                                    sym("="),
                                    vec![sym("load-u16"), sym("a"), vec![sym("-"), sym("n"), 2]],
                                    vec![sym("load-u16"), sym("b"), vec![sym("-"), sym("n"), 2]]
                                ]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("="), sym("n"), 1],
                    vec![
                        sym("return"),
                        vec![sym("if"), vec![sym("="), vec![sym("at"), sym("a"), 0], vec![sym("at"), sym("b"), 0]], 1, 0]
                    ]
                ],
                vec![sym("return"), 1]
            ]
        ]
    )
}

/// Part 1 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hash_hnode` .. `rt_w1d_hash_cost` (7 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hash_hnode",
            vec![vec![sym("hn"), sym("val")], vec![sym("d"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_w1d_sb_try_charge",
                            vec![sym("tc-load"), sym("base")],
                            vec![
                                sym("+"),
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
                                ],
                                1
                            ]
                        ],
                        0
                    ],
                    vec![sym("ret"), 0]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("op"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                    ],
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 0]],
                    vec![
                        sym("nslots"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 16], 3]
                    ],
                    vec![sym("acc"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_w1d_hash_take", vec![sym("+"), sym("nslots"), 1]], 0],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("nslots")],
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
                                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew"), 1]]],
                                    vec![sym("ek"), sym("val"), vec![sym("load"), sym("val"), sym("ep"), 8]],
                                    vec![sym("ev"), sym("val"), vec![sym("load"), sym("val"), sym("ep"), 16]],
                                    vec![sym("hk"), sym("i64"), vec![sym("call"), "rt_w1d_hash_d", sym("ek"), sym("d")]],
                                    vec![sym("hv"), sym("i64"), vec![sym("call"), "rt_w1d_hash_d", sym("ev"), sym("d")]],
                                    vec![
                                        sym("p"),
                                        sym("i64"),
                                        vec![sym("*"), vec![sym("xor"), vec![sym("*"), sym("hk"), 1099511628211], sym("hv")], 1099511628211]
                                    ]
                                ],
                                vec![sym("set!"), sym("acc"), vec![sym("+"), sym("acc"), sym("p")]]
                            ],
                            vec![
                                sym("set!"),
                                sym("acc"),
                                vec![sym("+"), sym("acc"), vec![sym("call"), "rt_w1d_hash_hnode", sym("el"), sym("d")]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hash_bytes_sb",
            vec![vec![sym("base"), sym("i64")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("call"),
                        "rt_w1d_sb_try_charge",
                        vec![sym("tc-load"), sym("base")],
                        vec![sym("+"), vec![sym("shr"), sym("slen"), 6], 1]
                    ],
                    0
                ],
                vec![sym("ret"), 0]
            ],
            vec![sym("tailcall"), "rt_w1d_hash_bytes_raw", sym("base"), sym("slen")]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hash_bytes_raw",
            vec![vec![sym("base"), sym("i64")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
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
                    vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("base")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("slen"), 16],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("slen"), 8],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("a"),
                                        sym("i64"),
                                        vec![sym("xor"), vec![sym("load"), sym("i64"), sym("bp"), 0], sym("seed")]
                                    ],
                                    vec![
                                        sym("b"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("load"), sym("i64"), sym("bp"), vec![sym("-"), sym("slen"), 8]],
                                            sym("sn")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                                ]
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
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("bp"), 0]],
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
                                                vec![sym("load"), sym("i32"), sym("bp"), vec![sym("-"), sym("slen"), 4]]
                                            ],
                                            sym("sn")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                                ]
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
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("bp"), 0]],
                                            vec![
                                                sym("or"),
                                                vec![
                                                    sym("shl"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), sym("bp"), vec![sym("shr"), sym("slen"), 1]]
                                                    ],
                                                    8
                                                ],
                                                vec![
                                                    sym("shl"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), sym("bp"), vec![sym("-"), sym("slen"), 1]]
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("a"), sym("i64"), vec![sym("xor"), sym("w"), sym("seed")]]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("xor"), vec![sym("*"), sym("a"), sym("sn")], vec![sym("umulh"), sym("a"), sym("sn")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("xor"), vec![sym("*"), sym("seed"), sym("sn")], vec![sym("umulh"), sym("seed"), sym("sn")]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("h"), sym("i64"), sym("sn")],
                        vec![sym("p"), sym("ptr"), sym("bp")],
                        vec![sym("rem"), sym("i64"), sym("slen")]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("rem"), 16],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("a"),
                                    sym("i64"),
                                    vec![sym("xor"), vec![sym("load"), sym("i64"), sym("p"), 0], sym("seed")]
                                ],
                                vec![sym("b"), sym("i64"), vec![sym("xor"), vec![sym("load"), sym("i64"), sym("p"), 8], sym("h")]]
                            ],
                            vec![
                                sym("set!"),
                                sym("h"),
                                vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                            ],
                            vec![sym("set!"), sym("p"), vec![sym("ptr+"), sym("p"), 16]],
                            vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 16]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ep"), sym("ptr"), vec![sym("ptr+"), sym("p"), sym("rem")]],
                            vec![
                                sym("a"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), sym("ep"), -16], sym("h")]
                            ],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![sym("xor"), vec![sym("load"), sym("i64"), sym("ep"), -8], sym("sn")]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("xor"), vec![sym("*"), sym("a"), sym("b")], vec![sym("umulh"), sym("a"), sym("b")]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hash_bytes",
            vec![vec![sym("base"), sym("i64")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_w1d_hash_bytes_sb", sym("base"), sym("slen")]
            ],
            vec![sym("tailcall"), "rt_w1d_hash_bytes_raw", sym("base"), sym("slen")]
        ],
        vec![
            sym("routine"),
            "rt_w1d_mix_i64",
            vec![vec![sym("v"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("seed"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
                    ],
                    vec![sym("x"), sym("i64"), vec![sym("xor"), sym("v"), sym("seed")]],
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
                vec![sym("ret"), vec![sym("xor"), sym("z"), vec![sym("shr"), sym("z"), 31]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hash_seed",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]], 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hash_take",
            vec![vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 63416]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("b"), sym("n")],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 63416, -1],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("tc")],
                    63416,
                    vec![sym("-"), sym("b"), sym("n")]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hash_cost",
            vec![vec![sym("w"), sym("i64")], vec![sym("d"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 1],
                    vec![sym("ret"), vec![sym("if"), vec![sym("<="), sym("d"), 0], 0, 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 6],
                    vec![
                        sym("ret"),
                        vec![
                            sym("+"),
                            vec![
                                sym("shr"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 6]], 16],
                                6
                            ],
                            1
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("tg"), 5], vec![sym(">"), sym("d"), 0]],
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
                                sym("let"),
                                vec![
                                    vec![
                                        sym("n"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("+"), vec![sym("if"), vec![sym("<"), sym("n"), 32], sym("n"), 32], 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                            vec![
                                sym("let"),
                                vec![vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8], 3]]],
                                vec![sym("ret"), vec![sym("+"), vec![sym("if"), vec![sym("<"), sym("n"), 32], sym("n"), 32], 1]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Piece 1 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
// local
fn xa_air_rt_w1d_hash_d_piece_1() -> Val {
    vec![
        sym("let*"),
        vec![
            vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
            vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 3],
            vec![
                sym("ret"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 3]], 16]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 2],
            vec![
                sym("let*"),
                vec![
                    vec![sym("os"), sym("i64"), vec![sym("-"), sym("w"), 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("shr"), sym("slen"), 9], 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_w1d_hash_take", vec![sym("shr"), sym("slen"), 9]], 0],
                        vec![sym("ret"), -3750763034362895579]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_hash_bytes", vec![sym("+"), sym("os"), 16], sym("slen")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 4],
            vec![
                sym("tailcall"),
                "rt_w1d_mix_i64",
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 4]], 8]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("tg"), 7]],
            vec![sym("tailcall"), "rt_w1d_mix_i64", sym("w")]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 6],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 6]]],
                    vec![sym("sign"), sym("i64"), vec![sym("load"), sym("i64"), sym("bp"), 8]],
                    vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), sym("bp"), 16]],
                    vec![
                        sym("h"),
                        sym("i64"),
                        vec![sym("*"), vec![sym("xor"), -3750763034362895579, sym("sign")], 1099511628211]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("shr"), sym("nl"), 7], 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_w1d_hash_take", vec![sym("shr"), sym("nl"), 7]], 0],
                        vec![sym("ret"), -3750763034362895579]
                    ]
                ],
                vec![sym("set!"), sym("h"), vec![sym("*"), vec![sym("xor"), sym("h"), sym("nl")], 1099511628211]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("nl")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("limb"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("bp"), sym("i"), 4, 24]]
                            ]
                        ],
                        vec![sym("set!"), sym("h"), vec![sym("*"), vec![sym("xor"), sym("h"), sym("limb")], 1099511628211]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), sym("h")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 1],
            vec![
                sym("progn"),
                vec![sym("if"), vec![sym("<="), sym("d"), 0], vec![sym("ret"), -3750763034362895579]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("call"), "rt_w1d_hash_take", 1], 0],
                    vec![sym("ret"), -3750763034362895579]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 1]]],
                        vec![sym("a"), sym("val"), vec![sym("load"), sym("val"), sym("pp"), 8]],
                        vec![sym("b"), sym("val"), vec![sym("load"), sym("val"), sym("pp"), 16]],
                        vec![
                            sym("h1"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1d_hash_d", sym("a"), vec![sym("-"), sym("d"), 1]]
                        ],
                        vec![
                            sym("h2"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1d_hash_d", sym("b"), vec![sym("-"), sym("d"), 1]]
                        ],
                        vec![
                            sym("m"),
                            sym("i64"),
                            vec![sym("*"), vec![sym("xor"), sym("h1"), -7046029254386353131], 1099511628211]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("*"), vec![sym("xor"), sym("h2"), sym("m")], 1099511628211]]
                ]
            ]
        ]
    ]
}

/// Piece 2 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
/// nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
// local
fn xa_air_rt_w1d_hash_d_piece_2() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 5],
            vec![
                sym("let*"),
                vec![
                    vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]],
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 0]],
                    vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 216],
                    vec![
                        sym("let"),
                        vec![vec![sym("bits"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("shl"), sym("bits"), 1], 0],
                            vec![sym("set!"), sym("bits"), 0]
                        ],
                        vec![sym("tailcall"), "rt_w1d_mix_i64", sym("bits")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 72],
                    vec![sym("tailcall"), "rt_w1d_mix_i64", vec![sym("load"), sym("i64"), sym("op"), 8]]
                ],
                vec![sym("if"), vec![sym("=="), sym("sub"), 176], vec![sym("tailcall"), "rt_w1d_mix_i64", 45061]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 200],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("bstr"), sym("val"), vec![sym("load"), sym("val"), sym("op"), 8]],
                            vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 16]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 24]],
                            vec![sym("bos"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("bstr")], 2]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("shr"), sym("slen"), 9], 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_w1d_hash_take", vec![sym("shr"), sym("slen"), 9]], 0],
                                vec![sym("ret"), -3750763034362895579]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_hash_bytes",
                            vec![sym("+"), vec![sym("+"), sym("bos"), 16], sym("off")],
                            sym("slen")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 168],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("<="), sym("d"), 0], vec![sym("ret"), -3750763034362895579]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("call"), "rt_w1d_hash_take", 1], 0],
                            vec![sym("ret"), -3750763034362895579]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                                vec![sym("root"), sym("val"), vec![sym("load"), sym("val"), sym("op"), 16]],
                                vec![
                                    sym("base_h"),
                                    sym("i64"),
                                    vec![sym("xor"), vec![sym("*"), sym("cnt"), 1099511628211], -7046029254386353131]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("val->i64"), sym("root")], 7],
                                vec![sym("ret"), sym("base_h")]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("eh"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_w1d_hash_hnode", sym("root"), vec![sym("-"), sym("d"), 1]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("<"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("tc-load"), sym("base")]], 63416],
                                        0
                                    ],
                                    vec![sym("ret"), sym("base_h")]
                                ],
                                vec![sym("ret"), vec![sym("+"), sym("base_h"), sym("eh")]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 104],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("<="), sym("d"), 0], vec![sym("ret"), -3750763034362895579]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                                vec![sym("lim"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("n"), 32], sym("n"), 32]],
                                vec![
                                    sym("h"),
                                    sym("i64"),
                                    vec![sym("*"), vec![sym("xor"), -3750763034362895579, sym("n")], 1099511628211]
                                ],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_w1d_hash_take", vec![sym("+"), sym("lim"), 1]], 0],
                                vec![sym("ret"), -3750763034362895579]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("lim")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("eh"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_w1d_hash_d",
                                                vec![
                                                    sym("loadx"),
                                                    sym("val"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("x")], 5]],
                                                    sym("i"),
                                                    8,
                                                    16
                                                ],
                                                vec![sym("-"), sym("d"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("h"), vec![sym("*"), vec![sym("xor"), sym("h"), sym("eh")], 1099511628211]],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ],
                            vec![sym("ret"), sym("h")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("sub"), 136], vec![sym("=="), sym("sub"), 56]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                            vec![sym("lim"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("n"), 32], sym("n"), 32]],
                            vec![
                                sym("h"),
                                sym("i64"),
                                vec![sym("*"), vec![sym("xor"), -3750763034362895579, sym("sub")], 1099511628211]
                            ],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![sym("set!"), sym("h"), vec![sym("*"), vec![sym("xor"), sym("h"), sym("n")], 1099511628211]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("lim")],
                            vec![
                                sym("let"),
                                vec![vec![sym("v"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("op"), sym("i"), 8, 16]]],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("=="), sym("sub"), 56], vec![sym("=="), vec![sym("shl"), sym("v"), 1], 0]],
                                    vec![sym("set!"), sym("v"), 0]
                                ],
                                vec![sym("set!"), sym("h"), vec![sym("*"), vec![sym("xor"), sym("h"), sym("v")], 1099511628211]],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![sym("ret"), sym("h")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("sub"), 88],
                        vec![sym("=="), sym("sub"), 184],
                        vec![sym("=="), sym("sub"), 248]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                            vec![sym("lim"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("n"), 32], sym("n"), 32]],
                            vec![
                                sym("h"),
                                sym("i64"),
                                vec![sym("*"), vec![sym("xor"), -3750763034362895579, sym("sub")], 1099511628211]
                            ],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![sym("set!"), sym("h"), vec![sym("*"), vec![sym("xor"), sym("h"), sym("n")], 1099511628211]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("lim")],
                            vec![
                                sym("let"),
                                vec![vec![sym("ev"), sym("i64"), 0]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 248],
                                    vec![
                                        sym("set!"),
                                        sym("ev"),
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("op"), sym("i"), 1, 16]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sub"), 184],
                                        vec![
                                            sym("set!"),
                                            sym("ev"),
                                            vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("op"), sym("i"), 4, 16]]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("set!"),
                                                sym("ev"),
                                                vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("op"), sym("i"), 4, 16]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("shl"), sym("ev"), 33], 0],
                                                vec![sym("set!"), sym("ev"), 0]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("h"), vec![sym("*"), vec![sym("xor"), sym("h"), sym("ev")], 1099511628211]],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![sym("ret"), sym("h")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("<="), sym("d"), 0], vec![sym("ret"), -3750763034362895579]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("op_i"), sym("i64"), vec![sym("-"), sym("w"), 5]],
                                vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8], 3]],
                                vec![sym("lim"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("n"), 32], sym("n"), 32]],
                                vec![
                                    sym("h"),
                                    sym("i64"),
                                    vec![sym("*"), vec![sym("xor"), -3750763034362895579, sym("n")], 1099511628211]
                                ],
                                vec![sym("i"), sym("i64"), 1]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_w1d_hash_take", vec![sym("+"), sym("lim"), 1]], 0],
                                vec![sym("ret"), -3750763034362895579]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("lim"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("s0h"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_w1d_hash_d",
                                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("op_i")], 8],
                                                vec![sym("-"), sym("d"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("h"), vec![sym("*"), vec![sym("xor"), sym("h"), sym("s0h")], 1099511628211]]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("lim")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rv"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("op_i")], sym("i"), 8, 8]
                                        ],
                                        vec![sym("eh"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sub"), 120],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("bits"), sym("i64"), sym("rv")]],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("shl"), sym("bits"), 1], 0],
                                                vec![sym("set!"), sym("bits"), 0]
                                            ],
                                            vec![sym("set!"), sym("eh"), vec![sym("call"), "rt_w1d_mix_i64", sym("bits")]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("rv"), 3], 3], sym("rv")],
                                            vec![sym("set!"), sym("eh"), vec![sym("call"), "rt_w1d_mix_i64", vec![sym("shl"), sym("rv"), 3]]],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("sign"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("rv"), 0], 1, -1]],
                                                    vec![
                                                        sym("mag"),
                                                        sym("i64"),
                                                        vec![sym("if"), vec![sym(">"), sym("rv"), 0], sym("rv"), vec![sym("-"), 0, sym("rv")]]
                                                    ],
                                                    vec![sym("l0"), sym("i64"), vec![sym("and"), sym("mag"), 4294967295]],
                                                    vec![sym("l1"), sym("i64"), vec![sym("shr"), sym("mag"), 32]],
                                                    vec![
                                                        sym("bh0"),
                                                        sym("i64"),
                                                        vec![sym("*"), vec![sym("xor"), -3750763034362895579, sym("sign")], 1099511628211]
                                                    ],
                                                    vec![sym("bh1"), sym("i64"), vec![sym("*"), vec![sym("xor"), sym("bh0"), 2], 1099511628211]],
                                                    vec![sym("bh2"), sym("i64"), vec![sym("*"), vec![sym("xor"), sym("bh1"), sym("l0")], 1099511628211]]
                                                ],
                                                vec![sym("set!"), sym("eh"), vec![sym("*"), vec![sym("xor"), sym("bh2"), sym("l1")], 1099511628211]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("h"), vec![sym("*"), vec![sym("xor"), sym("h"), sym("eh")], 1099511628211]],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ],
                            vec![sym("ret"), sym("h")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("sub"), 64], vec![sym("=="), sym("sub"), 96]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_eb_nothash"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_mix_i64", sym("sub")]
            ]
        ],
        vec![sym("tailcall"), "rt_w1d_mix_i64", sym("w")]
    ]
}

/// Rebuilds the oversized `rt_w1d_hash_d` routine form from inline quoted heads and same-shard
/// pieces so no helper exceeds the function size cap; the result is `equal` to the original.
// local
fn xa_air_rt_w1d_hash_d_form() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            vec![
                sym("routine"),
                "rt_w1d_hash_d",
                vec![vec![sym("x"), sym("val")], vec![sym("d"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cost"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1d_hash_cost", vec![sym("val->i64"), sym("x")], sym("d")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("cost"), 0],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("call"), "rt_w1d_sb_try_charge", vec![sym("tc-load"), sym("base")], sym("cost")],
                                    0
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ]
                ]
            ],
            vec![xa_air_rt_w1d_concat(vec![xa_air_rt_w1d_hash_d_piece_1(), xa_air_rt_w1d_hash_d_piece_2()])]
        ]
    )
}

/// Part 2 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_sb_fuel_chk` .. `rt_w1d_hnode_replace_slow` (9 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sb_fuel_chk",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("=="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                            2
                        ],
                        vec![
                            sym("<"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0],
                            0
                        ]
                    ],
                    vec![sym("call-void"), "rt_sandbox_fuel_err"]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_val_hash",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 3],
                    vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 13]]
                ],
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
                            vec![sym("v"), sym("i64"), vec![sym("xor"), sym("w"), sym("seed")]],
                            vec![
                                sym("y"),
                                sym("i64"),
                                vec![sym("*"), vec![sym("xor"), sym("v"), vec![sym("shr"), sym("v"), 30]], -4658895280553007687]
                            ],
                            vec![
                                sym("z"),
                                sym("i64"),
                                vec![sym("*"), vec![sym("xor"), sym("y"), vec![sym("shr"), sym("y"), 27]], -7723592293110705685]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("xor"), sym("z"), vec![sym("shr"), sym("z"), 31]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 2],
                    vec![
                        sym("let"),
                        vec![vec![sym("os"), sym("i64"), vec![sym("-"), sym("w"), 2]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("h"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_w1d_hash_bytes",
                                            vec![sym("+"), sym("os"), 16],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_w1d_sb_fuel_chk"],
                                vec![sym("ret"), sym("h")]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_hash_bytes",
                            vec![sym("+"), sym("os"), 16],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 4],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_mix_i64",
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 4]], 8]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("tc-load"), sym("base")]],
                    63416,
                    262144
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("h"), sym("i64"), vec![sym("call"), "rt_w1d_hash_d", sym("x"), 16]]],
                    vec![sym("call-void"), "rt_w1d_sb_fuel_chk"],
                    vec![sym("ret"), sym("h")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_alloc_slow",
            vec![vec![sym("cnt"), sym("i64")], vec![sym("root"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 24]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, 6312],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("cnt")],
                vec![sym("store"), sym("val"), sym("pp"), 16, sym("root")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_alloc",
            vec![vec![sym("cnt"), sym("i64")], vec![sym("root"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 24]]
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
                            vec![sym("store"), sym("i64"), sym("pp"), 0, 6312],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("cnt")],
                            vec![sym("store"), sym("val"), sym("pp"), 16, sym("root")],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_map_alloc_slow", sym("cnt"), sym("root")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_mk1_slow",
            vec![vec![sym("bmap"), sym("i64")], vec![sym("s0"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 24]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, 6376],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("bmap")],
                vec![sym("store"), sym("val"), sym("pp"), 16, sym("s0")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_mk1",
            vec![vec![sym("bmap"), sym("i64")], vec![sym("s0"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 24]]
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
                            vec![sym("store"), sym("i64"), sym("pp"), 0, 6376],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("bmap")],
                            vec![sym("store"), sym("val"), sym("pp"), 16, sym("s0")],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_hnode_mk1_slow", sym("bmap"), sym("s0")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_mk2_slow",
            vec![vec![sym("bmap"), sym("i64")], vec![sym("s0"), sym("val")], vec![sym("s1"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 32]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, 8424],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("bmap")],
                vec![sym("store"), sym("val"), sym("pp"), 16, sym("s0")],
                vec![sym("store"), sym("val"), sym("pp"), 24, sym("s1")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_mk2",
            vec![vec![sym("bmap"), sym("i64")], vec![sym("s0"), sym("val")], vec![sym("s1"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), 32]]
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
                            vec![sym("store"), sym("i64"), sym("pp"), 0, 8424],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("bmap")],
                            vec![sym("store"), sym("val"), sym("pp"), 16, sym("s0")],
                            vec![sym("store"), sym("val"), sym("pp"), 24, sym("s1")],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_hnode_mk2_slow", sym("bmap"), sym("s0"), sym("s1")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_replace_slow",
            vec![vec![sym("hn"), sym("val")], vec![sym("idx"), sym("i64")], vec![sym("newel"), sym("val")]],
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
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                0
                            ],
                            8
                        ]
                    ],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                    vec![sym("src"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                ],
                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("p")], vec![sym("i64->ptr"), sym("src")], sym("totb")],
                vec![sym("storex"), sym("val"), vec![sym("i64->ptr"), sym("p")], sym("idx"), 8, 16, sym("newel")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ]
    ]
}

/// Part 3 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hnode_replace` .. `rt_w1d_hnode_insert_slow` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hnode_replace",
            vec![vec![sym("hn"), sym("val")], vec![sym("idx"), sym("i64")], vec![sym("newel"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("src"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                    vec![
                        sym("totb"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("src")], 0], 8]
                    ],
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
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
                                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]],
                                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("src")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("totb"), 64],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("end64"), sym("i64"), vec![sym("-"), sym("nxt"), 64]]],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("i64->ptr"), sym("end64")],
                                        0,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 64]]
                                    ],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("i64->ptr"), sym("end64")],
                                        16,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 48]]
                                    ],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("i64->ptr"), sym("end64")],
                                        32,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 32]]
                                    ],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("i64->ptr"), sym("end64")],
                                        48,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 16]]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("u<"), vec![sym("ptr->i64"), sym("dp")], sym("end64")],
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
                                            32,
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 32]
                                        ],
                                        vec![
                                            sym("vstore"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            48,
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 48]
                                        ],
                                        vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 64]],
                                        vec![sym("set!"), sym("sp"), vec![sym("ptr+"), sym("sp"), 64]]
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
                                            vec![sym("-"), sym("totb"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("storex"), sym("val"), vec![sym("i64->ptr"), sym("cur")], sym("idx"), 8, 16, sym("newel")]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_hnode_replace_slow", sym("hn"), sym("idx"), sym("newel")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_replace_kv_slow",
            vec![
                vec![sym("hn"), sym("val")],
                vec![sym("idx"), sym("i64")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("npr"), sym("val"), vec![sym("call"), "rt_b_cons", sym("k"), sym("v")]]],
                vec![sym("tailcall"), "rt_w1d_hnode_replace", sym("hn"), sym("idx"), sym("npr")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_replace_kv",
            vec![
                vec![sym("hn"), sym("val")],
                vec![sym("idx"), sym("i64")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("totb"),
                        sym("i64"),
                        vec![
                            sym("shr"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("hn")]], -5],
                            8
                        ]
                    ],
                    vec![sym("need"), sym("i64"), vec![sym("+"), sym("totb"), 24]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), vec![sym("hp-get")], sym("need")], vec![sym("hl-get")]],
                    vec![sym("tailcall"), "rt_w1d_hnode_replace_kv_slow", sym("hn"), sym("idx"), sym("k"), sym("v")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("need")]],
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
                    ],
                    vec![sym("hp-set"), sym("nxt")],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                    vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")],
                    vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 24]]],
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("totb"), 64],
                            vec![
                                sym("let"),
                                vec![vec![sym("end64"), sym("i64"), vec![sym("-"), sym("nxt"), 64]]],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("i64->ptr"), sym("end64")],
                                    0,
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 64]]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("i64->ptr"), sym("end64")],
                                    16,
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 48]]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("i64->ptr"), sym("end64")],
                                    32,
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 32]]
                                ],
                                vec![
                                    sym("vstore"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("i64->ptr"), sym("end64")],
                                    48,
                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 16]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("u<"), vec![sym("ptr->i64"), sym("dp")], sym("end64")],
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
                                        32,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 32]
                                    ],
                                    vec![
                                        sym("vstore"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        sym("dp"),
                                        48,
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), 48]
                                    ],
                                    vec![sym("set!"), sym("dp"), vec![sym("ptr+"), sym("dp"), 64]],
                                    vec![sym("set!"), sym("sp"), vec![sym("ptr+"), sym("sp"), 64]]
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
                                        vec![sym("-"), sym("totb"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("-"), sym("totb"), 16]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("storex"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 24]],
                            sym("idx"),
                            8,
                            16,
                            vec![sym("i64->val"), vec![sym("or"), sym("cur"), 1]]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("cur"), 24], 5]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_insert_slow",
            vec![
                vec![sym("hn"), sym("val")],
                vec![sym("idx"), sym("i64")],
                vec![sym("newel"), sym("val")],
                vec![sym("nbmap"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("old_totb"),
                        sym("i64"),
                        vec![
                            sym("shr"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                0
                            ],
                            8
                        ]
                    ],
                    vec![sym("nslots"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("old_totb"), 16], 3]],
                    vec![sym("new_totb"), sym("i64"), vec![sym("+"), sym("old_totb"), 8]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("new_totb")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                    vec![sym("src"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("pp"),
                    0,
                    vec![sym("or"), vec![sym("shl"), sym("new_totb"), 8], 232]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("nbmap")],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("idx"), 0],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("src"), 16]],
                        vec![sym("shl"), sym("idx"), 3]
                    ]
                ],
                vec![sym("storex"), sym("val"), sym("pp"), sym("idx"), 8, 16, sym("newel")],
                vec![
                    sym("let"),
                    vec![vec![sym("tail"), sym("i64"), vec![sym("-"), sym("nslots"), sym("idx")]]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("tail"), 0],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("+"), 24, vec![sym("shl"), sym("idx"), 3]]]],
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), sym("src"), vec![sym("+"), 16, vec![sym("shl"), sym("idx"), 3]]]
                            ],
                            vec![sym("shl"), sym("tail"), 3]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ]
    ]
}

/// Part 4 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hnode_insert` .. `rt_w1d_hnode_insert_kv` (3 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hnode_insert",
            vec![
                vec![sym("hn"), sym("val")],
                vec![sym("idx"), sym("i64")],
                vec![sym("newel"), sym("val")],
                vec![sym("nbmap"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("new_totb"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![
                                sym("shr"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("hn")]], -5],
                                8
                            ],
                            8
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), vec![sym("hp-get")], sym("new_totb")], vec![sym("hl-get")]],
                    vec![sym("tailcall"), "rt_w1d_hnode_insert_slow", sym("hn"), sym("idx"), sym("newel"), sym("nbmap")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]],
                        vec![sym("pre_b"), sym("i64"), vec![sym("shl"), sym("idx"), 3]]
                    ],
                    vec![sym("hp-set"), vec![sym("+"), sym("cur"), sym("new_totb")]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("dp"),
                        0,
                        vec![sym("or"), vec![sym("shl"), sym("new_totb"), 8], 232]
                    ],
                    vec![sym("store"), sym("i64"), sym("dp"), 8, sym("nbmap")],
                    vec![sym("store"), sym("val"), sym("dp"), vec![sym("+"), 16, sym("pre_b")], sym("newel")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                            ]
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
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("cur"), 5]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_insert_kv_slow",
            vec![
                vec![sym("hn"), sym("val")],
                vec![sym("idx"), sym("i64")],
                vec![sym("nbmap"), sym("i64")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("npr"), sym("val"), vec![sym("call"), "rt_b_cons", sym("k"), sym("v")]]],
                vec![sym("tailcall"), "rt_w1d_hnode_insert", sym("hn"), sym("idx"), sym("npr"), sym("nbmap")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_insert_kv",
            vec![
                vec![sym("hn"), sym("val")],
                vec![sym("idx"), sym("i64")],
                vec![sym("nbmap"), sym("i64")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("need"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![
                                sym("shr"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("hn")]], -5],
                                8
                            ],
                            32
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), vec![sym("hp-get")], sym("need")], vec![sym("hl-get")]],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_hnode_insert_kv_slow",
                        sym("hn"),
                        sym("idx"),
                        sym("nbmap"),
                        sym("k"),
                        sym("v")
                    ]
                ],
                vec![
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
                            vec![sym("pre_b"), sym("i64"), vec![sym("shl"), sym("idx"), 3]]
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
                                    sym("sp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                                ]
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
                            ]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("hn_p"), 5]]]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 5 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hnode_remove_slow` .. `rt_w1d_map_str_leaf_slow` (5 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hnode_remove_slow",
            vec![vec![sym("hn"), sym("val")], vec![sym("idx"), sym("i64")], vec![sym("nbmap"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("old_totb"),
                        sym("i64"),
                        vec![
                            sym("shr"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                0
                            ],
                            8
                        ]
                    ],
                    vec![sym("nslots"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("old_totb"), 16], 3]],
                    vec![sym("new_totb"), sym("i64"), vec![sym("-"), sym("old_totb"), 8]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("new_totb")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                    vec![sym("src"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("pp"),
                    0,
                    vec![sym("or"), vec![sym("shl"), sym("new_totb"), 8], 232]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("nbmap")],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("idx"), 0],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("src"), 16]],
                        vec![sym("shl"), sym("idx"), 3]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tail"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("nslots"), sym("idx")], 1]]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("tail"), 0],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("p"), vec![sym("+"), 16, vec![sym("shl"), sym("idx"), 3]]]],
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), sym("src"), vec![sym("+"), 24, vec![sym("shl"), sym("idx"), 3]]]
                            ],
                            vec![sym("shl"), sym("tail"), 3]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_remove",
            vec![vec![sym("hn"), sym("val")], vec![sym("idx"), sym("i64")], vec![sym("nbmap"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("src"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                    vec![
                        sym("old_totb"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("src")], 0], 8]
                    ],
                    vec![sym("new_totb"), sym("i64"), vec![sym("-"), sym("old_totb"), 8]],
                    vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("new_totb")]]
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
                                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]],
                                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("src")]],
                                vec![sym("pre_b"), sym("i64"), vec![sym("shl"), sym("idx"), 3]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("dp"),
                                0,
                                vec![sym("or"), vec![sym("shl"), sym("new_totb"), 8], 232]
                            ],
                            vec![sym("store"), sym("i64"), sym("dp"), 8, sym("nbmap")],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("pre_b"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("u>="), sym("pre_b"), 64],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("ptr+"), sym("dp"), 16],
                                        vec![sym("ptr+"), sym("sp"), 16],
                                        sym("pre_b")
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("pre_b"), 16],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("dpre"), sym("ptr"), vec![sym("ptr+"), sym("dp"), 16]],
                                                vec![sym("spre"), sym("ptr"), vec![sym("ptr+"), sym("sp"), 16]],
                                                vec![sym("end"), sym("i64"), vec![sym("-"), sym("pre_b"), 16]],
                                                vec![sym("off"), sym("i64"), 0]
                                            ],
                                            vec![
                                                sym("vstore"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                sym("dpre"),
                                                sym("end"),
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("spre"), sym("end")]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("off"), sym("end")],
                                                vec![
                                                    sym("vstore"),
                                                    vec![sym("vec"), sym("i8"), 16],
                                                    sym("dpre"),
                                                    sym("off"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("spre"), sym("off")]
                                                ],
                                                vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 16]]
                                            ]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("dp"), 16, vec![sym("load"), sym("i64"), sym("sp"), 16]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("tail_b"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("new_totb"), 16], sym("pre_b")]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("tail_b"), 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("u>="), sym("tail_b"), 64],
                                        vec![
                                            sym("memcpy"),
                                            vec![sym("ptr+"), sym("dp"), vec![sym("+"), 16, sym("pre_b")]],
                                            vec![sym("ptr+"), sym("sp"), vec![sym("+"), 24, sym("pre_b")]],
                                            sym("tail_b")
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("tail_b"), 16],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("dtail"), sym("ptr"), vec![sym("ptr+"), sym("dp"), vec![sym("+"), 16, sym("pre_b")]]],
                                                    vec![sym("stail"), sym("ptr"), vec![sym("ptr+"), sym("sp"), vec![sym("+"), 24, sym("pre_b")]]],
                                                    vec![sym("end"), sym("i64"), vec![sym("-"), sym("tail_b"), 16]],
                                                    vec![sym("off"), sym("i64"), 0]
                                                ],
                                                vec![
                                                    sym("vstore"),
                                                    vec![sym("vec"), sym("i8"), 16],
                                                    sym("dtail"),
                                                    sym("end"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("stail"), sym("end")]
                                                ],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("<"), sym("off"), sym("end")],
                                                    vec![
                                                        sym("vstore"),
                                                        vec![sym("vec"), sym("i8"), 16],
                                                        sym("dtail"),
                                                        sym("off"),
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("stail"), sym("off")]
                                                    ],
                                                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 16]]
                                                ]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("dp"),
                                                vec![sym("+"), 16, sym("pre_b")],
                                                vec![sym("load"), sym("i64"), sym("sp"), vec![sym("+"), 24, sym("pre_b")]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1d_hnode_remove_slow", sym("hn"), sym("idx"), sym("nbmap")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_merge2",
            vec![
                vec![sym("p0"), sym("val")],
                vec![sym("p1"), sym("val")],
                vec![sym("h0_rem"), sym("i64")],
                vec![sym("h1_rem"), sym("i64")],
                vec![sym("depth"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym(">="), sym("depth"), 65],
                vec![sym("tailcall"), "rt_w1d_hnode_mk2", 4294967296, sym("p0"), sym("p1")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("i0"), sym("i64"), vec![sym("and"), sym("h0_rem"), 31]],
                    vec![sym("i1"), sym("i64"), vec![sym("and"), sym("h1_rem"), 31]],
                    vec![
                        sym("b0"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![
                                sym("loadx"),
                                sym("i32"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]],
                                sym("i0"),
                                4,
                                0
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("i0"), sym("i1")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sub"),
                                sym("val"),
                                vec![
                                    sym("call"),
                                    "rt_w1d_hnode_merge2",
                                    sym("p0"),
                                    sym("p1"),
                                    vec![sym("shr"), sym("h0_rem"), 5],
                                    vec![sym("shr"), sym("h1_rem"), 5],
                                    vec![sym("+"), sym("depth"), 5]
                                ]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_w1d_hnode_mk1", sym("b0"), sym("sub")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("b1"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("loadx"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]],
                                    sym("i1"),
                                    4,
                                    0
                                ]
                            ]
                        ],
                        vec![sym("bm"), sym("i64"), vec![sym("or"), sym("b0"), sym("b1")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("i0"), sym("i1")],
                        vec![sym("tailcall"), "rt_w1d_hnode_mk2", sym("bm"), sym("p0"), sym("p1")],
                        vec![sym("tailcall"), "rt_w1d_hnode_mk2", sym("bm"), sym("p1"), sym("p0")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_id_coll",
            vec![vec![sym("hn"), sym("val")], vec![sym("kw"), sym("i64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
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
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("ns")],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("and"), sym("i"), 63], 63],
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ],
                        vec![sym("call-void"), "rt_w1d_sb_charge", 1]
                    ],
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
                                sym("pp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pr")], 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("pp"), 8]], sym("kw")],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("mode"), 1],
                                vec![sym("ret"), vec![sym("load"), sym("val"), sym("pp"), 16]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("mode"), 2],
                                    vec![sym("ret"), vec![sym("true")]],
                                    vec![sym("ret"), sym("pr")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("i64->val"), 0], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_str_leaf_slow",
            vec![vec![sym("el"), sym("val")], vec![sym("k"), sym("val")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("pkw"),
                        sym("i64"),
                        vec![
                            sym("val->i64"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el")], 1]],
                                8
                            ]
                        ]
                    ],
                    vec![sym("ko"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("k")], 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ko")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("slen")]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("i64->val"), 0], vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("po"), sym("i64"), vec![sym("-"), sym("pkw"), 2]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("call"),
                                    "rt_w1d_eq_bytes",
                                    vec![sym("+"), sym("po"), 16],
                                    vec![sym("+"), sym("ko"), 16],
                                    sym("slen")
                                ],
                                0
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("mode"), 1],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el")], 1]],
                                        16
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("mode"), 2],
                                    vec![sym("ret"), vec![sym("true")]],
                                    vec![sym("ret"), sym("el")]
                                ]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("i64->val"), 0], vec![None]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("call"),
                                "rt_w1d_eq_bytes_raw",
                                vec![sym("+"), sym("po"), 16],
                                sym("slen"),
                                vec![sym("+"), sym("ko"), 16],
                                sym("slen")
                            ],
                            0
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("mode"), 1],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el")], 1]],
                                    16
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("mode"), 2],
                                vec![sym("ret"), vec![sym("true")]],
                                vec![sym("ret"), sym("el")]
                            ]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("i64->val"), 0], vec![None]]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 6 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_map_str_coll` .. `rt_w1d_map_str_leaf_get` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_map_str_coll",
            vec![vec![sym("hn"), sym("val")], vec![sym("k"), sym("val")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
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
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("k")], 2]],
                            8
                        ]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("ns")],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("and"), sym("i"), 63], 63],
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ],
                        vec![sym("call-void"), "rt_w1d_sb_charge", 1]
                    ],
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
                                sym("pkw"),
                                sym("i64"),
                                vec![
                                    sym("val->i64"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pr")], 1]],
                                        8
                                    ]
                                ]
                            ],
                            vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("pkw"), sym("kw")],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("mode"), 1],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pr")], 1]],
                                        16
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("mode"), 2],
                                    vec![sym("ret"), vec![sym("true")]],
                                    vec![sym("ret"), sym("pr")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("and"), sym("pkw"), 7], 2],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("pkw"), 2]], 8],
                                    sym("slen")
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("ko"), sym("i64"), vec![sym("-"), sym("kw"), 2]],
                                    vec![
                                        sym("eq"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                            vec![
                                                sym("call"),
                                                "rt_w1d_eq_bytes",
                                                vec![sym("+"), vec![sym("-"), sym("pkw"), 2], 16],
                                                vec![sym("+"), sym("ko"), 16],
                                                sym("slen")
                                            ],
                                            vec![
                                                sym("call"),
                                                "rt_w1d_eq_bytes_raw",
                                                vec![sym("+"), vec![sym("-"), sym("pkw"), 2], 16],
                                                sym("slen"),
                                                vec![sym("+"), sym("ko"), 16],
                                                sym("slen")
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("eq"), 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("mode"), 1],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("load"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pr")], 1]],
                                                16
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("mode"), 2],
                                            vec![sym("ret"), vec![sym("true")]],
                                            vec![sym("ret"), sym("pr")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("i64->val"), 0], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_find_slow_eq",
            vec![
                vec![sym("root"), sym("val")],
                vec![sym("k"), sym("val")],
                vec![sym("mode"), sym("i64")],
                vec![sym("rem"), sym("i64")],
                vec![sym("slim"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur"), sym("val"), sym("root")],
                    vec![sym("h_full"), sym("i64"), vec![sym("call"), "rt_val_hash", sym("k")]],
                    vec![sym("h"), sym("i64"), sym("h_full")]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cp_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 5]],
                            vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cp_i")]],
                            vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("ns"),
                                        sym("i64"),
                                        vec![
                                            sym("shr"),
                                            vec![sym("-"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("cp"), 0], 8], 16],
                                            3
                                        ]
                                    ],
                                    vec![sym("i"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("ns")],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), vec![sym("and"), sym("i"), 63], 63],
                                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                                        ],
                                        vec![sym("call-void"), "rt_w1d_sb_charge", 1]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("pr"),
                                                sym("val"),
                                                vec![
                                                    sym("loadx"),
                                                    sym("val"),
                                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 5]],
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
                                            ],
                                            vec![
                                                sym("eq"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_w1d_key_eq_rem", sym("pk"), sym("k"), sym("rem"), sym("slim")]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("eq"), 1],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("mode"), 1],
                                                vec![
                                                    sym("ret"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("pr")], 1]],
                                                        16
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("mode"), 2],
                                                    vec![sym("ret"), vec![sym("true")]],
                                                    vec![sym("ret"), sym("pr")]
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("eq"), 2], vec![sym("ret"), vec![sym("i64->val"), 2]]]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("i64->val"), 0], vec![None]]
                                ]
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
                                vec![
                                    sym("ret"),
                                    vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("i64->val"), 0], vec![None]]
                                ]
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
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("pk"),
                                                sym("val"),
                                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew"), 1]], 8]
                                            ],
                                            vec![
                                                sym("eq"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_w1d_key_eq_rem",
                                                    sym("pk"),
                                                    sym("k"),
                                                    vec![sym("or"), sym("rem"), 1],
                                                    sym("slim")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("eq"), 1],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("mode"), 1],
                                                vec![
                                                    sym("ret"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el")], 1]],
                                                        16
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("mode"), 2],
                                                    vec![sym("ret"), vec![sym("true")]],
                                                    vec![sym("ret"), sym("el")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("eq"), 2],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("call"), "rt_val_hash", sym("pk")], sym("h_full")],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("and"), sym("rem"), 1], 0],
                                                    vec![sym("ret"), vec![sym("i64->val"), 2]],
                                                    vec![sym("call-void"), "rt_err_depth"]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("ret"),
                                            vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("i64->val"), 0], vec![None]]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur"), sym("el")],
                                vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("i64->val"), 0], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_find_slow",
            vec![vec![sym("root"), sym("val")], vec![sym("k"), sym("val")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1d_map_find_slow_eq", sym("root"), sym("k"), sym("mode"), 1024, -1]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_str_leaf_get",
            vec![vec![sym("el"), sym("val")], vec![sym("k"), sym("val")], vec![sym("pkw"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]],
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]]
                ],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let"),
                    vec![vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("slen")],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("slen"), 8],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("slen"), 16],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("eq"),
                                        sym("b1"),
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
                                        ]
                                    ],
                                    vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                ],
                                vec![sym("ret"), vec![sym("select"), sym("eq"), sym("v"), vec![None]]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d0"),
                                        sym("i64"),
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
                                        ]
                                    ],
                                    vec![
                                        sym("d1"),
                                        sym("i64"),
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
                                        ]
                                    ],
                                    vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("select"), vec![sym("=="), vec![sym("or"), sym("d0"), sym("d1")], 0], sym("v"), vec![None]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("slen"), 4],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("eq"),
                                    sym("b1"),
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
                                    ]
                                ],
                                vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                            ],
                            vec![sym("ret"), vec![sym("select"), sym("eq"), sym("v"), vec![None]]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("slen"), 0],
                        vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("mid"), sym("i64"), vec![sym("shr"), sym("slen"), 1]],
                            vec![
                                sym("d"),
                                sym("i64"),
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
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 13]
                                            ],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]
                                            ]
                                        ],
                                        vec![
                                            sym("xor"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("mid"), 1, 14]
                                            ],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("mid"), 1, 14]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                        ],
                        vec![sym("ret"), vec![sym("select"), vec![sym("=="), sym("d"), 0], sym("v"), vec![None]]]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 7 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_map_str_leaf_has` .. `rt_w1d_map_str_long` (4 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_07() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_map_str_leaf_has",
            vec![vec![sym("k"), sym("val")], vec![sym("pkw"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]]],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let"),
                    vec![vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("slen")],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("slen"), 8],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("slen"), 16],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("eq"),
                                        sym("b1"),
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
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("select"), sym("eq"), vec![sym("true")], vec![None]]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d0"),
                                        sym("i64"),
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
                                        ]
                                    ],
                                    vec![
                                        sym("d1"),
                                        sym("i64"),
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
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("select"),
                                        vec![sym("=="), vec![sym("or"), sym("d0"), sym("d1")], 0],
                                        vec![sym("true")],
                                        vec![None]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("slen"), 4],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("eq"),
                                    sym("b1"),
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
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("select"), sym("eq"), vec![sym("true")], vec![None]]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("slen"), 0], vec![sym("ret"), vec![sym("true")]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("mid"), sym("i64"), vec![sym("shr"), sym("slen"), 1]],
                            vec![
                                sym("d"),
                                sym("i64"),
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
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 13]
                                            ],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]
                                            ]
                                        ],
                                        vec![
                                            sym("xor"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("mid"), 1, 14]
                                            ],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("mid"), 1, 14]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("select"), vec![sym("=="), sym("d"), 0], vec![sym("true")], vec![None]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_str_leaf_pair",
            vec![vec![sym("el"), sym("val")], vec![sym("k"), sym("val")], vec![sym("pkw"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]],
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2],
                    vec![sym("ret"), vec![sym("i64->val"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("slen")],
                        vec![sym("ret"), vec![sym("i64->val"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("slen"), 8],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("slen"), 16],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("eq"),
                                        sym("b1"),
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
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("select"), sym("eq"), vec![sym("i64->val"), sym("ew")], vec![sym("i64->val"), 0]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d0"),
                                        sym("i64"),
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
                                        ]
                                    ],
                                    vec![
                                        sym("d1"),
                                        sym("i64"),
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
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("select"),
                                        vec![sym("=="), vec![sym("or"), sym("d0"), sym("d1")], 0],
                                        vec![sym("i64->val"), sym("ew")],
                                        vec![sym("i64->val"), 0]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("slen"), 4],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("eq"),
                                    sym("b1"),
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
                                    ]
                                ]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("select"), sym("eq"), vec![sym("i64->val"), sym("ew")], vec![sym("i64->val"), 0]]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("slen"), 0], vec![sym("ret"), vec![sym("i64->val"), sym("ew")]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("mid"), sym("i64"), vec![sym("shr"), sym("slen"), 1]],
                            vec![
                                sym("d"),
                                sym("i64"),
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
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 13]
                                            ],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]
                                            ]
                                        ],
                                        vec![
                                            sym("xor"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("mid"), 1, 14]
                                            ],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("mid"), 1, 14]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("select"),
                                vec![sym("=="), sym("d"), 0],
                                vec![sym("i64->val"), sym("ew")],
                                vec![sym("i64->val"), 0]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_str_probe_h",
            vec![
                vec![sym("root"), sym("val")],
                vec![sym("k"), sym("val")],
                vec![sym("h_in"), sym("i64")],
                vec![sym("mode"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur_w"), sym("i64"), vec![sym("val->i64"), sym("root")]],
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                    vec![sym("h"), sym("i64"), sym("h_in")],
                    vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ew"),
                                sym("i64"),
                                vec![
                                    sym("val->i64"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), sym("cur_w")],
                                        vec![sym("and"), sym("h"), 31],
                                        8,
                                        11
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                    sym("kw")
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("mode"), 1],
                                    vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("mode"), 2],
                                            vec![sym("true")],
                                            vec![sym("i64->val"), sym("ew")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_map_str_leaf_slow",
                                    vec![sym("i64->val"), sym("ew")],
                                    sym("k"),
                                    sym("mode")
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("cur_w"), sym("ew")],
                        vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                        vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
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
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("bit"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_map_str_coll",
                                        vec![sym("i64->val"), sym("cur_w")],
                                        sym("k"),
                                        sym("mode")
                                    ],
                                    vec![
                                        sym("ret"),
                                        vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("i64->val"), 0], vec![None]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("slot_idx"),
                                        sym("i64"),
                                        vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                    ],
                                    vec![
                                        sym("ew"),
                                        sym("i64"),
                                        vec![
                                            sym("val->i64"),
                                            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                            sym("kw")
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("mode"), 1],
                                            vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]],
                                            vec![
                                                sym("ret"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("mode"), 2],
                                                    vec![sym("true")],
                                                    vec![sym("i64->val"), sym("ew")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1d_map_str_leaf_slow",
                                            vec![sym("i64->val"), sym("ew")],
                                            sym("k"),
                                            sym("mode")
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur_w"), sym("ew")],
                                vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym("=="), sym("mode"), 0], vec![sym("i64->val"), 0], vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_str_long",
            vec![vec![sym("root"), sym("val")], vec![sym("k"), sym("val")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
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
                vec![sym("tailcall"), "rt_w1d_map_str_probe_h", sym("root"), sym("k"), sym("h"), sym("mode")]
            ]
        ]
    ]
}

/// Part 8 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_map_get_str`, verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_08() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_map_get_str",
            vec![vec![sym("root"), sym("val")], vec![sym("k"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_w1d_map_find_slow", sym("root"), sym("k"), 1]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("root")]],
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("slen"), 32],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_map_str_long",
                        vec![sym("i64->val"), sym("rw")],
                        vec![sym("i64->val"), sym("kw")],
                        1
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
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
                            sym("if"),
                            vec![sym("<="), sym("slen"), 16],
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
                                sym("let*"),
                                vec![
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
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("h"),
                                    vec![sym("xor"), vec![sym("*"), sym("a1"), sym("b1")], vec![sym("umulh"), sym("a1"), sym("b1")]]
                                ]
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
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cur_w"), sym("i64"), sym("rw")],
                            vec![
                                sym("bt"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                            vec![
                                sym("while"),
                                vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("ew"),
                                            sym("i64"),
                                            vec![
                                                sym("val->i64"),
                                                vec![
                                                    sym("loadx"),
                                                    sym("val"),
                                                    vec![sym("i64->ptr"), sym("cur_w")],
                                                    vec![sym("and"), sym("h"), 31],
                                                    8,
                                                    11
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("pkw"),
                                                    sym("i64"),
                                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("pkw"), sym("kw")],
                                                vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]],
                                                vec![
                                                    sym("tailcall"),
                                                    "rt_w1d_map_str_leaf_get",
                                                    vec![sym("i64->val"), sym("ew")],
                                                    vec![sym("i64->val"), sym("kw")],
                                                    sym("pkw")
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur_w"), sym("ew")],
                                    vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                    vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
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
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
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
                                        vec![
                                            sym("ew"),
                                            sym("i64"),
                                            vec![
                                                sym("val->i64"),
                                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("cur_w"), sym("ew")],
                                            vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                            vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("pkw"),
                                                    sym("i64"),
                                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("pkw"), sym("kw")],
                                                vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                            ],
                                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2], vec![sym("ret"), vec![None]]],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("kl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                                    vec![sym("ret"), vec![None]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("u>"), sym("kl"), 16],
                                                    vec![
                                                        sym("tailcall"),
                                                        "rt_w1d_map_str_leaf_get",
                                                        vec![sym("i64->val"), sym("ew")],
                                                        vec![sym("i64->val"), sym("kw")],
                                                        sym("pkw")
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym(">="), sym("kl"), 8],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("eq"),
                                                                sym("b1"),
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
                                                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                                        ]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("ret"),
                                                            vec![
                                                                sym("select"),
                                                                sym("eq"),
                                                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15],
                                                                vec![None]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym(">="), sym("kl"), 4],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("eq"),
                                                                sym("b1"),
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
                                                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                                            ],
                                                                            vec![
                                                                                sym("zext"),
                                                                                sym("i64"),
                                                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("ret"),
                                                            vec![
                                                                sym("select"),
                                                                sym("eq"),
                                                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15],
                                                                vec![None]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("kl"), 0],
                                                    vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("d"),
                                                            sym("i64"),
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
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                                        ],
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("xor"),
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![
                                                                                sym("loadx"),
                                                                                sym("i8"),
                                                                                vec![sym("i64->ptr"), sym("pkw")],
                                                                                vec![sym("shr"), sym("kl"), 1],
                                                                                1,
                                                                                14
                                                                            ]
                                                                        ],
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![
                                                                                sym("loadx"),
                                                                                sym("i8"),
                                                                                vec![sym("i64->ptr"), sym("kw")],
                                                                                vec![sym("shr"), sym("kl"), 1],
                                                                                1,
                                                                                14
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("ret"),
                                                        vec![
                                                            sym("select"),
                                                            vec![sym("=="), sym("d"), 0],
                                                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15],
                                                            vec![None]
                                                        ]
                                                    ]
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
                                vec![
                                    vec![
                                        sym("bit"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1d_map_str_coll",
                                            vec![sym("i64->val"), sym("cur_w")],
                                            vec![sym("i64->val"), sym("kw")],
                                            1
                                        ],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("slot_idx"),
                                            sym("i64"),
                                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                        ],
                                        vec![
                                            sym("ew"),
                                            sym("i64"),
                                            vec![
                                                sym("val->i64"),
                                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                        vec![sym("progn"), vec![sym("set!"), sym("cur_w"), sym("ew")], vec![sym("break")]]
                                    ],
                                    vec![sym("set!"), sym("cur_w"), sym("ew")],
                                    vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                    vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("pkw"),
                                    sym("i64"),
                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 7]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("pkw"), sym("kw")],
                                vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 15]]
                            ],
                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2], vec![sym("ret"), vec![None]]],
                            vec![
                                sym("let"),
                                vec![vec![sym("kl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                    vec![sym("ret"), vec![None]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("kl"), 16],
                                    vec![
                                        sym("tailcall"),
                                        "rt_w1d_map_str_leaf_get",
                                        vec![sym("i64->val"), sym("cur_w")],
                                        vec![sym("i64->val"), sym("kw")],
                                        sym("pkw")
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("kl"), 8],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("eq"),
                                                sym("b1"),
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
                                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                        ]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("select"),
                                                sym("eq"),
                                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 15],
                                                vec![None]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("kl"), 4],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("eq"),
                                                sym("b1"),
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
                                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                            ],
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                            ]
                                                        ]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("select"),
                                                sym("eq"),
                                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 15],
                                                vec![None]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("kl"), 0],
                                    vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 15]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("d"),
                                            sym("i64"),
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
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                        ],
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("xor"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("loadx"),
                                                                sym("i8"),
                                                                vec![sym("i64->ptr"), sym("pkw")],
                                                                vec![sym("shr"), sym("kl"), 1],
                                                                1,
                                                                14
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("loadx"),
                                                                sym("i8"),
                                                                vec![sym("i64->ptr"), sym("kw")],
                                                                vec![sym("shr"), sym("kl"), 1],
                                                                1,
                                                                14
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("select"),
                                            vec![sym("=="), sym("d"), 0],
                                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 15],
                                            vec![None]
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

/// Part 9 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_map_has_str`, verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_09() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_map_has_str",
            vec![vec![sym("root"), sym("val")], vec![sym("k"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_w1d_map_find_slow", sym("root"), sym("k"), 2]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("root")]],
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("slen"), 32],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_map_str_long",
                        vec![sym("i64->val"), sym("rw")],
                        vec![sym("i64->val"), sym("kw")],
                        2
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rw")], 3]],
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
                            sym("if"),
                            vec![sym("<="), sym("slen"), 16],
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
                                sym("let*"),
                                vec![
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
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("h"),
                                    vec![sym("xor"), vec![sym("*"), sym("a1"), sym("b1")], vec![sym("umulh"), sym("a1"), sym("b1")]]
                                ]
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
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cur_w"), sym("i64"), sym("rw")],
                            vec![
                                sym("bt"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                            vec![
                                sym("while"),
                                vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("ew"),
                                            sym("i64"),
                                            vec![
                                                sym("val->i64"),
                                                vec![
                                                    sym("loadx"),
                                                    sym("val"),
                                                    vec![sym("i64->ptr"), sym("cur_w")],
                                                    vec![sym("and"), sym("h"), 31],
                                                    8,
                                                    11
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("pkw"),
                                                    sym("i64"),
                                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("pkw"), sym("kw")],
                                                vec![sym("ret"), vec![sym("true")]],
                                                vec![sym("tailcall"), "rt_w1d_map_str_leaf_has", vec![sym("i64->val"), sym("kw")], sym("pkw")]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur_w"), sym("ew")],
                                    vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                    vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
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
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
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
                                        vec![
                                            sym("ew"),
                                            sym("i64"),
                                            vec![
                                                sym("val->i64"),
                                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("cur_w"), sym("ew")],
                                            vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                            vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("pkw"),
                                                    sym("i64"),
                                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("=="), sym("pkw"), sym("kw")], vec![sym("ret"), vec![sym("true")]]],
                                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2], vec![sym("ret"), vec![None]]],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("kl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                                    vec![sym("ret"), vec![None]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("u>"), sym("kl"), 16],
                                                    vec![sym("tailcall"), "rt_w1d_map_str_leaf_has", vec![sym("i64->val"), sym("kw")], sym("pkw")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym(">="), sym("kl"), 8],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("eq"),
                                                                sym("b1"),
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
                                                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                                        ]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        vec![sym("ret"), vec![sym("select"), sym("eq"), vec![sym("true")], vec![None]]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym(">="), sym("kl"), 4],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("eq"),
                                                                sym("b1"),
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
                                                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                                            ],
                                                                            vec![
                                                                                sym("zext"),
                                                                                sym("i64"),
                                                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        vec![sym("ret"), vec![sym("select"), sym("eq"), vec![sym("true")], vec![None]]]
                                                    ]
                                                ],
                                                vec![sym("if"), vec![sym("=="), sym("kl"), 0], vec![sym("ret"), vec![sym("true")]]],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("d"),
                                                            sym("i64"),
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
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                                        ],
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("xor"),
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![
                                                                                sym("loadx"),
                                                                                sym("i8"),
                                                                                vec![sym("i64->ptr"), sym("pkw")],
                                                                                vec![sym("shr"), sym("kl"), 1],
                                                                                1,
                                                                                14
                                                                            ]
                                                                        ],
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![
                                                                                sym("loadx"),
                                                                                sym("i8"),
                                                                                vec![sym("i64->ptr"), sym("kw")],
                                                                                vec![sym("shr"), sym("kl"), 1],
                                                                                1,
                                                                                14
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![sym("ret"), vec![sym("select"), vec![sym("=="), sym("d"), 0], vec![sym("true")], vec![None]]]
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
                                vec![
                                    vec![
                                        sym("bit"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1d_map_str_coll",
                                            vec![sym("i64->val"), sym("cur_w")],
                                            vec![sym("i64->val"), sym("kw")],
                                            2
                                        ],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("slot_idx"),
                                            sym("i64"),
                                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                        ],
                                        vec![
                                            sym("ew"),
                                            sym("i64"),
                                            vec![
                                                sym("val->i64"),
                                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                        vec![sym("progn"), vec![sym("set!"), sym("cur_w"), sym("ew")], vec![sym("break")]]
                                    ],
                                    vec![sym("set!"), sym("cur_w"), sym("ew")],
                                    vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                    vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("pkw"),
                                    sym("i64"),
                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 7]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("pkw"), sym("kw")], vec![sym("ret"), vec![sym("true")]]],
                            vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2], vec![sym("ret"), vec![None]]],
                            vec![
                                sym("let"),
                                vec![vec![sym("kl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                    vec![sym("ret"), vec![None]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("kl"), 16],
                                    vec![sym("tailcall"), "rt_w1d_map_str_leaf_has", vec![sym("i64->val"), sym("kw")], sym("pkw")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("kl"), 8],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("eq"),
                                                sym("b1"),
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
                                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                        ]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        vec![sym("ret"), vec![sym("select"), sym("eq"), vec![sym("true")], vec![None]]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("kl"), 4],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("eq"),
                                                sym("b1"),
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
                                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                            ],
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                            ]
                                                        ]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        vec![sym("ret"), vec![sym("select"), sym("eq"), vec![sym("true")], vec![None]]]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("kl"), 0], vec![sym("ret"), vec![sym("true")]]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("d"),
                                            sym("i64"),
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
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                        ],
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("xor"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("loadx"),
                                                                sym("i8"),
                                                                vec![sym("i64->ptr"), sym("pkw")],
                                                                vec![sym("shr"), sym("kl"), 1],
                                                                1,
                                                                14
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("loadx"),
                                                                sym("i8"),
                                                                vec![sym("i64->ptr"), sym("kw")],
                                                                vec![sym("shr"), sym("kl"), 1],
                                                                1,
                                                                14
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("select"), vec![sym("=="), sym("d"), 0], vec![sym("true")], vec![None]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 10 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_map_find_str` .. `rt_w1d_map_find_pair` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_10() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_map_find_str",
            vec![vec![sym("root"), sym("val")], vec![sym("k"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_w1d_map_find_slow", sym("root"), sym("k"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rw"), sym("i64"), vec![sym("val->i64"), sym("root")]],
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("slen"), 32],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_map_str_long",
                        vec![sym("i64->val"), sym("rw")],
                        vec![sym("i64->val"), sym("kw")],
                        0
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
                            sym("if"),
                            vec![sym("<="), sym("slen"), 16],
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
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("kw"), sym("slen")]], 6],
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
                                sym("let*"),
                                vec![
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
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("kw"), sym("slen")]], -2],
                                            sym("h0")
                                        ]
                                    ],
                                    vec![
                                        sym("b1"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("kw"), sym("slen")]], 6],
                                            sym("sn")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("h"),
                                    vec![sym("xor"), vec![sym("*"), sym("a1"), sym("b1")], vec![sym("umulh"), sym("a1"), sym("b1")]]
                                ]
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
                                                vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("kw"), sym("slen")]], 10]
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
                                                                sym("load"),
                                                                sym("i8"),
                                                                vec![sym("i64->ptr"), vec![sym("+"), sym("kw"), vec![sym("shr"), sym("slen"), 1]]],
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
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("kw"), sym("slen")]], 13]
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
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur_w"), sym("i64"), sym("rw")],
                            vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ew"),
                                        sym("i64"),
                                        vec![
                                            sym("val->i64"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), sym("cur_w")],
                                                vec![sym("and"), sym("h"), 31],
                                                8,
                                                11
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("pkw"),
                                                sym("i64"),
                                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("pkw"), sym("kw")],
                                            vec![sym("ret"), vec![sym("i64->val"), sym("ew")]],
                                            vec![
                                                sym("tailcall"),
                                                "rt_w1d_map_str_leaf_pair",
                                                vec![sym("i64->val"), sym("ew")],
                                                vec![sym("i64->val"), sym("kw")],
                                                sym("pkw")
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur_w"), sym("ew")],
                                vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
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
                                sym("while"),
                                vec![sym("=="), 1, 1],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_w")]],
                                        vec![
                                            sym("bit"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                            vec![
                                                sym("tailcall"),
                                                "rt_w1d_map_str_coll",
                                                vec![sym("i64->val"), sym("cur_w")],
                                                vec![sym("i64->val"), sym("kw")],
                                                0
                                            ],
                                            vec![sym("ret"), vec![sym("i64->val"), 0]]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("slot_idx"),
                                                sym("i64"),
                                                vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                            ],
                                            vec![
                                                sym("ew"),
                                                sym("i64"),
                                                vec![sym("val->i64"), vec![sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8, 11]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("pkw"),
                                                        sym("i64"),
                                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("pkw"), sym("kw")],
                                                    vec![sym("ret"), vec![sym("i64->val"), sym("ew")]],
                                                    vec![
                                                        sym("tailcall"),
                                                        "rt_w1d_map_str_leaf_pair",
                                                        vec![sym("i64->val"), sym("ew")],
                                                        vec![sym("i64->val"), sym("kw")],
                                                        sym("pkw")
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("cur_w"), sym("ew")],
                                        vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                        vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_find_pair",
            vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("cur_w"),
                        sym("i64"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("cur_w"), 7], vec![sym("ret"), vec![sym("i64->val"), 0]]],
                vec![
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
                                vec![sym("=="), sym("tg"), 2],
                                vec![sym("tailcall"), "rt_w1d_map_find_str", vec![sym("i64->val"), sym("cur_w")], sym("k")],
                                vec![sym("tailcall"), "rt_w1d_map_find_slow", vec![sym("i64->val"), sym("cur_w")], sym("k"), 0]
                            ]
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
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur_w")]],
                                    vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 3]],
                                    vec![
                                        sym("bit"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                        vec![sym("tailcall"), "rt_w1d_map_id_coll", vec![sym("i64->val"), sym("cur_w")], sym("kw"), 0],
                                        vec![sym("ret"), vec![sym("i64->val"), 0]]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("slot_idx"),
                                            sym("i64"),
                                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                        ],
                                        vec![
                                            sym("ew"),
                                            sym("i64"),
                                            vec![sym("val->i64"), vec![sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8, 11]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("=="),
                                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                sym("kw")
                                            ],
                                            vec![sym("ret"), vec![sym("i64->val"), sym("ew")]],
                                            vec![sym("ret"), vec![sym("i64->val"), 0]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur_w"), sym("ew")],
                                    vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), 0]]
                ]
            ]
        ]
    ]
}

/// Part 11 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hnode_no_nan` .. `rt_b_map_len` (5 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_11() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hnode_no_nan",
            vec![vec![sym("hn"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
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
                                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("pp"), 8]]],
                                    vec![sym("vw"), sym("i64"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("pp"), 16]]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("kw"), 3], 1],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("kw"), 7], 1],
                                        vec![sym("ret"), 2],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("kp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("kw"), 5]]],
                                                vec![sym("ksub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("kp"), 0], 248]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("ksub"), 216],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("kp"), 8]]],
                                                    vec![sym("if"), vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]], vec![sym("ret"), 0]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("=="), sym("ksub"), 56],
                                                        vec![sym("=="), sym("ksub"), 88],
                                                        vec![sym("=="), sym("ksub"), 104],
                                                        vec![sym("=="), sym("ksub"), 120],
                                                        vec![sym("=="), sym("ksub"), 168],
                                                        vec![sym("=="), sym("ksub"), 232]
                                                    ],
                                                    vec![sym("ret"), 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("vw"), 3], 1],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("vw"), 7], 1],
                                        vec![sym("ret"), 2],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("vp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("vw"), 5]]],
                                                vec![sym("vsub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("vp"), 0], 248]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("vsub"), 216],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("vp"), 8]]],
                                                    vec![sym("if"), vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]], vec![sym("ret"), 0]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("=="), sym("vsub"), 56],
                                                        vec![sym("=="), sym("vsub"), 88],
                                                        vec![sym("=="), sym("vsub"), 104],
                                                        vec![sym("=="), sym("vsub"), 120],
                                                        vec![sym("=="), sym("vsub"), 168],
                                                        vec![sym("=="), sym("vsub"), 232]
                                                    ],
                                                    vec![sym("ret"), 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("r"), sym("i64"), vec![sym("call"), "rt_w1d_hnode_no_nan", sym("el")]]],
                                vec![sym("if"), vec![sym("!="), sym("r"), 1], vec![sym("ret"), sym("r")]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_no_nan_sb",
            vec![vec![sym("hn"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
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
                    vec![sym("call-void"), "rt_w1d_sb_charge", 1],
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
                                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("pp"), 8]]],
                                    vec![sym("vw"), sym("i64"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("pp"), 16]]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("kw"), 3], 1],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("kw"), 7], 1],
                                        vec![sym("ret"), 2],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("kp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("kw"), 5]]],
                                                vec![sym("ksub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("kp"), 0], 248]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("ksub"), 216],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("kp"), 8]]],
                                                    vec![sym("if"), vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]], vec![sym("ret"), 0]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("=="), sym("ksub"), 56],
                                                        vec![sym("=="), sym("ksub"), 88],
                                                        vec![sym("=="), sym("ksub"), 104],
                                                        vec![sym("=="), sym("ksub"), 120],
                                                        vec![sym("=="), sym("ksub"), 168],
                                                        vec![sym("=="), sym("ksub"), 232]
                                                    ],
                                                    vec![sym("ret"), 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("vw"), 3], 1],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("vw"), 7], 1],
                                        vec![sym("ret"), 2],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("vp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("vw"), 5]]],
                                                vec![sym("vsub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("vp"), 0], 248]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("vsub"), 216],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("fv"), sym("f64"), vec![sym("load"), sym("f64"), sym("vp"), 8]]],
                                                    vec![sym("if"), vec![sym("not"), vec![sym("f-ord"), sym("fv"), sym("fv")]], vec![sym("ret"), 0]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("=="), sym("vsub"), 56],
                                                        vec![sym("=="), sym("vsub"), 88],
                                                        vec![sym("=="), sym("vsub"), 104],
                                                        vec![sym("=="), sym("vsub"), 120],
                                                        vec![sym("=="), sym("vsub"), 168],
                                                        vec![sym("=="), sym("vsub"), 232]
                                                    ],
                                                    vec![sym("ret"), 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("r"), sym("i64"), vec![sym("call"), "rt_w1d_hnode_no_nan_sb", sym("el")]]],
                                vec![sym("if"), vec![sym("!="), sym("r"), 1], vec![sym("ret"), sym("r")]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_make_map",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("i64->val"),
                    vec![sym("or"), vec![sym("val->i64"), vec![sym("data"), "rt_d_empty_map_raw"]], 5]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_mapp",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("w"), 7], 5], vec![sym("ret"), vec![None]]],
                vec![
                    sym("ret"),
                    vec![
                        sym("select"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 6312],
                        vec![sym("true")],
                        vec![None]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_map_len",
            vec![vec![sym("m"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("m")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 6312],
                    vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("fix-word"),
                        vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 3], 3]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 11b of the Group B HAMT map routine bundle: lockstep leaf and collision-node equality helpers
/// (`rt_w1d_hnode_eq_leaf`, `rt_w1d_hnode_eq_coll`).
// local
fn xa_air_rt_w1d_hamt_part_11b() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hnode_eq_leaf",
            vec![
                vec![sym("el1"), sym("val")],
                vec![sym("el2"), sym("val")],
                vec![sym("rem"), sym("i64")],
                vec![sym("slim"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("k1"),
                        sym("val"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el1")], 1]],
                            8
                        ]
                    ],
                    vec![
                        sym("k2"),
                        sym("val"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el2")], 1]],
                            8
                        ]
                    ],
                    vec![sym("kw1"), sym("i64"), vec![sym("val->i64"), sym("k1")]],
                    vec![sym("kw2"), sym("i64"), vec![sym("val->i64"), sym("k2")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("kw1"), sym("kw2")],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("kw1"), 3], 1],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("call"), "rt_w1d_eq_self_fast", sym("kw1")], 0],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("tk1"), sym("i64"), vec![sym("and"), sym("kw1"), 7]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), sym("tk1"), vec![sym("and"), sym("kw2"), 7]],
                                vec![sym("=="), sym("tk1"), 0],
                                vec![sym("=="), sym("tk1"), 3],
                                vec![sym("=="), sym("tk1"), 4],
                                vec![sym("=="), sym("tk1"), 7]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("eq"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w1d_key_eq_rem", sym("k1"), sym("k2"), 1025, sym("slim")]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("eq"), 0], vec![sym("ret"), 0]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("eq"), 2],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("call"), "rt_val_hash", sym("k1")],
                                        vec![sym("call"), "rt_val_hash", sym("k2")]
                                    ],
                                    vec![sym("ret"), 0],
                                    vec![sym("ret"), 2]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("v1"),
                            sym("val"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el1")], 1]],
                                16
                            ]
                        ],
                        vec![
                            sym("v2"),
                            sym("val"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el2")], 1]],
                                16
                            ]
                        ],
                        vec![sym("vw1"), sym("i64"), vec![sym("val->i64"), sym("v1")]],
                        vec![sym("vw2"), sym("i64"), vec![sym("val->i64"), sym("v2")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("vw1"), sym("vw2")],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("vw1"), 3], 1],
                            vec![sym("ret"), 1],
                            vec![sym("tailcall"), "rt_w1d_eq_self_fast", sym("vw1")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("tv1"), sym("i64"), vec![sym("and"), sym("vw1"), 7]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), sym("tv1"), vec![sym("and"), sym("vw2"), 7]],
                                vec![sym("=="), sym("tv1"), 0],
                                vec![sym("=="), sym("tv1"), 3],
                                vec![sym("=="), sym("tv1"), 4],
                                vec![sym("=="), sym("tv1"), 7]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("tv1"), 2],
                                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("la"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vw1")], 6]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("la"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vw2")], 6]],
                                    vec![sym("ret"), 0]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_eq_bytes_raw",
                                    vec![sym("+"), sym("vw1"), 14],
                                    sym("la"),
                                    vec![sym("+"), sym("vw2"), 14],
                                    sym("la")
                                ]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_eq_rec",
                            sym("v1"),
                            sym("v2"),
                            vec![sym("or"), sym("rem"), 1],
                            sym("slim")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_eq_coll",
            vec![
                vec![sym("hn1"), sym("val")],
                vec![sym("hn2"), sym("val")],
                vec![sym("rem"), sym("i64")],
                vec![sym("slim"), sym("i64")],
                vec![sym("sb"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ns1"),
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
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn1")], 5]],
                                        0
                                    ],
                                    8
                                ],
                                16
                            ],
                            3
                        ]
                    ],
                    vec![
                        sym("ns2"),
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
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn2")], 5]],
                                        0
                                    ],
                                    8
                                ],
                                16
                            ],
                            3
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("ns1"), sym("ns2")], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("und"), sym("i64"), 0], vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("ns1")],
                        vec![sym("if"), vec![sym("!="), sym("sb"), 0], vec![sym("call-void"), "rt_w1d_sb_charge", 1]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("el1"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn1")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ],
                                vec![
                                    sym("k1"),
                                    sym("val"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el1")], 1]],
                                        8
                                    ]
                                ],
                                vec![
                                    sym("v1"),
                                    sym("val"),
                                    vec![
                                        sym("load"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el1")], 1]],
                                        16
                                    ]
                                ],
                                vec![sym("found"), sym("i64"), 0],
                                vec![sym("saw_u"), sym("i64"), 0],
                                vec![sym("j"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("j"), sym("ns2")],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("sb"), 0], vec![sym("=="), vec![sym("and"), sym("j"), 63], 63]],
                                    vec![sym("call-void"), "rt_w1d_sb_charge", 1]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("el2"),
                                            sym("val"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn2")], 5]],
                                                sym("j"),
                                                8,
                                                16
                                            ]
                                        ],
                                        vec![
                                            sym("k2"),
                                            sym("val"),
                                            vec![
                                                sym("load"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el2")], 1]],
                                                8
                                            ]
                                        ],
                                        vec![
                                            sym("eq"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_w1d_key_eq_rem", sym("k1"), sym("k2"), 1025, sym("slim")]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("eq"), 1],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("v2"),
                                                    sym("val"),
                                                    vec![
                                                        sym("load"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("el2")], 1]],
                                                        16
                                                    ]
                                                ],
                                                vec![
                                                    sym("vr"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_w1d_eq_rec",
                                                        sym("v1"),
                                                        sym("v2"),
                                                        vec![sym("or"), sym("rem"), 1],
                                                        sym("slim")
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("=="), sym("vr"), 0], vec![sym("ret"), 0]],
                                            vec![sym("if"), vec![sym("=="), sym("vr"), 2], vec![sym("set!"), sym("und"), 1]],
                                            vec![sym("set!"), sym("found"), 1],
                                            vec![sym("break")]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("eq"), 2], vec![sym("set!"), sym("saw_u"), 1]]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("found"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("saw_u"), 0],
                                    vec![sym("set!"), sym("und"), 1],
                                    vec![sym("ret"), 0]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("und"), 0], vec![sym("ret"), 1]],
                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rem"), 1], 0], vec![sym("ret"), 2]],
                    vec![sym("call-void"), "rt_err_depth"],
                    vec![sym("ret"), 0]
                ]
            ]
        ]
    ]
}

/// Part 11c of the Group B HAMT map routine bundle: single-pass lockstep structural HAMT equality
/// (`rt_w1d_hnode_eq`, `rt_w1d_hnode_eq_sb`).
// local
fn xa_air_rt_w1d_hamt_part_11c() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hnode_eq",
            vec![
                vec![sym("hn1"), sym("val")],
                vec![sym("hn2"), sym("val")],
                vec![sym("rem"), sym("i64")],
                vec![sym("slim"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("hn1")], vec![sym("val->i64"), sym("hn2")]],
                vec![
                    sym("let"),
                    vec![vec![sym("r"), sym("i64"), vec![sym("call"), "rt_w1d_hnode_no_nan", sym("hn1")]]],
                    vec![sym("if"), vec![sym("!="), sym("r"), 2], vec![sym("ret"), sym("r")]],
                    vec![sym("tailcall"), "rt_w1d_has_nan_eq", vec![sym("val->i64"), sym("hn1")]]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("p1"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn1")], 5]]
                    ],
                    vec![
                        sym("p2"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn2")], 5]]
                    ],
                    vec![sym("bm1"), sym("i64"), vec![sym("load"), sym("i64"), sym("p1"), 8]],
                    vec![sym("bm2"), sym("i64"), vec![sym("load"), sym("i64"), sym("p2"), 8]]
                ],
                vec![sym("if"), vec![sym("!="), sym("bm1"), sym("bm2")], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("shr"), sym("bm1"), 32], 0],
                    vec![sym("tailcall"), "rt_w1d_hnode_eq_coll", sym("hn1"), sym("hn2"), sym("rem"), sym("slim"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ns"),
                            sym("i64"),
                            vec![
                                sym("shr"),
                                vec![sym("-"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("p1"), 0], 8], 16],
                                3
                            ]
                        ],
                        vec![sym("has_same"), sym("i64"), 0],
                        vec![sym("und"), sym("i64"), 0],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("ns")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("el1"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn1")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ],
                                vec![
                                    sym("el2"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn2")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ],
                                vec![sym("ew1"), sym("i64"), vec![sym("val->i64"), sym("el1")]],
                                vec![sym("ew2"), sym("i64"), vec![sym("val->i64"), sym("el2")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ew1"), sym("ew2")],
                                vec![sym("set!"), sym("has_same"), 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("t1"), sym("i64"), vec![sym("and"), sym("ew1"), 7]]],
                                    vec![sym("if"), vec![sym("!="), sym("t1"), vec![sym("and"), sym("ew2"), 7]], vec![sym("ret"), 0]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("r"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("t1"), 1],
                                                    vec![sym("call"), "rt_w1d_hnode_eq_leaf", sym("el1"), sym("el2"), sym("rem"), sym("slim")],
                                                    vec![
                                                        sym("call"),
                                                        "rt_w1d_hnode_eq",
                                                        sym("el1"),
                                                        sym("el2"),
                                                        vec![sym("or"), sym("rem"), 1],
                                                        sym("slim")
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("r"), 0], vec![sym("ret"), 0]],
                                        vec![sym("if"), vec![sym("=="), sym("r"), 2], vec![sym("set!"), sym("und"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("has_same"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("j"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("j"), sym("ns")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("el1"),
                                            sym("val"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn1")], 5]],
                                                sym("j"),
                                                8,
                                                16
                                            ]
                                        ],
                                        vec![
                                            sym("el2"),
                                            sym("val"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn2")], 5]],
                                                sym("j"),
                                                8,
                                                16
                                            ]
                                        ],
                                        vec![sym("ew1"), sym("i64"), vec![sym("val->i64"), sym("el1")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("ew1"), vec![sym("val->i64"), sym("el2")]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("ew1"), 7], 1],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew1"), 1]]],
                                                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("pp"), 8]]],
                                                    vec![sym("vw"), sym("i64"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("pp"), 16]]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("and"), sym("kw"), 3], 1],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("call"), "rt_w1d_eq_self_fast", sym("kw")], 0],
                                                        vec![sym("ret"), 0]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("and"), sym("vw"), 3], 1],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("call"), "rt_w1d_eq_self_fast", sym("vw")], 0],
                                                        vec![sym("ret"), 0]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("r"), sym("i64"), vec![sym("call"), "rt_w1d_hnode_no_nan", sym("el1")]]],
                                                vec![sym("if"), vec![sym("=="), sym("r"), 0], vec![sym("ret"), 0]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("r"), 2],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("call"), "rt_w1d_has_nan_eq", sym("ew1")], 0],
                                                        vec![sym("ret"), 0]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("und"), 0], vec![sym("ret"), 1]],
                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rem"), 1], 0], vec![sym("ret"), 2]],
                    vec![sym("call-void"), "rt_err_depth"],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hnode_eq_sb",
            vec![
                vec![sym("hn1"), sym("val")],
                vec![sym("hn2"), sym("val")],
                vec![sym("rem"), sym("i64")],
                vec![sym("slim"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("hn1")], vec![sym("val->i64"), sym("hn2")]],
                vec![
                    sym("let"),
                    vec![vec![sym("r"), sym("i64"), vec![sym("call"), "rt_w1d_hnode_no_nan_sb", sym("hn1")]]],
                    vec![sym("if"), vec![sym("!="), sym("r"), 2], vec![sym("ret"), sym("r")]],
                    vec![sym("tailcall"), "rt_w1d_has_nan_eq", vec![sym("val->i64"), sym("hn1")]]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("p1"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn1")], 5]]
                    ],
                    vec![
                        sym("p2"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn2")], 5]]
                    ],
                    vec![sym("bm1"), sym("i64"), vec![sym("load"), sym("i64"), sym("p1"), 8]],
                    vec![sym("bm2"), sym("i64"), vec![sym("load"), sym("i64"), sym("p2"), 8]]
                ],
                vec![sym("if"), vec![sym("!="), sym("bm1"), sym("bm2")], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("shr"), sym("bm1"), 32], 0],
                    vec![sym("tailcall"), "rt_w1d_hnode_eq_coll", sym("hn1"), sym("hn2"), sym("rem"), sym("slim"), 1]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("ns"),
                            sym("i64"),
                            vec![
                                sym("shr"),
                                vec![sym("-"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("p1"), 0], 8], 16],
                                3
                            ]
                        ],
                        vec![sym("has_same"), sym("i64"), 0],
                        vec![sym("und"), sym("i64"), 0],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("ns")],
                        vec![sym("call-void"), "rt_w1d_sb_charge", 1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("el1"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn1")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ],
                                vec![
                                    sym("el2"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn2")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ],
                                vec![sym("ew1"), sym("i64"), vec![sym("val->i64"), sym("el1")]],
                                vec![sym("ew2"), sym("i64"), vec![sym("val->i64"), sym("el2")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ew1"), sym("ew2")],
                                vec![sym("set!"), sym("has_same"), 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("t1"), sym("i64"), vec![sym("and"), sym("ew1"), 7]]],
                                    vec![sym("if"), vec![sym("!="), sym("t1"), vec![sym("and"), sym("ew2"), 7]], vec![sym("ret"), 0]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("r"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("t1"), 1],
                                                    vec![sym("call"), "rt_w1d_hnode_eq_leaf", sym("el1"), sym("el2"), sym("rem"), sym("slim")],
                                                    vec![
                                                        sym("call"),
                                                        "rt_w1d_hnode_eq_sb",
                                                        sym("el1"),
                                                        sym("el2"),
                                                        vec![sym("or"), sym("rem"), 1],
                                                        sym("slim")
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("r"), 0], vec![sym("ret"), 0]],
                                        vec![sym("if"), vec![sym("=="), sym("r"), 2], vec![sym("set!"), sym("und"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("has_same"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("j"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("j"), sym("ns")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("el1"),
                                            sym("val"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn1")], 5]],
                                                sym("j"),
                                                8,
                                                16
                                            ]
                                        ],
                                        vec![
                                            sym("el2"),
                                            sym("val"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn2")], 5]],
                                                sym("j"),
                                                8,
                                                16
                                            ]
                                        ],
                                        vec![sym("ew1"), sym("i64"), vec![sym("val->i64"), sym("el1")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("ew1"), vec![sym("val->i64"), sym("el2")]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("ew1"), 7], 1],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew1"), 1]]],
                                                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("pp"), 8]]],
                                                    vec![sym("vw"), sym("i64"), vec![sym("val->i64"), vec![sym("load"), sym("val"), sym("pp"), 16]]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("and"), sym("kw"), 3], 1],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("call"), "rt_w1d_eq_self_fast", sym("kw")], 0],
                                                        vec![sym("ret"), 0]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("and"), sym("vw"), 3], 1],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("call"), "rt_w1d_eq_self_fast", sym("vw")], 0],
                                                        vec![sym("ret"), 0]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("r"), sym("i64"), vec![sym("call"), "rt_w1d_hnode_no_nan_sb", sym("el1")]]],
                                                vec![sym("if"), vec![sym("=="), sym("r"), 0], vec![sym("ret"), 0]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("r"), 2],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("call"), "rt_w1d_has_nan_eq", sym("ew1")], 0],
                                                        vec![sym("ret"), 0]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("und"), 0], vec![sym("ret"), 1]],
                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rem"), 1], 0], vec![sym("ret"), 2]],
                    vec![sym("call-void"), "rt_err_depth"],
                    vec![sym("ret"), 0]
                ]
            ]
        ]
    ]
}

/// Part 12 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_get_raw` .. `rt_b_map_has_raw` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_12() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_map_get_raw",
            vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("cur_w"),
                        sym("i64"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("cur_w"), 7], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                        vec![sym("tg"), sym("i64"), vec![sym("and"), sym("kw"), 7]],
                        vec![sym("h"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tg"), 2],
                        vec![sym("tailcall"), "rt_w1d_map_get_str", vec![sym("i64->val"), sym("cur_w")], sym("k")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]],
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
                                vec![sym("tailcall"), "rt_w1d_map_find_slow", vec![sym("i64->val"), sym("cur_w")], sym("k"), 1]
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
                                vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                                vec![
                                    sym("while"),
                                    vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("ew"),
                                                sym("i64"),
                                                vec![
                                                    sym("val->i64"),
                                                    vec![
                                                        sym("loadx"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), sym("cur_w")],
                                                        vec![sym("and"), sym("h"), 31],
                                                        8,
                                                        11
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("hit"),
                                                        sym("b1"),
                                                        vec![
                                                            sym("=="),
                                                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                            sym("kw")
                                                        ]
                                                    ],
                                                    vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                                ],
                                                vec![sym("ret"), vec![sym("select"), sym("hit"), sym("v"), vec![None]]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("cur_w"), sym("ew")],
                                        vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                        vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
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
                                                vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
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
                                            vec![
                                                sym("ew"),
                                                sym("i64"),
                                                vec![
                                                    sym("val->i64"),
                                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("cur_w"), sym("ew")],
                                                vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                                vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("hit"),
                                                        sym("b1"),
                                                        vec![
                                                            sym("=="),
                                                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                            sym("kw")
                                                        ]
                                                    ],
                                                    vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                                ],
                                                vec![sym("ret"), vec![sym("select"), sym("hit"), sym("v"), vec![None]]]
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
                                    vec![
                                        vec![
                                            sym("bit"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                            vec![sym("tailcall"), "rt_w1d_map_id_coll", vec![sym("i64->val"), sym("cur_w")], sym("kw"), 1],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("slot_idx"),
                                                sym("i64"),
                                                vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                            ],
                                            vec![
                                                sym("ew"),
                                                sym("i64"),
                                                vec![
                                                    sym("val->i64"),
                                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("hit"),
                                                        sym("b1"),
                                                        vec![
                                                            sym("=="),
                                                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                            sym("kw")
                                                        ]
                                                    ],
                                                    vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                                ],
                                                vec![sym("ret"), vec![sym("select"), sym("hit"), sym("v"), vec![None]]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("cur_w"), sym("ew")],
                                        vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                        vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_map_has_raw",
            vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("cur_w"),
                        sym("i64"),
                        vec![
                            sym("val->i64"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("cur_w"), 7], vec![sym("ret"), vec![None]]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                        vec![sym("tg"), sym("i64"), vec![sym("and"), sym("kw"), 7]],
                        vec![sym("h"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tg"), 2],
                        vec![sym("tailcall"), "rt_w1d_map_has_str", vec![sym("i64->val"), sym("cur_w")], sym("k")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]],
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
                                vec![sym("tailcall"), "rt_w1d_map_find_slow", vec![sym("i64->val"), sym("cur_w")], sym("k"), 2]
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
                                vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                                vec![
                                    sym("while"),
                                    vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("ew"),
                                                sym("i64"),
                                                vec![
                                                    sym("val->i64"),
                                                    vec![
                                                        sym("loadx"),
                                                        sym("val"),
                                                        vec![sym("i64->ptr"), sym("cur_w")],
                                                        vec![sym("and"), sym("h"), 31],
                                                        8,
                                                        11
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                            vec![
                                                sym("ret"),
                                                vec![
                                                    sym("select"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                        sym("kw")
                                                    ],
                                                    vec![sym("true")],
                                                    vec![None]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("cur_w"), sym("ew")],
                                        vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                        vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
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
                                                vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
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
                                            vec![
                                                sym("ew"),
                                                sym("i64"),
                                                vec![
                                                    sym("val->i64"),
                                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("cur_w"), sym("ew")],
                                                vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                                vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                            ],
                                            vec![
                                                sym("ret"),
                                                vec![
                                                    sym("select"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                        sym("kw")
                                                    ],
                                                    vec![sym("true")],
                                                    vec![None]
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
                                    vec![
                                        vec![
                                            sym("bit"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                            vec![sym("tailcall"), "rt_w1d_map_id_coll", vec![sym("i64->val"), sym("cur_w")], sym("kw"), 2],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("slot_idx"),
                                                sym("i64"),
                                                vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                            ],
                                            vec![
                                                sym("ew"),
                                                sym("i64"),
                                                vec![
                                                    sym("val->i64"),
                                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                            vec![
                                                sym("ret"),
                                                vec![
                                                    sym("select"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                        sym("kw")
                                                    ],
                                                    vec![sym("true")],
                                                    vec![None]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("cur_w"), sym("ew")],
                                        vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                        vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 13 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_get`, verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_13() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_map_get",
            vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("m")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 6312],
                    vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
                ],
                vec![sym("tailcall"), "rt_b_map_get_raw", sym("m"), sym("k")]
            ]
        ]
    ]
}

/// Part 14 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_has` .. `rt_w1d_map_sym_find` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_14() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_map_has",
            vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("m")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], -5], 6312],
                    vec![sym("tailcall"), "rt_w1d_err_not_map_val"]
                ],
                vec![sym("tailcall"), "rt_b_map_has_raw", sym("m"), sym("k")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_sym_find",
            vec![vec![sym("m"), sym("val")], vec![sym("symk"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("symk")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("kw"), 7], 3],
                    vec![sym("tailcall"), "rt_w1d_map_find_pair", sym("m"), vec![sym("i64->val"), sym("kw")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cur_w"),
                            sym("i64"),
                            vec![
                                sym("val->i64"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("cur_w"), 7], vec![sym("ret"), vec![sym("i64->val"), 0]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 13]],
                            vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ew"),
                                        sym("i64"),
                                        vec![
                                            sym("val->i64"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), sym("cur_w")],
                                                vec![sym("and"), sym("h"), 31],
                                                8,
                                                11
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                            sym("kw")
                                        ],
                                        vec![sym("ret"), vec![sym("i64->val"), sym("ew")]],
                                        vec![sym("ret"), vec![sym("i64->val"), 0]]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur_w"), sym("ew")],
                                vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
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
                                sym("while"),
                                vec![sym("=="), 1, 1],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("bit"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                            vec![sym("tailcall"), "rt_w1d_map_id_coll", vec![sym("i64->val"), sym("cur_w")], sym("kw"), 0],
                                            vec![sym("ret"), vec![sym("i64->val"), 0]]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("slot_idx"),
                                                sym("i64"),
                                                vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                            ],
                                            vec![
                                                sym("ew"),
                                                sym("i64"),
                                                vec![
                                                    sym("val->i64"),
                                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("=="),
                                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                    sym("kw")
                                                ],
                                                vec![sym("ret"), vec![sym("i64->val"), sym("ew")]],
                                                vec![sym("ret"), vec![sym("i64->val"), 0]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("cur_w"), sym("ew")],
                                        vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                        vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), 0]]
                ]
            ]
        ]
    ]
}

/// Part 15 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_get_sym_raw` .. `rt_b_map_has_sym_raw` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_15() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_map_get_sym_raw",
            vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("kw"), 7], 3],
                    vec![sym("tailcall"), "rt_b_map_get_raw", sym("m"), vec![sym("i64->val"), sym("kw")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cur_w"),
                            sym("i64"),
                            vec![
                                sym("val->i64"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("cur_w"), 7], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 13]],
                            vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]],
                            vec![
                                sym("bt"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("bit"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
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
                                        vec![
                                            sym("ew"),
                                            sym("i64"),
                                            vec![
                                                sym("val->i64"),
                                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("cur_w"), sym("ew")],
                                            vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                            vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("hit"),
                                                    sym("b1"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                        sym("kw")
                                                    ]
                                                ],
                                                vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                            ],
                                            vec![sym("ret"), vec![sym("select"), sym("hit"), sym("v"), vec![None]]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ew"),
                                        sym("i64"),
                                        vec![
                                            sym("val->i64"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), sym("cur_w")],
                                                vec![sym("and"), sym("h"), 31],
                                                8,
                                                11
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("hit"),
                                                sym("b1"),
                                                vec![
                                                    sym("=="),
                                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                    sym("kw")
                                                ]
                                            ],
                                            vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                        ],
                                        vec![sym("ret"), vec![sym("select"), sym("hit"), sym("v"), vec![None]]]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur_w"), sym("ew")],
                                vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("bit"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                        vec![sym("tailcall"), "rt_w1d_map_id_coll", vec![sym("i64->val"), sym("cur_w")], sym("kw"), 1],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("slot_idx"),
                                            sym("i64"),
                                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                        ],
                                        vec![
                                            sym("ew"),
                                            sym("i64"),
                                            vec![
                                                sym("val->i64"),
                                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("hit"),
                                                    sym("b1"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                        sym("kw")
                                                    ]
                                                ],
                                                vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                            ],
                                            vec![sym("ret"), vec![sym("select"), sym("hit"), sym("v"), vec![None]]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur_w"), sym("ew")],
                                    vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                    vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_map_has_sym_raw",
            vec![vec![sym("m"), sym("val")], vec![sym("k"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("kw"), 7], 3],
                    vec![sym("tailcall"), "rt_b_map_has_raw", sym("m"), vec![sym("i64->val"), sym("kw")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cur_w"),
                            sym("i64"),
                            vec![
                                sym("val->i64"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("m")]], 11]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("cur_w"), 7], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 13]],
                            vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]],
                            vec![
                                sym("bt"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("bit"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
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
                                        vec![
                                            sym("ew"),
                                            sym("i64"),
                                            vec![
                                                sym("val->i64"),
                                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("cur_w"), sym("ew")],
                                            vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                            vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                        ],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("select"),
                                                vec![
                                                    sym("=="),
                                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                    sym("kw")
                                                ],
                                                vec![sym("true")],
                                                vec![None]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ew"),
                                        sym("i64"),
                                        vec![
                                            sym("val->i64"),
                                            vec![
                                                sym("loadx"),
                                                sym("val"),
                                                vec![sym("i64->ptr"), sym("cur_w")],
                                                vec![sym("and"), sym("h"), 31],
                                                8,
                                                11
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("select"),
                                            vec![
                                                sym("=="),
                                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                sym("kw")
                                            ],
                                            vec![sym("true")],
                                            vec![None]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur_w"), sym("ew")],
                                vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("bit"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                        vec![sym("tailcall"), "rt_w1d_map_id_coll", vec![sym("i64->val"), sym("cur_w")], sym("kw"), 2],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("slot_idx"),
                                            sym("i64"),
                                            vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                        ],
                                        vec![
                                            sym("ew"),
                                            sym("i64"),
                                            vec![
                                                sym("val->i64"),
                                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                        vec![
                                            sym("ret"),
                                            vec![
                                                sym("select"),
                                                vec![
                                                    sym("=="),
                                                    vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                    sym("kw")
                                                ],
                                                vec![sym("true")],
                                                vec![None]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur_w"), sym("ew")],
                                    vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                    vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 15b of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_get_id_sub` (1 non-cold sub-node continuation for inline identity-key root probes).
// local
fn xa_air_rt_w1d_hamt_part_15b() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_map_get_id_sub",
            vec![vec![sym("node"), sym("val")], vec![sym("k"), sym("val")], vec![sym("h0"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur_w"), sym("i64"), vec![sym("val->i64"), sym("node")]],
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                    vec![sym("h"), sym("i64"), vec![sym("shr"), sym("h0"), 5]],
                    vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]],
                    vec![
                        sym("bt"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("bit"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                vec![sym("tailcall"), "rt_w1d_map_id_coll", vec![sym("i64->val"), sym("cur_w")], sym("kw"), 1],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("slot_idx"),
                                    sym("i64"),
                                    vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                ],
                                vec![
                                    sym("ew"),
                                    sym("i64"),
                                    vec![
                                        sym("val->i64"),
                                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("cur_w"), sym("ew")],
                                    vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                    vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("hit"),
                                            sym("b1"),
                                            vec![
                                                sym("=="),
                                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                sym("kw")
                                            ]
                                        ],
                                        vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                    ],
                                    vec![sym("ret"), vec![sym("select"), sym("hit"), sym("v"), vec![None]]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ew"),
                                sym("i64"),
                                vec![
                                    sym("val->i64"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), sym("cur_w")],
                                        vec![sym("and"), sym("h"), 31],
                                        8,
                                        11
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("hit"),
                                        sym("b1"),
                                        vec![
                                            sym("=="),
                                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                            sym("kw")
                                        ]
                                    ],
                                    vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                ],
                                vec![sym("ret"), vec![sym("select"), sym("hit"), sym("v"), vec![None]]]
                            ]
                        ],
                        vec![sym("set!"), sym("cur_w"), sym("ew")],
                        vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                        vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("bit"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                vec![sym("tailcall"), "rt_w1d_map_id_coll", vec![sym("i64->val"), sym("cur_w")], sym("kw"), 1],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("slot_idx"),
                                    sym("i64"),
                                    vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                ],
                                vec![
                                    sym("ew"),
                                    sym("i64"),
                                    vec![
                                        sym("val->i64"),
                                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("hit"),
                                            sym("b1"),
                                            vec![
                                                sym("=="),
                                                vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]],
                                                sym("kw")
                                            ]
                                        ],
                                        vec![sym("v"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                    ],
                                    vec![sym("ret"), vec![sym("select"), sym("hit"), sym("v"), vec![None]]]
                                ]
                            ],
                            vec![sym("set!"), sym("cur_w"), sym("ew")],
                            vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                            vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ]
    ]
}

/// Part 15c of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_b_map_get_str_sub` (1 non-cold sub-node continuation for inline short-string root probes).
// local
fn xa_air_rt_w1d_hamt_part_15c() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_map_get_str_sub",
            vec![vec![sym("node"), sym("val")], vec![sym("k"), sym("val")], vec![sym("h0"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cur_w"), sym("i64"), vec![sym("val->i64"), sym("node")]],
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("k")]],
                    vec![sym("h"), sym("i64"), vec![sym("shr"), sym("h0"), 5]],
                    vec![sym("bm"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]],
                    vec![
                        sym("bt"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_bit32"]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                    vec![
                        sym("while"),
                        vec![sym("=="), vec![sym("trunc"), sym("i32"), sym("bm")], -1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ew"),
                                    sym("i64"),
                                    vec![
                                        sym("val->i64"),
                                        vec![
                                            sym("loadx"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), sym("cur_w")],
                                            vec![sym("and"), sym("h"), 31],
                                            8,
                                            11
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("pkw"),
                                            sym("i64"),
                                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("pkw"), sym("kw")],
                                        vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]],
                                        vec![
                                            sym("tailcall"),
                                            "rt_w1d_map_str_leaf_get",
                                            vec![sym("i64->val"), sym("ew")],
                                            vec![sym("i64->val"), sym("kw")],
                                            sym("pkw")
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("cur_w"), sym("ew")],
                            vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                            vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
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
                                    vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_map_str_coll",
                                    vec![sym("i64->val"), sym("cur_w")],
                                    vec![sym("i64->val"), sym("kw")],
                                    1
                                ],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("slot_idx"),
                                    sym("i64"),
                                    vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                ],
                                vec![
                                    sym("ew"),
                                    sym("i64"),
                                    vec![
                                        sym("val->i64"),
                                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("cur_w"), sym("ew")],
                                    vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                                    vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("pkw"),
                                            sym("i64"),
                                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 7]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("pkw"), sym("kw")],
                                        vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                    ],
                                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2], vec![sym("ret"), vec![None]]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("kl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                            vec![sym("ret"), vec![None]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("u>"), sym("kl"), 16],
                                            vec![
                                                sym("tailcall"),
                                                "rt_w1d_map_str_leaf_get",
                                                vec![sym("i64->val"), sym("ew")],
                                                vec![sym("i64->val"), sym("kw")],
                                                sym("pkw")
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("kl"), 8],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("eq"),
                                                        sym("b1"),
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
                                                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                                ]
                                                            ],
                                                            0
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("ret"),
                                                    vec![
                                                        sym("select"),
                                                        sym("eq"),
                                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15],
                                                        vec![None]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("kl"), 4],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("eq"),
                                                        sym("b1"),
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
                                                                        vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                                    ],
                                                                    vec![
                                                                        sym("zext"),
                                                                        sym("i64"),
                                                                        vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                                    ]
                                                                ]
                                                            ],
                                                            0
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("ret"),
                                                    vec![
                                                        sym("select"),
                                                        sym("eq"),
                                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15],
                                                        vec![None]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("kl"), 0],
                                            vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("d"),
                                                    sym("i64"),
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
                                                                vec![
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                                ],
                                                                vec![
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("xor"),
                                                                vec![
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    vec![
                                                                        sym("loadx"),
                                                                        sym("i8"),
                                                                        vec![sym("i64->ptr"), sym("pkw")],
                                                                        vec![sym("shr"), sym("kl"), 1],
                                                                        1,
                                                                        14
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    vec![
                                                                        sym("loadx"),
                                                                        sym("i8"),
                                                                        vec![sym("i64->ptr"), sym("kw")],
                                                                        vec![sym("shr"), sym("kl"), 1],
                                                                        1,
                                                                        14
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("ret"),
                                                vec![
                                                    sym("select"),
                                                    vec![sym("=="), sym("d"), 0],
                                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("ew")], 15],
                                                    vec![None]
                                                ]
                                            ]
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
                        vec![
                            vec![
                                sym("bit"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), sym("bt"), vec![sym("and"), sym("h"), 31], 4, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("bm"), sym("bit")], 0],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("shr"), sym("bm"), 32], 0],
                                vec![
                                    sym("tailcall"),
                                    "rt_w1d_map_str_coll",
                                    vec![sym("i64->val"), sym("cur_w")],
                                    vec![sym("i64->val"), sym("kw")],
                                    1
                                ],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("slot_idx"),
                                    sym("i64"),
                                    vec![sym("popcnt"), vec![sym("and"), sym("bm"), vec![sym("-"), sym("bit"), 1]]]
                                ],
                                vec![
                                    sym("ew"),
                                    sym("i64"),
                                    vec![
                                        sym("val->i64"),
                                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("ew"), 4], 0],
                                vec![sym("progn"), vec![sym("set!"), sym("cur_w"), sym("ew")], vec![sym("break")]]
                            ],
                            vec![sym("set!"), sym("cur_w"), sym("ew")],
                            vec![sym("set!"), sym("h"), vec![sym("shr"), sym("h"), 5]],
                            vec![sym("set!"), sym("bm"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur_w")], 3]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("pkw"),
                            sym("i64"),
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 7]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("pkw"), sym("kw")],
                        vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 15]]
                    ],
                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("pkw"), 7], 2], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let"),
                        vec![vec![sym("kl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], 6]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("kl"), 16],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_map_str_leaf_get",
                                vec![sym("i64->val"), sym("cur_w")],
                                vec![sym("i64->val"), sym("kw")],
                                sym("pkw")
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("kl"), 8],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("eq"),
                                        sym("b1"),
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
                                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                ]
                                            ],
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("select"),
                                        sym("eq"),
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 15],
                                        vec![None]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("kl"), 4],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("eq"),
                                        sym("b1"),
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
                                                        vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                    ],
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                    ]
                                                ]
                                            ],
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("select"),
                                        sym("eq"),
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 15],
                                        vec![None]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("kl"), 0],
                            vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 15]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("d"),
                                    sym("i64"),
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
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                ],
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("loadx"), sym("i8"), vec![sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]
                                                ]
                                            ],
                                            vec![
                                                sym("xor"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("loadx"),
                                                        sym("i8"),
                                                        vec![sym("i64->ptr"), sym("pkw")],
                                                        vec![sym("shr"), sym("kl"), 1],
                                                        1,
                                                        14
                                                    ]
                                                ],
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("loadx"),
                                                        sym("i8"),
                                                        vec![sym("i64->ptr"), sym("kw")],
                                                        vec![sym("shr"), sym("kl"), 1],
                                                        1,
                                                        14
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("select"),
                                    vec![sym("=="), sym("d"), 0],
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur_w")], 15],
                                    vec![None]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 16 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
/// `rt_w1d_hnode_put` .. `rt_w1d_map_put_root_split_do` (2 routines), verbatim in template order.
// local
fn xa_air_rt_w1d_hamt_part_16() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hnode_put",
            vec![
                vec![sym("hn"), sym("val")],
                vec![sym("h_rem"), sym("i64")],
                vec![sym("depth"), sym("i64")],
                vec![sym("k"), sym("val")],
                vec![sym("v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val"), sym("i64")],
            vec![
                sym("let"),
                vec![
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
                ],
                vec![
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
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("nhn"),
                                                    sym("val"),
                                                    vec![sym("call"), "rt_w1d_hnode_replace_kv", sym("hn"), sym("i"), sym("k"), sym("v")]
                                                ]
                                            ],
                                            vec![sym("ret"), sym("nhn"), 0]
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
                ],
                vec![
                    sym("let*"),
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
                    ],
                    vec![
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
                            vec![sym("!="), vec![sym("and"), sym("ew"), 4], 0],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("nc"), sym("val")], vec![sym("added"), sym("i64")]],
                                vec![
                                    sym("call"),
                                    "rt_w1d_hnode_put",
                                    sym("el"),
                                    vec![sym("shr"), sym("h_rem"), 5],
                                    vec![sym("+"), sym("depth"), 5],
                                    sym("k"),
                                    sym("v")
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("val->i64"), sym("nc")], vec![sym("val->i64"), sym("el")]],
                                    vec![sym("ret"), sym("hn"), 0]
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
                        ],
                        vec![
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
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("pv"),
                                            sym("val"),
                                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("el")]], 15]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("val->i64"), sym("pv")], vec![sym("val->i64"), sym("v")]],
                                        vec![sym("ret"), sym("hn"), 0]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("nhn"),
                                                sym("val"),
                                                vec![sym("call"), "rt_w1d_hnode_replace_kv", sym("hn"), sym("slot_idx"), sym("k"), sym("v")]
                                            ]
                                        ],
                                        vec![sym("ret"), sym("nhn"), 0]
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
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), sym("pk2t"), 2],
                                                    vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2]
                                                ],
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
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_map_put_root_split_do",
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
                        vec![sym("+"), vec![sym("hp-get")], vec![sym("+"), sym("totb"), 80]],
                        vec![sym("hl-get")]
                    ],
                    vec![sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
                    ],
                    vec![sym("hp-set"), vec![sym("+"), sym("cur"), vec![sym("+"), sym("totb"), 80]]],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                    vec![sym("store"), sym("val"), sym("pp"), 8, sym("k")],
                    vec![sym("store"), sym("val"), sym("pp"), 16, sym("v")],
                    vec![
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
                                sym("old_el"),
                                sym("val"),
                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("r_src")], sym("slot_idx"), 8, 16]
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
                                vec![sym("store"), sym("val"), sym("pp"), 40, sym("old_el")],
                                vec![sym("store"), sym("val"), sym("pp"), 48, sym("new_pr")]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("val"), sym("pp"), 40, sym("new_pr")],
                                vec![sym("store"), sym("val"), sym("pp"), 48, sym("old_el")]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("rt_p"), sym("i64"), vec![sym("+"), sym("cur"), 56]],
                                vec![sym("mp_new"), sym("i64"), vec![sym("+"), sym("rt_p"), sym("totb")]],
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
                                    vec![sym("cd"), sym("ptr"), vec![sym("i64->ptr"), sym("rt_p")]],
                                    vec![sym("cs"), sym("ptr"), vec![sym("i64->ptr"), sym("r_src")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("totb"), 32],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("end32"), sym("i64"), vec![sym("-"), sym("mp_new"), 32]]],
                                        vec![
                                            sym("vstore"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("i64->ptr"), sym("end32")],
                                            0,
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("totb"), 32]]
                                        ],
                                        vec![
                                            sym("vstore"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("i64->ptr"), sym("end32")],
                                            16,
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("totb"), 16]]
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
                                            vec![sym("-"), sym("totb"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("cs"), vec![sym("-"), sym("totb"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("storex"),
                                sym("val"),
                                vec![sym("i64->ptr"), sym("rt_p")],
                                sym("slot_idx"),
                                8,
                                16,
                                vec![sym("i64->val"), vec![sym("+"), sym("cur"), 29]]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("+"), sym("mp_new"), 5]]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Returns the first half of the Group B persistent HAMT map routine bundle, in template order;
/// xa-air-rt-w1d-map-routines (xa_air_rt_w1_data_hamt_b.aln) appends the second half.
pub fn xa_air_rt_w1d_hamt_a_routines() -> Val {
    xa_air_rt_w1d_concat(
        vec![
            xa_air_rt_w1d_hamt_part_01(),
            vec![xa_air_rt_w1d_hash_d_form()],
            xa_air_rt_w1d_hamt_part_02(),
            xa_air_rt_w1d_hamt_part_03(),
            xa_air_rt_w1d_hamt_part_04(),
            xa_air_rt_w1d_hamt_part_05(),
            xa_air_rt_w1d_hamt_part_06(),
            xa_air_rt_w1d_hamt_part_07(),
            xa_air_rt_w1d_hamt_part_08(),
            xa_air_rt_w1d_hamt_part_09(),
            xa_air_rt_w1d_hamt_part_10(),
            xa_air_rt_w1d_hamt_part_11(),
            xa_air_rt_w1d_hamt_part_11b(),
            xa_air_rt_w1d_hamt_part_11c(),
            xa_air_rt_w1d_hamt_part_12(),
            xa_air_rt_w1d_hamt_part_13(),
            xa_air_rt_w1d_hamt_part_14(),
            xa_air_rt_w1d_hamt_part_15(),
            xa_air_rt_w1d_hamt_part_15b(),
            xa_air_rt_w1d_hamt_part_15c(),
            xa_air_rt_w1d_hamt_part_16()
        ]
    )
}

/// Pure 4-arg `(ext-bytes-f32-beam-search q eb meta s)` copying & FBIP in-place builtin entrypoints.
pub fn xa_air_rt_w1d_ext_bytes_f32_beam_api() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_eb_beam_chk",
            vec![
                vec![sym("q"), sym("val")],
                vec![sym("eb"), sym("val")],
                vec![sym("meta"), sym("val")],
                vec![sym("s"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wq"), sym("i64"), vec![sym("val->i64"), sym("q")]],
                    vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("eb")]],
                    vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("meta")]],
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]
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
                        vec![sym("!="), vec![sym("and"), sym("we"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("we")], -5], 248],
                            64
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wm"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wm")], -5], 248],
                            136
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_i64v", sym("wm")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("ws"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f64v", sym("ws")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("_base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wm")], 3]],
                            vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 3]],
                            vec![sym("qlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wq")], 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("mlen"), 9], vec![sym("<"), sym("slen"), 4]],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wm"), 11]]],
                                vec![sym("vec_off"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 0]],
                                vec![sym("dim"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 8]],
                                vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 16]],
                                vec![sym("opos"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 24]],
                                vec![sym("npos"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 32]],
                                vec![sym("e0"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 40]],
                                vec![sym("pk_off"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 48]],
                                vec![sym("su"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 56]],
                                vec![sym("ef"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 64]],
                                vec![
                                    sym("ccap"),
                                    sym("i64"),
                                    vec![
                                        sym("f64->i64"),
                                        vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ws"), 11]], 16]
                                    ]
                                ],
                                vec![sym("vw"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("n"), 63], 6]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("dim"), 1],
                                    vec![sym(">"), sym("dim"), sym("qlen")],
                                    vec![sym(">"), sym("dim"), 268435456],
                                    vec![sym("<"), sym("n"), 1],
                                    vec![sym(">"), sym("n"), 2147483647],
                                    vec![sym("<"), sym("su"), 0],
                                    vec![sym(">="), sym("su"), sym("n")],
                                    vec![sym("<"), sym("ef"), 1],
                                    vec![sym(">"), sym("ef"), sym("n")],
                                    vec![sym(">"), sym("ef"), 4096],
                                    vec![sym("<"), sym("ccap"), 1],
                                    vec![sym(">"), sym("ccap"), 1048576],
                                    vec![sym("<"), sym("e0"), 0],
                                    vec![sym(">"), sym("e0"), 268435456],
                                    vec![sym("<"), sym("vec_off"), 0],
                                    vec![sym(">"), sym("vec_off"), sym("blen")],
                                    vec![
                                        sym(">"),
                                        sym("n"),
                                        vec![sym("udiv"), vec![sym("-"), sym("blen"), sym("vec_off")], vec![sym("shl"), sym("dim"), 2]]
                                    ],
                                    vec![sym("<"), sym("opos"), 0],
                                    vec![sym(">"), sym("opos"), sym("blen")],
                                    vec![
                                        sym(">"),
                                        vec![sym("+"), sym("n"), 1],
                                        vec![sym("udiv"), vec![sym("-"), sym("blen"), sym("opos")], 4]
                                    ],
                                    vec![sym("<"), sym("npos"), 0],
                                    vec![sym(">"), sym("npos"), sym("blen")],
                                    vec![sym(">"), sym("e0"), vec![sym("udiv"), vec![sym("-"), sym("blen"), sym("npos")], 4]],
                                    vec![sym("<"), sym("pk_off"), 0],
                                    vec![sym(">"), sym("pk_off"), sym("blen")],
                                    vec![sym(">"), sym("n"), vec![sym("udiv"), vec![sym("-"), sym("blen"), sym("pk_off")], 24]],
                                    vec![
                                        sym(">"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), 4, vec![sym("shl"), vec![sym("+"), sym("ef"), sym("ccap")], 1]],
                                            sym("vw")
                                        ],
                                        sym("slen")
                                    ]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                            ],
                            vec![sym("ret"), 1]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_ext_bytes_f32_beam_search",
            vec![
                vec![sym("q"), sym("val")],
                vec![sym("eb"), sym("val")],
                vec![sym("meta"), sym("val")],
                vec![sym("s"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("call"), "rt_w1d_eb_beam_chk", sym("q"), sym("eb"), sym("meta"), sym("s")],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("c"), sym("val"), vec![sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("_blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_w1d_eb_beam_run",
                                vec![sym("val->i64"), sym("q")],
                                sym("base"),
                                vec![sym("val->i64"), sym("meta")],
                                vec![sym("val->i64"), sym("c")]
                            ],
                            0
                        ],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_ext_bytes_f32_beam_search",
            vec![
                vec![sym("q"), sym("val")],
                vec![sym("eb"), sym("val")],
                vec![sym("meta"), sym("val")],
                vec![sym("s"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                vec![sym("tailcall"), "rt_b_ext_bytes_f32_beam_search", sym("q"), sym("eb"), sym("meta"), sym("s")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("call"), "rt_w1d_eb_beam_chk", sym("q"), sym("eb"), sym("meta"), sym("s")],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let-mv"),
                vec![vec![sym("base"), sym("i64")], vec![sym("_blen"), sym("i64")]],
                vec![sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_w1d_eb_beam_run",
                            vec![sym("val->i64"), sym("q")],
                            sym("base"),
                            vec![sym("val->i64"), sym("meta")],
                            vec![sym("val->i64"), sym("s")]
                        ],
                        0
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![sym("ret"), sym("s")]
        ]
    ]
}

