# [Alien pure view (python) | 14 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)

# Serialize a list of unsigned 32-bit integers into little-endian bytes for static .rodata.
# local
def xa_air_rt_w1d_sha1_u32_bytes(ws, acc):
    if (ws is None):
        return reverse(acc)
    else:
        w = head(ws)
        return xa_air_rt_w1d_sha1_u32_bytes(tail(ws), cons(((w >> 24) & 255), cons(((w >> 16) & 255), cons(((w >> 8) & 255), cons((w & 255), acc)))))

# Static FIPS 180-4 Section 5.3.1 SHA-1 initial hash values H0..H4 in native little-endian u32 order.
def xa_air_rt_w1d_sha1_data():
    return [
        [
            sym("data"),
            "rt_d_sha1_iv",
            "raw",
            xa_air_rt_w1d_sha1_u32_bytes([1732584193, 4023233417, 2562383102, 271733878, 3285377520], None)
        ]
    ]

# Emit the core state-update pair for one SHA-1 round `rnd` using current schedule word `w`.
# local
def xa_air_rt_w1d_sha1_step(rnd, va, vb, vc, vd, ve):
    fexpr = ([sym("xor"), vd, [sym("and"), vb, [sym("xor"), vc, vd]]] if (rnd < 20) else ([sym("xor"), vb, [sym("xor"), vc, vd]] if (rnd < 40) else ([sym("or"), [sym("and"), vb, vc], [sym("and"), vd, [sym("or"), vb, vc]]] if (rnd < 60) else [sym("xor"), vb, [sym("xor"), vc, vd]])))
    kconst = (1518500249 if (rnd < 20) else (1859775393 if (rnd < 40) else (-1894007588 if (rnd < 60) else -899497514)))
    return [
        [
            sym("set!"),
            ve,
            [sym("+"), [sym("+"), [sym("+"), ve, [sym("rotr32"), va, 27]], [sym("+"), fexpr, kconst]], sym("w")]
        ],
        [sym("set!"), vb, [sym("rotr32"), vb, 2]]
    ]

# Emit cyclic 16-word message-schedule expansion and state update for SHA-1 round `rnd` in 16..79.
# local
def xa_air_rt_w1d_sha1_sched_step(rnd, va, vb, vc, vd, ve):
    s = (rnd & 15)
    i2 = ((s + 2) & 15)
    i8 = ((s + 8) & 15)
    i13 = ((s + 13) & 15)
    wload = [
        sym("set!"),
        sym("w"),
        [
            sym("rotr32"),
            [
                sym("xor"),
                [
                    sym("xor"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), (i13 * 4)]],
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), (i8 * 4)]]
                ],
                [
                    sym("xor"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), (i2 * 4)]],
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("wp"), (s * 4)]]
                ]
            ],
            31
        ]
    ]
    step = xa_air_rt_w1d_sha1_step(rnd, va, vb, vc, vd, ve)
    if (rnd < 77):
        return cons(
            wload,
            cons([sym("store"), sym("i32"), sym("wp"), (s * 4), [sym("trunc"), sym("i32"), sym("w")]], step)
        )
    else:
        return cons(wload, step)

# Flatten all 80 unrolled SHA-1 rounds while rotating the five working variable names each step.
# local
def xa_air_rt_w1d_sha1_rounds(rnd, stvars, acc):
    if (rnd >= 80):
        return acc
    else:
        va = nth(0, stvars)
        vb = nth(1, stvars)
        vc = nth(2, stvars)
        vd = nth(3, stvars)
        ve = nth(4, stvars)
        nst = [ve, va, vb, vc, vd]
        stmts = ((
            lambda step:
                (
                    cons(
                        [sym("set!"), sym("qw"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), (rnd * 4)]]],
                        cons(
                            [sym("set!"), sym("w"), [sym("shr"), sym("qw"), 32]],
                            cons([sym("store"), sym("i32"), sym("wp"), (rnd * 4), [sym("trunc"), sym("i32"), sym("w")]], step)
                        )
                    )
                    if al_num_eq((rnd & 1), 0)
                    else cons(
                        [sym("set!"), sym("w"), sym("qw")],
                        cons([sym("store"), sym("i32"), sym("wp"), (rnd * 4), [sym("trunc"), sym("i32"), sym("w")]], step)
                    )
                )
        )(xa_air_rt_w1d_sha1_step(rnd, va, vb, vc, vd, ve)) if (rnd < 16) else xa_air_rt_w1d_sha1_sched_step(rnd, va, vb, vc, vd, ve))
        return xa_air_rt_w1d_sha1_rounds((rnd + 1), nst, xa_append_fast(acc, stmts))

# Fully unrolled constant-time 80-round FIPS 180-4 SHA-1 multi-block compressor `rt_w1d_sha1_compress`.
# local
def xa_air_rt_w1d_sha1_compress_routine():
    rounds = xa_air_rt_w1d_sha1_rounds(0, [sym("a"), sym("b"), sym("c"), sym("d"), sym("e")], None)
    return [
        sym("routine"),
        "rt_w1d_sha1_compress",
        [
            [sym("st"), sym("ptr")],
            [sym("blk"), sym("i64")],
            [sym("nblks"), sym("i64")],
            [sym("wp"), sym("ptr")]
        ],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
                [sym("rem"), sym("i64"), sym("nblks")],
                [sym("qw"), sym("i64"), 0],
                [sym("w"), sym("i64"), 0]
            ],
            [
                sym("while"),
                [sym(">"), sym("rem"), 0],
                [
                    sym("let"),
                    [
                        [sym("a"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 0]]],
                        [sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 4]]],
                        [sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 8]]],
                        [sym("d"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 12]]],
                        [sym("e"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 16]]]
                    ],
                    cons(sym("progn"), rounds),
                    [
                        sym("store"),
                        sym("i32"),
                        sym("st"),
                        0,
                        [
                            sym("trunc"),
                            sym("i32"),
                            [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 0]], sym("a")]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("st"),
                        4,
                        [
                            sym("trunc"),
                            sym("i32"),
                            [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 4]], sym("b")]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("st"),
                        8,
                        [
                            sym("trunc"),
                            sym("i32"),
                            [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 8]], sym("c")]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("st"),
                        12,
                        [
                            sym("trunc"),
                            sym("i32"),
                            [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 12]], sym("d")]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("st"),
                        16,
                        [
                            sym("trunc"),
                            sym("i32"),
                            [sym("+"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("st"), 16]], sym("e")]
                        ]
                    ],
                    [sym("set!"), sym("bp"), [sym("ptr+"), sym("bp"), 64]],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]
                ]
            ]
        ]
    ]

# SHA-1 block-zero helper, HW leaf stub, raw driver and `bytes-sha1` builtin entrypoint.
# local
def xa_air_rt_w1d_sha1_hash_routines():
    return [
        [
            sym("routine"),
            "rt_sha1_blocks_shani",
            [[sym("st"), sym("ptr")], [sym("blk"), sym("i64")], [sym("nblks"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("noinline"), sym("hw-sha1")],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_w1d_sha1_zero64",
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
            [sym("store"), sym("i64"), sym("p"), 56, 0]
        ],
        [
            sym("routine"),
            "rt_w1d_sha1_raw",
            [[sym("mp"), sym("i64")], [sym("mlen"), sym("i64")], [sym("op"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("iv"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha1_iv"]]]],
                    [
                        sym("shani"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ],
                    [sym("scr"), sym("ptr"), [sym("alloca"), 224]],
                    [sym("st"), sym("ptr"), sym("scr")],
                    [sym("wp"), sym("ptr"), [sym("ptr+"), sym("scr"), 24]],
                    [sym("blk"), sym("ptr"), [sym("ptr+"), sym("scr"), 88]],
                    [sym("nfull"), sym("i64"), [sym("shr"), sym("mlen"), 6]],
                    [sym("rem"), sym("i64"), [sym("and"), sym("mlen"), 63]]
                ],
                [sym("store"), sym("i64"), sym("st"), 0, [sym("load"), sym("i64"), sym("iv"), 0]],
                [sym("store"), sym("i64"), sym("st"), 8, [sym("load"), sym("i64"), sym("iv"), 8]],
                [sym("store"), sym("i32"), sym("st"), 16, [sym("load"), sym("i32"), sym("iv"), 16]],
                [
                    sym("if"),
                    [sym(">"), sym("nfull"), 0],
                    [
                        sym("if"),
                        [sym("=="), sym("shani"), 1],
                        [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), sym("mp"), sym("nfull")],
                        [sym("call-void"), "rt_w1d_sha1_compress", sym("st"), sym("mp"), sym("nfull"), sym("wp")]
                    ]
                ],
                [sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
                [
                    sym("if"),
                    [sym(">="), sym("rem"), 56],
                    [sym("call-void"), "rt_w1d_sha1_zero64", [sym("ptr+"), sym("blk"), 64]]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("rem"), 0],
                    [
                        sym("memcpy"),
                        sym("blk"),
                        [sym("i64->ptr"), [sym("+"), sym("mp"), [sym("shl"), sym("nfull"), 6]]],
                        sym("rem")
                    ]
                ],
                [sym("store"), sym("i8"), sym("blk"), sym("rem"), [sym("trunc"), sym("i8"), 128]],
                [
                    sym("let"),
                    [[sym("nb"), sym("i64"), [sym("if"), [sym(">="), sym("rem"), 56], 2, 1]]],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("blk"),
                        [sym("-"), [sym("shl"), sym("nb"), 6], 8],
                        [sym("bswap64"), [sym("shl"), sym("mlen"), 3]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("shani"), 1],
                        [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), [sym("ptr->i64"), sym("blk")], sym("nb")],
                        [
                            sym("call-void"),
                            "rt_w1d_sha1_compress",
                            sym("st"),
                            [sym("ptr->i64"), sym("blk")],
                            sym("nb"),
                            sym("wp")
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]]],
                    [sym("store"), sym("i32"), sym("o"), 0, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 0]]],
                    [sym("store"), sym("i32"), sym("o"), 4, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 4]]],
                    [sym("store"), sym("i32"), sym("o"), 8, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 8]]],
                    [sym("store"), sym("i32"), sym("o"), 12, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 12]]],
                    [sym("store"), sym("i32"), sym("o"), 16, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 16]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("shani"), 1],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("st"), 0, 0],
                        [sym("store"), sym("i64"), sym("st"), 8, 0],
                        [sym("store"), sym("i64"), sym("st"), 16, 0],
                        [sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
                        [
                            sym("if"),
                            [sym(">="), sym("rem"), 56],
                            [sym("call-void"), "rt_w1d_sha1_zero64", [sym("ptr+"), sym("blk"), 64]]
                        ]
                    ],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("scr"), 224]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_sha1",
            [[sym("data"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("wd"), sym("i64"), [sym("val->i64"), sym("data")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wd"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        [
                            sym("+"),
                            1,
                            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wd"), 2]], 8], 6]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 20]],
                        [sym("od"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data")], 2]],
                        [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_sha1_raw",
                        [sym("+"), sym("od"), 16],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("od")], 8],
                        [sym("+"), sym("oo"), 16]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# RFC 2104 HMAC-SHA1 raw driver and `bytes-hmac-sha1` builtin entrypoint.
# local
def xa_air_rt_w1d_hmac_sha1_routines():
    return [
        [
            sym("routine"),
            "rt_w1d_hmac_sha1_raw",
            [
                [sym("kp"), sym("i64")],
                [sym("klen"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("mlen"), sym("i64")],
                [sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("iv"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha1_iv"]]]],
                    [sym("hcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_hmac_consts"]]]],
                    [
                        sym("shani"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ],
                    [sym("ip_c"), sym("i64"), [sym("load"), sym("i64"), sym("hcp"), 0]],
                    [sym("op_c"), sym("i64"), [sym("load"), sym("i64"), sym("hcp"), 16]],
                    [sym("scr"), sym("ptr"), [sym("alloca"), 408]],
                    [sym("st"), sym("ptr"), sym("scr")],
                    [sym("wp"), sym("ptr"), [sym("ptr+"), sym("scr"), 24]],
                    [sym("ipad"), sym("ptr"), [sym("ptr+"), sym("scr"), 88]],
                    [sym("blk"), sym("ptr"), [sym("ptr+"), sym("scr"), 152]],
                    [sym("opad"), sym("ptr"), [sym("ptr+"), sym("scr"), 280]],
                    [sym("oblk"), sym("ptr"), [sym("ptr+"), sym("scr"), 344]],
                    [sym("nfull"), sym("i64"), [sym("shr"), sym("mlen"), 6]],
                    [sym("rem"), sym("i64"), [sym("and"), sym("mlen"), 63]],
                    [sym("j"), sym("i64"), 0]
                ],
                [sym("call-void"), "rt_w1d_sha1_zero64", sym("ipad")],
                [
                    sym("if"),
                    [sym(">"), sym("klen"), 64],
                    [sym("call-void"), "rt_w1d_sha1_raw", sym("kp"), sym("klen"), [sym("ptr->i64"), sym("ipad")]],
                    [
                        sym("if"),
                        [sym(">"), sym("klen"), 0],
                        [sym("memcpy"), sym("ipad"), [sym("i64->ptr"), sym("kp")], sym("klen")]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("j"), 64],
                    [
                        sym("let"),
                        [[sym("kw"), sym("i64"), [sym("load"), sym("i64"), sym("ipad"), sym("j")]]],
                        [sym("store"), sym("i64"), sym("opad"), sym("j"), [sym("xor"), sym("kw"), sym("op_c")]],
                        [sym("store"), sym("i64"), sym("ipad"), sym("j"), [sym("xor"), sym("kw"), sym("ip_c")]]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                ],
                [sym("store"), sym("i64"), sym("st"), 0, [sym("load"), sym("i64"), sym("iv"), 0]],
                [sym("store"), sym("i64"), sym("st"), 8, [sym("load"), sym("i64"), sym("iv"), 8]],
                [sym("store"), sym("i32"), sym("st"), 16, [sym("load"), sym("i32"), sym("iv"), 16]],
                [sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
                [
                    sym("if"),
                    [sym(">="), sym("rem"), 56],
                    [sym("call-void"), "rt_w1d_sha1_zero64", [sym("ptr+"), sym("blk"), 64]]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("rem"), 0],
                    [
                        sym("memcpy"),
                        sym("blk"),
                        [sym("i64->ptr"), [sym("+"), sym("mp"), [sym("shl"), sym("nfull"), 6]]],
                        sym("rem")
                    ]
                ],
                [sym("store"), sym("i8"), sym("blk"), sym("rem"), [sym("trunc"), sym("i8"), 128]],
                [
                    sym("let"),
                    [[sym("nb"), sym("i64"), [sym("if"), [sym(">="), sym("rem"), 56], 2, 1]]],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("blk"),
                        [sym("-"), [sym("shl"), sym("nb"), 6], 8],
                        [sym("bswap64"), [sym("shl"), [sym("+"), sym("mlen"), 64], 3]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("shani"), 1],
                        [
                            sym("if"),
                            [sym("=="), sym("nfull"), 0],
                            [
                                sym("call-void"),
                                "rt_sha1_blocks_shani",
                                sym("st"),
                                [sym("ptr->i64"), sym("ipad")],
                                [sym("+"), sym("nb"), 1]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), [sym("ptr->i64"), sym("ipad")], 1],
                                [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), sym("mp"), sym("nfull")],
                                [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), [sym("ptr->i64"), sym("blk")], sym("nb")]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_sha1_compress", sym("st"), [sym("ptr->i64"), sym("ipad")], 1, sym("wp")],
                            [
                                sym("if"),
                                [sym(">"), sym("nfull"), 0],
                                [sym("call-void"), "rt_w1d_sha1_compress", sym("st"), sym("mp"), sym("nfull"), sym("wp")]
                            ],
                            [
                                sym("call-void"),
                                "rt_w1d_sha1_compress",
                                sym("st"),
                                [sym("ptr->i64"), sym("blk")],
                                sym("nb"),
                                sym("wp")
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_w1d_sha1_zero64", sym("oblk")],
                [
                    sym("store"),
                    sym("i32"),
                    sym("oblk"),
                    0,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 0]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("oblk"),
                    4,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 4]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("oblk"),
                    8,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 8]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("oblk"),
                    12,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 12]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("oblk"),
                    16,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 16]]
                ],
                [sym("store"), sym("i8"), sym("oblk"), 20, [sym("trunc"), sym("i8"), 128]],
                [sym("store"), sym("i64"), sym("oblk"), 56, [sym("bswap64"), 672]],
                [sym("store"), sym("i64"), sym("st"), 0, [sym("load"), sym("i64"), sym("iv"), 0]],
                [sym("store"), sym("i64"), sym("st"), 8, [sym("load"), sym("i64"), sym("iv"), 8]],
                [sym("store"), sym("i32"), sym("st"), 16, [sym("load"), sym("i32"), sym("iv"), 16]],
                [
                    sym("if"),
                    [sym("=="), sym("shani"), 1],
                    [sym("call-void"), "rt_sha1_blocks_shani", sym("st"), [sym("ptr->i64"), sym("opad")], 2],
                    [sym("call-void"), "rt_w1d_sha1_compress", sym("st"), [sym("ptr->i64"), sym("opad")], 2, sym("wp")]
                ],
                [
                    sym("let"),
                    [[sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]]],
                    [sym("store"), sym("i32"), sym("o"), 0, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 0]]],
                    [sym("store"), sym("i32"), sym("o"), 4, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 4]]],
                    [sym("store"), sym("i32"), sym("o"), 8, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 8]]],
                    [sym("store"), sym("i32"), sym("o"), 12, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 12]]],
                    [sym("store"), sym("i32"), sym("o"), 16, [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 16]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("shani"), 1],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("st"), 0, 0],
                        [sym("store"), sym("i64"), sym("st"), 8, 0],
                        [sym("store"), sym("i64"), sym("st"), 16, 0],
                        [sym("call-void"), "rt_w1d_sha1_zero64", sym("ipad")],
                        [sym("call-void"), "rt_w1d_sha1_zero64", sym("blk")],
                        [
                            sym("if"),
                            [sym(">="), sym("rem"), 56],
                            [sym("call-void"), "rt_w1d_sha1_zero64", [sym("ptr+"), sym("blk"), 64]]
                        ],
                        [sym("call-void"), "rt_w1d_sha1_zero64", sym("opad")],
                        [sym("call-void"), "rt_w1d_sha1_zero64", sym("oblk")]
                    ],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("scr"), 408]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_hmac_sha1",
            [[sym("key"), sym("val")], [sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wk"), 7], 2], [sym("!="), [sym("and"), sym("wm"), 7], 2]],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("let*"),
                        [
                            [
                                sym("klen0"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8]
                            ],
                            [
                                sym("mlen0"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2]], 8]
                            ],
                            [sym("kcost"), sym("i64"), [sym("select"), [sym(">"), sym("klen0"), 64], sym("klen0"), 0]]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 2, [sym("shr"), [sym("+"), sym("kcost"), sym("mlen0")], 6]]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 20]],
                        [sym("ok"), sym("i64"), [sym("-"), [sym("val->i64"), sym("key")], 2]],
                        [sym("om"), sym("i64"), [sym("-"), [sym("val->i64"), sym("msg")], 2]],
                        [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_hmac_sha1_raw",
                        [sym("+"), sym("ok"), 16],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ok")], 8],
                        [sym("+"), sym("om"), 16],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om")], 8],
                        [sym("+"), sym("oo"), 16]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# Generated routine `rt_w1d_aes_dec_planes(rkp, nr, pl)`: constant-time 4-block bitsliced AES decryption in place.
# local
def xa_air_rt_w1d_aes_dec_planes_routine():
    return [
        sym("routine"),
        "rt_w1d_aes_dec_planes",
        [[sym("rkp"), sym("ptr")], [sym("nr"), sym("i64")], [sym("pl"), sym("ptr")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("top"), sym("i64"), [sym("shl"), sym("nr"), 6]],
                [
                    sym("p0"),
                    sym("i64"),
                    [
                        sym("xor"),
                        [sym("load"), sym("i64"), sym("pl"), 0],
                        [sym("load"), sym("i64"), sym("rkp"), sym("top")]
                    ]
                ],
                [
                    sym("p1"),
                    sym("i64"),
                    [
                        sym("xor"),
                        [sym("load"), sym("i64"), sym("pl"), 8],
                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("top"), 8]]
                    ]
                ],
                [
                    sym("p2"),
                    sym("i64"),
                    [
                        sym("xor"),
                        [sym("load"), sym("i64"), sym("pl"), 16],
                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("top"), 16]]
                    ]
                ],
                [
                    sym("p3"),
                    sym("i64"),
                    [
                        sym("xor"),
                        [sym("load"), sym("i64"), sym("pl"), 24],
                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("top"), 24]]
                    ]
                ],
                [
                    sym("p4"),
                    sym("i64"),
                    [
                        sym("xor"),
                        [sym("load"), sym("i64"), sym("pl"), 32],
                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("top"), 32]]
                    ]
                ],
                [
                    sym("p5"),
                    sym("i64"),
                    [
                        sym("xor"),
                        [sym("load"), sym("i64"), sym("pl"), 40],
                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("top"), 40]]
                    ]
                ],
                [
                    sym("p6"),
                    sym("i64"),
                    [
                        sym("xor"),
                        [sym("load"), sym("i64"), sym("pl"), 48],
                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("top"), 48]]
                    ]
                ],
                [
                    sym("p7"),
                    sym("i64"),
                    [
                        sym("xor"),
                        [sym("load"), sym("i64"), sym("pl"), 56],
                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("top"), 56]]
                    ]
                ],
                [sym("r"), sym("i64"), [sym("-"), sym("nr"), 1]]
            ],
            [
                sym("while"),
                [sym(">="), sym("r"), 0],
                [
                    sym("let*"),
                    [
                        [sym("ro"), sym("i64"), [sym("shl"), sym("r"), 6]],
                        [sym("q0"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p0"))],
                        [sym("q1"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p1"))],
                        [sym("q2"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p2"))],
                        [sym("q3"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p3"))],
                        [sym("q4"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p4"))],
                        [sym("q5"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p5"))],
                        [sym("q6"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p6"))],
                        [sym("q7"), sym("i64"), xa_air_rt_w1d_aes_isr(sym("p7"))],
                        [
                            sym("a0"),
                            sym("i64"),
                            [sym("xor"), [sym("xor"), sym("q7"), sym("q5")], [sym("xor"), sym("q2"), -1]]
                        ],
                        [sym("a1"), sym("i64"), [sym("xor"), [sym("xor"), sym("q0"), sym("q6")], sym("q3")]],
                        [
                            sym("a2"),
                            sym("i64"),
                            [sym("xor"), [sym("xor"), sym("q1"), sym("q7")], [sym("xor"), sym("q4"), -1]]
                        ],
                        [sym("a3"), sym("i64"), [sym("xor"), [sym("xor"), sym("q2"), sym("q0")], sym("q5")]],
                        [sym("a4"), sym("i64"), [sym("xor"), [sym("xor"), sym("q3"), sym("q1")], sym("q6")]],
                        [sym("a5"), sym("i64"), [sym("xor"), [sym("xor"), sym("q4"), sym("q2")], sym("q7")]],
                        [sym("a6"), sym("i64"), [sym("xor"), [sym("xor"), sym("q5"), sym("q3")], sym("q0")]],
                        [sym("a7"), sym("i64"), [sym("xor"), [sym("xor"), sym("q6"), sym("q4")], sym("q1")]]
                    ],
                    xa_air_rt_w1d_aes_bp_sbox(
                        -1,
                        [sym("a0"), sym("a1"), sym("a2"), sym("a3"), sym("a4"), sym("a5"), sym("a6"), sym("a7")],
                        [sym("s0"), sym("s1"), sym("s2"), sym("s3"), sym("s4"), sym("s5"), sym("s6"), sym("s7")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("c0"),
                                    sym("i64"),
                                    [
                                        sym("xor"),
                                        [sym("xor"), [sym("xor"), sym("s7"), sym("s5")], [sym("xor"), sym("s2"), -1]],
                                        [sym("load"), sym("i64"), sym("rkp"), sym("ro")]
                                    ]
                                ],
                                [
                                    sym("c1"),
                                    sym("i64"),
                                    [
                                        sym("xor"),
                                        [sym("xor"), [sym("xor"), sym("s0"), sym("s6")], sym("s3")],
                                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("ro"), 8]]
                                    ]
                                ],
                                [
                                    sym("c2"),
                                    sym("i64"),
                                    [
                                        sym("xor"),
                                        [sym("xor"), [sym("xor"), sym("s1"), sym("s7")], [sym("xor"), sym("s4"), -1]],
                                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("ro"), 16]]
                                    ]
                                ],
                                [
                                    sym("c3"),
                                    sym("i64"),
                                    [
                                        sym("xor"),
                                        [sym("xor"), [sym("xor"), sym("s2"), sym("s0")], sym("s5")],
                                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("ro"), 24]]
                                    ]
                                ],
                                [
                                    sym("c4"),
                                    sym("i64"),
                                    [
                                        sym("xor"),
                                        [sym("xor"), [sym("xor"), sym("s3"), sym("s1")], sym("s6")],
                                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("ro"), 32]]
                                    ]
                                ],
                                [
                                    sym("c5"),
                                    sym("i64"),
                                    [
                                        sym("xor"),
                                        [sym("xor"), [sym("xor"), sym("s4"), sym("s2")], sym("s7")],
                                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("ro"), 40]]
                                    ]
                                ],
                                [
                                    sym("c6"),
                                    sym("i64"),
                                    [
                                        sym("xor"),
                                        [sym("xor"), [sym("xor"), sym("s5"), sym("s3")], sym("s0")],
                                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("ro"), 48]]
                                    ]
                                ],
                                [
                                    sym("c7"),
                                    sym("i64"),
                                    [
                                        sym("xor"),
                                        [sym("xor"), [sym("xor"), sym("s6"), sym("s4")], sym("s1")],
                                        [sym("load"), sym("i64"), sym("rkp"), [sym("+"), sym("ro"), 56]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("r"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [sym("d0"), sym("i64"), [sym("xor"), sym("c0"), xa_air_rt_w1d_aes_rr2(sym("c0"))]],
                                        [sym("d1"), sym("i64"), [sym("xor"), sym("c1"), xa_air_rt_w1d_aes_rr2(sym("c1"))]],
                                        [sym("d2"), sym("i64"), [sym("xor"), sym("c2"), xa_air_rt_w1d_aes_rr2(sym("c2"))]],
                                        [sym("d3"), sym("i64"), [sym("xor"), sym("c3"), xa_air_rt_w1d_aes_rr2(sym("c3"))]],
                                        [sym("d4"), sym("i64"), [sym("xor"), sym("c4"), xa_air_rt_w1d_aes_rr2(sym("c4"))]],
                                        [sym("d5"), sym("i64"), [sym("xor"), sym("c5"), xa_air_rt_w1d_aes_rr2(sym("c5"))]],
                                        [sym("d6"), sym("i64"), [sym("xor"), sym("c6"), xa_air_rt_w1d_aes_rr2(sym("c6"))]],
                                        [sym("d7"), sym("i64"), [sym("xor"), sym("c7"), xa_air_rt_w1d_aes_rr2(sym("c7"))]],
                                        [sym("b0"), sym("i64"), [sym("xor"), sym("c0"), sym("d6")]],
                                        [sym("b1"), sym("i64"), [sym("xor"), sym("c1"), [sym("xor"), sym("d7"), sym("d6")]]],
                                        [sym("b2"), sym("i64"), [sym("xor"), sym("c2"), [sym("xor"), sym("d0"), sym("d7")]]],
                                        [sym("b3"), sym("i64"), [sym("xor"), sym("c3"), [sym("xor"), sym("d1"), sym("d6")]]],
                                        [
                                            sym("b4"),
                                            sym("i64"),
                                            [sym("xor"), sym("c4"), [sym("xor"), [sym("xor"), sym("d2"), sym("d7")], sym("d6")]]
                                        ],
                                        [sym("b5"), sym("i64"), [sym("xor"), sym("c5"), [sym("xor"), sym("d3"), sym("d7")]]],
                                        [sym("b6"), sym("i64"), [sym("xor"), sym("c6"), sym("d4")]],
                                        [sym("b7"), sym("i64"), [sym("xor"), sym("c7"), sym("d5")]],
                                        [sym("v0"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b0"))],
                                        [sym("v1"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b1"))],
                                        [sym("v2"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b2"))],
                                        [sym("v3"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b3"))],
                                        [sym("v4"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b4"))],
                                        [sym("v5"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b5"))],
                                        [sym("v6"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b6"))],
                                        [sym("v7"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("b7"))],
                                        [sym("t0"), sym("i64"), [sym("xor"), sym("b0"), sym("v0")]],
                                        [sym("t1"), sym("i64"), [sym("xor"), sym("b1"), sym("v1")]],
                                        [sym("t2"), sym("i64"), [sym("xor"), sym("b2"), sym("v2")]],
                                        [sym("t3"), sym("i64"), [sym("xor"), sym("b3"), sym("v3")]],
                                        [sym("t4"), sym("i64"), [sym("xor"), sym("b4"), sym("v4")]],
                                        [sym("t5"), sym("i64"), [sym("xor"), sym("b5"), sym("v5")]],
                                        [sym("t6"), sym("i64"), [sym("xor"), sym("b6"), sym("v6")]],
                                        [sym("t7"), sym("i64"), [sym("xor"), sym("b7"), sym("v7")]]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("p0"),
                                        [sym("xor"), [sym("xor"), sym("t7"), sym("v0")], xa_air_rt_w1d_aes_rr2(sym("t0"))]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("p1"),
                                        [
                                            sym("xor"),
                                            [sym("xor"), [sym("xor"), sym("t0"), sym("t7")], sym("v1")],
                                            xa_air_rt_w1d_aes_rr2(sym("t1"))
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("p2"),
                                        [sym("xor"), [sym("xor"), sym("t1"), sym("v2")], xa_air_rt_w1d_aes_rr2(sym("t2"))]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("p3"),
                                        [
                                            sym("xor"),
                                            [sym("xor"), [sym("xor"), sym("t2"), sym("t7")], sym("v3")],
                                            xa_air_rt_w1d_aes_rr2(sym("t3"))
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("p4"),
                                        [
                                            sym("xor"),
                                            [sym("xor"), [sym("xor"), sym("t3"), sym("t7")], sym("v4")],
                                            xa_air_rt_w1d_aes_rr2(sym("t4"))
                                        ]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("p5"),
                                        [sym("xor"), [sym("xor"), sym("t4"), sym("v5")], xa_air_rt_w1d_aes_rr2(sym("t5"))]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("p6"),
                                        [sym("xor"), [sym("xor"), sym("t5"), sym("v6")], xa_air_rt_w1d_aes_rr2(sym("t6"))]
                                    ],
                                    [
                                        sym("set!"),
                                        sym("p7"),
                                        [sym("xor"), [sym("xor"), sym("t6"), sym("v7")], xa_air_rt_w1d_aes_rr2(sym("t7"))]
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("p0"), sym("c0")],
                                    [sym("set!"), sym("p1"), sym("c1")],
                                    [sym("set!"), sym("p2"), sym("c2")],
                                    [sym("set!"), sym("p3"), sym("c3")],
                                    [sym("set!"), sym("p4"), sym("c4")],
                                    [sym("set!"), sym("p5"), sym("c5")],
                                    [sym("set!"), sym("p6"), sym("c6")],
                                    [sym("set!"), sym("p7"), sym("c7")]
                                ]
                            ]
                        ]
                    ),
                    [sym("set!"), sym("r"), [sym("-"), sym("r"), 1]]
                ]
            ],
            [sym("store"), sym("i64"), sym("pl"), 0, sym("p0")],
            [sym("store"), sym("i64"), sym("pl"), 8, sym("p1")],
            [sym("store"), sym("i64"), sym("pl"), 16, sym("p2")],
            [sym("store"), sym("i64"), sym("pl"), 24, sym("p3")],
            [sym("store"), sym("i64"), sym("pl"), 32, sym("p4")],
            [sym("store"), sym("i64"), sym("pl"), 40, sym("p5")],
            [sym("store"), sym("i64"), sym("pl"), 48, sym("p6")],
            [sym("store"), sym("i64"), sym("pl"), 56, sym("p7")]
        ]
    ]

# Portable constant-time bitsliced AES-128/256 inverse block cipher and ECB builtins.
# local
def xa_air_rt_w1d_aes_blk_sw():
    return cons(
        xa_air_rt_w1d_aes_dec_planes_routine(),
        [
            [
                sym("routine"),
                "rt_w1d_aes_dec_sw",
                [
                    [sym("rk"), sym("ptr")],
                    [sym("nr"), sym("i64")],
                    [sym("inp"), sym("i64")],
                    [sym("outp"), sym("i64")]
                ],
                sym("->"),
                None,
                [sym("attrs"), sym("noguard")],
                [
                    sym("let"),
                    [[sym("rkp"), sym("ptr"), [sym("alloca"), 960]], [sym("pl"), sym("ptr"), [sym("alloca"), 64]]],
                    [sym("call-void"), "rt_w1d_aes_pack_rk", sym("rk"), sym("nr"), sym("rkp")],
                    [sym("call-void"), "rt_w1d_aes_pack1", sym("inp"), sym("pl"), 0],
                    [sym("call-void"), "rt_w1d_aes_dec_planes", sym("rkp"), sym("nr"), sym("pl")],
                    [sym("call-void"), "rt_w1d_aes_unpack1", sym("pl"), 0, sym("outp")],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("pl"), 64],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rkp"), 960],
                    [sym("call-void"), "rt_w1d_aes_scrub_stack"]
                ]
            ],
            [
                sym("routine"),
                "rt_w1d_aes_ecb_op",
                [
                    [sym("key"), sym("val")],
                    [sym("blk"), sym("val")],
                    [sym("klen"), sym("i64")],
                    [sym("isdec"), sym("i64")]
                ],
                sym("->"),
                [sym("val")],
                [
                    sym("let"),
                    [
                        [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                        [sym("wb"), sym("i64"), [sym("val->i64"), sym("blk")]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("!="), [sym("and"), sym("wk"), 7], 2], [sym("!="), [sym("and"), sym("wb"), 7], 2]],
                        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8], sym("klen")],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), sym("isdec"), 0],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aes256_ecb_bad_key"]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("klen"), 32],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aes256_dec_bad_key"]],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aes128_dec_bad_key"]]
                                ]
                            ],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2]], 8], 16],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), sym("isdec"), 0],
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aes256_ecb_bad_blk"]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("klen"), 32],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aes256_dec_bad_blk"]],
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aes128_dec_bad_blk"]]
                                ]
                            ],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", 1]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 16]],
                            [sym("kp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2], 16]],
                            [sym("bp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("blk")], 2], 16]],
                            [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                            [sym("nr"), sym("i64"), [sym("if"), [sym("=="), sym("klen"), 32], 14, 10]],
                            [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("fl"), 2], 0],
                            [
                                sym("let"),
                                [[sym("ctx"), sym("ptr"), [sym("alloca"), 40]]],
                                [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                                [sym("store"), sym("i64"), sym("ctx"), 8, sym("bp")],
                                [sym("store"), sym("i64"), sym("ctx"), 16, sym("op")],
                                [sym("store"), sym("i64"), sym("ctx"), 24, sym("nr")],
                                [sym("store"), sym("i64"), sym("ctx"), 32, sym("isdec")],
                                [sym("call"), "rt_aead_aes_ecb_hw", [sym("ptr->i64"), sym("ctx")]]
                            ],
                            [
                                sym("let"),
                                [[sym("rk"), sym("ptr"), [sym("alloca"), 240]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("nr"), 14],
                                    [sym("call-void"), "rt_w1d_aes256_expand_sw", sym("kp"), sym("rk")],
                                    [sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("isdec"), 0],
                                    [sym("call-void"), "rt_w1d_aes_dec_sw", sym("rk"), sym("nr"), sym("bp"), sym("op")],
                                    [sym("call-void"), "rt_w1d_aes_enc_sw", sym("rk"), sym("nr"), sym("bp"), sym("op")]
                                ],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 240]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ],
            [
                sym("routine"),
                "rt_b_bytes_aes256_ecb_block",
                [[sym("key"), sym("val")], [sym("blk"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("tailcall"), "rt_w1d_aes_ecb_op", sym("key"), sym("blk"), 32, 0]
            ],
            [
                sym("routine"),
                "rt_b_bytes_aes128_ecb_decrypt_block",
                [[sym("key"), sym("val")], [sym("blk"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("tailcall"), "rt_w1d_aes_ecb_op", sym("key"), sym("blk"), 16, 1]
            ],
            [
                sym("routine"),
                "rt_b_bytes_aes256_ecb_decrypt_block",
                [[sym("key"), sym("val")], [sym("blk"), sym("val")]],
                sym("->"),
                [sym("val")],
                [sym("tailcall"), "rt_w1d_aes_ecb_op", sym("key"), sym("blk"), 32, 1]
            ]
        ]
    )

# AES-128 CBC-MAC and AES-128 CTR32BE runtime builtins (`bytes-aes128-cbc-mac`, `bytes-aes128-ctr32be`).
# local
def xa_air_rt_w1d_aes_mode_builtins():
    return [
        [
            sym("routine"),
            "rt_b_bytes_aes128_cbc_mac",
            [[sym("key"), sym("val")], [sym("iv"), sym("val")], [sym("blks"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("iv")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("blks")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wk"), 7], 2],
                        [sym("or"), [sym("!="), [sym("and"), sym("wi"), 7], 2], [sym("!="), [sym("and"), sym("wb"), 7], 2]]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8], 16],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aes128_cbc_bad_key"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("ilen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wi"), 2]], 8]],
                        [sym("blen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("ilen"), 16],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aes128_cbc_bad_iv"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("blen"), 15], 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aes128_cbc_bad_blks"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("nblks"), sym("i64"), [sym("shr"), sym("blen"), 4]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, sym("nblks")]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 16]],
                                [sym("kp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2], 16]],
                                [sym("ivp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("iv")], 2], 16]],
                                [sym("bp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("blks")], 2], 16]],
                                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                                [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), sym("fl"), 2], 0],
                                [
                                    sym("let"),
                                    [[sym("ctx"), sym("ptr"), [sym("alloca"), 40]]],
                                    [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                                    [sym("store"), sym("i64"), sym("ctx"), 8, sym("ivp")],
                                    [sym("store"), sym("i64"), sym("ctx"), 16, sym("bp")],
                                    [sym("store"), sym("i64"), sym("ctx"), 24, sym("nblks")],
                                    [sym("store"), sym("i64"), sym("ctx"), 32, sym("op")],
                                    [sym("call"), "rt_aead_aes128_cbcmac_hw", [sym("ptr->i64"), sym("ctx")]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("optr"), sym("ptr"), [sym("i64->ptr"), sym("op")]]],
                                    [sym("memcpy"), sym("optr"), [sym("i64->ptr"), sym("ivp")], 16],
                                    [
                                        sym("if"),
                                        [sym(">"), sym("nblks"), 0],
                                        [
                                            sym("let"),
                                            [
                                                [sym("rk"), sym("ptr"), [sym("alloca"), 176]],
                                                [sym("rkp"), sym("ptr"), [sym("alloca"), 704]],
                                                [sym("pl"), sym("ptr"), [sym("alloca"), 64]],
                                                [sym("tmp"), sym("ptr"), [sym("alloca"), 16]],
                                                [sym("pos"), sym("i64"), 0]
                                            ],
                                            [sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")],
                                            [sym("call-void"), "rt_w1d_aes_pack_rk", sym("rk"), 10, sym("rkp")],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("pos"), sym("blen")],
                                                [
                                                    sym("let"),
                                                    [[sym("cur"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), sym("pos")]]]],
                                                    [
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("tmp"),
                                                        0,
                                                        [sym("xor"), [sym("load"), sym("i64"), sym("optr"), 0], [sym("load"), sym("i64"), sym("cur"), 0]]
                                                    ],
                                                    [
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("tmp"),
                                                        8,
                                                        [sym("xor"), [sym("load"), sym("i64"), sym("optr"), 8], [sym("load"), sym("i64"), sym("cur"), 8]]
                                                    ],
                                                    [sym("call-void"), "rt_w1d_aes_pack1", [sym("ptr->i64"), sym("tmp")], sym("pl"), 0],
                                                    [sym("call-void"), "rt_w1d_aes_enc_planes", sym("rkp"), 10, sym("pl")],
                                                    [sym("call-void"), "rt_w1d_aes_unpack1", sym("pl"), 0, sym("op")]
                                                ],
                                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                            ],
                                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 16],
                                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("pl"), 64],
                                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rkp"), 704],
                                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 176],
                                            [sym("call-void"), "rt_w1d_aes_scrub_stack"]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes128_ctr32be",
            [[sym("key"), sym("val")], [sym("iv"), sym("val")], [sym("data"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("iv")]],
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("data")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wk"), 7], 2],
                        [sym("or"), [sym("!="), [sym("and"), sym("wi"), 7], 2], [sym("!="), [sym("and"), sym("wd"), 7], 2]]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8], 16],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aes128_ctr_bad_key"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wi"), 2]], 8], 16],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aes128_ctr_bad_iv"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wd"), 2]], 8]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1, [sym("shr"), sym("dlen"), 4]]]
                    ],
                    [sym("if"), [sym("=="), sym("dlen"), 0], [sym("ret"), [sym("call"), "rt_str_alloc", 0]]],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("dlen")]],
                            [sym("kp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2], 16]],
                            [sym("ivp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("iv")], 2], 16]],
                            [sym("dp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("data")], 2], 16]],
                            [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                            [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("fl"), 2], 0],
                            [
                                sym("let"),
                                [[sym("ctx"), sym("ptr"), [sym("alloca"), 40]]],
                                [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                                [sym("store"), sym("i64"), sym("ctx"), 8, sym("ivp")],
                                [sym("store"), sym("i64"), sym("ctx"), 16, sym("dp")],
                                [sym("store"), sym("i64"), sym("ctx"), 24, sym("dlen")],
                                [sym("store"), sym("i64"), sym("ctx"), 32, sym("op")],
                                [sym("call"), "rt_aead_aes128_ctr_hw", [sym("ptr->i64"), sym("ctx")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("rk"), sym("ptr"), [sym("alloca"), 176]],
                                    [sym("rkp"), sym("ptr"), [sym("alloca"), 704]],
                                    [sym("pl"), sym("ptr"), [sym("alloca"), 64]],
                                    [sym("ctr"), sym("ptr"), [sym("alloca"), 16]],
                                    [sym("ks"), sym("ptr"), [sym("alloca"), 64]],
                                    [sym("pos"), sym("i64"), 0]
                                ],
                                [sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")],
                                [sym("call-void"), "rt_w1d_aes_pack_rk", sym("rk"), 10, sym("rkp")],
                                [sym("memcpy"), sym("ctr"), [sym("i64->ptr"), sym("ivp")], 16],
                                [
                                    sym("while"),
                                    [sym("<"), sym("pos"), sym("dlen")],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("rem"), sym("i64"), [sym("-"), sym("dlen"), sym("pos")]],
                                            [sym("nb0"), sym("i64"), [sym("shr"), [sym("+"), sym("rem"), 15], 4]],
                                            [sym("nb"), sym("i64"), [sym("if"), [sym(">"), sym("nb0"), 4], 4, sym("nb0")]],
                                            [sym("l"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("l"), sym("nb")],
                                            [
                                                sym("call-void"),
                                                "rt_w1d_aes_pack1",
                                                [sym("ptr->i64"), sym("ctr")],
                                                sym("pl"),
                                                [sym("shl"), sym("l"), 4]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i32"),
                                                sym("ctr"),
                                                12,
                                                [
                                                    sym("bswap32"),
                                                    [
                                                        sym("trunc"),
                                                        sym("i32"),
                                                        [
                                                            sym("+"),
                                                            [sym("zext"), sym("i64"), [sym("bswap32"), [sym("load"), sym("i32"), sym("ctr"), 12]]],
                                                            1
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("l"), [sym("+"), sym("l"), 1]]
                                        ],
                                        [sym("call-void"), "rt_w1d_aes_enc_planes", sym("rkp"), 10, sym("pl")],
                                        [sym("set!"), sym("l"), 0],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("l"), sym("nb")],
                                            [
                                                sym("call-void"),
                                                "rt_w1d_aes_unpack1",
                                                sym("pl"),
                                                [sym("shl"), sym("l"), 4],
                                                [sym("+"), [sym("ptr->i64"), sym("ks")], [sym("shl"), sym("l"), 4]]
                                            ],
                                            [sym("set!"), sym("l"), [sym("+"), sym("l"), 1]]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("chunk"), sym("i64"), [sym("if"), [sym(">="), sym("rem"), 64], 64, sym("rem")]],
                                                [sym("j"), sym("i64"), 0]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("<="), [sym("+"), sym("j"), 8], sym("chunk")],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("+"), sym("op"), [sym("+"), sym("pos"), sym("j")]]],
                                                    0,
                                                    [
                                                        sym("xor"),
                                                        [
                                                            sym("load"),
                                                            sym("i64"),
                                                            [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("+"), sym("pos"), sym("j")]]],
                                                            0
                                                        ],
                                                        [sym("load"), sym("i64"), sym("ks"), sym("j")]
                                                    ]
                                                ],
                                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("<"), sym("j"), sym("chunk")],
                                                [
                                                    sym("store"),
                                                    sym("i8"),
                                                    [sym("i64->ptr"), [sym("+"), sym("op"), [sym("+"), sym("pos"), sym("j")]]],
                                                    0,
                                                    [
                                                        sym("trunc"),
                                                        sym("i8"),
                                                        [
                                                            sym("xor"),
                                                            [
                                                                sym("zext"),
                                                                sym("i64"),
                                                                [
                                                                    sym("load"),
                                                                    sym("i8"),
                                                                    [sym("i64->ptr"), [sym("+"), sym("dp"), [sym("+"), sym("pos"), sym("j")]]],
                                                                    0
                                                                ]
                                                            ],
                                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ks"), sym("j")]]
                                                        ]
                                                    ]
                                                ],
                                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                            ],
                                            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("chunk")]]
                                        ]
                                    ]
                                ],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ctr"), 16],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 64],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("pl"), 64],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rkp"), 704],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 176],
                                [sym("call-void"), "rt_w1d_aes_scrub_stack"]
                            ]
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Variable-base 4-bit odd-signed-window P-256 scalar multiplication helper for `i64-vec-ecc` op 16 (e=1).
# local
def xa_air_rt_w1d_ecc_vmul_routine():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_p256_vmul",
            [[sym("sb"), sym("i64")], [sym("kp"), sym("i64")], [sym("hw"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("k"), sym("ptr"), [sym("i64->ptr"), sym("kp")]],
                    [sym("k0"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 0]],
                    [sym("k1"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 8]],
                    [sym("k2"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 16]],
                    [sym("k3"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 24]],
                    [sym("k4"), sym("i64"), [sym("load"), sym("i64"), sym("k"), 32]],
                    [sym("w0"), sym("i64"), [sym("or"), sym("k0"), [sym("shl"), sym("k1"), 52]]],
                    [sym("w1"), sym("i64"), [sym("or"), [sym("shr"), sym("k1"), 12], [sym("shl"), sym("k2"), 40]]],
                    [sym("w2"), sym("i64"), [sym("or"), [sym("shr"), sym("k2"), 24], [sym("shl"), sym("k3"), 28]]],
                    [sym("w3"), sym("i64"), [sym("or"), [sym("shr"), sym("k3"), 36], [sym("shl"), sym("k4"), 16]]],
                    [sym("qt"), sym("ptr"), [sym("alloca"), 512]],
                    [sym("qti"), sym("i64"), [sym("ptr->i64"), sym("qt")]],
                    [sym("u"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("z0"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("ny"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("z0i"), sym("i64"), [sym("ptr->i64"), sym("z0")]],
                    [sym("nyi"), sym("i64"), [sym("ptr->i64"), sym("ny")]],
                    [sym("m"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("m"), 8],
                    [
                        sym("memcpy"),
                        [sym("ptr+"), sym("qt"), [sym("shl"), sym("m"), 6]],
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("sb"), 800], [sym("*"), sym("m"), 96]]],
                        64
                    ],
                    [sym("set!"), sym("m"), [sym("+"), sym("m"), 1]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    0,
                    [sym("or"), [sym("shr"), sym("w0"), 1], [sym("shl"), sym("w1"), 63]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    8,
                    [sym("or"), [sym("shr"), sym("w1"), 1], [sym("shl"), sym("w2"), 63]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    16,
                    [sym("or"), [sym("shr"), sym("w2"), 1], [sym("shl"), sym("w3"), 63]]
                ],
                [sym("store"), sym("i64"), sym("u"), 24, [sym("shr"), sym("w3"), 1]],
                [sym("memset"), sym("z0"), 0, 32],
                [
                    sym("let"),
                    [
                        [
                            sym("idx63"),
                            sym("i64"),
                            [sym("and"), [sym("shr"), [sym("load"), sym("i64"), sym("u"), 24], 60], 7]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("hw"), 0],
                        [sym("call-void"), "rt_ecc_lookup_hw", sym("sb"), sym("qti"), 2, 8, sym("idx63")],
                        [sym("call-void"), "rt_w1d_ecc_lookup", sym("sb"), sym("qti"), 8, 8, sym("idx63")]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("sb"), 64]],
                        [sym("i64->ptr"), [sym("+"), sym("sb"), 672]],
                        32
                    ]
                ],
                [
                    sym("let"),
                    [[sym("j"), sym("i64"), 62]],
                    [
                        sym("while"),
                        [sym(">="), sym("j"), 1],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("wj"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), sym("u"), [sym("shl"), [sym("shr"), sym("j"), 4], 3]]
                                ],
                                [
                                    sym("vj"),
                                    sym("i64"),
                                    [sym("and"), [sym("shr"), sym("wj"), [sym("shl"), [sym("and"), sym("j"), 15], 2]], 15]
                                ],
                                [sym("neg"), sym("i64"), [sym("xor"), [sym("shr"), sym("vj"), 3], 1]],
                                [sym("idx"), sym("i64"), [sym("and"), [sym("xor"), sym("vj"), [sym("-"), 0, sym("neg")]], 7]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("hw"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 4],
                                    [sym("call-void"), "rt_ecc_lookup_hw", [sym("+"), sym("sb"), 96], sym("qti"), 2, 8, sym("idx")],
                                    [
                                        sym("call-void"),
                                        "rt_p256_madd_hw",
                                        sym("sb"),
                                        [sym("+"), sym("sb"), 96],
                                        sym("neg"),
                                        [sym("+"), sym("sb"), 320]
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 4],
                                    [sym("call-void"), "rt_w1d_ecc_lookup", [sym("+"), sym("sb"), 96], sym("qti"), 8, 8, sym("idx")],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_ecc_p256_madd_sw",
                                        sym("sb"),
                                        [sym("+"), sym("sb"), 96],
                                        sym("neg"),
                                        [sym("+"), sym("sb"), 320]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("j"), [sym("-"), sym("j"), 1]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("v0"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("u"), 0], 15]],
                        [sym("neg0"), sym("i64"), [sym("xor"), [sym("shr"), sym("v0"), 3], 1]],
                        [sym("idx0"), sym("i64"), [sym("and"), [sym("xor"), sym("v0"), [sym("-"), 0, sym("neg0")]], 7]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("hw"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 4],
                            [sym("call-void"), "rt_ecc_lookup_hw", [sym("+"), sym("sb"), 192], sym("qti"), 2, 8, sym("idx0")],
                            [sym("call-void"), "rt_p256_sub_hw", sym("nyi"), sym("z0i"), [sym("+"), sym("sb"), 224]]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 4],
                            [sym("call-void"), "rt_w1d_ecc_lookup", [sym("+"), sym("sb"), 192], sym("qti"), 8, 8, sym("idx0")],
                            [sym("call-void"), "rt_w1d_ecc_sub", sym("nyi"), sym("z0i"), [sym("+"), sym("sb"), 224], 1]
                        ]
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_ecc_cmov",
                        [sym("+"), sym("sb"), 224],
                        sym("nyi"),
                        4,
                        [sym("-"), 0, sym("neg0")]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("sb"), 256]],
                        [sym("i64->ptr"), [sym("+"), sym("sb"), 672]],
                        32
                    ]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("qt"), 512],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("u"), 32],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ny"), 32]
            ]
        ]
    ]

# Target stubs for the AES ECB/CBC-MAC/CTR leaves (`a64-p` selects `a64-aead-hw` replacement on Linux AArch64).
def xa_air_rt_w1d_aes_blk_stubs(a64_p):
    if al_truthy(a64_p):
        return [
            [
                sym("routine"),
                "rt_aead_aes_ecb_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_aes128_cbcmac_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_aes128_ctr_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ]
        ]
    else:
        return [
            [
                sym("routine"),
                "rt_aead_aes_ecb_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_aes128_cbcmac_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_aes128_ctr_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ]
        ]

# Complete SHA-1, HMAC-SHA1, and AES block-mode routine list merged into `xa-air-rt-w1d-routines`.
def xa_air_rt_w1d_sha1_routines():
    return cons(
        xa_air_rt_w1d_sha1_compress_routine(),
        xa_append_fast(
            xa_air_rt_w1d_sha1_hash_routines(),
            xa_append_fast(
                xa_air_rt_w1d_hmac_sha1_routines(),
                xa_append_fast(
                    xa_air_rt_w1d_aes_blk_sw(),
                    xa_append_fast(xa_air_rt_w1d_aes_mode_builtins(), xa_air_rt_w1d_ecc_vmul_routine())
                )
            )
        )
    )

