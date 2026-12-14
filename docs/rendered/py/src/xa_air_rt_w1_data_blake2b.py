# [Alien pure view (python) | 15 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")

# Serialize a list of (low32 high32) 64-bit word pairs into little-endian bytes for static .rodata.
# local
def xa_air_rt_w1d_b2b_u64_bytes(hs, acc):
    if (hs is None):
        return reverse(acc)
    else:
        p = head(hs)
        lo = head(p)
        hi = head(tail(p))
        return xa_air_rt_w1d_b2b_u64_bytes(tail(hs), cons(
            ((hi >> 24) & 255),
            cons(
                ((hi >> 16) & 255),
                cons(
                    ((hi >> 8) & 255),
                    cons(
                        (hi & 255),
                        cons(((lo >> 24) & 255), cons(((lo >> 16) & 255), cons(((lo >> 8) & 255), cons((lo & 255), acc))))
                    )
                )
            )
        ))

# Static BLAKE2b and Argon2 data: 64-byte little-endian IV table and parameter validation error messages.
def xa_air_rt_w1d_blake2b_data():
    return [
        [
            sym("data"),
            "rt_d_blake2b_iv",
            "raw",
            xa_air_rt_w1d_b2b_u64_bytes(xa_air_rt_w1d_sha512_iv_halves(), None)
        ],
        [
            sym("data"),
            "rt_d_blake2b_bad",
            "string",
            "bytes-blake2b: invalid out-len (1..64), key (0..64), salt (0..16), or personal (0..16)\n"
        ],
        [
            sym("data"),
            "rt_d_argon2_bad",
            "string",
            "i32-vec-argon2-fill-block: invalid block vector, offset, or xor flag\n"
        ]
    ]

# RFC 7693 Section 2.7 message-word permutation rows for rounds 0..11 (rows 10 and 11 repeat 0 and 1).
# local
def xa_air_rt_w1d_b2b_sigma():
    return [
        [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15],
        [14, 10, 4, 8, 9, 15, 13, 6, 1, 12, 0, 2, 11, 7, 5, 3],
        [11, 8, 12, 0, 5, 2, 15, 13, 10, 14, 3, 6, 7, 1, 9, 4],
        [7, 9, 3, 1, 13, 12, 11, 14, 2, 6, 5, 10, 4, 0, 15, 8],
        [9, 0, 5, 7, 2, 4, 10, 15, 14, 1, 11, 12, 6, 8, 3, 13],
        [2, 12, 6, 10, 0, 11, 8, 3, 4, 13, 7, 5, 15, 14, 1, 9],
        [12, 5, 1, 15, 14, 13, 4, 10, 0, 7, 6, 3, 9, 2, 8, 11],
        [13, 11, 7, 14, 12, 1, 3, 9, 5, 0, 15, 4, 8, 6, 2, 10],
        [6, 15, 14, 9, 11, 3, 0, 8, 12, 2, 13, 7, 1, 4, 10, 5],
        [10, 2, 8, 4, 7, 6, 1, 5, 15, 11, 9, 14, 3, 12, 13, 0],
        [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15],
        [14, 10, 4, 8, 9, 15, 13, 6, 1, 12, 0, 2, 11, 7, 5, 3]
    ]

# Emit one RFC 7693 G(v, a, b, c, d, m[mx], m[my]) quarter-round; two-step rotates match xa-air-rotl-match.
# local
def xa_air_rt_w1d_b2b_g(va, vb, vc, vd, mx, my):
    return [
        [sym("set!"), va, [sym("+"), [sym("+"), va, vb], [sym("load"), sym("i64"), sym("bp"), (mx * 8)]]],
        [sym("set!"), vd, [sym("xor"), vd, va]],
        [sym("set!"), vd, [sym("or"), [sym("shr"), vd, 32], [sym("shl"), vd, 32]]],
        [sym("set!"), vc, [sym("+"), vc, vd]],
        [sym("set!"), vb, [sym("xor"), vb, vc]],
        [sym("set!"), vb, [sym("or"), [sym("shr"), vb, 24], [sym("shl"), vb, 40]]],
        [sym("set!"), va, [sym("+"), [sym("+"), va, vb], [sym("load"), sym("i64"), sym("bp"), (my * 8)]]],
        [sym("set!"), vd, [sym("xor"), vd, va]],
        [sym("set!"), vd, [sym("or"), [sym("shr"), vd, 16], [sym("shl"), vd, 48]]],
        [sym("set!"), vc, [sym("+"), vc, vd]],
        [sym("set!"), vb, [sym("xor"), vb, vc]],
        [sym("set!"), vb, [sym("or"), [sym("shr"), vb, 63], [sym("shl"), vb, 1]]]
    ]

# Emit all eight G quarter-rounds (four column, four diagonal) for one SIGMA row.
# local
def xa_air_rt_w1d_b2b_round(row):
    __th_1 = xa_air_rt_w1d_b2b_g(sym("v3"), sym("v4"), sym("v9"), sym("v14"), nth(14, row), nth(15, row))
    __th_2 = xa_append_fast(
        xa_air_rt_w1d_b2b_g(sym("v2"), sym("v7"), sym("v8"), sym("v13"), nth(12, row), nth(13, row)),
        __th_1
    )
    __th_3 = xa_append_fast(
        xa_air_rt_w1d_b2b_g(sym("v1"), sym("v6"), sym("v11"), sym("v12"), nth(10, row), nth(11, row)),
        __th_2
    )
    __th_4 = xa_append_fast(
        xa_air_rt_w1d_b2b_g(sym("v0"), sym("v5"), sym("v10"), sym("v15"), nth(8, row), nth(9, row)),
        __th_3
    )
    __th_5 = xa_append_fast(
        xa_air_rt_w1d_b2b_g(sym("v3"), sym("v7"), sym("v11"), sym("v15"), nth(6, row), nth(7, row)),
        __th_4
    )
    __th_6 = xa_append_fast(
        xa_air_rt_w1d_b2b_g(sym("v2"), sym("v6"), sym("v10"), sym("v14"), nth(4, row), nth(5, row)),
        __th_5
    )
    __th_7 = xa_append_fast(
        xa_air_rt_w1d_b2b_g(sym("v1"), sym("v5"), sym("v9"), sym("v13"), nth(2, row), nth(3, row)),
        __th_6
    )
    return xa_append_fast(
        xa_air_rt_w1d_b2b_g(sym("v0"), sym("v4"), sym("v8"), sym("v12"), nth(0, row), nth(1, row)),
        __th_7
    )

# Flatten all twelve unrolled BLAKE2b rounds in order with compile-time constant message offsets.
# local
def xa_air_rt_w1d_b2b_rounds(rows, acc):
    if (rows is None):
        return acc
    else:
        return xa_air_rt_w1d_b2b_rounds(tail(rows), xa_append_fast(acc, xa_air_rt_w1d_b2b_round(head(rows))))

# Fully unrolled constant-time 12-round RFC 7693 compression function `rt_w1d_blake2b_compress`.
# local
def xa_air_rt_w1d_blake2b_compress_routine():
    rounds = xa_air_rt_w1d_b2b_rounds(xa_air_rt_w1d_b2b_sigma(), None)
    return [
        sym("routine"),
        "rt_w1d_blake2b_compress",
        [
            [sym("st"), sym("ptr")],
            [sym("blk"), sym("i64")],
            [sym("t0"), sym("i64")],
            [sym("t1"), sym("i64")],
            [sym("f0"), sym("i64")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
                [sym("iv"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_blake2b_iv"]]]],
                [sym("v0"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0]],
                [sym("v1"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8]],
                [sym("v2"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16]],
                [sym("v3"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24]],
                [sym("v4"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32]],
                [sym("v5"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 40]],
                [sym("v6"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 48]],
                [sym("v7"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 56]],
                [sym("v8"), sym("i64"), [sym("load"), sym("i64"), sym("iv"), 0]],
                [sym("v9"), sym("i64"), [sym("load"), sym("i64"), sym("iv"), 8]],
                [sym("v10"), sym("i64"), [sym("load"), sym("i64"), sym("iv"), 16]],
                [sym("v11"), sym("i64"), [sym("load"), sym("i64"), sym("iv"), 24]],
                [sym("v12"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("iv"), 32], sym("t0")]],
                [sym("v13"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("iv"), 40], sym("t1")]],
                [sym("v14"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("iv"), 48], sym("f0")]],
                [sym("v15"), sym("i64"), [sym("load"), sym("i64"), sym("iv"), 56]]
            ],
            cons(sym("progn"), rounds),
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                0,
                [sym("xor"), [sym("load"), sym("i64"), sym("st"), 0], [sym("xor"), sym("v0"), sym("v8")]]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                8,
                [sym("xor"), [sym("load"), sym("i64"), sym("st"), 8], [sym("xor"), sym("v1"), sym("v9")]]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                16,
                [sym("xor"), [sym("load"), sym("i64"), sym("st"), 16], [sym("xor"), sym("v2"), sym("v10")]]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                24,
                [sym("xor"), [sym("load"), sym("i64"), sym("st"), 24], [sym("xor"), sym("v3"), sym("v11")]]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                32,
                [sym("xor"), [sym("load"), sym("i64"), sym("st"), 32], [sym("xor"), sym("v4"), sym("v12")]]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                40,
                [sym("xor"), [sym("load"), sym("i64"), sym("st"), 40], [sym("xor"), sym("v5"), sym("v13")]]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                48,
                [sym("xor"), [sym("load"), sym("i64"), sym("st"), 48], [sym("xor"), sym("v6"), sym("v14")]]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                56,
                [sym("xor"), [sym("load"), sym("i64"), sym("st"), 56], [sym("xor"), sym("v7"), sym("v15")]]
            ]
        ]
    ]

# BLAKE2b multi-block driver and builtin entrypoints (`bytes-blake2b` and `bytes-blake2b-param`).
# local
def xa_air_rt_w1d_blake2b_drivers():
    return [
        [
            sym("routine"),
            "rt_w1d_blake2b_zero128",
            [[sym("p"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("store"), sym("i64"), sym("p"), 0, 0],
            [sym("store"), sym("i64"), sym("p"), 8, 0],
            [sym("store"), sym("i64"), sym("p"), 16, 0],
            [sym("store"), sym("i64"), sym("p"), 24, 0],
            [sym("store"), sym("i64"), sym("p"), 32, 0],
            [sym("store"), sym("i64"), sym("p"), 40, 0],
            [sym("store"), sym("i64"), sym("p"), 48, 0],
            [sym("store"), sym("i64"), sym("p"), 56, 0],
            [sym("store"), sym("i64"), sym("p"), 64, 0],
            [sym("store"), sym("i64"), sym("p"), 72, 0],
            [sym("store"), sym("i64"), sym("p"), 80, 0],
            [sym("store"), sym("i64"), sym("p"), 88, 0],
            [sym("store"), sym("i64"), sym("p"), 96, 0],
            [sym("store"), sym("i64"), sym("p"), 104, 0],
            [sym("store"), sym("i64"), sym("p"), 112, 0],
            [sym("store"), sym("i64"), sym("p"), 120, 0]
        ],
        [
            sym("routine"),
            "rt_w1d_blake2b_raw",
            [
                [sym("od"), sym("i64")],
                [sym("ok"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("oo"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("od")], 8]],
                    [sym("klen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ok")], 8]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8]],
                    [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op")], 8]],
                    [sym("olen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oo")], 8]],
                    [sym("iv"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_blake2b_iv"]]]],
                    [sym("scr"), sym("ptr"), [sym("alloca"), 192]],
                    [sym("st"), sym("ptr"), sym("scr")],
                    [sym("blk"), sym("ptr"), [sym("ptr+"), sym("scr"), 64]],
                    [sym("t0"), sym("i64"), 0],
                    [sym("t1"), sym("i64"), 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("st"),
                    0,
                    [
                        sym("xor"),
                        [sym("load"), sym("i64"), sym("iv"), 0],
                        [sym("or"), [sym("or"), sym("olen"), [sym("shl"), sym("klen"), 8]], 16842752]
                    ]
                ],
                [sym("store"), sym("i64"), sym("st"), 8, [sym("load"), sym("i64"), sym("iv"), 8]],
                [sym("store"), sym("i64"), sym("st"), 16, [sym("load"), sym("i64"), sym("iv"), 16]],
                [sym("store"), sym("i64"), sym("st"), 24, [sym("load"), sym("i64"), sym("iv"), 24]],
                [sym("store"), sym("i64"), sym("st"), 32, [sym("load"), sym("i64"), sym("iv"), 32]],
                [sym("store"), sym("i64"), sym("st"), 40, [sym("load"), sym("i64"), sym("iv"), 40]],
                [sym("store"), sym("i64"), sym("st"), 48, [sym("load"), sym("i64"), sym("iv"), 48]],
                [sym("store"), sym("i64"), sym("st"), 56, [sym("load"), sym("i64"), sym("iv"), 56]],
                [
                    sym("if"),
                    [sym(">"), sym("slen"), 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("blk"), 0, 0],
                        [sym("store"), sym("i64"), sym("blk"), 8, 0],
                        [sym("memcpy"), sym("blk"), [sym("i64->ptr"), [sym("+"), sym("os"), 16]], sym("slen")],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("st"),
                            32,
                            [sym("xor"), [sym("load"), sym("i64"), sym("st"), 32], [sym("load"), sym("i64"), sym("blk"), 0]]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("st"),
                            40,
                            [sym("xor"), [sym("load"), sym("i64"), sym("st"), 40], [sym("load"), sym("i64"), sym("blk"), 8]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("plen"), 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("blk"), 0, 0],
                        [sym("store"), sym("i64"), sym("blk"), 8, 0],
                        [sym("memcpy"), sym("blk"), [sym("i64->ptr"), [sym("+"), sym("op"), 16]], sym("plen")],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("st"),
                            48,
                            [sym("xor"), [sym("load"), sym("i64"), sym("st"), 48], [sym("load"), sym("i64"), sym("blk"), 0]]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("st"),
                            56,
                            [sym("xor"), [sym("load"), sym("i64"), sym("st"), 56], [sym("load"), sym("i64"), sym("blk"), 8]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("klen"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w1d_blake2b_zero128", sym("blk")],
                        [sym("memcpy"), sym("blk"), [sym("i64->ptr"), [sym("+"), sym("ok"), 16]], sym("klen")],
                        [sym("set!"), sym("t0"), 128],
                        [
                            sym("if"),
                            [sym("=="), sym("dlen"), 0],
                            [sym("call-void"), "rt_w1d_blake2b_compress", sym("st"), [sym("ptr->i64"), sym("blk")], 128, 0, -1],
                            [sym("call-void"), "rt_w1d_blake2b_compress", sym("st"), [sym("ptr->i64"), sym("blk")], 128, 0, 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym(">"), sym("dlen"), 0], [sym("=="), sym("klen"), 0]],
                    [
                        sym("let"),
                        [[sym("pos"), sym("i64"), 0], [sym("dp"), sym("i64"), [sym("+"), sym("od"), 16]]],
                        [
                            sym("while"),
                            [sym(">"), [sym("-"), sym("dlen"), sym("pos")], 128],
                            [
                                sym("let"),
                                [[sym("nt0"), sym("i64"), [sym("+"), sym("t0"), 128]]],
                                [
                                    sym("set!"),
                                    sym("t1"),
                                    [sym("+"), sym("t1"), [sym("select"), [sym("u<"), sym("nt0"), sym("t0")], 1, 0]]
                                ],
                                [sym("set!"), sym("t0"), sym("nt0")]
                            ],
                            [
                                sym("call-void"),
                                "rt_w1d_blake2b_compress",
                                sym("st"),
                                [sym("+"), sym("dp"), sym("pos")],
                                sym("t0"),
                                sym("t1"),
                                0
                            ],
                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 128]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("rem"), sym("i64"), [sym("-"), sym("dlen"), sym("pos")]],
                                [sym("nt0"), sym("i64"), [sym("+"), sym("t0"), sym("rem")]]
                            ],
                            [
                                sym("set!"),
                                sym("t1"),
                                [sym("+"), sym("t1"), [sym("select"), [sym("u<"), sym("nt0"), sym("t0")], 1, 0]]
                            ],
                            [sym("set!"), sym("t0"), sym("nt0")],
                            [
                                sym("if"),
                                [sym("=="), sym("rem"), 128],
                                [
                                    sym("call-void"),
                                    "rt_w1d_blake2b_compress",
                                    sym("st"),
                                    [sym("+"), sym("dp"), sym("pos")],
                                    sym("t0"),
                                    sym("t1"),
                                    -1
                                ],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w1d_blake2b_zero128", sym("blk")],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("rem"), 0],
                                        [sym("memcpy"), sym("blk"), [sym("i64->ptr"), [sym("+"), sym("dp"), sym("pos")]], sym("rem")]
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_blake2b_compress",
                                        sym("st"),
                                        [sym("ptr->i64"), sym("blk")],
                                        sym("t0"),
                                        sym("t1"),
                                        -1
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [sym("memcpy"), [sym("i64->ptr"), [sym("+"), sym("oo"), 16]], sym("st"), sym("olen")],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("scr"), 192],
                [sym("call-void"), "rt_w1d_blake2b_compress", sym("st"), [sym("ptr->i64"), sym("blk")], 0, 0, 0],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 64]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_blake2b_param",
            [
                [sym("data"), sym("val")],
                [sym("olen_v"), sym("val")],
                [sym("key"), sym("val")],
                [sym("salt"), sym("val")],
                [sym("pers"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("data")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("olen_v")]],
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("salt")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pers")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wd"), 7], 2],
                        [sym("!="), [sym("and"), sym("wk"), 7], 2],
                        [sym("!="), [sym("and"), sym("ws"), 7], 2],
                        [sym("!="), [sym("and"), sym("wp"), 7], 2]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7], 0], [sym("tailcall"), "rt_w1d_err_not_num_val"]],
                [
                    sym("let"),
                    [
                        [sym("olen"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wd"), 2]], 8]],
                        [sym("klen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8]],
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8]],
                        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), [sym("-"), sym("olen"), 1], 63],
                            [sym("u>"), sym("klen"), 64],
                            [sym("u>"), sym("slen"), 16],
                            [sym("u>"), sym("plen"), 16]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_blake2b_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [
                                sym("+"),
                                [sym("+"), 1, [sym("select"), [sym(">"), sym("klen"), 0], 1, 0]],
                                [sym("shr"), sym("dlen"), 7]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("olen")]],
                            [sym("od"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data")], 2]],
                            [sym("ok"), sym("i64"), [sym("-"), [sym("val->i64"), sym("key")], 2]],
                            [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("salt")], 2]],
                            [sym("op"), sym("i64"), [sym("-"), [sym("val->i64"), sym("pers")], 2]],
                            [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                        ],
                        [sym("call-void"), "rt_w1d_blake2b_raw", sym("od"), sym("ok"), sym("os"), sym("op"), sym("oo")],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_blake2b",
            [[sym("data"), sym("val")], [sym("olen_v"), sym("val")], [sym("key"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("tailcall"),
                "rt_b_bytes_blake2b_param",
                sym("data"),
                sym("olen_v"),
                sym("key"),
                [sym("data"), "rt_d_empty"],
                [sym("data"), "rt_d_empty"]
            ]
        ]
    ]

# Emit one RFC 9106 Argon2 GB(va, vb, vc, vd) quarter-round in native 64-bit i64 arithmetic.
# local
def xa_air_rt_w1d_a2_gb(va, vb, vc, vd):
    return [
        [
            sym("set!"),
            va,
            [
                sym("+"),
                [sym("+"), va, vb],
                [sym("shl"), [sym("*"), [sym("and"), va, 4294967295], [sym("and"), vb, 4294967295]], 1]
            ]
        ],
        [sym("set!"), vd, [sym("xor"), vd, va]],
        [sym("set!"), vd, [sym("or"), [sym("shr"), vd, 32], [sym("shl"), vd, 32]]],
        [
            sym("set!"),
            vc,
            [
                sym("+"),
                [sym("+"), vc, vd],
                [sym("shl"), [sym("*"), [sym("and"), vc, 4294967295], [sym("and"), vd, 4294967295]], 1]
            ]
        ],
        [sym("set!"), vb, [sym("xor"), vb, vc]],
        [sym("set!"), vb, [sym("or"), [sym("shr"), vb, 24], [sym("shl"), vb, 40]]],
        [
            sym("set!"),
            va,
            [
                sym("+"),
                [sym("+"), va, vb],
                [sym("shl"), [sym("*"), [sym("and"), va, 4294967295], [sym("and"), vb, 4294967295]], 1]
            ]
        ],
        [sym("set!"), vd, [sym("xor"), vd, va]],
        [sym("set!"), vd, [sym("or"), [sym("shr"), vd, 16], [sym("shl"), vd, 48]]],
        [
            sym("set!"),
            vc,
            [
                sym("+"),
                [sym("+"), vc, vd],
                [sym("shl"), [sym("*"), [sym("and"), vc, 4294967295], [sym("and"), vd, 4294967295]], 1]
            ]
        ],
        [sym("set!"), vb, [sym("xor"), vb, vc]],
        [sym("set!"), vb, [sym("or"), [sym("shr"), vb, 63], [sym("shl"), vb, 1]]]
    ]

# Flatten all eight RFC 9106 Argon2 P quarter-rounds (four column, four diagonal) over v0..v15.
# local
def xa_air_rt_w1d_a2_p_ops():
    __th_1 = xa_air_rt_w1d_a2_gb(sym("v3"), sym("v4"), sym("v9"), sym("v14"))
    __th_2 = xa_append_fast(xa_air_rt_w1d_a2_gb(sym("v2"), sym("v7"), sym("v8"), sym("v13")), __th_1)
    __th_3 = xa_append_fast(xa_air_rt_w1d_a2_gb(sym("v1"), sym("v6"), sym("v11"), sym("v12")), __th_2)
    __th_4 = xa_append_fast(xa_air_rt_w1d_a2_gb(sym("v0"), sym("v5"), sym("v10"), sym("v15")), __th_3)
    __th_5 = xa_append_fast(xa_air_rt_w1d_a2_gb(sym("v3"), sym("v7"), sym("v11"), sym("v15")), __th_4)
    __th_6 = xa_append_fast(xa_air_rt_w1d_a2_gb(sym("v2"), sym("v6"), sym("v10"), sym("v14")), __th_5)
    __th_7 = xa_append_fast(xa_air_rt_w1d_a2_gb(sym("v1"), sym("v5"), sym("v9"), sym("v13")), __th_6)
    return xa_append_fast(xa_air_rt_w1d_a2_gb(sym("v0"), sym("v4"), sym("v8"), sym("v12")), __th_7)

# Build `let*` bindings loading v0..v15 from `base` with 128-bit pair stride `pstep` (16 for row, 128 for col).
# local
def xa_air_rt_w1d_a2_loads(i, pstep, acc):
    if al_num_eq(i, 16):
        return reverse(acc)
    else:
        pair = al_div(i, 2)
        word = (i % 2)
        off = ((pair * pstep) + (word * 8))
        nm = string_to_symbol(("v" + str(i)))
        return xa_air_rt_w1d_a2_loads((i + 1), pstep, cons([nm, sym("i64"), [sym("load"), sym("i64"), sym("base"), off]], acc))

# Build stores writing v0..v15 back to `base` with 128-bit pair stride `pstep` (16 for row, 128 for col).
# local
def xa_air_rt_w1d_a2_stores(i, pstep, acc):
    if al_num_eq(i, 16):
        return reverse(acc)
    else:
        pair = al_div(i, 2)
        word = (i % 2)
        off = ((pair * pstep) + (word * 8))
        nm = string_to_symbol(("v" + str(i)))
        return xa_air_rt_w1d_a2_stores((i + 1), pstep, cons([sym("store"), sym("i64"), sym("base"), off, nm], acc))

# Build one portable 64-bit RFC 9106 Argon2 permutation routine (`rt_w1d_argon2_p_row` or `rt_w1d_argon2_p_col`).
# local
def xa_air_rt_w1d_a2_p_routine(rname, pstep):
    return [
        sym("routine"),
        rname,
        [[sym("base"), sym("ptr")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            xa_air_rt_w1d_a2_loads(0, pstep, None),
            cons(
                sym("progn"),
                xa_append_fast(xa_air_rt_w1d_a2_p_ops(), xa_air_rt_w1d_a2_stores(0, pstep, None))
            )
        ]
    ]

# Portable 64-bit Argon2 block compression driver, SIMD dispatch, and pure/FBIP `i32-vec-argon2-fill-block` entries.
# local
def xa_air_rt_w1d_argon2_drivers():
    return [
        [
            sym("routine"),
            "rt_w1d_argon2_fill_block_sw",
            [
                [sym("dstp"), sym("i64")],
                [sym("prevp"), sym("i64")],
                [sym("refp"), sym("i64")],
                [sym("xorp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("scr"), sym("ptr"), [sym("alloca"), 2048]],
                    [sym("rbuf"), sym("ptr"), sym("scr")],
                    [sym("zbuf"), sym("ptr"), [sym("ptr+"), sym("scr"), 1024]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 1024],
                    [
                        sym("let"),
                        [[sym("w"), sym("i64"), 0]],
                        [
                            sym("if"),
                            [sym("!="), sym("prevp"), 0],
                            [
                                sym("set!"),
                                sym("w"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("prevp"), sym("i")]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("refp"), 0],
                            [
                                sym("set!"),
                                sym("w"),
                                [
                                    sym("xor"),
                                    sym("w"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("refp"), sym("i")]], 0]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), sym("rbuf"), sym("i"), sym("w")],
                        [sym("store"), sym("i64"), sym("zbuf"), sym("i"), sym("w")]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [
                    sym("let"),
                    [[sym("r"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("r"), 8],
                        [sym("call-void"), "rt_w1d_argon2_p_row", [sym("ptr+"), sym("zbuf"), [sym("shl"), sym("r"), 7]]],
                        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("c"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("c"), 8],
                        [sym("call-void"), "rt_w1d_argon2_p_col", [sym("ptr+"), sym("zbuf"), [sym("shl"), sym("c"), 4]]],
                        [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                    ]
                ],
                [sym("set!"), sym("i"), 0],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 1024],
                    [
                        sym("let"),
                        [
                            [
                                sym("o"),
                                sym("i64"),
                                [
                                    sym("xor"),
                                    [sym("load"), sym("i64"), sym("rbuf"), sym("i")],
                                    [sym("load"), sym("i64"), sym("zbuf"), sym("i")]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("xorp"), 0],
                            [
                                sym("set!"),
                                sym("o"),
                                [
                                    sym("xor"),
                                    sym("o"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("dstp"), sym("i")]], 0]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("dstp"), sym("i")]], 0, sym("o")]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("scr"), 2048]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_argon2_fill_block_raw",
            [
                [sym("dstp"), sym("i64")],
                [sym("prevp"), sym("i64")],
                [sym("refp"), sym("i64")],
                [sym("xorp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("and"), [sym("!="), sym("prevp"), 0], [sym("!="), sym("refp"), 0]],
                [
                    sym("let"),
                    [[sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 16], 0],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("call"), "rt_argon2_fill_block_avx512", sym("dstp"), sym("prevp"), sym("refp"), sym("xorp")],
                                1
                            ],
                            [sym("ret")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 4], 0],
                        [
                            sym("if"),
                            [
                                sym("=="),
                                [sym("call"), "rt_argon2_fill_block_avx2", sym("dstp"), sym("prevp"), sym("refp"), sym("xorp")],
                                1
                            ],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            [
                sym("call-void"),
                "rt_w1d_argon2_fill_block_sw",
                sym("dstp"),
                sym("prevp"),
                sym("refp"),
                sym("xorp")
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_argon2_fill_block",
            [
                [sym("affine"), sym("i64")],
                [sym("dst"), sym("val")],
                [sym("doffv"), sym("val")],
                [sym("prev"), sym("val")],
                [sym("poffv"), sym("val")],
                [sym("ref"), sym("val")],
                [sym("roffv"), sym("val")],
                [sym("xorpv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                    [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]],
                    [sym("rw"), sym("i64"), [sym("val->i64"), sym("ref")]],
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("doffv")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("poffv")]],
                    [sym("wr"), sym("i64"), [sym("val->i64"), sym("roffv")]],
                    [sym("wx"), sym("i64"), [sym("val->i64"), sym("xorpv")]],
                    [sym("nilw"), sym("i64"), [sym("val->i64"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("dw")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 184],
                    [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("dw")]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("or"), sym("wd"), sym("wp")], [sym("or"), sym("wr"), sym("wx")]], 7],
                        0
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("doff"), sym("i64"), [sym("sar"), sym("wd"), 3]],
                        [sym("poff"), sym("i64"), [sym("sar"), sym("wp"), 3]],
                        [sym("roff"), sym("i64"), [sym("sar"), sym("wr"), 3]],
                        [sym("xorp"), sym("i64"), [sym("sar"), sym("wx"), 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("xorp"), 0], [sym(">"), sym("xorp"), 1]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_argon2_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("doff"), 0], [sym(">"), sym("doff"), [sym("-"), sym("dlen"), 256]]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("pw"), sym("nilw")],
                        [
                            sym("if"),
                            [sym("!="), sym("poff"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_argon2_bad"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("pw"), 7], 5],
                                [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("pw")]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5], 248], 184],
                                [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("pw")]
                            ],
                            [
                                sym("let"),
                                [[sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3]]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<"), sym("poff"), 0], [sym(">"), sym("poff"), [sym("-"), sym("plen"), 256]]],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("rw"), sym("nilw")],
                        [
                            sym("if"),
                            [sym("!="), sym("roff"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_argon2_bad"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("rw"), 7], 5],
                                [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("rw")]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5], 248], 184],
                                [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("rw")]
                            ],
                            [
                                sym("let"),
                                [[sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3]]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<"), sym("roff"), 0], [sym(">"), sym("roff"), [sym("-"), sym("rlen"), 256]]],
                                    [sym("tailcall"), "rt_prim_oob_val"]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                            [sym("reuse"), sym("i64"), 0],
                            [sym("obj"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("affine"), 0],
                                [sym("!="), sym("sb"), 2],
                                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("dst")], 5]], 1]
                            ],
                            [sym("set!"), sym("reuse"), 1]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sb"), 2],
                            [
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                [
                                    sym("+"),
                                    16,
                                    [
                                        sym("if"),
                                        [sym("=="), sym("reuse"), 0],
                                        [sym("shr"), [sym("and"), [sym("+"), [sym("shl"), sym("dlen"), 2], 23], -8], 6],
                                        0
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("reuse"), 1],
                            [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("dst")], 5]],
                            [
                                sym("let"),
                                [[sym("total"), sym("i64"), [sym("and"), [sym("+"), [sym("shl"), sym("dlen"), 2], 23], -8]]],
                                [sym("set!"), sym("obj"), [sym("call"), "rt_alloc", sym("total")]],
                                [
                                    sym("let"),
                                    [[sym("dsrc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5]]],
                                    [
                                        sym("memcpy"),
                                        [sym("i64->ptr"), [sym("+"), sym("obj"), 8]],
                                        [sym("i64->ptr"), [sym("+"), sym("dsrc"), 8]],
                                        [sym("-"), sym("total"), 8]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("obj")],
                                        0,
                                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dsrc")], 0], -5]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("obj"), 5]]],
                                [sym("dstp"), sym("i64"), [sym("+"), [sym("+"), sym("obj"), 16], [sym("shl"), sym("doff"), 2]]],
                                [
                                    sym("prevp"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("val->i64"), sym("prev")], sym("nilw")],
                                        0,
                                        [
                                            sym("+"),
                                            [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 5], 16],
                                            [sym("shl"), sym("poff"), 2]
                                        ]
                                    ]
                                ],
                                [
                                    sym("refp"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("val->i64"), sym("ref")], sym("nilw")],
                                        0,
                                        [
                                            sym("+"),
                                            [sym("+"), [sym("-"), [sym("val->i64"), sym("ref")], 5], 16],
                                            [sym("shl"), sym("roff"), 2]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("call-void"),
                                "rt_w1d_argon2_fill_block_raw",
                                sym("dstp"),
                                sym("prevp"),
                                sym("refp"),
                                sym("xorp")
                            ],
                            [sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_i32_vec_argon2_fill_block",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("prev"), sym("val")],
                [sym("poff"), sym("val")],
                [sym("ref"), sym("val")],
                [sym("roff"), sym("val")],
                [sym("xorp"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_argon2_fill_block",
                0,
                sym("dst"),
                sym("doff"),
                sym("prev"),
                sym("poff"),
                sym("ref"),
                sym("roff"),
                sym("xorp")
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_i32_vec_argon2_fill_block",
            [
                [sym("dst"), sym("val")],
                [sym("doff"), sym("val")],
                [sym("prev"), sym("val")],
                [sym("poff"), sym("val")],
                [sym("ref"), sym("val")],
                [sym("roff"), sym("val")],
                [sym("xorp"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_argon2_fill_block",
                1,
                sym("dst"),
                sym("doff"),
                sym("prev"),
                sym("poff"),
                sym("ref"),
                sym("roff"),
                sym("xorp")
            ]
        ]
    ]

# Complete BLAKE2b and Argon2 routine list merged into `xa-air-rt-w1d-routines`.
def xa_air_rt_w1d_blake2b_routines():
    return cons(
        xa_air_rt_w1d_blake2b_compress_routine(),
        xa_append_fast(
            xa_air_rt_w1d_blake2b_drivers(),
            cons(
                xa_air_rt_w1d_a2_p_routine("rt_w1d_argon2_p_row", 16),
                cons(xa_air_rt_w1d_a2_p_routine("rt_w1d_argon2_p_col", 128), xa_air_rt_w1d_argon2_drivers())
            )
        )
    )

