# [Alien pure view (python) | 29 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Typed Alien-S unsigned lexicographic byte comparator (`rt_w1d_cmp_bytes`, 4-i64 flattened slice ABI, noguard).
# Compares 8 bytes per step (little-endian words: the lowest differing byte is the first difference), then
# one overlapping word ending at `lim` (ranked by its first differing byte); shorter slices use the byte loop; `tie`
# (the length order) is computed first so the lengths are dead in the loops. Every `at`/`load-u64`
# is checked, and the bounds facts (`lim <= len`, loop conditions, `i >= 0`) let the expander drop all checks.
def xa_air_rt_w1d_cmp_bytes_routine():
    return xa_air_rt_s_expand(
        [
            sym("def"),
            sym("rt_w1d_cmp_bytes"),
            [[sym("a"), [sym("slice"), sym("u8")]], [sym("b"), [sym("slice"), sym("u8")]]],
            sym("->"),
            sym("i64"),
            [
                sym("let*"),
                [
                    [sym("la"), sym("i64"), [sym("len"), sym("a")]],
                    [sym("lb"), sym("i64"), [sym("len"), sym("b")]],
                    [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("la"), sym("lb")], sym("la"), sym("lb")]],
                    [
                        sym("tie"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("<"), sym("la"), sym("lb")],
                            -1,
                            [sym("if"), [sym(">"), sym("la"), sym("lb")], 1, 0]
                        ]
                    ],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("lim"), 8],
                    [
                        sym("let*"),
                        [[sym("last"), sym("i64"), [sym("-"), sym("lim"), 8]]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("last")],
                            [
                                sym("if"),
                                [sym("!="), [sym("load-u64"), sym("a"), sym("i")], [sym("load-u64"), sym("b"), sym("i")]],
                                [sym("break")]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                        ],
                        [sym("if"), [sym(">"), sym("i"), sym("last")], [sym("set!"), sym("i"), sym("last")]],
                        [
                            sym("let*"),
                            [
                                [sym("wa"), sym("i64"), [sym("load-u64"), sym("a"), sym("i")]],
                                [sym("wb"), sym("i64"), [sym("load-u64"), sym("b"), sym("i")]],
                                [sym("x"), sym("i64"), [sym("bit-xor"), sym("wa"), sym("wb")]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("x"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [sym("low7"), sym("i64"), 9187201950435737471],
                                        [
                                            sym("y"),
                                            sym("i64"),
                                            [
                                                sym("bit-and"),
                                                [sym("bit-or"), [sym("+"), [sym("bit-and"), sym("x"), sym("low7")], sym("low7")], sym("x")],
                                                [sym("bit-xor"), sym("low7"), -1]
                                            ]
                                        ],
                                        [sym("f"), sym("i64"), [sym("bit-and"), sym("y"), [sym("-"), 0, sym("y")]]],
                                        [sym("m"), sym("i64"), [sym("-"), [sym("shl"), sym("f"), 1], 1]]
                                    ],
                                    [
                                        sym("return"),
                                        [
                                            sym("if"),
                                            [sym("u<"), [sym("bit-and"), sym("wa"), sym("m")], [sym("bit-and"), sym("wb"), sym("m")]],
                                            -1,
                                            1
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("return"), sym("tie")]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">="), sym("lim"), 4],
                        [sym("="), [sym("load-u32"), sym("a"), 0], [sym("load-u32"), sym("b"), 0]]
                    ],
                    [sym("set!"), sym("i"), 4]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("lim")],
                    [
                        sym("let*"),
                        [
                            [sym("ca"), sym("i64"), [sym("at"), sym("a"), sym("i")]],
                            [sym("cb"), sym("i64"), [sym("at"), sym("b"), sym("i")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("ca"), sym("cb")],
                            [sym("return"), [sym("if"), [sym("<"), sym("ca"), sym("cb")], -1, 1]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("return"), sym("tie")]
            ]
        ]
    )

# Typed Alien-S raw byte-slice equality leaf (`rt_w1d_eq_bytes_raw`, 4-i64 flattened slice ABI, noguard).
# Equal lengths of 8+ bytes compare 8-byte words, finishing with one overlapping word ending at `n`;
# shorter slices use the checked byte loop. `n = (len a) = (len b)` and the loop conditions prove every access.
# On x86-64 it tail-calls the 16-byte SSE2 compare rt_w1x_eq_bytes (same result, same read range).
def xa_air_rt_w1d_eq_bytes_raw_routine():
    return xa_air_rt_w1d_with_x64_arm(xa_air_rt_w1d_eq_bytes_raw_portable(), [
        [
            sym("tailcall"),
            "rt_w1x_eq_bytes",
            sym("xa-s-base-a"),
            sym("xa-s-len-a"),
            sym("xa-s-base-b"),
            sym("xa-s-len-b")
        ]
    ])

# Wraps a `(routine name params -> rets (attrs ...) stmts...)` form's statements as the portable arm of an
# `(impl ...)` whose x86-64 arm is `x86-stmts`.
def xa_air_rt_w1d_with_x64_arm(rform, x86_stmts):
    return append(
        [nth(0, rform), nth(1, rform), nth(2, rform), nth(3, rform), nth(4, rform), nth(5, rform)],
        [
            [
                sym("impl"),
                cons(sym("x86-64"), x86_stmts),
                cons(sym("portable"), tail(tail(tail(tail(tail(tail(rform)))))))
            ]
        ]
    )

# The typed Alien-S portable body of `rt_w1d_eq_bytes_raw` (see xa-air-rt-w1d-eq-bytes-raw-routine).
def xa_air_rt_w1d_eq_bytes_raw_portable():
    return xa_air_rt_s_expand(
        [
            sym("def"),
            sym("rt_w1d_eq_bytes_raw"),
            [[sym("a"), [sym("slice"), sym("u8")]], [sym("b"), [sym("slice"), sym("u8")]]],
            sym("->"),
            sym("i64"),
            [
                sym("let*"),
                [[sym("n"), sym("i64"), [sym("len"), sym("a")]], [sym("i"), sym("i64"), 0]],
                [sym("if"), [sym("!="), sym("n"), [sym("len"), sym("b")]], [sym("return"), 0]],
                [
                    sym("if"),
                    [sym(">="), sym("n"), 8],
                    [
                        sym("let*"),
                        [[sym("last"), sym("i64"), [sym("-"), sym("n"), 8]]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("last")],
                            [
                                sym("if"),
                                [sym("!="), [sym("load-u64"), sym("a"), sym("i")], [sym("load-u64"), sym("b"), sym("i")]],
                                [sym("return"), 0]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                        ],
                        [
                            sym("return"),
                            [
                                sym("if"),
                                [sym("="), [sym("load-u64"), sym("a"), sym("last")], [sym("load-u64"), sym("b"), sym("last")]],
                                1,
                                0
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("n"), 4],
                    [
                        sym("return"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("="), [sym("load-u32"), sym("a"), 0], [sym("load-u32"), sym("b"), 0]],
                                [
                                    sym("="),
                                    [sym("load-u32"), sym("a"), [sym("-"), sym("n"), 4]],
                                    [sym("load-u32"), sym("b"), [sym("-"), sym("n"), 4]]
                                ]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("n"), 2],
                    [
                        sym("return"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("="), [sym("load-u16"), sym("a"), 0], [sym("load-u16"), sym("b"), 0]],
                                [
                                    sym("="),
                                    [sym("load-u16"), sym("a"), [sym("-"), sym("n"), 2]],
                                    [sym("load-u16"), sym("b"), [sym("-"), sym("n"), 2]]
                                ]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("="), sym("n"), 1],
                    [sym("return"), [sym("if"), [sym("="), [sym("at"), sym("a"), 0], [sym("at"), sym("b"), 0]], 1, 0]]
                ],
                [sym("return"), 1]
            ]
        ]
    )

# Part 1 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_hash_hnode` .. `rt_w1d_hash_cost` (7 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_01():
    return [
        [
            sym("routine"),
            "rt_w1d_hash_hnode",
            [[sym("hn"), sym("val")], [sym("d"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_w1d_sb_try_charge",
                            [sym("tc-load"), sym("base")],
                            [
                                sym("+"),
                                [
                                    sym("shr"),
                                    [
                                        sym("-"),
                                        [
                                            sym("shr"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]], 0],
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
                    [sym("ret"), 0]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]]],
                    [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0]],
                    [sym("nslots"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 16], 3]],
                    [sym("acc"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("+"), sym("nslots"), 1]], 0],
                    [sym("ret"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("nslots")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("el"),
                                sym("val"),
                                [
                                    sym("loadx"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("ew"), 7], 1],
                            [
                                sym("let*"),
                                [
                                    [sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ew"), 1]]],
                                    [sym("ek"), sym("val"), [sym("load"), sym("val"), sym("ep"), 8]],
                                    [sym("ev"), sym("val"), [sym("load"), sym("val"), sym("ep"), 16]],
                                    [sym("hk"), sym("i64"), [sym("call"), "rt_w1d_hash_d", sym("ek"), sym("d")]],
                                    [sym("hv"), sym("i64"), [sym("call"), "rt_w1d_hash_d", sym("ev"), sym("d")]],
                                    [
                                        sym("p"),
                                        sym("i64"),
                                        [sym("*"), [sym("xor"), [sym("*"), sym("hk"), 1099511628211], sym("hv")], 1099511628211]
                                    ]
                                ],
                                [sym("set!"), sym("acc"), [sym("+"), sym("acc"), sym("p")]]
                            ],
                            [
                                sym("set!"),
                                sym("acc"),
                                [sym("+"), sym("acc"), [sym("call"), "rt_w1d_hash_hnode", sym("el"), sym("d")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("acc")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hash_bytes_sb",
            [[sym("base"), sym("i64")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [
                    sym("=="),
                    [
                        sym("call"),
                        "rt_w1d_sb_try_charge",
                        [sym("tc-load"), sym("base")],
                        [sym("+"), [sym("shr"), sym("slen"), 6], 1]
                    ],
                    0
                ],
                [sym("ret"), 0]
            ],
            [sym("tailcall"), "rt_w1d_hash_bytes_raw", sym("base"), sym("slen")]
        ],
        [
            sym("routine"),
            "rt_w1d_hash_bytes_raw",
            [[sym("base"), sym("i64")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("seed"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                    ],
                    [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("slen")], -1800455987208640293]],
                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]]
                ],
                [
                    sym("if"),
                    [sym("u<="), sym("slen"), 16],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym(">="), sym("slen"), 8],
                            [
                                sym("let*"),
                                [
                                    [sym("a"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("bp"), 0], sym("seed")]],
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), sym("bp"), [sym("-"), sym("slen"), 8]], sym("sn")]
                                    ]
                                ],
                                [sym("ret"), [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("slen"), 4],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("a"),
                                        sym("i64"),
                                        [sym("xor"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0]], sym("seed")]
                                    ],
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), [sym("-"), sym("slen"), 4]]],
                                            sym("sn")
                                        ]
                                    ]
                                ],
                                [sym("ret"), [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("slen"), 0],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("w"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 0]],
                                            [
                                                sym("or"),
                                                [
                                                    sym("shl"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), [sym("shr"), sym("slen"), 1]]],
                                                    8
                                                ],
                                                [
                                                    sym("shl"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), [sym("-"), sym("slen"), 1]]],
                                                    16
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("a"), sym("i64"), [sym("xor"), sym("w"), sym("seed")]]
                                ],
                                [sym("ret"), [sym("xor"), [sym("*"), sym("a"), sym("sn")], [sym("umulh"), sym("a"), sym("sn")]]]
                            ]
                        ],
                        [
                            sym("ret"),
                            [sym("xor"), [sym("*"), sym("seed"), sym("sn")], [sym("umulh"), sym("seed"), sym("sn")]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("h"), sym("i64"), sym("sn")],
                        [sym("p"), sym("ptr"), sym("bp")],
                        [sym("rem"), sym("i64"), sym("slen")]
                    ],
                    [
                        sym("while"),
                        [sym(">"), sym("rem"), 16],
                        [
                            sym("let*"),
                            [
                                [sym("a"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("p"), 0], sym("seed")]],
                                [sym("b"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("p"), 8], sym("h")]]
                            ],
                            [
                                sym("set!"),
                                sym("h"),
                                [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                            ],
                            [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 16]],
                            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 16]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ep"), sym("ptr"), [sym("ptr+"), sym("p"), sym("rem")]],
                            [sym("a"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("ep"), -16], sym("h")]],
                            [sym("b"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("ep"), -8], sym("sn")]]
                        ],
                        [sym("ret"), [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hash_bytes",
            [[sym("base"), sym("i64")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_w1d_hash_bytes_sb", sym("base"), sym("slen")]
            ],
            [sym("tailcall"), "rt_w1d_hash_bytes_raw", sym("base"), sym("slen")]
        ],
        [
            sym("routine"),
            "rt_w1d_mix_i64",
            [[sym("v"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("seed"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                    ],
                    [sym("x"), sym("i64"), [sym("xor"), sym("v"), sym("seed")]],
                    [
                        sym("y"),
                        sym("i64"),
                        [sym("*"), [sym("xor"), sym("x"), [sym("shr"), sym("x"), 30]], -4658895280553007687]
                    ],
                    [
                        sym("z"),
                        sym("i64"),
                        [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27]], -7723592293110705685]
                    ]
                ],
                [sym("ret"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hash_seed",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]]
        ],
        [
            sym("routine"),
            "rt_w1d_hash_take",
            [[sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                    [sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 63416]]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("b"), sym("n")],
                    [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 63416, -1], [sym("ret"), 0]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 63416, [sym("-"), sym("b"), sym("n")]],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hash_cost",
            [[sym("w"), sym("i64")], [sym("d"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]],
                [sym("if"), [sym("=="), sym("tg"), 1], [sym("ret"), [sym("if"), [sym("<="), sym("d"), 0], 0, 1]]],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 6],
                    [
                        sym("ret"),
                        [
                            sym("+"),
                            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 6]], 16], 6],
                            1
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("tg"), 5], [sym(">"), sym("d"), 0]],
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
                                sym("let"),
                                [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]],
                                [sym("ret"), [sym("+"), [sym("if"), [sym("<"), sym("n"), 32], sym("n"), 32], 1]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("sub"), 120], [sym("=="), sym("sub"), 152]],
                            [
                                sym("let"),
                                [[sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 8], 3]]],
                                [sym("ret"), [sym("+"), [sym("if"), [sym("<"), sym("n"), 32], sym("n"), 32], 1]]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), 0]
            ]
        ]
    ]

# Piece 1 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
# nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
# local
def xa_air_rt_w1d_hash_d_piece_1():
    return [
        sym("let*"),
        [
            [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
            [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
        ],
        [
            sym("if"),
            [sym("=="), sym("tg"), 3],
            [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 3]], 16]]
        ],
        [
            sym("if"),
            [sym("=="), sym("tg"), 2],
            [
                sym("let*"),
                [
                    [sym("os"), sym("i64"), [sym("-"), sym("w"), 2]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("shr"), sym("slen"), 9], 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("shr"), sym("slen"), 9]], 0],
                        [sym("ret"), -3750763034362895579]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_hash_bytes", [sym("+"), sym("os"), 16], sym("slen")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("tg"), 4],
            [
                sym("tailcall"),
                "rt_w1d_mix_i64",
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 4]], 8]
            ]
        ],
        [
            sym("if"),
            [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("tg"), 7]],
            [sym("tailcall"), "rt_w1d_mix_i64", sym("w")]
        ],
        [
            sym("if"),
            [sym("=="), sym("tg"), 6],
            [
                sym("let*"),
                [
                    [sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 6]]],
                    [sym("sign"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 8]],
                    [sym("nl"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 16]],
                    [sym("h"), sym("i64"), [sym("*"), [sym("xor"), -3750763034362895579, sym("sign")], 1099511628211]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("shr"), sym("nl"), 7], 0],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("shr"), sym("nl"), 7]], 0],
                        [sym("ret"), -3750763034362895579]
                    ]
                ],
                [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("nl")], 1099511628211]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("nl")],
                    [
                        sym("let"),
                        [
                            [
                                sym("limb"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bp"), sym("i"), 4, 24]]
                            ]
                        ],
                        [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("limb")], 1099511628211]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [sym("ret"), sym("h")]
            ]
        ],
        [
            sym("if"),
            [sym("=="), sym("tg"), 1],
            [
                sym("progn"),
                [sym("if"), [sym("<="), sym("d"), 0], [sym("ret"), -3750763034362895579]],
                [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_w1d_hash_take", 1], 0],
                    [sym("ret"), -3750763034362895579]
                ],
                [
                    sym("let*"),
                    [
                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 1]]],
                        [sym("a"), sym("val"), [sym("load"), sym("val"), sym("pp"), 8]],
                        [sym("b"), sym("val"), [sym("load"), sym("val"), sym("pp"), 16]],
                        [sym("h1"), sym("i64"), [sym("call"), "rt_w1d_hash_d", sym("a"), [sym("-"), sym("d"), 1]]],
                        [sym("h2"), sym("i64"), [sym("call"), "rt_w1d_hash_d", sym("b"), [sym("-"), sym("d"), 1]]],
                        [sym("m"), sym("i64"), [sym("*"), [sym("xor"), sym("h1"), -7046029254386353131], 1099511628211]]
                    ],
                    [sym("ret"), [sym("*"), [sym("xor"), sym("h2"), sym("m")], 1099511628211]]
                ]
            ]
        ]
    ]

# Piece 2 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
# nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
# local
def xa_air_rt_w1d_hash_d_piece_2():
    return [
        [
            sym("if"),
            [sym("=="), sym("tg"), 5],
            [
                sym("let*"),
                [
                    [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]]],
                    [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0]],
                    [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 216],
                    [
                        sym("let"),
                        [[sym("bits"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]]],
                        [sym("if"), [sym("=="), [sym("shl"), sym("bits"), 1], 0], [sym("set!"), sym("bits"), 0]],
                        [sym("tailcall"), "rt_w1d_mix_i64", sym("bits")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 72],
                    [sym("tailcall"), "rt_w1d_mix_i64", [sym("load"), sym("i64"), sym("op"), 8]]
                ],
                [sym("if"), [sym("=="), sym("sub"), 176], [sym("tailcall"), "rt_w1d_mix_i64", 45061]],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 200],
                    [
                        sym("let*"),
                        [
                            [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("op"), 8]],
                            [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 24]],
                            [sym("bos"), sym("i64"), [sym("-"), [sym("val->i64"), sym("bstr")], 2]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("shr"), sym("slen"), 9], 0],
                            [
                                sym("if"),
                                [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("shr"), sym("slen"), 9]], 0],
                                [sym("ret"), -3750763034362895579]
                            ]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1d_hash_bytes",
                            [sym("+"), [sym("+"), sym("bos"), 16], sym("off")],
                            sym("slen")
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 168],
                    [
                        sym("progn"),
                        [sym("if"), [sym("<="), sym("d"), 0], [sym("ret"), -3750763034362895579]],
                        [
                            sym("if"),
                            [sym("=="), [sym("call"), "rt_w1d_hash_take", 1], 0],
                            [sym("ret"), -3750763034362895579]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]],
                                [sym("root"), sym("val"), [sym("load"), sym("val"), sym("op"), 16]],
                                [
                                    sym("base_h"),
                                    sym("i64"),
                                    [sym("xor"), [sym("*"), sym("cnt"), 1099511628211], -7046029254386353131]
                                ]
                            ],
                            [sym("if"), [sym("=="), [sym("val->i64"), sym("root")], 7], [sym("ret"), sym("base_h")]],
                            [
                                sym("let"),
                                [[sym("eh"), sym("i64"), [sym("call"), "rt_w1d_hash_hnode", sym("root"), [sym("-"), sym("d"), 1]]]],
                                [
                                    sym("if"),
                                    [sym("<"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]], 63416], 0],
                                    [sym("ret"), sym("base_h")]
                                ],
                                [sym("ret"), [sym("+"), sym("base_h"), sym("eh")]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sub"), 104],
                    [
                        sym("progn"),
                        [sym("if"), [sym("<="), sym("d"), 0], [sym("ret"), -3750763034362895579]],
                        [
                            sym("let*"),
                            [
                                [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]],
                                [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("n"), 32], sym("n"), 32]],
                                [sym("h"), sym("i64"), [sym("*"), [sym("xor"), -3750763034362895579, sym("n")], 1099511628211]],
                                [sym("i"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("+"), sym("lim"), 1]], 0],
                                [sym("ret"), -3750763034362895579]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("lim")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("eh"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_w1d_hash_d",
                                                [
                                                    sym("loadx"),
                                                    sym("val"),
                                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("x")], 5]],
                                                    sym("i"),
                                                    8,
                                                    16
                                                ],
                                                [sym("-"), sym("d"), 1]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("eh")], 1099511628211]],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ],
                            [sym("ret"), sym("h")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("sub"), 136], [sym("=="), sym("sub"), 56]],
                    [
                        sym("let*"),
                        [
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]],
                            [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("n"), 32], sym("n"), 32]],
                            [sym("h"), sym("i64"), [sym("*"), [sym("xor"), -3750763034362895579, sym("sub")], 1099511628211]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("n")], 1099511628211]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("lim")],
                            [
                                sym("let"),
                                [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), sym("op"), sym("i"), 8, 16]]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("sub"), 56], [sym("=="), [sym("shl"), sym("v"), 1], 0]],
                                    [sym("set!"), sym("v"), 0]
                                ],
                                [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("v")], 1099511628211]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [sym("ret"), sym("h")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("sub"), 88], [sym("=="), sym("sub"), 184], [sym("=="), sym("sub"), 248]],
                    [
                        sym("let*"),
                        [
                            [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8]],
                            [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("n"), 32], sym("n"), 32]],
                            [sym("h"), sym("i64"), [sym("*"), [sym("xor"), -3750763034362895579, sym("sub")], 1099511628211]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("n")], 1099511628211]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("lim")],
                            [
                                sym("let"),
                                [[sym("ev"), sym("i64"), 0]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sub"), 248],
                                    [
                                        sym("set!"),
                                        sym("ev"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("op"), sym("i"), 1, 16]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sub"), 184],
                                        [
                                            sym("set!"),
                                            sym("ev"),
                                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("op"), sym("i"), 4, 16]]
                                        ],
                                        [
                                            sym("progn"),
                                            [
                                                sym("set!"),
                                                sym("ev"),
                                                [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("op"), sym("i"), 4, 16]]
                                            ],
                                            [sym("if"), [sym("=="), [sym("shl"), sym("ev"), 33], 0], [sym("set!"), sym("ev"), 0]]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("ev")], 1099511628211]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [sym("ret"), sym("h")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("sub"), 120], [sym("=="), sym("sub"), 152]],
                    [
                        sym("progn"),
                        [sym("if"), [sym("<="), sym("d"), 0], [sym("ret"), -3750763034362895579]],
                        [
                            sym("let*"),
                            [
                                [sym("op_i"), sym("i64"), [sym("-"), sym("w"), 5]],
                                [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 8], 3]],
                                [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("n"), 32], sym("n"), 32]],
                                [sym("h"), sym("i64"), [sym("*"), [sym("xor"), -3750763034362895579, sym("n")], 1099511628211]],
                                [sym("i"), sym("i64"), 1]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("+"), sym("lim"), 1]], 0],
                                [sym("ret"), -3750763034362895579]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("lim"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("s0h"),
                                            sym("i64"),
                                            [
                                                sym("call"),
                                                "rt_w1d_hash_d",
                                                [sym("load"), sym("val"), [sym("i64->ptr"), sym("op_i")], 8],
                                                [sym("-"), sym("d"), 1]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("s0h")], 1099511628211]]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("lim")],
                                [
                                    sym("let"),
                                    [
                                        [sym("rv"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("op_i")], sym("i"), 8, 8]],
                                        [sym("eh"), sym("i64"), 0]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("sub"), 120],
                                        [
                                            sym("let"),
                                            [[sym("bits"), sym("i64"), sym("rv")]],
                                            [sym("if"), [sym("=="), [sym("shl"), sym("bits"), 1], 0], [sym("set!"), sym("bits"), 0]],
                                            [sym("set!"), sym("eh"), [sym("call"), "rt_w1d_mix_i64", sym("bits")]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("sar"), [sym("shl"), sym("rv"), 3], 3], sym("rv")],
                                            [sym("set!"), sym("eh"), [sym("call"), "rt_w1d_mix_i64", [sym("shl"), sym("rv"), 3]]],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("sign"), sym("i64"), [sym("if"), [sym(">"), sym("rv"), 0], 1, -1]],
                                                    [sym("mag"), sym("i64"), [sym("if"), [sym(">"), sym("rv"), 0], sym("rv"), [sym("-"), 0, sym("rv")]]],
                                                    [sym("l0"), sym("i64"), [sym("and"), sym("mag"), 4294967295]],
                                                    [sym("l1"), sym("i64"), [sym("shr"), sym("mag"), 32]],
                                                    [sym("bh0"), sym("i64"), [sym("*"), [sym("xor"), -3750763034362895579, sym("sign")], 1099511628211]],
                                                    [sym("bh1"), sym("i64"), [sym("*"), [sym("xor"), sym("bh0"), 2], 1099511628211]],
                                                    [sym("bh2"), sym("i64"), [sym("*"), [sym("xor"), sym("bh1"), sym("l0")], 1099511628211]]
                                                ],
                                                [sym("set!"), sym("eh"), [sym("*"), [sym("xor"), sym("bh2"), sym("l1")], 1099511628211]]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("eh")], 1099511628211]],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ],
                            [sym("ret"), sym("h")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("sub"), 64], [sym("=="), sym("sub"), 96]],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_msg_eb_nothash"]],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_mix_i64", sym("sub")]
            ]
        ],
        [sym("tailcall"), "rt_w1d_mix_i64", sym("w")]
    ]

# Rebuilds the oversized `rt_w1d_hash_d` routine form from inline quoted heads and same-shard
# pieces so no helper exceeds the function size cap; the result is `equal` to the original.
# local
def xa_air_rt_w1d_hash_d_form():
    return xa_air_rt_w1d_concat(
        [
            [
                sym("routine"),
                "rt_w1d_hash_d",
                [[sym("x"), sym("val")], [sym("d"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("let"),
                        [[sym("cost"), sym("i64"), [sym("call"), "rt_w1d_hash_cost", [sym("val->i64"), sym("x")], sym("d")]]],
                        [
                            sym("if"),
                            [sym(">"), sym("cost"), 0],
                            [
                                sym("if"),
                                [sym("=="), [sym("call"), "rt_w1d_sb_try_charge", [sym("tc-load"), sym("base")], sym("cost")], 0],
                                [sym("ret"), 0]
                            ]
                        ]
                    ]
                ]
            ],
            [xa_air_rt_w1d_concat([xa_air_rt_w1d_hash_d_piece_1(), xa_air_rt_w1d_hash_d_piece_2()])]
        ]
    )

# Part 2 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_sb_fuel_chk` .. `rt_w1d_hnode_replace_slow` (9 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_02():
    return [
        [
            sym("routine"),
            "rt_w1d_sb_fuel_chk",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320]], 0], 2],
                        [sym("<"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328]], 0], 0]
                    ],
                    [sym("call-void"), "rt_sandbox_fuel_err"]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_val_hash",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 3],
                    [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 13]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("tg"), 7]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("seed"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                            ],
                            [sym("v"), sym("i64"), [sym("xor"), sym("w"), sym("seed")]],
                            [
                                sym("y"),
                                sym("i64"),
                                [sym("*"), [sym("xor"), sym("v"), [sym("shr"), sym("v"), 30]], -4658895280553007687]
                            ],
                            [
                                sym("z"),
                                sym("i64"),
                                [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27]], -7723592293110705685]
                            ]
                        ],
                        [sym("ret"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31]]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 2],
                    [
                        sym("let"),
                        [[sym("os"), sym("i64"), [sym("-"), sym("w"), 2]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("h"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_w1d_hash_bytes",
                                            [sym("+"), sym("os"), 16],
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8]
                                        ]
                                    ]
                                ],
                                [sym("call-void"), "rt_w1d_sb_fuel_chk"],
                                [sym("ret"), sym("h")]
                            ]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1d_hash_bytes",
                            [sym("+"), sym("os"), 16],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 4],
                    [
                        sym("tailcall"),
                        "rt_w1d_mix_i64",
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 4]], 8]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]], 63416, 262144],
                [
                    sym("let"),
                    [[sym("h"), sym("i64"), [sym("call"), "rt_w1d_hash_d", sym("x"), 16]]],
                    [sym("call-void"), "rt_w1d_sb_fuel_chk"],
                    [sym("ret"), sym("h")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_alloc_slow",
            [[sym("cnt"), sym("i64")], [sym("root"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 24]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, 6312],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("cnt")],
                [sym("store"), sym("val"), sym("pp"), 16, sym("root")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_alloc",
            [[sym("cnt"), sym("i64")], [sym("root"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 24]]],
                [
                    sym("if"),
                    [sym("u<="), sym("nxt"), [sym("hl-get")]],
                    [
                        sym("progn"),
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                            [sym("store"), sym("i64"), sym("pp"), 0, 6312],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("cnt")],
                            [sym("store"), sym("val"), sym("pp"), 16, sym("root")],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_map_alloc_slow", sym("cnt"), sym("root")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_mk1_slow",
            [[sym("bmap"), sym("i64")], [sym("s0"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 24]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, 6376],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("bmap")],
                [sym("store"), sym("val"), sym("pp"), 16, sym("s0")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_mk1",
            [[sym("bmap"), sym("i64")], [sym("s0"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 24]]],
                [
                    sym("if"),
                    [sym("u<="), sym("nxt"), [sym("hl-get")]],
                    [
                        sym("progn"),
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                            [sym("store"), sym("i64"), sym("pp"), 0, 6376],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("bmap")],
                            [sym("store"), sym("val"), sym("pp"), 16, sym("s0")],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_hnode_mk1_slow", sym("bmap"), sym("s0")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_mk2_slow",
            [[sym("bmap"), sym("i64")], [sym("s0"), sym("val")], [sym("s1"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 32]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, 8424],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("bmap")],
                [sym("store"), sym("val"), sym("pp"), 16, sym("s0")],
                [sym("store"), sym("val"), sym("pp"), 24, sym("s1")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_mk2",
            [[sym("bmap"), sym("i64")], [sym("s0"), sym("val")], [sym("s1"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 32]]],
                [
                    sym("if"),
                    [sym("u<="), sym("nxt"), [sym("hl-get")]],
                    [
                        sym("progn"),
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                            [sym("store"), sym("i64"), sym("pp"), 0, 8424],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("bmap")],
                            [sym("store"), sym("val"), sym("pp"), 16, sym("s0")],
                            [sym("store"), sym("val"), sym("pp"), 24, sym("s1")],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_hnode_mk2_slow", sym("bmap"), sym("s0"), sym("s1")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_replace_slow",
            [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("newel"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [
                        sym("totb"),
                        sym("i64"),
                        [
                            sym("shr"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]], 0],
                            8
                        ]
                    ],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                    [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5]]
                ],
                [sym("memcpy"), [sym("i64->ptr"), sym("p")], [sym("i64->ptr"), sym("src")], sym("totb")],
                [sym("storex"), sym("val"), [sym("i64->ptr"), sym("p")], sym("idx"), 8, 16, sym("newel")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ]
    ]

# Part 3 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_hnode_replace` .. `rt_w1d_hnode_insert_slow` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_03():
    return [
        [
            sym("routine"),
            "rt_w1d_hnode_replace",
            [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("newel"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5]],
                    [
                        sym("totb"),
                        sym("i64"),
                        [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 0], 8]
                    ],
                    [sym("cur"), sym("i64"), [sym("hp-get")]],
                    [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                ],
                [
                    sym("if"),
                    [sym("u<="), sym("nxt"), [sym("hl-get")]],
                    [
                        sym("progn"),
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [
                                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("totb"), 64],
                                [
                                    sym("let"),
                                    [[sym("end64"), sym("i64"), [sym("-"), sym("nxt"), 64]]],
                                    [
                                        sym("vstore"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("i64->ptr"), sym("end64")],
                                        0,
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 64]]
                                    ],
                                    [
                                        sym("vstore"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("i64->ptr"), sym("end64")],
                                        16,
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 48]]
                                    ],
                                    [
                                        sym("vstore"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("i64->ptr"), sym("end64")],
                                        32,
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 32]]
                                    ],
                                    [
                                        sym("vstore"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("i64->ptr"), sym("end64")],
                                        48,
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 16]]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("u<"), [sym("ptr->i64"), sym("dp")], sym("end64")],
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
                                            32,
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 32]
                                        ],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            48,
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 48]
                                        ],
                                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64]],
                                        [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 64]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("totb"), 32],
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
                                            [sym("-"), sym("totb"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("storex"), sym("val"), [sym("i64->ptr"), sym("cur")], sym("idx"), 8, 16, sym("newel")]
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_hnode_replace_slow", sym("hn"), sym("idx"), sym("newel")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_replace_kv_slow",
            [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("npr"), sym("val"), [sym("call"), "rt_b_cons", sym("k"), sym("v")]]],
                [sym("tailcall"), "rt_w1d_hnode_replace", sym("hn"), sym("idx"), sym("npr")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_replace_kv",
            [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("totb"),
                        sym("i64"),
                        [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("hn")]], -5], 8]
                    ],
                    [sym("need"), sym("i64"), [sym("+"), sym("totb"), 24]]
                ],
                [
                    sym("if"),
                    [sym("u>"), [sym("+"), [sym("hp-get")], sym("need")], [sym("hl-get")]],
                    [sym("tailcall"), "rt_w1d_hnode_replace_kv_slow", sym("hn"), sym("idx"), sym("k"), sym("v")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("cur"), sym("i64"), [sym("hp-get")]],
                        [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("need")]],
                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]
                    ],
                    [sym("hp-set"), sym("nxt")],
                    [sym("store"), sym("i64"), sym("pp"), 0, 6152],
                    [sym("store"), sym("val"), sym("pp"), 8, sym("k")],
                    [sym("store"), sym("val"), sym("pp"), 16, sym("v")],
                    [
                        sym("let"),
                        [
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 24]]],
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("totb"), 64],
                            [
                                sym("let"),
                                [[sym("end64"), sym("i64"), [sym("-"), sym("nxt"), 64]]],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("i64->ptr"), sym("end64")],
                                    0,
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 64]]
                                ],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("i64->ptr"), sym("end64")],
                                    16,
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 48]]
                                ],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("i64->ptr"), sym("end64")],
                                    32,
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 32]]
                                ],
                                [
                                    sym("vstore"),
                                    [sym("vec"), sym("i8"), 16],
                                    [sym("i64->ptr"), sym("end64")],
                                    48,
                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 16]]
                                ],
                                [
                                    sym("while"),
                                    [sym("u<"), [sym("ptr->i64"), sym("dp")], sym("end64")],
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
                                        32,
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 32]
                                    ],
                                    [
                                        sym("vstore"),
                                        [sym("vec"), sym("i8"), 16],
                                        sym("dp"),
                                        48,
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), 48]
                                    ],
                                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64]],
                                    [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 64]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("totb"), 32],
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
                                        [sym("-"), sym("totb"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("totb"), 16]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("storex"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("+"), sym("cur"), 24]],
                            sym("idx"),
                            8,
                            16,
                            [sym("i64->val"), [sym("or"), sym("cur"), 1]]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("cur"), 24], 5]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_insert_slow",
            [
                [sym("hn"), sym("val")],
                [sym("idx"), sym("i64")],
                [sym("newel"), sym("val")],
                [sym("nbmap"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [
                        sym("old_totb"),
                        sym("i64"),
                        [
                            sym("shr"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]], 0],
                            8
                        ]
                    ],
                    [sym("nslots"), sym("i64"), [sym("shr"), [sym("-"), sym("old_totb"), 16], 3]],
                    [sym("new_totb"), sym("i64"), [sym("+"), sym("old_totb"), 8]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("new_totb")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                    [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("new_totb"), 8], 232]],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("nbmap")],
                [
                    sym("if"),
                    [sym(">"), sym("idx"), 0],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("p"), 16]],
                        [sym("i64->ptr"), [sym("+"), sym("src"), 16]],
                        [sym("shl"), sym("idx"), 3]
                    ]
                ],
                [sym("storex"), sym("val"), sym("pp"), sym("idx"), 8, 16, sym("newel")],
                [
                    sym("let"),
                    [[sym("tail"), sym("i64"), [sym("-"), sym("nslots"), sym("idx")]]],
                    [
                        sym("if"),
                        [sym(">"), sym("tail"), 0],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("p"), [sym("+"), 24, [sym("shl"), sym("idx"), 3]]]],
                            [sym("i64->ptr"), [sym("+"), sym("src"), [sym("+"), 16, [sym("shl"), sym("idx"), 3]]]],
                            [sym("shl"), sym("tail"), 3]
                        ]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ]
    ]

# Part 4 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_hnode_insert` .. `rt_w1d_hnode_insert_kv` (3 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_04():
    return [
        [
            sym("routine"),
            "rt_w1d_hnode_insert",
            [
                [sym("hn"), sym("val")],
                [sym("idx"), sym("i64")],
                [sym("newel"), sym("val")],
                [sym("nbmap"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("new_totb"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("hn")]], -5], 8],
                            8
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("u>"), [sym("+"), [sym("hp-get")], sym("new_totb")], [sym("hl-get")]],
                    [sym("tailcall"), "rt_w1d_hnode_insert_slow", sym("hn"), sym("idx"), sym("newel"), sym("nbmap")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("cur"), sym("i64"), [sym("hp-get")]],
                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                        [sym("pre_b"), sym("i64"), [sym("shl"), sym("idx"), 3]]
                    ],
                    [sym("hp-set"), [sym("+"), sym("cur"), sym("new_totb")]],
                    [sym("store"), sym("i64"), sym("dp"), 0, [sym("or"), [sym("shl"), sym("new_totb"), 8], 232]],
                    [sym("store"), sym("i64"), sym("dp"), 8, sym("nbmap")],
                    [sym("store"), sym("val"), sym("dp"), [sym("+"), 16, sym("pre_b")], sym("newel")],
                    [
                        sym("let"),
                        [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]]]],
                        [
                            sym("if"),
                            [sym(">"), sym("pre_b"), 0],
                            [
                                sym("if"),
                                [sym(">"), sym("pre_b"), 32],
                                [
                                    sym("let"),
                                    [
                                        [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), 16]],
                                        [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), 16]],
                                        [sym("rem"), sym("i64"), sym("pre_b")]
                                    ],
                                    [
                                        sym("while"),
                                        [sym(">"), sym("rem"), 32],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            sym("cd"),
                                            0,
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 0]
                                        ],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            sym("cd"),
                                            16,
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 16]
                                        ],
                                        [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 32]],
                                        [sym("set!"), sym("cs"), [sym("ptr+"), sym("cs"), 32]],
                                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32]]
                                    ],
                                    [
                                        sym("vstore"),
                                        [sym("vec"), sym("i8"), 16],
                                        sym("dp"),
                                        [sym("-"), sym("pre_b"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("pre_b"), 16]]
                                    ],
                                    [
                                        sym("vstore"),
                                        [sym("vec"), sym("i8"), 16],
                                        sym("dp"),
                                        sym("pre_b"),
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("pre_b"), 16],
                                    [
                                        sym("progn"),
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
                                            sym("pre_b"),
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), sym("dp"), 16, [sym("load"), sym("i64"), sym("sp"), 16]]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("tail_b"), sym("i64"), [sym("-"), [sym("-"), sym("new_totb"), 24], sym("pre_b")]]],
                            [
                                sym("if"),
                                [sym(">"), sym("tail_b"), 0],
                                [
                                    sym("if"),
                                    [sym(">"), sym("tail_b"), 32],
                                    [
                                        sym("let"),
                                        [
                                            [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 24, sym("pre_b")]]],
                                            [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 16, sym("pre_b")]]],
                                            [sym("rem"), sym("i64"), sym("tail_b")]
                                        ],
                                        [
                                            sym("while"),
                                            [sym(">"), sym("rem"), 32],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("cd"),
                                                0,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 0]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("cd"),
                                                16,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 16]
                                            ],
                                            [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 32]],
                                            [sym("set!"), sym("cs"), [sym("ptr+"), sym("cs"), 32]],
                                            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32]]
                                        ],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            [sym("-"), sym("new_totb"), 32],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("new_totb"), 40]]
                                        ],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            [sym("-"), sym("new_totb"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("new_totb"), 24]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("tail_b"), 16],
                                        [
                                            sym("let"),
                                            [
                                                [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 24, sym("pre_b")]]],
                                                [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 16, sym("pre_b")]]]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("cd"),
                                                0,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 0]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("cd"),
                                                [sym("-"), sym("tail_b"), 16],
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), [sym("-"), sym("tail_b"), 16]]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("dp"),
                                            [sym("+"), 24, sym("pre_b")],
                                            [sym("load"), sym("i64"), sym("sp"), [sym("+"), 16, sym("pre_b")]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("+"), sym("cur"), 5]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_insert_kv_slow",
            [
                [sym("hn"), sym("val")],
                [sym("idx"), sym("i64")],
                [sym("nbmap"), sym("i64")],
                [sym("k"), sym("val")],
                [sym("v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("npr"), sym("val"), [sym("call"), "rt_b_cons", sym("k"), sym("v")]]],
                [sym("tailcall"), "rt_w1d_hnode_insert", sym("hn"), sym("idx"), sym("npr"), sym("nbmap")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_insert_kv",
            [
                [sym("hn"), sym("val")],
                [sym("idx"), sym("i64")],
                [sym("nbmap"), sym("i64")],
                [sym("k"), sym("val")],
                [sym("v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("need"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("hn")]], -5], 8],
                            32
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("u>"), [sym("+"), [sym("hp-get")], sym("need")], [sym("hl-get")]],
                    [
                        sym("tailcall"),
                        "rt_w1d_hnode_insert_kv_slow",
                        sym("hn"),
                        sym("idx"),
                        sym("nbmap"),
                        sym("k"),
                        sym("v")
                    ]
                ],
                [
                    sym("let*"),
                    [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                    [sym("hp-set"), [sym("+"), sym("cur"), sym("need")]],
                    [sym("store"), sym("i64"), sym("pp"), 0, 6152],
                    [sym("store"), sym("val"), sym("pp"), 8, sym("k")],
                    [sym("store"), sym("val"), sym("pp"), 16, sym("v")],
                    [sym("store"), sym("i64"), sym("pp"), 32, sym("nbmap")],
                    [
                        sym("let*"),
                        [
                            [sym("hn_p"), sym("i64"), [sym("+"), sym("cur"), 24]],
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("hn_p")]],
                            [sym("new_totb"), sym("i64"), [sym("-"), sym("need"), 24]],
                            [sym("pre_b"), sym("i64"), [sym("shl"), sym("idx"), 3]]
                        ],
                        [sym("store"), sym("i64"), sym("dp"), 0, [sym("or"), [sym("shl"), sym("new_totb"), 8], 232]],
                        [
                            sym("store"),
                            sym("val"),
                            sym("dp"),
                            [sym("+"), 16, sym("pre_b")],
                            [sym("i64->val"), [sym("+"), sym("cur"), 1]]
                        ],
                        [
                            sym("let"),
                            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]]]],
                            [
                                sym("if"),
                                [sym(">"), sym("pre_b"), 0],
                                [
                                    sym("if"),
                                    [sym(">"), sym("pre_b"), 32],
                                    [
                                        sym("let"),
                                        [
                                            [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), 16]],
                                            [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), 16]],
                                            [sym("rem"), sym("i64"), sym("pre_b")]
                                        ],
                                        [
                                            sym("while"),
                                            [sym(">"), sym("rem"), 32],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("cd"),
                                                0,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 0]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("cd"),
                                                16,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 16]
                                            ],
                                            [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 32]],
                                            [sym("set!"), sym("cs"), [sym("ptr+"), sym("cs"), 32]],
                                            [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32]]
                                        ],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            [sym("-"), sym("pre_b"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("pre_b"), 16]]
                                        ],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            sym("dp"),
                                            sym("pre_b"),
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("pre_b"), 16],
                                        [
                                            sym("progn"),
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
                                                sym("pre_b"),
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), sym("pre_b")]
                                            ]
                                        ],
                                        [sym("store"), sym("i64"), sym("dp"), 16, [sym("load"), sym("i64"), sym("sp"), 16]]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("tail_b"), sym("i64"), [sym("-"), [sym("-"), sym("new_totb"), 24], sym("pre_b")]]],
                                [
                                    sym("if"),
                                    [sym(">"), sym("tail_b"), 0],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("tail_b"), 32],
                                        [
                                            sym("let"),
                                            [
                                                [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 24, sym("pre_b")]]],
                                                [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 16, sym("pre_b")]]],
                                                [sym("rem"), sym("i64"), sym("tail_b")]
                                            ],
                                            [
                                                sym("while"),
                                                [sym(">"), sym("rem"), 32],
                                                [
                                                    sym("vstore"),
                                                    [sym("vec"), sym("i8"), 16],
                                                    sym("cd"),
                                                    0,
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 0]
                                                ],
                                                [
                                                    sym("vstore"),
                                                    [sym("vec"), sym("i8"), 16],
                                                    sym("cd"),
                                                    16,
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 16]
                                                ],
                                                [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 32]],
                                                [sym("set!"), sym("cs"), [sym("ptr+"), sym("cs"), 32]],
                                                [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32]]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                [sym("-"), sym("new_totb"), 32],
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("new_totb"), 40]]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("dp"),
                                                [sym("-"), sym("new_totb"), 16],
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sp"), [sym("-"), sym("new_totb"), 24]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">="), sym("tail_b"), 16],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 24, sym("pre_b")]]],
                                                    [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 16, sym("pre_b")]]]
                                                ],
                                                [
                                                    sym("vstore"),
                                                    [sym("vec"), sym("i8"), 16],
                                                    sym("cd"),
                                                    0,
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 0]
                                                ],
                                                [
                                                    sym("vstore"),
                                                    [sym("vec"), sym("i8"), 16],
                                                    sym("cd"),
                                                    [sym("-"), sym("tail_b"), 16],
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), [sym("-"), sym("tail_b"), 16]]
                                                ]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                sym("dp"),
                                                [sym("+"), 24, sym("pre_b")],
                                                [sym("load"), sym("i64"), sym("sp"), [sym("+"), 16, sym("pre_b")]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("+"), sym("hn_p"), 5]]]
                    ]
                ]
            ]
        ]
    ]

# Part 5 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_hnode_remove_slow` .. `rt_w1d_map_str_leaf_slow` (5 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_05():
    return [
        [
            sym("routine"),
            "rt_w1d_hnode_remove_slow",
            [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("nbmap"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [
                        sym("old_totb"),
                        sym("i64"),
                        [
                            sym("shr"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]], 0],
                            8
                        ]
                    ],
                    [sym("nslots"), sym("i64"), [sym("shr"), [sym("-"), sym("old_totb"), 16], 3]],
                    [sym("new_totb"), sym("i64"), [sym("-"), sym("old_totb"), 8]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("new_totb")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                    [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("new_totb"), 8], 232]],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("nbmap")],
                [
                    sym("if"),
                    [sym(">"), sym("idx"), 0],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("p"), 16]],
                        [sym("i64->ptr"), [sym("+"), sym("src"), 16]],
                        [sym("shl"), sym("idx"), 3]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("tail"), sym("i64"), [sym("-"), [sym("-"), sym("nslots"), sym("idx")], 1]]],
                    [
                        sym("if"),
                        [sym(">"), sym("tail"), 0],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("p"), [sym("+"), 16, [sym("shl"), sym("idx"), 3]]]],
                            [sym("i64->ptr"), [sym("+"), sym("src"), [sym("+"), 24, [sym("shl"), sym("idx"), 3]]]],
                            [sym("shl"), sym("tail"), 3]
                        ]
                    ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_remove",
            [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("nbmap"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5]],
                    [
                        sym("old_totb"),
                        sym("i64"),
                        [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 0], 8]
                    ],
                    [sym("new_totb"), sym("i64"), [sym("-"), sym("old_totb"), 8]],
                    [sym("cur"), sym("i64"), [sym("hp-get")]],
                    [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("new_totb")]]
                ],
                [
                    sym("if"),
                    [sym("u<="), sym("nxt"), [sym("hl-get")]],
                    [
                        sym("progn"),
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [
                                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]],
                                [sym("pre_b"), sym("i64"), [sym("shl"), sym("idx"), 3]]
                            ],
                            [sym("store"), sym("i64"), sym("dp"), 0, [sym("or"), [sym("shl"), sym("new_totb"), 8], 232]],
                            [sym("store"), sym("i64"), sym("dp"), 8, sym("nbmap")],
                            [
                                sym("if"),
                                [sym(">"), sym("pre_b"), 0],
                                [
                                    sym("if"),
                                    [sym("u>="), sym("pre_b"), 64],
                                    [sym("memcpy"), [sym("ptr+"), sym("dp"), 16], [sym("ptr+"), sym("sp"), 16], sym("pre_b")],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("pre_b"), 16],
                                        [
                                            sym("let"),
                                            [
                                                [sym("dpre"), sym("ptr"), [sym("ptr+"), sym("dp"), 16]],
                                                [sym("spre"), sym("ptr"), [sym("ptr+"), sym("sp"), 16]],
                                                [sym("end"), sym("i64"), [sym("-"), sym("pre_b"), 16]],
                                                [sym("off"), sym("i64"), 0]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("dpre"),
                                                sym("end"),
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("spre"), sym("end")]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("off"), sym("end")],
                                                [
                                                    sym("vstore"),
                                                    [sym("vec"), sym("i8"), 16],
                                                    sym("dpre"),
                                                    sym("off"),
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("spre"), sym("off")]
                                                ],
                                                [sym("set!"), sym("off"), [sym("+"), sym("off"), 16]]
                                            ]
                                        ],
                                        [sym("store"), sym("i64"), sym("dp"), 16, [sym("load"), sym("i64"), sym("sp"), 16]]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("tail_b"), sym("i64"), [sym("-"), [sym("-"), sym("new_totb"), 16], sym("pre_b")]]],
                                [
                                    sym("if"),
                                    [sym(">"), sym("tail_b"), 0],
                                    [
                                        sym("if"),
                                        [sym("u>="), sym("tail_b"), 64],
                                        [
                                            sym("memcpy"),
                                            [sym("ptr+"), sym("dp"), [sym("+"), 16, sym("pre_b")]],
                                            [sym("ptr+"), sym("sp"), [sym("+"), 24, sym("pre_b")]],
                                            sym("tail_b")
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">="), sym("tail_b"), 16],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("dtail"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 16, sym("pre_b")]]],
                                                    [sym("stail"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 24, sym("pre_b")]]],
                                                    [sym("end"), sym("i64"), [sym("-"), sym("tail_b"), 16]],
                                                    [sym("off"), sym("i64"), 0]
                                                ],
                                                [
                                                    sym("vstore"),
                                                    [sym("vec"), sym("i8"), 16],
                                                    sym("dtail"),
                                                    sym("end"),
                                                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("stail"), sym("end")]
                                                ],
                                                [
                                                    sym("while"),
                                                    [sym("<"), sym("off"), sym("end")],
                                                    [
                                                        sym("vstore"),
                                                        [sym("vec"), sym("i8"), 16],
                                                        sym("dtail"),
                                                        sym("off"),
                                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("stail"), sym("off")]
                                                    ],
                                                    [sym("set!"), sym("off"), [sym("+"), sym("off"), 16]]
                                                ]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                sym("dp"),
                                                [sym("+"), 16, sym("pre_b")],
                                                [sym("load"), sym("i64"), sym("sp"), [sym("+"), 24, sym("pre_b")]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_hnode_remove_slow", sym("hn"), sym("idx"), sym("nbmap")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_merge2",
            [
                [sym("p0"), sym("val")],
                [sym("p1"), sym("val")],
                [sym("h0_rem"), sym("i64")],
                [sym("h1_rem"), sym("i64")],
                [sym("depth"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym(">="), sym("depth"), 65],
                [sym("tailcall"), "rt_w1d_hnode_mk2", 4294967296, sym("p0"), sym("p1")]
            ],
            [
                sym("let*"),
                [
                    [sym("i0"), sym("i64"), [sym("and"), sym("h0_rem"), 31]],
                    [sym("i1"), sym("i64"), [sym("and"), sym("h1_rem"), 31]],
                    [
                        sym("b0"),
                        sym("i64"),
                        [
                            sym("zext"),
                            sym("i64"),
                            [
                                sym("loadx"),
                                sym("i32"),
                                [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]],
                                sym("i0"),
                                4,
                                0
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("i0"), sym("i1")],
                    [
                        sym("let"),
                        [
                            [
                                sym("sub"),
                                sym("val"),
                                [
                                    sym("call"),
                                    "rt_w1d_hnode_merge2",
                                    sym("p0"),
                                    sym("p1"),
                                    [sym("shr"), sym("h0_rem"), 5],
                                    [sym("shr"), sym("h1_rem"), 5],
                                    [sym("+"), sym("depth"), 5]
                                ]
                            ]
                        ],
                        [sym("tailcall"), "rt_w1d_hnode_mk1", sym("b0"), sym("sub")]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("b1"),
                            sym("i64"),
                            [
                                sym("zext"),
                                sym("i64"),
                                [
                                    sym("loadx"),
                                    sym("i32"),
                                    [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]],
                                    sym("i1"),
                                    4,
                                    0
                                ]
                            ]
                        ],
                        [sym("bm"), sym("i64"), [sym("or"), sym("b0"), sym("b1")]]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("i0"), sym("i1")],
                        [sym("tailcall"), "rt_w1d_hnode_mk2", sym("bm"), sym("p0"), sym("p1")],
                        [sym("tailcall"), "rt_w1d_hnode_mk2", sym("bm"), sym("p1"), sym("p0")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_id_coll",
            [[sym("hn"), sym("val")], [sym("kw"), sym("i64")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("ns"),
                        sym("i64"),
                        [
                            sym("shr"),
                            [
                                sym("-"),
                                [
                                    sym("shr"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]], 0],
                                    8
                                ],
                                16
                            ],
                            3
                        ]
                    ],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("ns")],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("and"), sym("i"), 63], 63],
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                        ],
                        [sym("call-void"), "rt_w1d_sb_charge", 1]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("pr"),
                                sym("val"),
                                [
                                    sym("loadx"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 8]], sym("kw")],
                            [
                                sym("if"),
                                [sym("=="), sym("mode"), 1],
                                [sym("ret"), [sym("load"), sym("val"), sym("pp"), 16]],
                                [sym("if"), [sym("=="), sym("mode"), 2], [sym("ret"), [sym("true")]], [sym("ret"), sym("pr")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0], [sym("i64->val"), 0], [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_str_leaf_slow",
            [[sym("el"), sym("val")], [sym("k"), sym("val")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("pkw"),
                        sym("i64"),
                        [
                            sym("val->i64"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el")], 1]], 8]
                        ]
                    ],
                    [sym("ko"), sym("i64"), [sym("-"), [sym("val->i64"), sym("k")], 2]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ko")], 8]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("pkw"), 7], 2],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6], sym("slen")]
                    ],
                    [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0], [sym("i64->val"), 0], [None]]]
                ],
                [
                    sym("let"),
                    [[sym("po"), sym("i64"), [sym("-"), sym("pkw"), 2]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("call"), "rt_w1d_eq_bytes", [sym("+"), sym("po"), 16], [sym("+"), sym("ko"), 16], sym("slen")],
                                0
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("mode"), 1],
                                [
                                    sym("ret"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el")], 1]], 16]
                                ],
                                [sym("if"), [sym("=="), sym("mode"), 2], [sym("ret"), [sym("true")]], [sym("ret"), sym("el")]]
                            ],
                            [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0], [sym("i64->val"), 0], [None]]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("call"),
                                "rt_w1d_eq_bytes_raw",
                                [sym("+"), sym("po"), 16],
                                sym("slen"),
                                [sym("+"), sym("ko"), 16],
                                sym("slen")
                            ],
                            0
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("mode"), 1],
                            [
                                sym("ret"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el")], 1]], 16]
                            ],
                            [sym("if"), [sym("=="), sym("mode"), 2], [sym("ret"), [sym("true")]], [sym("ret"), sym("el")]]
                        ]
                    ],
                    [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0], [sym("i64->val"), 0], [None]]]
                ]
            ]
        ]
    ]

# Part 6 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_map_str_coll` .. `rt_w1d_map_str_leaf_get` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_06():
    return [
        [
            sym("routine"),
            "rt_w1d_map_str_coll",
            [[sym("hn"), sym("val")], [sym("k"), sym("val")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("ns"),
                        sym("i64"),
                        [
                            sym("shr"),
                            [
                                sym("-"),
                                [
                                    sym("shr"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]], 0],
                                    8
                                ],
                                16
                            ],
                            3
                        ]
                    ],
                    [
                        sym("slen"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("k")], 2]], 8]
                    ],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("ns")],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), [sym("and"), sym("i"), 63], 63],
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                        ],
                        [sym("call-void"), "rt_w1d_sb_charge", 1]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("pr"),
                                sym("val"),
                                [
                                    sym("loadx"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            [
                                sym("pkw"),
                                sym("i64"),
                                [
                                    sym("val->i64"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1]], 8]
                                ]
                            ],
                            [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("pkw"), sym("kw")],
                            [
                                sym("if"),
                                [sym("=="), sym("mode"), 1],
                                [
                                    sym("ret"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1]], 16]
                                ],
                                [sym("if"), [sym("=="), sym("mode"), 2], [sym("ret"), [sym("true")]], [sym("ret"), sym("pr")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("and"), sym("pkw"), 7], 2],
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("pkw"), 2]], 8], sym("slen")]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("ko"), sym("i64"), [sym("-"), sym("kw"), 2]],
                                    [
                                        sym("eq"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                            [
                                                sym("call"),
                                                "rt_w1d_eq_bytes",
                                                [sym("+"), [sym("-"), sym("pkw"), 2], 16],
                                                [sym("+"), sym("ko"), 16],
                                                sym("slen")
                                            ],
                                            [
                                                sym("call"),
                                                "rt_w1d_eq_bytes_raw",
                                                [sym("+"), [sym("-"), sym("pkw"), 2], 16],
                                                sym("slen"),
                                                [sym("+"), sym("ko"), 16],
                                                sym("slen")
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("eq"), 0],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("mode"), 1],
                                        [
                                            sym("ret"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1]], 16]
                                        ],
                                        [sym("if"), [sym("=="), sym("mode"), 2], [sym("ret"), [sym("true")]], [sym("ret"), sym("pr")]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0], [sym("i64->val"), 0], [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_find_slow_eq",
            [
                [sym("root"), sym("val")],
                [sym("k"), sym("val")],
                [sym("mode"), sym("i64")],
                [sym("rem"), sym("i64")],
                [sym("slim"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cur"), sym("val"), sym("root")],
                    [sym("h_full"), sym("i64"), [sym("call"), "rt_val_hash", sym("k")]],
                    [sym("h"), sym("i64"), sym("h_full")]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let*"),
                        [
                            [sym("cp_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cur")], 5]],
                            [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cp_i")]],
                            [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("ns"),
                                        sym("i64"),
                                        [sym("shr"), [sym("-"), [sym("shr"), [sym("load"), sym("i64"), sym("cp"), 0], 8], 16], 3]
                                    ],
                                    [sym("i"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("ns")],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("=="), [sym("and"), sym("i"), 63], 63],
                                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2]
                                        ],
                                        [sym("call-void"), "rt_w1d_sb_charge", 1]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("pr"),
                                                sym("val"),
                                                [
                                                    sym("loadx"),
                                                    sym("val"),
                                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 5]],
                                                    sym("i"),
                                                    8,
                                                    16
                                                ]
                                            ],
                                            [
                                                sym("pk"),
                                                sym("val"),
                                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1]], 8]
                                            ],
                                            [
                                                sym("eq"),
                                                sym("i64"),
                                                [sym("call"), "rt_w1d_key_eq_rem", sym("pk"), sym("k"), sym("rem"), sym("slim")]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("eq"), 1],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("mode"), 1],
                                                [
                                                    sym("ret"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1]], 16]
                                                ],
                                                [sym("if"), [sym("=="), sym("mode"), 2], [sym("ret"), [sym("true")]], [sym("ret"), sym("pr")]]
                                            ]
                                        ],
                                        [sym("if"), [sym("=="), sym("eq"), 2], [sym("ret"), [sym("i64->val"), 2]]]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0], [sym("i64->val"), 0], [None]]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("bit"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("loadx"),
                                            sym("i32"),
                                            [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]],
                                            [sym("and"), sym("h"), 31],
                                            4,
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                                [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0], [sym("i64->val"), 0], [None]]]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                    [sym("el"), sym("val"), [sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8, 16]],
                                    [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("ew"), 7], 1],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("pk"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ew"), 1]], 8]],
                                            [
                                                sym("eq"),
                                                sym("i64"),
                                                [sym("call"), "rt_w1d_key_eq_rem", sym("pk"), sym("k"), [sym("or"), sym("rem"), 1], sym("slim")]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("eq"), 1],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("mode"), 1],
                                                [
                                                    sym("ret"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el")], 1]], 16]
                                                ],
                                                [sym("if"), [sym("=="), sym("mode"), 2], [sym("ret"), [sym("true")]], [sym("ret"), sym("el")]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("eq"), 2],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("call"), "rt_val_hash", sym("pk")], sym("h_full")],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("and"), sym("rem"), 1], 0],
                                                    [sym("ret"), [sym("i64->val"), 2]],
                                                    [sym("call-void"), "rt_err_depth"]
                                                ]
                                            ]
                                        ],
                                        [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0], [sym("i64->val"), 0], [None]]]
                                    ]
                                ],
                                [sym("set!"), sym("cur"), sym("el")],
                                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0], [sym("i64->val"), 0], [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_find_slow",
            [[sym("root"), sym("val")], [sym("k"), sym("val")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_w1d_map_find_slow_eq", sym("root"), sym("k"), sym("mode"), 1024, -1]
        ],
        [
            sym("routine"),
            "rt_w1d_map_str_leaf_get",
            [[sym("el"), sym("val")], [sym("k"), sym("val")], [sym("pkw"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]],
                    [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7], 2], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6], sym("slen")],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("slen"), 8],
                        [
                            sym("if"),
                            [sym("<="), sym("slen"), 16],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("eq"),
                                        sym("b1"),
                                        [
                                            sym("=="),
                                            [
                                                sym("or"),
                                                [
                                                    sym("xor"),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                                ],
                                                [
                                                    sym("xor"),
                                                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 6],
                                                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6]
                                                ]
                                            ],
                                            0
                                        ]
                                    ],
                                    [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                ],
                                [sym("ret"), [sym("select"), sym("eq"), sym("v"), [None]]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("d0"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                            ],
                                            [
                                                sym("xor"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 22],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("d1"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, -2],
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, -2]
                                            ],
                                            [
                                                sym("xor"),
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 6],
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6]
                                            ]
                                        ]
                                    ],
                                    [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                ],
                                [sym("ret"), [sym("select"), [sym("=="), [sym("or"), sym("d0"), sym("d1")], 0], sym("v"), [None]]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("slen"), 4],
                        [
                            sym("let"),
                            [
                                [
                                    sym("eq"),
                                    sym("b1"),
                                    [
                                        sym("=="),
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]]
                                            ],
                                            [
                                                sym("xor"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 10]
                                                ],
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 10]
                                                ]
                                            ]
                                        ],
                                        0
                                    ]
                                ],
                                [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                            ],
                            [sym("ret"), [sym("select"), sym("eq"), sym("v"), [None]]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("slen"), 0],
                        [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("mid"), sym("i64"), [sym("shr"), sym("slen"), 1]],
                            [
                                sym("d"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [
                                        sym("xor"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14]],
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]]
                                    ],
                                    [
                                        sym("or"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 13]
                                            ],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]
                                            ]
                                        ],
                                        [
                                            sym("xor"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("mid"), 1, 14]
                                            ],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("mid"), 1, 14]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                        ],
                        [sym("ret"), [sym("select"), [sym("=="), sym("d"), 0], sym("v"), [None]]]
                    ]
                ]
            ]
        ]
    ]

# Part 7 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_map_str_leaf_has` .. `rt_w1d_map_str_long` (4 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_07():
    return [
        [
            sym("routine"),
            "rt_w1d_map_str_leaf_has",
            [[sym("k"), sym("val")], [sym("pkw"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7], 2], [sym("ret"), [None]]],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6], sym("slen")],
                        [sym("ret"), [None]]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("slen"), 8],
                        [
                            sym("if"),
                            [sym("<="), sym("slen"), 16],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("eq"),
                                        sym("b1"),
                                        [
                                            sym("=="),
                                            [
                                                sym("or"),
                                                [
                                                    sym("xor"),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                                ],
                                                [
                                                    sym("xor"),
                                                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 6],
                                                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6]
                                                ]
                                            ],
                                            0
                                        ]
                                    ]
                                ],
                                [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [None]]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("d0"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                            ],
                                            [
                                                sym("xor"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 22],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("d1"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, -2],
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, -2]
                                            ],
                                            [
                                                sym("xor"),
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 6],
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("ret"),
                                    [sym("select"), [sym("=="), [sym("or"), sym("d0"), sym("d1")], 0], [sym("true")], [None]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("slen"), 4],
                        [
                            sym("let"),
                            [
                                [
                                    sym("eq"),
                                    sym("b1"),
                                    [
                                        sym("=="),
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]]
                                            ],
                                            [
                                                sym("xor"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 10]
                                                ],
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 10]
                                                ]
                                            ]
                                        ],
                                        0
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [None]]]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("slen"), 0], [sym("ret"), [sym("true")]]],
                    [
                        sym("let*"),
                        [
                            [sym("mid"), sym("i64"), [sym("shr"), sym("slen"), 1]],
                            [
                                sym("d"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [
                                        sym("xor"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14]],
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]]
                                    ],
                                    [
                                        sym("or"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 13]
                                            ],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]
                                            ]
                                        ],
                                        [
                                            sym("xor"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("mid"), 1, 14]
                                            ],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("mid"), 1, 14]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), [sym("select"), [sym("=="), sym("d"), 0], [sym("true")], [None]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_str_leaf_pair",
            [[sym("el"), sym("val")], [sym("k"), sym("val")], [sym("pkw"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]],
                    [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7], 2], [sym("ret"), [sym("i64->val"), 0]]],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6], sym("slen")],
                        [sym("ret"), [sym("i64->val"), 0]]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("slen"), 8],
                        [
                            sym("if"),
                            [sym("<="), sym("slen"), 16],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("eq"),
                                        sym("b1"),
                                        [
                                            sym("=="),
                                            [
                                                sym("or"),
                                                [
                                                    sym("xor"),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                                ],
                                                [
                                                    sym("xor"),
                                                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 6],
                                                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6]
                                                ]
                                            ],
                                            0
                                        ]
                                    ]
                                ],
                                [sym("ret"), [sym("select"), sym("eq"), [sym("i64->val"), sym("ew")], [sym("i64->val"), 0]]]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("d0"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                            ],
                                            [
                                                sym("xor"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 22],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("d1"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, -2],
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, -2]
                                            ],
                                            [
                                                sym("xor"),
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 6],
                                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("ret"),
                                    [
                                        sym("select"),
                                        [sym("=="), [sym("or"), sym("d0"), sym("d1")], 0],
                                        [sym("i64->val"), sym("ew")],
                                        [sym("i64->val"), 0]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("slen"), 4],
                        [
                            sym("let"),
                            [
                                [
                                    sym("eq"),
                                    sym("b1"),
                                    [
                                        sym("=="),
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]]
                                            ],
                                            [
                                                sym("xor"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 10]
                                                ],
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 10]
                                                ]
                                            ]
                                        ],
                                        0
                                    ]
                                ]
                            ],
                            [sym("ret"), [sym("select"), sym("eq"), [sym("i64->val"), sym("ew")], [sym("i64->val"), 0]]]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("slen"), 0], [sym("ret"), [sym("i64->val"), sym("ew")]]],
                    [
                        sym("let*"),
                        [
                            [sym("mid"), sym("i64"), [sym("shr"), sym("slen"), 1]],
                            [
                                sym("d"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [
                                        sym("xor"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14]],
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]]
                                    ],
                                    [
                                        sym("or"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1, 13]
                                            ],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]
                                            ]
                                        ],
                                        [
                                            sym("xor"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("mid"), 1, 14]
                                            ],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("mid"), 1, 14]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("ret"),
                            [sym("select"), [sym("=="), sym("d"), 0], [sym("i64->val"), sym("ew")], [sym("i64->val"), 0]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_str_probe_h",
            [
                [sym("root"), sym("val")],
                [sym("k"), sym("val")],
                [sym("h_in"), sym("i64")],
                [sym("mode"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cur_w"), sym("i64"), [sym("val->i64"), sym("root")]],
                    [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                    [sym("h"), sym("i64"), sym("h_in")],
                    [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                ],
                [
                    sym("while"),
                    [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                    [
                        sym("let"),
                        [
                            [
                                sym("ew"),
                                sym("i64"),
                                [
                                    sym("val->i64"),
                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31], 8, 11]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("ew"), 4], 0],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                    sym("kw")
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("mode"), 1],
                                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]],
                                    [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 2], [sym("true")], [sym("i64->val"), sym("ew")]]]
                                ],
                                [sym("tailcall"), "rt_w1d_map_str_leaf_slow", [sym("i64->val"), sym("ew")], sym("k"), sym("mode")]
                            ]
                        ],
                        [sym("set!"), sym("cur_w"), sym("ew")],
                        [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                        [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let"),
                            [
                                [
                                    sym("bit"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                    [sym("tailcall"), "rt_w1d_map_str_coll", [sym("i64->val"), sym("cur_w")], sym("k"), sym("mode")],
                                    [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0], [sym("i64->val"), 0], [None]]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                    [
                                        sym("ew"),
                                        sym("i64"),
                                        [
                                            sym("val->i64"),
                                            [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                            sym("kw")
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("mode"), 1],
                                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]],
                                            [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 2], [sym("true")], [sym("i64->val"), sym("ew")]]]
                                        ],
                                        [sym("tailcall"), "rt_w1d_map_str_leaf_slow", [sym("i64->val"), sym("ew")], sym("k"), sym("mode")]
                                    ]
                                ],
                                [sym("set!"), sym("cur_w"), sym("ew")],
                                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0], [sym("i64->val"), 0], [None]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_str_long",
            [[sym("root"), sym("val")], [sym("k"), sym("val")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                    [
                        sym("h"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_w1d_hash_bytes",
                            [sym("+"), sym("kw"), 14],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1d_map_str_probe_h", sym("root"), sym("k"), sym("h"), sym("mode")]
            ]
        ]
    ]

# Part 8 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_map_get_str`, verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_08():
    return [
        [
            sym("routine"),
            "rt_w1d_map_get_str",
            [[sym("root"), sym("val")], [sym("k"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_w1d_map_find_slow", sym("root"), sym("k"), 1]
            ],
            [
                sym("let*"),
                [
                    [sym("rw"), sym("i64"), [sym("val->i64"), sym("root")]],
                    [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]
                ],
                [
                    sym("if"),
                    [sym("u>"), sym("slen"), 32],
                    [
                        sym("tailcall"),
                        "rt_w1d_map_str_long",
                        [sym("i64->val"), sym("rw")],
                        [sym("i64->val"), sym("kw")],
                        1
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                        [
                            sym("seed"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                        ],
                        [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("slen")], -1800455987208640293]],
                        [sym("h"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("slen"), 8],
                        [
                            sym("if"),
                            [sym("<="), sym("slen"), 16],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("a"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14], sym("seed")]
                                    ],
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [sym("xor"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6], sym("sn")]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("a0"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14], sym("seed")]
                                    ],
                                    [
                                        sym("b0"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22], sym("sn")]
                                    ],
                                    [
                                        sym("h0"),
                                        sym("i64"),
                                        [sym("xor"), [sym("*"), sym("a0"), sym("b0")], [sym("umulh"), sym("a0"), sym("b0")]]
                                    ],
                                    [
                                        sym("a1"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, -2],
                                            sym("h0")
                                        ]
                                    ],
                                    [
                                        sym("b1"),
                                        sym("i64"),
                                        [sym("xor"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6], sym("sn")]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("a1"), sym("b1")], [sym("umulh"), sym("a1"), sym("b1")]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("slen"), 4],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("a"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]],
                                            sym("seed")
                                        ]
                                    ],
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 10]
                                            ],
                                            sym("sn")
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("slen"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("w"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]],
                                                [
                                                    sym("or"),
                                                    [
                                                        sym("shl"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("slen"), 1], 1, 14]
                                                        ],
                                                        8
                                                    ],
                                                    [
                                                        sym("shl"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]
                                                        ],
                                                        16
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("a"), sym("i64"), [sym("xor"), sym("w"), sym("seed")]]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("h"),
                                        [sym("xor"), [sym("*"), sym("a"), sym("sn")], [sym("umulh"), sym("a"), sym("sn")]]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("seed"), sym("sn")], [sym("umulh"), sym("seed"), sym("sn")]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("cur_w"), sym("i64"), sym("rw")],
                            [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                            [
                                sym("while"),
                                [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("ew"),
                                            sym("i64"),
                                            [
                                                sym("val->i64"),
                                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31], 8, 11]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("pkw"),
                                                    sym("i64"),
                                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("pkw"), sym("kw")],
                                                [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]],
                                                [
                                                    sym("tailcall"),
                                                    "rt_w1d_map_str_leaf_get",
                                                    [sym("i64->val"), sym("ew")],
                                                    [sym("i64->val"), sym("kw")],
                                                    sym("pkw")
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("cur_w"), sym("ew")],
                                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("bit"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                    ]
                                ],
                                [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0], [sym("ret"), [None]]],
                                [
                                    sym("let*"),
                                    [
                                        [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                        [
                                            sym("ew"),
                                            sym("i64"),
                                            [
                                                sym("val->i64"),
                                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("ew"), 4], 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("cur_w"), sym("ew")],
                                            [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                            [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("pkw"),
                                                    sym("i64"),
                                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("pkw"), sym("kw")],
                                                [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                            ],
                                            [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7], 2], [sym("ret"), [None]]],
                                            [
                                                sym("let"),
                                                [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                                    [sym("ret"), [None]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("u>"), sym("kl"), 16],
                                                    [
                                                        sym("tailcall"),
                                                        "rt_w1d_map_str_leaf_get",
                                                        [sym("i64->val"), sym("ew")],
                                                        [sym("i64->val"), sym("kw")],
                                                        sym("pkw")
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym(">="), sym("kl"), 8],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("eq"),
                                                                sym("b1"),
                                                                [
                                                                    sym("=="),
                                                                    [
                                                                        sym("or"),
                                                                        [
                                                                            sym("xor"),
                                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                                                        ],
                                                                        [
                                                                            sym("xor"),
                                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                                        ]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        [
                                                            sym("ret"),
                                                            [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15], [None]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym(">="), sym("kl"), 4],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("eq"),
                                                                sym("b1"),
                                                                [
                                                                    sym("=="),
                                                                    [
                                                                        sym("or"),
                                                                        [
                                                                            sym("xor"),
                                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]]
                                                                        ],
                                                                        [
                                                                            sym("xor"),
                                                                            [
                                                                                sym("zext"),
                                                                                sym("i64"),
                                                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                                            ],
                                                                            [
                                                                                sym("zext"),
                                                                                sym("i64"),
                                                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        [
                                                            sym("ret"),
                                                            [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15], [None]]
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("kl"), 0],
                                                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                                ],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("d"),
                                                            sym("i64"),
                                                            [
                                                                sym("or"),
                                                                [
                                                                    sym("xor"),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]]
                                                                ],
                                                                [
                                                                    sym("or"),
                                                                    [
                                                                        sym("xor"),
                                                                        [
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                                        ],
                                                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]]
                                                                    ],
                                                                    [
                                                                        sym("xor"),
                                                                        [
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                                        ],
                                                                        [
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("ret"),
                                                        [
                                                            sym("select"),
                                                            [sym("=="), sym("d"), 0],
                                                            [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15],
                                                            [None]
                                                        ]
                                                    ]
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
                                [
                                    [
                                        sym("bit"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                        [
                                            sym("tailcall"),
                                            "rt_w1d_map_str_coll",
                                            [sym("i64->val"), sym("cur_w")],
                                            [sym("i64->val"), sym("kw")],
                                            1
                                        ],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                        [
                                            sym("ew"),
                                            sym("i64"),
                                            [
                                                sym("val->i64"),
                                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                        [sym("progn"), [sym("set!"), sym("cur_w"), sym("ew")], [sym("break")]]
                                    ],
                                    [sym("set!"), sym("cur_w"), sym("ew")],
                                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("pkw"),
                                    sym("i64"),
                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 7]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("pkw"), sym("kw")],
                                [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15]]
                            ],
                            [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7], 2], [sym("ret"), [None]]],
                            [
                                sym("let"),
                                [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                    [sym("ret"), [None]]
                                ],
                                [
                                    sym("if"),
                                    [sym("u>"), sym("kl"), 16],
                                    [
                                        sym("tailcall"),
                                        "rt_w1d_map_str_leaf_get",
                                        [sym("i64->val"), sym("cur_w")],
                                        [sym("i64->val"), sym("kw")],
                                        sym("pkw")
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("kl"), 8],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("eq"),
                                                sym("b1"),
                                                [
                                                    sym("=="),
                                                    [
                                                        sym("or"),
                                                        [
                                                            sym("xor"),
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                                        ],
                                                        [
                                                            sym("xor"),
                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                        ]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("ret"),
                                            [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15], [None]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("kl"), 4],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("eq"),
                                                sym("b1"),
                                                [
                                                    sym("=="),
                                                    [
                                                        sym("or"),
                                                        [
                                                            sym("xor"),
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]]
                                                        ],
                                                        [
                                                            sym("xor"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                            ],
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                            ]
                                                        ]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("ret"),
                                            [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15], [None]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("kl"), 0],
                                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("d"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [
                                                    sym("xor"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]]
                                                ],
                                                [
                                                    sym("or"),
                                                    [
                                                        sym("xor"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                        ],
                                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]]
                                                    ],
                                                    [
                                                        sym("xor"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                        ],
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("ret"),
                                        [
                                            sym("select"),
                                            [sym("=="), sym("d"), 0],
                                            [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15],
                                            [None]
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

# Part 9 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_map_has_str`, verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_09():
    return [
        [
            sym("routine"),
            "rt_w1d_map_has_str",
            [[sym("root"), sym("val")], [sym("k"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_w1d_map_find_slow", sym("root"), sym("k"), 2]
            ],
            [
                sym("let*"),
                [
                    [sym("rw"), sym("i64"), [sym("val->i64"), sym("root")]],
                    [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]
                ],
                [
                    sym("if"),
                    [sym("u>"), sym("slen"), 32],
                    [
                        sym("tailcall"),
                        "rt_w1d_map_str_long",
                        [sym("i64->val"), sym("rw")],
                        [sym("i64->val"), sym("kw")],
                        2
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]],
                        [
                            sym("seed"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                        ],
                        [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("slen")], -1800455987208640293]],
                        [sym("h"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("slen"), 8],
                        [
                            sym("if"),
                            [sym("<="), sym("slen"), 16],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("a"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14], sym("seed")]
                                    ],
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [sym("xor"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6], sym("sn")]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("a0"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14], sym("seed")]
                                    ],
                                    [
                                        sym("b0"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22], sym("sn")]
                                    ],
                                    [
                                        sym("h0"),
                                        sym("i64"),
                                        [sym("xor"), [sym("*"), sym("a0"), sym("b0")], [sym("umulh"), sym("a0"), sym("b0")]]
                                    ],
                                    [
                                        sym("a1"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, -2],
                                            sym("h0")
                                        ]
                                    ],
                                    [
                                        sym("b1"),
                                        sym("i64"),
                                        [sym("xor"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 6], sym("sn")]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("a1"), sym("b1")], [sym("umulh"), sym("a1"), sym("b1")]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("slen"), 4],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("a"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]],
                                            sym("seed")
                                        ]
                                    ],
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 10]
                                            ],
                                            sym("sn")
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("slen"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("w"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]],
                                                [
                                                    sym("or"),
                                                    [
                                                        sym("shl"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("slen"), 1], 1, 14]
                                                        ],
                                                        8
                                                    ],
                                                    [
                                                        sym("shl"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1, 13]
                                                        ],
                                                        16
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("a"), sym("i64"), [sym("xor"), sym("w"), sym("seed")]]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("h"),
                                        [sym("xor"), [sym("*"), sym("a"), sym("sn")], [sym("umulh"), sym("a"), sym("sn")]]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("seed"), sym("sn")], [sym("umulh"), sym("seed"), sym("sn")]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("cur_w"), sym("i64"), sym("rw")],
                            [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                            [
                                sym("while"),
                                [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("ew"),
                                            sym("i64"),
                                            [
                                                sym("val->i64"),
                                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31], 8, 11]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("pkw"),
                                                    sym("i64"),
                                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("pkw"), sym("kw")],
                                                [sym("ret"), [sym("true")]],
                                                [sym("tailcall"), "rt_w1d_map_str_leaf_has", [sym("i64->val"), sym("kw")], sym("pkw")]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("cur_w"), sym("ew")],
                                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("bit"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                    ]
                                ],
                                [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0], [sym("ret"), [None]]],
                                [
                                    sym("let*"),
                                    [
                                        [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                        [
                                            sym("ew"),
                                            sym("i64"),
                                            [
                                                sym("val->i64"),
                                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("ew"), 4], 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("cur_w"), sym("ew")],
                                            [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                            [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("pkw"),
                                                    sym("i64"),
                                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]]
                                                ]
                                            ],
                                            [sym("if"), [sym("=="), sym("pkw"), sym("kw")], [sym("ret"), [sym("true")]]],
                                            [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7], 2], [sym("ret"), [None]]],
                                            [
                                                sym("let"),
                                                [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]],
                                                [
                                                    sym("if"),
                                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                                    [sym("ret"), [None]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("u>"), sym("kl"), 16],
                                                    [sym("tailcall"), "rt_w1d_map_str_leaf_has", [sym("i64->val"), sym("kw")], sym("pkw")]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym(">="), sym("kl"), 8],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("eq"),
                                                                sym("b1"),
                                                                [
                                                                    sym("=="),
                                                                    [
                                                                        sym("or"),
                                                                        [
                                                                            sym("xor"),
                                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                                                        ],
                                                                        [
                                                                            sym("xor"),
                                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                                        ]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [None]]]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym(">="), sym("kl"), 4],
                                                    [
                                                        sym("let"),
                                                        [
                                                            [
                                                                sym("eq"),
                                                                sym("b1"),
                                                                [
                                                                    sym("=="),
                                                                    [
                                                                        sym("or"),
                                                                        [
                                                                            sym("xor"),
                                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]]
                                                                        ],
                                                                        [
                                                                            sym("xor"),
                                                                            [
                                                                                sym("zext"),
                                                                                sym("i64"),
                                                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                                            ],
                                                                            [
                                                                                sym("zext"),
                                                                                sym("i64"),
                                                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    0
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [None]]]
                                                    ]
                                                ],
                                                [sym("if"), [sym("=="), sym("kl"), 0], [sym("ret"), [sym("true")]]],
                                                [
                                                    sym("let"),
                                                    [
                                                        [
                                                            sym("d"),
                                                            sym("i64"),
                                                            [
                                                                sym("or"),
                                                                [
                                                                    sym("xor"),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]]
                                                                ],
                                                                [
                                                                    sym("or"),
                                                                    [
                                                                        sym("xor"),
                                                                        [
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                                        ],
                                                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]]
                                                                    ],
                                                                    [
                                                                        sym("xor"),
                                                                        [
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                                        ],
                                                                        [
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    [sym("ret"), [sym("select"), [sym("=="), sym("d"), 0], [sym("true")], [None]]]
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
                                [
                                    [
                                        sym("bit"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                        [
                                            sym("tailcall"),
                                            "rt_w1d_map_str_coll",
                                            [sym("i64->val"), sym("cur_w")],
                                            [sym("i64->val"), sym("kw")],
                                            2
                                        ],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                        [
                                            sym("ew"),
                                            sym("i64"),
                                            [
                                                sym("val->i64"),
                                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                        [sym("progn"), [sym("set!"), sym("cur_w"), sym("ew")], [sym("break")]]
                                    ],
                                    [sym("set!"), sym("cur_w"), sym("ew")],
                                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("pkw"),
                                    sym("i64"),
                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 7]]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("pkw"), sym("kw")], [sym("ret"), [sym("true")]]],
                            [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7], 2], [sym("ret"), [None]]],
                            [
                                sym("let"),
                                [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                    [sym("ret"), [None]]
                                ],
                                [
                                    sym("if"),
                                    [sym("u>"), sym("kl"), 16],
                                    [sym("tailcall"), "rt_w1d_map_str_leaf_has", [sym("i64->val"), sym("kw")], sym("pkw")]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("kl"), 8],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("eq"),
                                                sym("b1"),
                                                [
                                                    sym("=="),
                                                    [
                                                        sym("or"),
                                                        [
                                                            sym("xor"),
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                                        ],
                                                        [
                                                            sym("xor"),
                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                        ]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [None]]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">="), sym("kl"), 4],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("eq"),
                                                sym("b1"),
                                                [
                                                    sym("=="),
                                                    [
                                                        sym("or"),
                                                        [
                                                            sym("xor"),
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]]
                                                        ],
                                                        [
                                                            sym("xor"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                            ],
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                            ]
                                                        ]
                                                    ],
                                                    0
                                                ]
                                            ]
                                        ],
                                        [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [None]]]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("kl"), 0], [sym("ret"), [sym("true")]]],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("d"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [
                                                    sym("xor"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]]
                                                ],
                                                [
                                                    sym("or"),
                                                    [
                                                        sym("xor"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                        ],
                                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]]
                                                    ],
                                                    [
                                                        sym("xor"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                        ],
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("ret"), [sym("select"), [sym("=="), sym("d"), 0], [sym("true")], [None]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 10 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_map_find_str` .. `rt_w1d_map_find_pair` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_10():
    return [
        [
            sym("routine"),
            "rt_w1d_map_find_str",
            [[sym("root"), sym("val")], [sym("k"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_w1d_map_find_slow", sym("root"), sym("k"), 0]
            ],
            [
                sym("let*"),
                [
                    [sym("rw"), sym("i64"), [sym("val->i64"), sym("root")]],
                    [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]
                ],
                [
                    sym("if"),
                    [sym("u>"), sym("slen"), 32],
                    [
                        sym("tailcall"),
                        "rt_w1d_map_str_long",
                        [sym("i64->val"), sym("rw")],
                        [sym("i64->val"), sym("kw")],
                        0
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("seed"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                        ],
                        [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("slen")], -1800455987208640293]],
                        [sym("h"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("slen"), 8],
                        [
                            sym("if"),
                            [sym("<="), sym("slen"), 16],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("a"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14], sym("seed")]
                                    ],
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("kw"), sym("slen")]], 6],
                                            sym("sn")
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("a0"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14], sym("seed")]
                                    ],
                                    [
                                        sym("b0"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22], sym("sn")]
                                    ],
                                    [
                                        sym("h0"),
                                        sym("i64"),
                                        [sym("xor"), [sym("*"), sym("a0"), sym("b0")], [sym("umulh"), sym("a0"), sym("b0")]]
                                    ],
                                    [
                                        sym("a1"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("kw"), sym("slen")]], -2],
                                            sym("h0")
                                        ]
                                    ],
                                    [
                                        sym("b1"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("kw"), sym("slen")]], 6],
                                            sym("sn")
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("a1"), sym("b1")], [sym("umulh"), sym("a1"), sym("b1")]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("slen"), 4],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("a"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]],
                                            sym("seed")
                                        ]
                                    ],
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [
                                            sym("xor"),
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("kw"), sym("slen")]], 10]
                                            ],
                                            sym("sn")
                                        ]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("slen"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("w"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]],
                                                [
                                                    sym("or"),
                                                    [
                                                        sym("shl"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("kw"), [sym("shr"), sym("slen"), 1]]], 14]
                                                        ],
                                                        8
                                                    ],
                                                    [
                                                        sym("shl"),
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("kw"), sym("slen")]], 13]
                                                        ],
                                                        16
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("a"), sym("i64"), [sym("xor"), sym("w"), sym("seed")]]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("h"),
                                        [sym("xor"), [sym("*"), sym("a"), sym("sn")], [sym("umulh"), sym("a"), sym("sn")]]
                                    ]
                                ],
                                [
                                    sym("set!"),
                                    sym("h"),
                                    [sym("xor"), [sym("*"), sym("seed"), sym("sn")], [sym("umulh"), sym("seed"), sym("sn")]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("cur_w"), sym("i64"), sym("rw")],
                            [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                        ],
                        [
                            sym("while"),
                            [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ew"),
                                        sym("i64"),
                                        [
                                            sym("val->i64"),
                                            [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31], 8, 11]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("pkw"),
                                                sym("i64"),
                                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("pkw"), sym("kw")],
                                            [sym("ret"), [sym("i64->val"), sym("ew")]],
                                            [
                                                sym("tailcall"),
                                                "rt_w1d_map_str_leaf_pair",
                                                [sym("i64->val"), sym("ew")],
                                                [sym("i64->val"), sym("kw")],
                                                sym("pkw")
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("cur_w"), sym("ew")],
                                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
                            [
                                sym("while"),
                                [sym("=="), 1, 1],
                                [
                                    sym("let*"),
                                    [
                                        [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cur_w")]],
                                        [
                                            sym("bit"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                            [
                                                sym("tailcall"),
                                                "rt_w1d_map_str_coll",
                                                [sym("i64->val"), sym("cur_w")],
                                                [sym("i64->val"), sym("kw")],
                                                0
                                            ],
                                            [sym("ret"), [sym("i64->val"), 0]]
                                        ]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                            [
                                                sym("ew"),
                                                sym("i64"),
                                                [sym("val->i64"), [sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8, 11]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("pkw"),
                                                        sym("i64"),
                                                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]]
                                                    ]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("pkw"), sym("kw")],
                                                    [sym("ret"), [sym("i64->val"), sym("ew")]],
                                                    [
                                                        sym("tailcall"),
                                                        "rt_w1d_map_str_leaf_pair",
                                                        [sym("i64->val"), sym("ew")],
                                                        [sym("i64->val"), sym("kw")],
                                                        sym("pkw")
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("cur_w"), sym("ew")],
                                        [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                        [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), 0]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_find_pair",
            [[sym("m"), sym("val")], [sym("k"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("cur_w"),
                        sym("i64"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11]]
                    ]
                ],
                [sym("if"), [sym("=="), sym("cur_w"), 7], [sym("ret"), [sym("i64->val"), 0]]],
                [
                    sym("let*"),
                    [
                        [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                        [sym("tg"), sym("i64"), [sym("and"), sym("kw"), 7]],
                        [sym("h"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tg"), 3],
                        [sym("set!"), sym("h"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13]],
                        [
                            sym("if"),
                            [sym("u<="), [sym("and"), [sym("+"), sym("kw"), 1], 7], 1],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("seed"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                                    ],
                                    [sym("x"), sym("i64"), [sym("xor"), sym("kw"), sym("seed")]],
                                    [
                                        sym("y"),
                                        sym("i64"),
                                        [sym("*"), [sym("xor"), sym("x"), [sym("shr"), sym("x"), 30]], -4658895280553007687]
                                    ],
                                    [
                                        sym("z"),
                                        sym("i64"),
                                        [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27]], -7723592293110705685]
                                    ]
                                ],
                                [sym("set!"), sym("h"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tg"), 2],
                                [sym("tailcall"), "rt_w1d_map_find_str", [sym("i64->val"), sym("cur_w")], sym("k")],
                                [sym("tailcall"), "rt_w1d_map_find_slow", [sym("i64->val"), sym("cur_w")], sym("k"), 0]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let*"),
                                [
                                    [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cur_w")]],
                                    [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 3]],
                                    [
                                        sym("bit"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                        [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 0],
                                        [sym("ret"), [sym("i64->val"), 0]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                        [
                                            sym("ew"),
                                            sym("i64"),
                                            [sym("val->i64"), [sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8, 11]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                        [
                                            sym("if"),
                                            [
                                                sym("=="),
                                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                sym("kw")
                                            ],
                                            [sym("ret"), [sym("i64->val"), sym("ew")]],
                                            [sym("ret"), [sym("i64->val"), 0]]
                                        ]
                                    ],
                                    [sym("set!"), sym("cur_w"), sym("ew")],
                                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), 0]]
                ]
            ]
        ]
    ]

# Part 11 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_hnode_no_nan` .. `rt_b_map_len` (5 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_11():
    return [
        [
            sym("routine"),
            "rt_w1d_hnode_no_nan",
            [[sym("hn"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("hdr"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]], 0]
                    ],
                    [sym("ns"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 16], 3]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("ns")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("el"),
                                sym("val"),
                                [
                                    sym("loadx"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("ew"), 7], 1],
                            [
                                sym("let*"),
                                [
                                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ew"), 1]]],
                                    [sym("kw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 8]]],
                                    [sym("vw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 16]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("kw"), 3], 1],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("kw"), 7], 1],
                                        [sym("ret"), 2],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("kp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("kw"), 5]]],
                                                [sym("ksub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("kp"), 0], 248]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("ksub"), 216],
                                                [
                                                    sym("let"),
                                                    [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("kp"), 8]]],
                                                    [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("=="), sym("ksub"), 56],
                                                        [sym("=="), sym("ksub"), 88],
                                                        [sym("=="), sym("ksub"), 104],
                                                        [sym("=="), sym("ksub"), 120],
                                                        [sym("=="), sym("ksub"), 168],
                                                        [sym("=="), sym("ksub"), 232]
                                                    ],
                                                    [sym("ret"), 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("vw"), 3], 1],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("vw"), 7], 1],
                                        [sym("ret"), 2],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5]]],
                                                [sym("vsub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0], 248]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("vsub"), 216],
                                                [
                                                    sym("let"),
                                                    [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("vp"), 8]]],
                                                    [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("=="), sym("vsub"), 56],
                                                        [sym("=="), sym("vsub"), 88],
                                                        [sym("=="), sym("vsub"), 104],
                                                        [sym("=="), sym("vsub"), 120],
                                                        [sym("=="), sym("vsub"), 168],
                                                        [sym("=="), sym("vsub"), 232]
                                                    ],
                                                    [sym("ret"), 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan", sym("el")]]],
                                [sym("if"), [sym("!="), sym("r"), 1], [sym("ret"), sym("r")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_no_nan_sb",
            [[sym("hn"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("hdr"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]], 0]
                    ],
                    [sym("ns"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 16], 3]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("ns")],
                    [sym("call-void"), "rt_w1d_sb_charge", 1],
                    [
                        sym("let*"),
                        [
                            [
                                sym("el"),
                                sym("val"),
                                [
                                    sym("loadx"),
                                    sym("val"),
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("ew"), 7], 1],
                            [
                                sym("let*"),
                                [
                                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ew"), 1]]],
                                    [sym("kw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 8]]],
                                    [sym("vw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 16]]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("kw"), 3], 1],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("kw"), 7], 1],
                                        [sym("ret"), 2],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("kp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("kw"), 5]]],
                                                [sym("ksub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("kp"), 0], 248]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("ksub"), 216],
                                                [
                                                    sym("let"),
                                                    [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("kp"), 8]]],
                                                    [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("=="), sym("ksub"), 56],
                                                        [sym("=="), sym("ksub"), 88],
                                                        [sym("=="), sym("ksub"), 104],
                                                        [sym("=="), sym("ksub"), 120],
                                                        [sym("=="), sym("ksub"), 168],
                                                        [sym("=="), sym("ksub"), 232]
                                                    ],
                                                    [sym("ret"), 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("vw"), 3], 1],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("vw"), 7], 1],
                                        [sym("ret"), 2],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5]]],
                                                [sym("vsub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0], 248]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("vsub"), 216],
                                                [
                                                    sym("let"),
                                                    [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("vp"), 8]]],
                                                    [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym("=="), sym("vsub"), 56],
                                                        [sym("=="), sym("vsub"), 88],
                                                        [sym("=="), sym("vsub"), 104],
                                                        [sym("=="), sym("vsub"), 120],
                                                        [sym("=="), sym("vsub"), 168],
                                                        [sym("=="), sym("vsub"), 232]
                                                    ],
                                                    [sym("ret"), 2]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan_sb", sym("el")]]],
                                [sym("if"), [sym("!="), sym("r"), 1], [sym("ret"), sym("r")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_b_make_map",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [sym("i64->val"), [sym("or"), [sym("val->i64"), [sym("data"), "rt_d_empty_map_raw"]], 5]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_mapp",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 5], [sym("ret"), [None]]],
                [
                    sym("ret"),
                    [
                        sym("select"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 6312],
                        [sym("true")],
                        [None]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_map_len",
            [[sym("m"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 5], [sym("tailcall"), "rt_w1d_err_not_map_val"]],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 6312],
                    [sym("tailcall"), "rt_w1d_err_not_map_val"]
                ],
                [
                    sym("ret"),
                    [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3], 3]]
                ]
            ]
        ]
    ]

# Part 11b of the Group B HAMT map routine bundle: lockstep leaf and collision-node equality helpers
# (`rt_w1d_hnode_eq_leaf`, `rt_w1d_hnode_eq_coll`).
# local
def xa_air_rt_w1d_hamt_part_11b():
    return [
        [
            sym("routine"),
            "rt_w1d_hnode_eq_leaf",
            [
                [sym("el1"), sym("val")],
                [sym("el2"), sym("val")],
                [sym("rem"), sym("i64")],
                [sym("slim"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("k1"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el1")], 1]], 8]
                    ],
                    [
                        sym("k2"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el2")], 1]], 8]
                    ],
                    [sym("kw1"), sym("i64"), [sym("val->i64"), sym("k1")]],
                    [sym("kw2"), sym("i64"), [sym("val->i64"), sym("k2")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("kw1"), sym("kw2")],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("kw1"), 3], 1],
                        [sym("if"), [sym("=="), [sym("call"), "rt_w1d_eq_self_fast", sym("kw1")], 0], [sym("ret"), 0]]
                    ],
                    [
                        sym("let"),
                        [[sym("tk1"), sym("i64"), [sym("and"), sym("kw1"), 7]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), sym("tk1"), [sym("and"), sym("kw2"), 7]],
                                [sym("=="), sym("tk1"), 0],
                                [sym("=="), sym("tk1"), 3],
                                [sym("=="), sym("tk1"), 4],
                                [sym("=="), sym("tk1"), 7]
                            ],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("let"),
                            [[sym("eq"), sym("i64"), [sym("call"), "rt_w1d_key_eq_rem", sym("k1"), sym("k2"), 1025, sym("slim")]]],
                            [sym("if"), [sym("=="), sym("eq"), 0], [sym("ret"), 0]],
                            [
                                sym("if"),
                                [sym("=="), sym("eq"), 2],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("call"), "rt_val_hash", sym("k1")], [sym("call"), "rt_val_hash", sym("k2")]],
                                    [sym("ret"), 0],
                                    [sym("ret"), 2]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("v1"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el1")], 1]], 16]
                        ],
                        [
                            sym("v2"),
                            sym("val"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el2")], 1]], 16]
                        ],
                        [sym("vw1"), sym("i64"), [sym("val->i64"), sym("v1")]],
                        [sym("vw2"), sym("i64"), [sym("val->i64"), sym("v2")]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("vw1"), sym("vw2")],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("vw1"), 3], 1],
                            [sym("ret"), 1],
                            [sym("tailcall"), "rt_w1d_eq_self_fast", sym("vw1")]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("tv1"), sym("i64"), [sym("and"), sym("vw1"), 7]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("!="), sym("tv1"), [sym("and"), sym("vw2"), 7]],
                                [sym("=="), sym("tv1"), 0],
                                [sym("=="), sym("tv1"), 3],
                                [sym("=="), sym("tv1"), 4],
                                [sym("=="), sym("tv1"), 7]
                            ],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("tv1"), 2], [sym("!="), [sym("tc-load"), sym("sandbox")], 2]],
                            [
                                sym("let"),
                                [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vw1")], 6]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vw2")], 6]],
                                    [sym("ret"), 0]
                                ],
                                [
                                    sym("tailcall"),
                                    "rt_w1d_eq_bytes_raw",
                                    [sym("+"), sym("vw1"), 14],
                                    sym("la"),
                                    [sym("+"), sym("vw2"), 14],
                                    sym("la")
                                ]
                            ]
                        ],
                        [sym("tailcall"), "rt_w1d_eq_rec", sym("v1"), sym("v2"), [sym("or"), sym("rem"), 1], sym("slim")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_eq_coll",
            [
                [sym("hn1"), sym("val")],
                [sym("hn2"), sym("val")],
                [sym("rem"), sym("i64")],
                [sym("slim"), sym("i64")],
                [sym("sb"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("ns1"),
                        sym("i64"),
                        [
                            sym("shr"),
                            [
                                sym("-"),
                                [
                                    sym("shr"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5]], 0],
                                    8
                                ],
                                16
                            ],
                            3
                        ]
                    ],
                    [
                        sym("ns2"),
                        sym("i64"),
                        [
                            sym("shr"),
                            [
                                sym("-"),
                                [
                                    sym("shr"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5]], 0],
                                    8
                                ],
                                16
                            ],
                            3
                        ]
                    ]
                ],
                [sym("if"), [sym("!="), sym("ns1"), sym("ns2")], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("und"), sym("i64"), 0], [sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("ns1")],
                        [sym("if"), [sym("!="), sym("sb"), 0], [sym("call-void"), "rt_w1d_sb_charge", 1]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("el1"),
                                    sym("val"),
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ],
                                [
                                    sym("k1"),
                                    sym("val"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el1")], 1]], 8]
                                ],
                                [
                                    sym("v1"),
                                    sym("val"),
                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el1")], 1]], 16]
                                ],
                                [sym("found"), sym("i64"), 0],
                                [sym("saw_u"), sym("i64"), 0],
                                [sym("j"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("j"), sym("ns2")],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("sb"), 0], [sym("=="), [sym("and"), sym("j"), 63], 63]],
                                    [sym("call-void"), "rt_w1d_sb_charge", 1]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("el2"),
                                            sym("val"),
                                            [
                                                sym("loadx"),
                                                sym("val"),
                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5]],
                                                sym("j"),
                                                8,
                                                16
                                            ]
                                        ],
                                        [
                                            sym("k2"),
                                            sym("val"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el2")], 1]], 8]
                                        ],
                                        [sym("eq"), sym("i64"), [sym("call"), "rt_w1d_key_eq_rem", sym("k1"), sym("k2"), 1025, sym("slim")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("eq"), 1],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("v2"),
                                                    sym("val"),
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el2")], 1]], 16]
                                                ],
                                                [
                                                    sym("vr"),
                                                    sym("i64"),
                                                    [sym("call"), "rt_w1d_eq_rec", sym("v1"), sym("v2"), [sym("or"), sym("rem"), 1], sym("slim")]
                                                ]
                                            ],
                                            [sym("if"), [sym("=="), sym("vr"), 0], [sym("ret"), 0]],
                                            [sym("if"), [sym("=="), sym("vr"), 2], [sym("set!"), sym("und"), 1]],
                                            [sym("set!"), sym("found"), 1],
                                            [sym("break")]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), sym("eq"), 2], [sym("set!"), sym("saw_u"), 1]]
                                ],
                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("found"), 0],
                                [sym("if"), [sym("!="), sym("saw_u"), 0], [sym("set!"), sym("und"), 1], [sym("ret"), 0]]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("if"), [sym("=="), sym("und"), 0], [sym("ret"), 1]],
                    [sym("if"), [sym("!="), [sym("and"), sym("rem"), 1], 0], [sym("ret"), 2]],
                    [sym("call-void"), "rt_err_depth"],
                    [sym("ret"), 0]
                ]
            ]
        ]
    ]

# Part 11c of the Group B HAMT map routine bundle: single-pass lockstep structural HAMT equality
# (`rt_w1d_hnode_eq`, `rt_w1d_hnode_eq_sb`).
# local
def xa_air_rt_w1d_hamt_part_11c():
    return [
        [
            sym("routine"),
            "rt_w1d_hnode_eq",
            [
                [sym("hn1"), sym("val")],
                [sym("hn2"), sym("val")],
                [sym("rem"), sym("i64")],
                [sym("slim"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("val->i64"), sym("hn1")], [sym("val->i64"), sym("hn2")]],
                [
                    sym("let"),
                    [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan", sym("hn1")]]],
                    [sym("if"), [sym("!="), sym("r"), 2], [sym("ret"), sym("r")]],
                    [sym("tailcall"), "rt_w1d_has_nan_eq", [sym("val->i64"), sym("hn1")]]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p1"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5]]],
                    [sym("p2"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5]]],
                    [sym("bm1"), sym("i64"), [sym("load"), sym("i64"), sym("p1"), 8]],
                    [sym("bm2"), sym("i64"), [sym("load"), sym("i64"), sym("p2"), 8]]
                ],
                [sym("if"), [sym("!="), sym("bm1"), sym("bm2")], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("!="), [sym("shr"), sym("bm1"), 32], 0],
                    [sym("tailcall"), "rt_w1d_hnode_eq_coll", sym("hn1"), sym("hn2"), sym("rem"), sym("slim"), 0]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("ns"),
                            sym("i64"),
                            [sym("shr"), [sym("-"), [sym("shr"), [sym("load"), sym("i64"), sym("p1"), 0], 8], 16], 3]
                        ],
                        [sym("has_same"), sym("i64"), 0],
                        [sym("und"), sym("i64"), 0],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("ns")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("el1"),
                                    sym("val"),
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ],
                                [
                                    sym("el2"),
                                    sym("val"),
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ],
                                [sym("ew1"), sym("i64"), [sym("val->i64"), sym("el1")]],
                                [sym("ew2"), sym("i64"), [sym("val->i64"), sym("el2")]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("ew1"), sym("ew2")],
                                [sym("set!"), sym("has_same"), 1],
                                [
                                    sym("let"),
                                    [[sym("t1"), sym("i64"), [sym("and"), sym("ew1"), 7]]],
                                    [sym("if"), [sym("!="), sym("t1"), [sym("and"), sym("ew2"), 7]], [sym("ret"), 0]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("r"),
                                                sym("i64"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("t1"), 1],
                                                    [sym("call"), "rt_w1d_hnode_eq_leaf", sym("el1"), sym("el2"), sym("rem"), sym("slim")],
                                                    [sym("call"), "rt_w1d_hnode_eq", sym("el1"), sym("el2"), [sym("or"), sym("rem"), 1], sym("slim")]
                                                ]
                                            ]
                                        ],
                                        [sym("if"), [sym("=="), sym("r"), 0], [sym("ret"), 0]],
                                        [sym("if"), [sym("=="), sym("r"), 2], [sym("set!"), sym("und"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("has_same"), 0],
                        [
                            sym("let"),
                            [[sym("j"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("j"), sym("ns")],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("el1"),
                                            sym("val"),
                                            [
                                                sym("loadx"),
                                                sym("val"),
                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5]],
                                                sym("j"),
                                                8,
                                                16
                                            ]
                                        ],
                                        [
                                            sym("el2"),
                                            sym("val"),
                                            [
                                                sym("loadx"),
                                                sym("val"),
                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5]],
                                                sym("j"),
                                                8,
                                                16
                                            ]
                                        ],
                                        [sym("ew1"), sym("i64"), [sym("val->i64"), sym("el1")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("ew1"), [sym("val->i64"), sym("el2")]],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("ew1"), 7], 1],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ew1"), 1]]],
                                                    [sym("kw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 8]]],
                                                    [sym("vw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 16]]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("and"), sym("kw"), 3], 1],
                                                    [sym("if"), [sym("=="), [sym("call"), "rt_w1d_eq_self_fast", sym("kw")], 0], [sym("ret"), 0]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("and"), sym("vw"), 3], 1],
                                                    [sym("if"), [sym("=="), [sym("call"), "rt_w1d_eq_self_fast", sym("vw")], 0], [sym("ret"), 0]]
                                                ]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan", sym("el1")]]],
                                                [sym("if"), [sym("=="), sym("r"), 0], [sym("ret"), 0]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("r"), 2],
                                                    [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan_eq", sym("ew1")], 0], [sym("ret"), 0]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("und"), 0], [sym("ret"), 1]],
                    [sym("if"), [sym("!="), [sym("and"), sym("rem"), 1], 0], [sym("ret"), 2]],
                    [sym("call-void"), "rt_err_depth"],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_hnode_eq_sb",
            [
                [sym("hn1"), sym("val")],
                [sym("hn2"), sym("val")],
                [sym("rem"), sym("i64")],
                [sym("slim"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("val->i64"), sym("hn1")], [sym("val->i64"), sym("hn2")]],
                [
                    sym("let"),
                    [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan_sb", sym("hn1")]]],
                    [sym("if"), [sym("!="), sym("r"), 2], [sym("ret"), sym("r")]],
                    [sym("tailcall"), "rt_w1d_has_nan_eq", [sym("val->i64"), sym("hn1")]]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("p1"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5]]],
                    [sym("p2"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5]]],
                    [sym("bm1"), sym("i64"), [sym("load"), sym("i64"), sym("p1"), 8]],
                    [sym("bm2"), sym("i64"), [sym("load"), sym("i64"), sym("p2"), 8]]
                ],
                [sym("if"), [sym("!="), sym("bm1"), sym("bm2")], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("!="), [sym("shr"), sym("bm1"), 32], 0],
                    [sym("tailcall"), "rt_w1d_hnode_eq_coll", sym("hn1"), sym("hn2"), sym("rem"), sym("slim"), 1]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("ns"),
                            sym("i64"),
                            [sym("shr"), [sym("-"), [sym("shr"), [sym("load"), sym("i64"), sym("p1"), 0], 8], 16], 3]
                        ],
                        [sym("has_same"), sym("i64"), 0],
                        [sym("und"), sym("i64"), 0],
                        [sym("i"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("ns")],
                        [sym("call-void"), "rt_w1d_sb_charge", 1],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("el1"),
                                    sym("val"),
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ],
                                [
                                    sym("el2"),
                                    sym("val"),
                                    [
                                        sym("loadx"),
                                        sym("val"),
                                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5]],
                                        sym("i"),
                                        8,
                                        16
                                    ]
                                ],
                                [sym("ew1"), sym("i64"), [sym("val->i64"), sym("el1")]],
                                [sym("ew2"), sym("i64"), [sym("val->i64"), sym("el2")]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("ew1"), sym("ew2")],
                                [sym("set!"), sym("has_same"), 1],
                                [
                                    sym("let"),
                                    [[sym("t1"), sym("i64"), [sym("and"), sym("ew1"), 7]]],
                                    [sym("if"), [sym("!="), sym("t1"), [sym("and"), sym("ew2"), 7]], [sym("ret"), 0]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("r"),
                                                sym("i64"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("t1"), 1],
                                                    [sym("call"), "rt_w1d_hnode_eq_leaf", sym("el1"), sym("el2"), sym("rem"), sym("slim")],
                                                    [sym("call"), "rt_w1d_hnode_eq_sb", sym("el1"), sym("el2"), [sym("or"), sym("rem"), 1], sym("slim")]
                                                ]
                                            ]
                                        ],
                                        [sym("if"), [sym("=="), sym("r"), 0], [sym("ret"), 0]],
                                        [sym("if"), [sym("=="), sym("r"), 2], [sym("set!"), sym("und"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("has_same"), 0],
                        [
                            sym("let"),
                            [[sym("j"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("j"), sym("ns")],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("el1"),
                                            sym("val"),
                                            [
                                                sym("loadx"),
                                                sym("val"),
                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5]],
                                                sym("j"),
                                                8,
                                                16
                                            ]
                                        ],
                                        [
                                            sym("el2"),
                                            sym("val"),
                                            [
                                                sym("loadx"),
                                                sym("val"),
                                                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5]],
                                                sym("j"),
                                                8,
                                                16
                                            ]
                                        ],
                                        [sym("ew1"), sym("i64"), [sym("val->i64"), sym("el1")]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("ew1"), [sym("val->i64"), sym("el2")]],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("ew1"), 7], 1],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ew1"), 1]]],
                                                    [sym("kw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 8]]],
                                                    [sym("vw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 16]]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("and"), sym("kw"), 3], 1],
                                                    [sym("if"), [sym("=="), [sym("call"), "rt_w1d_eq_self_fast", sym("kw")], 0], [sym("ret"), 0]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("and"), sym("vw"), 3], 1],
                                                    [sym("if"), [sym("=="), [sym("call"), "rt_w1d_eq_self_fast", sym("vw")], 0], [sym("ret"), 0]]
                                                ]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan_sb", sym("el1")]]],
                                                [sym("if"), [sym("=="), sym("r"), 0], [sym("ret"), 0]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("r"), 2],
                                                    [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan_eq", sym("ew1")], 0], [sym("ret"), 0]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("und"), 0], [sym("ret"), 1]],
                    [sym("if"), [sym("!="), [sym("and"), sym("rem"), 1], 0], [sym("ret"), 2]],
                    [sym("call-void"), "rt_err_depth"],
                    [sym("ret"), 0]
                ]
            ]
        ]
    ]

# Part 12 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_b_map_get_raw` .. `rt_b_map_has_raw` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_12():
    return [
        [
            sym("routine"),
            "rt_b_map_get_raw",
            [[sym("m"), sym("val")], [sym("k"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("cur_w"),
                        sym("i64"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11]]
                    ]
                ],
                [sym("if"), [sym("=="), sym("cur_w"), 7], [sym("ret"), [None]]],
                [
                    sym("let*"),
                    [
                        [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                        [sym("tg"), sym("i64"), [sym("and"), sym("kw"), 7]],
                        [sym("h"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tg"), 2],
                        [sym("tailcall"), "rt_w1d_map_get_str", [sym("i64->val"), sym("cur_w")], sym("k")]
                    ],
                    [
                        sym("let"),
                        [[sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]],
                        [
                            sym("if"),
                            [sym("u<="), [sym("and"), [sym("+"), sym("kw"), 1], 7], 1],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("seed"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                                    ],
                                    [sym("x"), sym("i64"), [sym("xor"), sym("kw"), sym("seed")]],
                                    [
                                        sym("y"),
                                        sym("i64"),
                                        [sym("*"), [sym("xor"), sym("x"), [sym("shr"), sym("x"), 30]], -4658895280553007687]
                                    ],
                                    [
                                        sym("z"),
                                        sym("i64"),
                                        [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27]], -7723592293110705685]
                                    ]
                                ],
                                [sym("set!"), sym("h"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tg"), 3],
                                [sym("set!"), sym("h"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13]],
                                [sym("tailcall"), "rt_w1d_map_find_slow", [sym("i64->val"), sym("cur_w")], sym("k"), 1]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                                [
                                    sym("while"),
                                    [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("ew"),
                                                sym("i64"),
                                                [
                                                    sym("val->i64"),
                                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31], 8, 11]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("hit"),
                                                        sym("b1"),
                                                        [
                                                            sym("=="),
                                                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                            sym("kw")
                                                        ]
                                                    ],
                                                    [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                                ],
                                                [sym("ret"), [sym("select"), sym("hit"), sym("v"), [None]]]
                                            ]
                                        ],
                                        [sym("set!"), sym("cur_w"), sym("ew")],
                                        [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                        [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("bit"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0], [sym("ret"), [None]]],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                            [
                                                sym("ew"),
                                                sym("i64"),
                                                [
                                                    sym("val->i64"),
                                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("ew"), 4], 0],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("cur_w"), sym("ew")],
                                                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                            ],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("hit"),
                                                        sym("b1"),
                                                        [
                                                            sym("=="),
                                                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                            sym("kw")
                                                        ]
                                                    ],
                                                    [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                                ],
                                                [sym("ret"), [sym("select"), sym("hit"), sym("v"), [None]]]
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
                                    [
                                        [
                                            sym("bit"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                            [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 1],
                                            [sym("ret"), [None]]
                                        ]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                            [
                                                sym("ew"),
                                                sym("i64"),
                                                [
                                                    sym("val->i64"),
                                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("hit"),
                                                        sym("b1"),
                                                        [
                                                            sym("=="),
                                                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                            sym("kw")
                                                        ]
                                                    ],
                                                    [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                                ],
                                                [sym("ret"), [sym("select"), sym("hit"), sym("v"), [None]]]
                                            ]
                                        ],
                                        [sym("set!"), sym("cur_w"), sym("ew")],
                                        [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                        [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), [None]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_map_has_raw",
            [[sym("m"), sym("val")], [sym("k"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("cur_w"),
                        sym("i64"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11]]
                    ]
                ],
                [sym("if"), [sym("=="), sym("cur_w"), 7], [sym("ret"), [None]]],
                [
                    sym("let*"),
                    [
                        [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                        [sym("tg"), sym("i64"), [sym("and"), sym("kw"), 7]],
                        [sym("h"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("tg"), 2],
                        [sym("tailcall"), "rt_w1d_map_has_str", [sym("i64->val"), sym("cur_w")], sym("k")]
                    ],
                    [
                        sym("let"),
                        [[sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]],
                        [
                            sym("if"),
                            [sym("u<="), [sym("and"), [sym("+"), sym("kw"), 1], 7], 1],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("seed"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                                    ],
                                    [sym("x"), sym("i64"), [sym("xor"), sym("kw"), sym("seed")]],
                                    [
                                        sym("y"),
                                        sym("i64"),
                                        [sym("*"), [sym("xor"), sym("x"), [sym("shr"), sym("x"), 30]], -4658895280553007687]
                                    ],
                                    [
                                        sym("z"),
                                        sym("i64"),
                                        [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27]], -7723592293110705685]
                                    ]
                                ],
                                [sym("set!"), sym("h"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31]]]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tg"), 3],
                                [sym("set!"), sym("h"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13]],
                                [sym("tailcall"), "rt_w1d_map_find_slow", [sym("i64->val"), sym("cur_w")], sym("k"), 2]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                                [
                                    sym("while"),
                                    [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("ew"),
                                                sym("i64"),
                                                [
                                                    sym("val->i64"),
                                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31], 8, 11]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                            [
                                                sym("ret"),
                                                [
                                                    sym("select"),
                                                    [
                                                        sym("=="),
                                                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                        sym("kw")
                                                    ],
                                                    [sym("true")],
                                                    [None]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("cur_w"), sym("ew")],
                                        [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                        [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("bit"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                        ]
                                    ],
                                    [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0], [sym("ret"), [None]]],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                            [
                                                sym("ew"),
                                                sym("i64"),
                                                [
                                                    sym("val->i64"),
                                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("ew"), 4], 0],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("cur_w"), sym("ew")],
                                                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                            ],
                                            [
                                                sym("ret"),
                                                [
                                                    sym("select"),
                                                    [
                                                        sym("=="),
                                                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                        sym("kw")
                                                    ],
                                                    [sym("true")],
                                                    [None]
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
                                    [
                                        [
                                            sym("bit"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                            [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 2],
                                            [sym("ret"), [None]]
                                        ]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                            [
                                                sym("ew"),
                                                sym("i64"),
                                                [
                                                    sym("val->i64"),
                                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                            [
                                                sym("ret"),
                                                [
                                                    sym("select"),
                                                    [
                                                        sym("=="),
                                                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                        sym("kw")
                                                    ],
                                                    [sym("true")],
                                                    [None]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("cur_w"), sym("ew")],
                                        [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                        [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), [None]]
                    ]
                ]
            ]
        ]
    ]

# Part 13 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_b_map_get`, verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_13():
    return [
        [
            sym("routine"),
            "rt_b_map_get",
            [[sym("m"), sym("val")], [sym("k"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 5], [sym("tailcall"), "rt_w1d_err_not_map_val"]],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 6312],
                    [sym("tailcall"), "rt_w1d_err_not_map_val"]
                ],
                [sym("tailcall"), "rt_b_map_get_raw", sym("m"), sym("k")]
            ]
        ]
    ]

# Part 14 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_b_map_has` .. `rt_w1d_map_sym_find` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_14():
    return [
        [
            sym("routine"),
            "rt_b_map_has",
            [[sym("m"), sym("val")], [sym("k"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 5], [sym("tailcall"), "rt_w1d_err_not_map_val"]],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5], 6312],
                    [sym("tailcall"), "rt_w1d_err_not_map_val"]
                ],
                [sym("tailcall"), "rt_b_map_has_raw", sym("m"), sym("k")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_sym_find",
            [[sym("m"), sym("val")], [sym("symk"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("kw"), sym("i64"), [sym("val->i64"), sym("symk")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("kw"), 7], 3],
                    [sym("tailcall"), "rt_w1d_map_find_pair", sym("m"), [sym("i64->val"), sym("kw")]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("cur_w"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11]]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("cur_w"), 7], [sym("ret"), [sym("i64->val"), 0]]],
                    [
                        sym("let"),
                        [
                            [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13]],
                            [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                        ],
                        [
                            sym("while"),
                            [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ew"),
                                        sym("i64"),
                                        [
                                            sym("val->i64"),
                                            [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31], 8, 11]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                            sym("kw")
                                        ],
                                        [sym("ret"), [sym("i64->val"), sym("ew")]],
                                        [sym("ret"), [sym("i64->val"), 0]]
                                    ]
                                ],
                                [sym("set!"), sym("cur_w"), sym("ew")],
                                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
                            [
                                sym("while"),
                                [sym("=="), 1, 1],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("bit"),
                                            sym("i64"),
                                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                            [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 0],
                                            [sym("ret"), [sym("i64->val"), 0]]
                                        ]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                            [
                                                sym("ew"),
                                                sym("i64"),
                                                [
                                                    sym("val->i64"),
                                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                            [
                                                sym("if"),
                                                [
                                                    sym("=="),
                                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                    sym("kw")
                                                ],
                                                [sym("ret"), [sym("i64->val"), sym("ew")]],
                                                [sym("ret"), [sym("i64->val"), 0]]
                                            ]
                                        ],
                                        [sym("set!"), sym("cur_w"), sym("ew")],
                                        [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                        [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("i64->val"), 0]]
                ]
            ]
        ]
    ]

# Part 15 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_b_map_get_sym_raw` .. `rt_b_map_has_sym_raw` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_15():
    return [
        [
            sym("routine"),
            "rt_b_map_get_sym_raw",
            [[sym("m"), sym("val")], [sym("k"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("kw"), 7], 3],
                    [sym("tailcall"), "rt_b_map_get_raw", sym("m"), [sym("i64->val"), sym("kw")]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("cur_w"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11]]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("cur_w"), 7], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [
                            [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13]],
                            [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]],
                            [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("bit"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                    ]
                                ],
                                [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0], [sym("ret"), [None]]],
                                [
                                    sym("let*"),
                                    [
                                        [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                        [
                                            sym("ew"),
                                            sym("i64"),
                                            [
                                                sym("val->i64"),
                                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("ew"), 4], 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("cur_w"), sym("ew")],
                                            [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                            [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("hit"),
                                                    sym("b1"),
                                                    [
                                                        sym("=="),
                                                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                        sym("kw")
                                                    ]
                                                ],
                                                [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                            ],
                                            [sym("ret"), [sym("select"), sym("hit"), sym("v"), [None]]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ew"),
                                        sym("i64"),
                                        [
                                            sym("val->i64"),
                                            [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31], 8, 11]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("hit"),
                                                sym("b1"),
                                                [
                                                    sym("=="),
                                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                    sym("kw")
                                                ]
                                            ],
                                            [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                        ],
                                        [sym("ret"), [sym("select"), sym("hit"), sym("v"), [None]]]
                                    ]
                                ],
                                [sym("set!"), sym("cur_w"), sym("ew")],
                                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("bit"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                        [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 1],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                        [
                                            sym("ew"),
                                            sym("i64"),
                                            [
                                                sym("val->i64"),
                                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("hit"),
                                                    sym("b1"),
                                                    [
                                                        sym("=="),
                                                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                        sym("kw")
                                                    ]
                                                ],
                                                [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                            ],
                                            [sym("ret"), [sym("select"), sym("hit"), sym("v"), [None]]]
                                        ]
                                    ],
                                    [sym("set!"), sym("cur_w"), sym("ew")],
                                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                ]
                            ]
                        ],
                        [sym("ret"), [None]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_map_has_sym_raw",
            [[sym("m"), sym("val")], [sym("k"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("kw"), 7], 3],
                    [sym("tailcall"), "rt_b_map_has_raw", sym("m"), [sym("i64->val"), sym("kw")]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("cur_w"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11]]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("cur_w"), 7], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [
                            [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13]],
                            [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]],
                            [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("bit"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                    ]
                                ],
                                [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0], [sym("ret"), [None]]],
                                [
                                    sym("let*"),
                                    [
                                        [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                        [
                                            sym("ew"),
                                            sym("i64"),
                                            [
                                                sym("val->i64"),
                                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("and"), sym("ew"), 4], 0],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("cur_w"), sym("ew")],
                                            [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                            [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                        ],
                                        [
                                            sym("ret"),
                                            [
                                                sym("select"),
                                                [
                                                    sym("=="),
                                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                    sym("kw")
                                                ],
                                                [sym("true")],
                                                [None]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ew"),
                                        sym("i64"),
                                        [
                                            sym("val->i64"),
                                            [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31], 8, 11]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                    [
                                        sym("ret"),
                                        [
                                            sym("select"),
                                            [
                                                sym("=="),
                                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                sym("kw")
                                            ],
                                            [sym("true")],
                                            [None]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("cur_w"), sym("ew")],
                                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("bit"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                        [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 2],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                        [
                                            sym("ew"),
                                            sym("i64"),
                                            [
                                                sym("val->i64"),
                                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                        [
                                            sym("ret"),
                                            [
                                                sym("select"),
                                                [
                                                    sym("=="),
                                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                    sym("kw")
                                                ],
                                                [sym("true")],
                                                [None]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("cur_w"), sym("ew")],
                                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                ]
                            ]
                        ],
                        [sym("ret"), [None]]
                    ]
                ]
            ]
        ]
    ]

# Part 15b of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_b_map_get_id_sub` (1 non-cold sub-node continuation for inline identity-key root probes).
# local
def xa_air_rt_w1d_hamt_part_15b():
    return [
        [
            sym("routine"),
            "rt_b_map_get_id_sub",
            [[sym("node"), sym("val")], [sym("k"), sym("val")], [sym("h0"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cur_w"), sym("i64"), [sym("val->i64"), sym("node")]],
                    [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                    [sym("h"), sym("i64"), [sym("shr"), sym("h0"), 5]],
                    [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]],
                    [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                    [
                        sym("let"),
                        [
                            [
                                sym("bit"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                            [
                                sym("if"),
                                [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 1],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                [
                                    sym("ew"),
                                    sym("i64"),
                                    [
                                        sym("val->i64"),
                                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("ew"), 4], 0],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("cur_w"), sym("ew")],
                                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("hit"),
                                            sym("b1"),
                                            [
                                                sym("=="),
                                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                sym("kw")
                                            ]
                                        ],
                                        [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                    ],
                                    [sym("ret"), [sym("select"), sym("hit"), sym("v"), [None]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("ew"),
                                sym("i64"),
                                [
                                    sym("val->i64"),
                                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31], 8, 11]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("ew"), 4], 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("hit"),
                                        sym("b1"),
                                        [
                                            sym("=="),
                                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                            sym("kw")
                                        ]
                                    ],
                                    [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                ],
                                [sym("ret"), [sym("select"), sym("hit"), sym("v"), [None]]]
                            ]
                        ],
                        [sym("set!"), sym("cur_w"), sym("ew")],
                        [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                        [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [
                            [
                                sym("bit"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                            [
                                sym("if"),
                                [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 1],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                [
                                    sym("ew"),
                                    sym("i64"),
                                    [
                                        sym("val->i64"),
                                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("hit"),
                                            sym("b1"),
                                            [
                                                sym("=="),
                                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                                sym("kw")
                                            ]
                                        ],
                                        [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                    ],
                                    [sym("ret"), [sym("select"), sym("hit"), sym("v"), [None]]]
                                ]
                            ],
                            [sym("set!"), sym("cur_w"), sym("ew")],
                            [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                            [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                        ]
                    ]
                ],
                [sym("ret"), [None]]
            ]
        ]
    ]

# Part 15c of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_b_map_get_str_sub` (1 non-cold sub-node continuation for inline short-string root probes).
# local
def xa_air_rt_w1d_hamt_part_15c():
    return [
        [
            sym("routine"),
            "rt_b_map_get_str_sub",
            [[sym("node"), sym("val")], [sym("k"), sym("val")], [sym("h0"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cur_w"), sym("i64"), [sym("val->i64"), sym("node")]],
                    [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                    [sym("h"), sym("i64"), [sym("shr"), sym("h0"), 5]],
                    [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]],
                    [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                    [
                        sym("while"),
                        [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ew"),
                                    sym("i64"),
                                    [
                                        sym("val->i64"),
                                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31], 8, 11]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("pkw"),
                                            sym("i64"),
                                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("pkw"), sym("kw")],
                                        [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]],
                                        [
                                            sym("tailcall"),
                                            "rt_w1d_map_str_leaf_get",
                                            [sym("i64->val"), sym("ew")],
                                            [sym("i64->val"), sym("kw")],
                                            sym("pkw")
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("cur_w"), sym("ew")],
                            [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                            [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("bit"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                            [
                                sym("if"),
                                [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                [
                                    sym("tailcall"),
                                    "rt_w1d_map_str_coll",
                                    [sym("i64->val"), sym("cur_w")],
                                    [sym("i64->val"), sym("kw")],
                                    1
                                ],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                [
                                    sym("ew"),
                                    sym("i64"),
                                    [
                                        sym("val->i64"),
                                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("ew"), 4], 0],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("cur_w"), sym("ew")],
                                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("pkw"),
                                            sym("i64"),
                                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("pkw"), sym("kw")],
                                        [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                    ],
                                    [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7], 2], [sym("ret"), [None]]],
                                    [
                                        sym("let"),
                                        [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                            [sym("ret"), [None]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("u>"), sym("kl"), 16],
                                            [
                                                sym("tailcall"),
                                                "rt_w1d_map_str_leaf_get",
                                                [sym("i64->val"), sym("ew")],
                                                [sym("i64->val"), sym("kw")],
                                                sym("pkw")
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">="), sym("kl"), 8],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("eq"),
                                                        sym("b1"),
                                                        [
                                                            sym("=="),
                                                            [
                                                                sym("or"),
                                                                [
                                                                    sym("xor"),
                                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                                                ],
                                                                [
                                                                    sym("xor"),
                                                                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                                ]
                                                            ],
                                                            0
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("ret"),
                                                    [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15], [None]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">="), sym("kl"), 4],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("eq"),
                                                        sym("b1"),
                                                        [
                                                            sym("=="),
                                                            [
                                                                sym("or"),
                                                                [
                                                                    sym("xor"),
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]]
                                                                ],
                                                                [
                                                                    sym("xor"),
                                                                    [
                                                                        sym("zext"),
                                                                        sym("i64"),
                                                                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                                    ],
                                                                    [
                                                                        sym("zext"),
                                                                        sym("i64"),
                                                                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                                    ]
                                                                ]
                                                            ],
                                                            0
                                                        ]
                                                    ]
                                                ],
                                                [
                                                    sym("ret"),
                                                    [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15], [None]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("kl"), 0],
                                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15]]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("d"),
                                                    sym("i64"),
                                                    [
                                                        sym("or"),
                                                        [
                                                            sym("xor"),
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]]
                                                        ],
                                                        [
                                                            sym("or"),
                                                            [
                                                                sym("xor"),
                                                                [
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                                ],
                                                                [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]]
                                                            ],
                                                            [
                                                                sym("xor"),
                                                                [
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                                ],
                                                                [
                                                                    sym("zext"),
                                                                    sym("i64"),
                                                                    [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("ret"),
                                                [
                                                    sym("select"),
                                                    [sym("=="), sym("d"), 0],
                                                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15],
                                                    [None]
                                                ]
                                            ]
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
                        [
                            [
                                sym("bit"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31], 4, 0]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                            [
                                sym("if"),
                                [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                                [
                                    sym("tailcall"),
                                    "rt_w1d_map_str_coll",
                                    [sym("i64->val"), sym("cur_w")],
                                    [sym("i64->val"), sym("kw")],
                                    1
                                ],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]],
                                [
                                    sym("ew"),
                                    sym("i64"),
                                    [
                                        sym("val->i64"),
                                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8, 11]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("ew"), 4], 0],
                                [sym("progn"), [sym("set!"), sym("cur_w"), sym("ew")], [sym("break")]]
                            ],
                            [sym("set!"), sym("cur_w"), sym("ew")],
                            [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5]],
                            [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("pkw"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 7]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("pkw"), sym("kw")],
                        [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15]]
                    ],
                    [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7], 2], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                            [sym("ret"), [None]]
                        ],
                        [
                            sym("if"),
                            [sym("u>"), sym("kl"), 16],
                            [
                                sym("tailcall"),
                                "rt_w1d_map_str_leaf_get",
                                [sym("i64->val"), sym("cur_w")],
                                [sym("i64->val"), sym("kw")],
                                sym("pkw")
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("kl"), 8],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("eq"),
                                        sym("b1"),
                                        [
                                            sym("=="),
                                            [
                                                sym("or"),
                                                [
                                                    sym("xor"),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14],
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14]
                                                ],
                                                [
                                                    sym("xor"),
                                                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 6],
                                                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 6]
                                                ]
                                            ],
                                            0
                                        ]
                                    ]
                                ],
                                [
                                    sym("ret"),
                                    [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15], [None]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("kl"), 4],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("eq"),
                                        sym("b1"),
                                        [
                                            sym("=="),
                                            [
                                                sym("or"),
                                                [
                                                    sym("xor"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14]],
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14]]
                                                ],
                                                [
                                                    sym("xor"),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 10]
                                                    ],
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 10]
                                                    ]
                                                ]
                                            ],
                                            0
                                        ]
                                    ]
                                ],
                                [
                                    sym("ret"),
                                    [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15], [None]]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("kl"), 0],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("d"),
                                    sym("i64"),
                                    [
                                        sym("or"),
                                        [
                                            sym("xor"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14]],
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14]]
                                        ],
                                        [
                                            sym("or"),
                                            [
                                                sym("xor"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1, 13]
                                                ],
                                                [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1, 13]]
                                            ],
                                            [
                                                sym("xor"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                ],
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1], 1, 14]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("ret"),
                                [
                                    sym("select"),
                                    [sym("=="), sym("d"), 0],
                                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15],
                                    [None]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Part 16 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
# `rt_w1d_hnode_put` .. `rt_w1d_map_put_root_split_do` (2 routines), verbatim in template order.
# local
def xa_air_rt_w1d_hamt_part_16():
    return [
        [
            sym("routine"),
            "rt_w1d_hnode_put",
            [
                [sym("hn"), sym("val")],
                [sym("h_rem"), sym("i64")],
                [sym("depth"), sym("i64")],
                [sym("k"), sym("val")],
                [sym("v"), sym("val")]
            ],
            sym("->"),
            [sym("val"), sym("i64")],
            [
                sym("let"),
                [
                    [
                        sym("bm"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]], 8]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("shr"), sym("bm"), 32], 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("hdr"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]], 0]
                            ],
                            [sym("ns"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 16], 3]],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), sym("ns")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("pr"),
                                        sym("val"),
                                        [
                                            sym("loadx"),
                                            sym("val"),
                                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]],
                                            sym("i"),
                                            8,
                                            16
                                        ]
                                    ],
                                    [
                                        sym("pk"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1]], 8]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("call"), "rt_w1d_key_eq", sym("pk"), sym("k")], 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("pv"),
                                                sym("val"),
                                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1]], 16]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("val->i64"), sym("pv")], [sym("val->i64"), sym("v")]],
                                            [sym("ret"), sym("hn"), 0]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("nhn"),
                                                    sym("val"),
                                                    [sym("call"), "rt_w1d_hnode_replace_kv", sym("hn"), sym("i"), sym("k"), sym("v")]
                                                ]
                                            ],
                                            [sym("ret"), sym("nhn"), 0]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nhn"),
                                    sym("val"),
                                    [sym("call"), "rt_w1d_hnode_insert_kv", sym("hn"), sym("ns"), 4294967296, sym("k"), sym("v")]
                                ]
                            ],
                            [sym("ret"), sym("nhn"), 1]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("bit"),
                            sym("i64"),
                            [
                                sym("zext"),
                                sym("i64"),
                                [
                                    sym("loadx"),
                                    sym("i32"),
                                    [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]],
                                    [sym("and"), sym("h_rem"), 31],
                                    4,
                                    0
                                ]
                            ]
                        ],
                        [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1]]]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("nhn"),
                                    sym("val"),
                                    [
                                        sym("call"),
                                        "rt_w1d_hnode_insert_kv",
                                        sym("hn"),
                                        sym("slot_idx"),
                                        [sym("or"), sym("bm"), sym("bit")],
                                        sym("k"),
                                        sym("v")
                                    ]
                                ]
                            ],
                            [sym("ret"), sym("nhn"), 1]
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
                                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5]],
                                    sym("slot_idx"),
                                    8,
                                    16
                                ]
                            ],
                            [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("ew"), 4], 0],
                            [
                                sym("let-mv"),
                                [[sym("nc"), sym("val")], [sym("added"), sym("i64")]],
                                [
                                    sym("call"),
                                    "rt_w1d_hnode_put",
                                    sym("el"),
                                    [sym("shr"), sym("h_rem"), 5],
                                    [sym("+"), sym("depth"), 5],
                                    sym("k"),
                                    sym("v")
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("val->i64"), sym("nc")], [sym("val->i64"), sym("el")]],
                                    [sym("ret"), sym("hn"), 0]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("nhn"),
                                            sym("val"),
                                            [sym("call"), "rt_w1d_hnode_replace", sym("hn"), sym("slot_idx"), sym("nc")]
                                        ]
                                    ],
                                    [sym("ret"), sym("nhn"), sym("added")]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("pk"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7]],
                                [sym("pkw"), sym("i64"), [sym("val->i64"), sym("pk")]],
                                [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                                [sym("ktg"), sym("i64"), [sym("and"), sym("kw"), 7]],
                                [sym("matched"), sym("i64"), 0],
                                [sym("h_old"), sym("i64"), 0],
                                [sym("have_h"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("ktg"), 3], [sym("=="), sym("ktg"), 0], [sym("=="), sym("ktg"), 7]],
                                [sym("if"), [sym("=="), sym("pkw"), sym("kw")], [sym("set!"), sym("matched"), 1]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("ktg"), 2], [sym("!="), [sym("tc-load"), sym("sandbox")], 2]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("pkw"), sym("kw")],
                                        [sym("set!"), sym("matched"), 1],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("and"), sym("pkw"), 7], 2],
                                            [
                                                sym("let"),
                                                [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6]]],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6], sym("kl")],
                                                    [
                                                        sym("set!"),
                                                        sym("matched"),
                                                        [
                                                            sym("call"),
                                                            "rt_w1d_eq_bytes_raw",
                                                            [sym("+"), sym("pkw"), 14],
                                                            sym("kl"),
                                                            [sym("+"), sym("kw"), 14],
                                                            sym("kl")
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("matched"), [sym("call"), "rt_w1d_key_eq_rem", sym("pk"), sym("k"), 1025, -1]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("matched"), 1],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("pv"),
                                            sym("val"),
                                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("el")]], 15]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("val->i64"), sym("pv")], [sym("val->i64"), sym("v")]],
                                        [sym("ret"), sym("hn"), 0]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("nhn"),
                                                sym("val"),
                                                [sym("call"), "rt_w1d_hnode_replace_kv", sym("hn"), sym("slot_idx"), sym("k"), sym("v")]
                                            ]
                                        ],
                                        [sym("ret"), sym("nhn"), 0]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("matched"), 2],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("h_old"), [sym("call"), "rt_val_hash", sym("pk")]],
                                    [sym("set!"), sym("have_h"), 1],
                                    [
                                        sym("if"),
                                        [
                                            sym("=="),
                                            [sym("if"), [sym("<"), sym("depth"), 64], [sym("shr"), sym("h_old"), sym("depth")], 0],
                                            sym("h_rem")
                                        ],
                                        [sym("call-void"), "rt_err_depth"]
                                    ]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("npr"), sym("val"), [sym("call"), "rt_b_cons", sym("k"), sym("v")]],
                                    [
                                        sym("pk2"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("el")]], 7]
                                    ],
                                    [sym("pk2w"), sym("i64"), [sym("val->i64"), sym("pk2")]],
                                    [sym("pk2t"), sym("i64"), [sym("and"), sym("pk2w"), 7]],
                                    [sym("h0"), sym("i64"), 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("have_h"), 0],
                                    [sym("set!"), sym("h0"), sym("h_old")],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("pk2t"), 3],
                                        [sym("set!"), sym("h0"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pk2w")], 13]],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("=="), sym("pk2t"), 0], [sym("=="), sym("pk2t"), 7]],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("seed"),
                                                        sym("i64"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0]
                                                    ],
                                                    [sym("x"), sym("i64"), [sym("xor"), sym("pk2w"), sym("seed")]],
                                                    [
                                                        sym("y"),
                                                        sym("i64"),
                                                        [sym("*"), [sym("xor"), sym("x"), [sym("shr"), sym("x"), 30]], -4658895280553007687]
                                                    ],
                                                    [
                                                        sym("z"),
                                                        sym("i64"),
                                                        [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27]], -7723592293110705685]
                                                    ]
                                                ],
                                                [sym("set!"), sym("h0"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31]]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("and"), [sym("=="), sym("pk2t"), 2], [sym("!="), [sym("tc-load"), sym("sandbox")], 2]],
                                                [
                                                    sym("set!"),
                                                    sym("h0"),
                                                    [
                                                        sym("call"),
                                                        "rt_w1d_hash_bytes_raw",
                                                        [sym("+"), sym("pk2w"), 14],
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pk2w")], 6]
                                                    ]
                                                ],
                                                [sym("set!"), sym("h0"), [sym("call"), "rt_val_hash", sym("pk2")]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("ndepth"), sym("i64"), [sym("+"), sym("depth"), 5]],
                                        [
                                            sym("h0_next"),
                                            sym("i64"),
                                            [sym("if"), [sym("<"), sym("ndepth"), 64], [sym("shr"), sym("h0"), sym("ndepth")], 0]
                                        ],
                                        [
                                            sym("sub"),
                                            sym("val"),
                                            [
                                                sym("call"),
                                                "rt_w1d_hnode_merge2",
                                                sym("el"),
                                                sym("npr"),
                                                sym("h0_next"),
                                                [sym("shr"), sym("h_rem"), 5],
                                                sym("ndepth")
                                            ]
                                        ],
                                        [
                                            sym("nhn"),
                                            sym("val"),
                                            [sym("call"), "rt_w1d_hnode_replace", sym("hn"), sym("slot_idx"), sym("sub")]
                                        ]
                                    ],
                                    [sym("ret"), sym("nhn"), 1]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_map_put_root_split_do",
            [
                [sym("m"), sym("val")],
                [sym("k"), sym("val")],
                [sym("v"), sym("val")],
                [sym("slot_idx"), sym("i64")],
                [sym("i01"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("rw"),
                        sym("i64"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11]]
                    ],
                    [
                        sym("totb"),
                        sym("i64"),
                        [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 8]
                    ]
                ],
                [
                    sym("if"),
                    [sym("u>"), [sym("+"), [sym("hp-get")], [sym("+"), sym("totb"), 80]], [sym("hl-get")]],
                    [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
                ],
                [
                    sym("let*"),
                    [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                    [sym("hp-set"), [sym("+"), sym("cur"), [sym("+"), sym("totb"), 80]]],
                    [sym("store"), sym("i64"), sym("pp"), 0, 6152],
                    [sym("store"), sym("val"), sym("pp"), 8, sym("k")],
                    [sym("store"), sym("val"), sym("pp"), 16, sym("v")],
                    [
                        sym("let*"),
                        [
                            [sym("i0"), sym("i64"), [sym("and"), sym("i01"), 31]],
                            [sym("i1"), sym("i64"), [sym("shr"), sym("i01"), 8]],
                            [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]],
                            [
                                sym("cbm"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), sym("i0"), 4, 0]],
                                    [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), sym("i1"), 4, 0]]
                                ]
                            ],
                            [
                                sym("r_src"),
                                sym("i64"),
                                [
                                    sym("-"),
                                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11]],
                                    5
                                ]
                            ],
                            [
                                sym("old_el"),
                                sym("val"),
                                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("r_src")], sym("slot_idx"), 8, 16]
                            ],
                            [sym("new_pr"), sym("val"), [sym("i64->val"), [sym("+"), sym("cur"), 1]]]
                        ],
                        [sym("store"), sym("i64"), sym("pp"), 24, 8424],
                        [sym("store"), sym("i64"), sym("pp"), 32, sym("cbm")],
                        [
                            sym("if"),
                            [sym("<"), sym("i0"), sym("i1")],
                            [
                                sym("progn"),
                                [sym("store"), sym("val"), sym("pp"), 40, sym("old_el")],
                                [sym("store"), sym("val"), sym("pp"), 48, sym("new_pr")]
                            ],
                            [
                                sym("progn"),
                                [sym("store"), sym("val"), sym("pp"), 40, sym("new_pr")],
                                [sym("store"), sym("val"), sym("pp"), 48, sym("old_el")]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("rt_p"), sym("i64"), [sym("+"), sym("cur"), 56]],
                                [sym("mp_new"), sym("i64"), [sym("+"), sym("rt_p"), sym("totb")]],
                                [sym("np"), sym("ptr"), [sym("i64->ptr"), sym("mp_new")]]
                            ],
                            [sym("store"), sym("i64"), sym("np"), 0, 6312],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("np"),
                                8,
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 3], 1]
                            ],
                            [sym("store"), sym("val"), sym("np"), 16, [sym("i64->val"), [sym("+"), sym("rt_p"), 5]]],
                            [
                                sym("let"),
                                [
                                    [sym("cd"), sym("ptr"), [sym("i64->ptr"), sym("rt_p")]],
                                    [sym("cs"), sym("ptr"), [sym("i64->ptr"), sym("r_src")]]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("totb"), 32],
                                    [
                                        sym("let"),
                                        [[sym("end32"), sym("i64"), [sym("-"), sym("mp_new"), 32]]],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("i64->ptr"), sym("end32")],
                                            0,
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), [sym("-"), sym("totb"), 32]]
                                        ],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            [sym("i64->ptr"), sym("end32")],
                                            16,
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), [sym("-"), sym("totb"), 16]]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("u<"), [sym("ptr->i64"), sym("cd")], sym("end32")],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("cd"),
                                                0,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 0]
                                            ],
                                            [
                                                sym("vstore"),
                                                [sym("vec"), sym("i8"), 16],
                                                sym("cd"),
                                                16,
                                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 16]
                                            ],
                                            [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 32]],
                                            [sym("set!"), sym("cs"), [sym("ptr+"), sym("cs"), 32]]
                                        ]
                                    ],
                                    [
                                        sym("progn"),
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            sym("cd"),
                                            0,
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), 0]
                                        ],
                                        [
                                            sym("vstore"),
                                            [sym("vec"), sym("i8"), 16],
                                            sym("cd"),
                                            [sym("-"), sym("totb"), 16],
                                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("cs"), [sym("-"), sym("totb"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("storex"),
                                sym("val"),
                                [sym("i64->ptr"), sym("rt_p")],
                                sym("slot_idx"),
                                8,
                                16,
                                [sym("i64->val"), [sym("+"), sym("cur"), 29]]
                            ],
                            [sym("ret"), [sym("i64->val"), [sym("+"), sym("mp_new"), 5]]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Returns the first half of the Group B persistent HAMT map routine bundle, in template order;
# xa-air-rt-w1d-map-routines (xa_air_rt_w1_data_hamt_b.aln) appends the second half.
def xa_air_rt_w1d_hamt_a_routines():
    return xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_hamt_part_01(),
            [xa_air_rt_w1d_hash_d_form()],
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

# Pure 4-arg `(ext-bytes-f32-beam-search q eb meta s)` copying & FBIP in-place builtin entrypoints.
def xa_air_rt_w1d_ext_bytes_f32_beam_api():
    return [
        [
            sym("routine"),
            "rt_w1d_eb_beam_chk",
            [[sym("q"), sym("val")], [sym("eb"), sym("val")], [sym("meta"), sym("val")], [sym("s"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("wq"), sym("i64"), [sym("val->i64"), sym("q")]],
                    [sym("we"), sym("i64"), [sym("val->i64"), sym("eb")]],
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("meta")]],
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wq"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], -5], 248], 88]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wq")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("we"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], -5], 248], 64]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wm"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wm")], -5], 248], 136]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("wm")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("ws"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5], 248], 56]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f64v", sym("ws")], [sym("ret"), 0]]
                ],
                [
                    sym("let-mv"),
                    [[sym("_base"), sym("i64")], [sym("blen"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    [
                        sym("let"),
                        [
                            [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wm")], 3]],
                            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3]],
                            [sym("qlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], 3]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("mlen"), 9], [sym("<"), sym("slen"), 4]],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("mp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wm"), 11]]],
                                [sym("vec_off"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 0]],
                                [sym("dim"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 8]],
                                [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 16]],
                                [sym("opos"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 24]],
                                [sym("npos"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 32]],
                                [sym("e0"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 40]],
                                [sym("pk_off"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 48]],
                                [sym("su"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 56]],
                                [sym("ef"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 64]],
                                [
                                    sym("ccap"),
                                    sym("i64"),
                                    [sym("f64->i64"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11]], 16]]
                                ],
                                [sym("vw"), sym("i64"), [sym("shr"), [sym("+"), sym("n"), 63], 6]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("<"), sym("dim"), 1],
                                    [sym(">"), sym("dim"), sym("qlen")],
                                    [sym(">"), sym("dim"), 268435456],
                                    [sym("<"), sym("n"), 1],
                                    [sym(">"), sym("n"), 2147483647],
                                    [sym("<"), sym("su"), 0],
                                    [sym(">="), sym("su"), sym("n")],
                                    [sym("<"), sym("ef"), 1],
                                    [sym(">"), sym("ef"), sym("n")],
                                    [sym(">"), sym("ef"), 4096],
                                    [sym("<"), sym("ccap"), 1],
                                    [sym(">"), sym("ccap"), 1048576],
                                    [sym("<"), sym("e0"), 0],
                                    [sym(">"), sym("e0"), 268435456],
                                    [sym("<"), sym("vec_off"), 0],
                                    [sym(">"), sym("vec_off"), sym("blen")],
                                    [
                                        sym(">"),
                                        sym("n"),
                                        [sym("udiv"), [sym("-"), sym("blen"), sym("vec_off")], [sym("shl"), sym("dim"), 2]]
                                    ],
                                    [sym("<"), sym("opos"), 0],
                                    [sym(">"), sym("opos"), sym("blen")],
                                    [sym(">"), [sym("+"), sym("n"), 1], [sym("udiv"), [sym("-"), sym("blen"), sym("opos")], 4]],
                                    [sym("<"), sym("npos"), 0],
                                    [sym(">"), sym("npos"), sym("blen")],
                                    [sym(">"), sym("e0"), [sym("udiv"), [sym("-"), sym("blen"), sym("npos")], 4]],
                                    [sym("<"), sym("pk_off"), 0],
                                    [sym(">"), sym("pk_off"), sym("blen")],
                                    [sym(">"), sym("n"), [sym("udiv"), [sym("-"), sym("blen"), sym("pk_off")], 24]],
                                    [
                                        sym(">"),
                                        [sym("+"), [sym("+"), 4, [sym("shl"), [sym("+"), sym("ef"), sym("ccap")], 1]], sym("vw")],
                                        sym("slen")
                                    ]
                                ],
                                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0]]
                            ],
                            [sym("ret"), 1]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_ext_bytes_f32_beam_search",
            [[sym("q"), sym("val")], [sym("eb"), sym("val")], [sym("meta"), sym("val")], [sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_eb_beam_chk", sym("q"), sym("eb"), sym("meta"), sym("s")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("let"),
                [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
                [
                    sym("let-mv"),
                    [[sym("base"), sym("i64")], [sym("_blen"), sym("i64")]],
                    [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_w1d_eb_beam_run",
                                [sym("val->i64"), sym("q")],
                                sym("base"),
                                [sym("val->i64"), sym("meta")],
                                [sym("val->i64"), sym("c")]
                            ],
                            0
                        ],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_ext_bytes_f32_beam_search",
            [[sym("q"), sym("val")], [sym("eb"), sym("val")], [sym("meta"), sym("val")], [sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0],
                [sym("tailcall"), "rt_b_ext_bytes_f32_beam_search", sym("q"), sym("eb"), sym("meta"), sym("s")]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_eb_beam_chk", sym("q"), sym("eb"), sym("meta"), sym("s")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("let-mv"),
                [[sym("base"), sym("i64")], [sym("_blen"), sym("i64")]],
                [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_w1d_eb_beam_run",
                            [sym("val->i64"), sym("q")],
                            sym("base"),
                            [sym("val->i64"), sym("meta")],
                            [sym("val->i64"), sym("s")]
                        ],
                        0
                    ],
                    [sym("ret"), [None]]
                ]
            ],
            [sym("ret"), sym("s")]
        ]
    ]

