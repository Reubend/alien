# [Alien pure view (python) | 68 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_num_eq(a, b): return type(a) is type(b) and type(a) in (int, float) and a == b  # =: strict numeric equality (bool != int, int != float)
def al_wrap(x): return ((x + (1 << 60)) & ((1 << 61) - 1)) - (1 << 60)  # fixnum ops wrap at 61 bits

# Data definitions for AEAD, Keccak and SHA-512: lazy CPUID flag words, public AES Rcon, Keccak iota constants,
# SHA-512 round constants and initial values, and error strings.
def xa_air_rt_w1d_aead_data():
    return xa_append_fast(
        [
            [sym("data"), "rt_d_aead_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
            [sym("data"), "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"],
            [sym("data"), "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"],
            [sym("data"), "rt_d_aead_bad_blk", "string", "AES-128-ECB: block must be 16 bytes\n"],
            [
                sym("data"),
                "rt_d_aead_too_long",
                "string",
                "AEAD: plaintext exceeds the per-nonce length limit\n"
            ],
            [sym("data"), "rt_d_aes_rcon", "raw", [1, 2, 4, 8, 16, 32, 64, 128, 27, 54, 0, 0, 0, 0, 0, 0]]
        ],
        xa_append_fast(
            xa_air_rt_w1d_keccak_data(),
            xa_append_fast(
                xa_air_rt_w1d_pq_data(),
                xa_append_fast(xa_air_rt_w1d_sha512_data(), xa_air_rt_w1d_ecc_data())
            )
        )
    )

# Keccak data: the 24 FIPS 202 iota round constants as little-endian 64-bit slots and the parameter error string.
def xa_air_rt_w1d_keccak_data():
    return [
        [
            sym("data"),
            "rt_d_keccak_rc",
            "raw",
            xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_kk_rc_halves(), None)
        ],
        [
            sym("data"),
            "rt_d_keccak_bad",
            "string",
            "Keccak: invalid sponge rate, domain byte, output length or state\n"
        ],
        [sym("data"), "rt_d_pqc_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]]
    ]

# Portable AES-128/256 key expansion (16 B -> 176 B, 32 B -> 240 B) and single-block encryption with `nr` rounds.
# local
def xa_air_rt_w1d_aead_aes_sw():
    return [
        [
            sym("routine"),
            "rt_w1d_aes_gf8_mul",
            [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("a"), sym("i64"), sym("x")],
                    [sym("b"), sym("i64"), sym("y")],
                    [sym("p"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 8],
                    [
                        sym("let"),
                        [
                            [sym("lo"), sym("i64"), [sym("and"), sym("b"), 72340172838076673]],
                            [sym("hi"), sym("i64"), [sym("and"), [sym("shr"), sym("a"), 7], 72340172838076673]]
                        ],
                        [sym("set!"), sym("p"), [sym("xor"), sym("p"), [sym("and"), sym("a"), [sym("*"), sym("lo"), 255]]]],
                        [
                            sym("set!"),
                            sym("a"),
                            [sym("xor"), [sym("and"), [sym("shl"), sym("a"), 1], -72340172838076674], [sym("*"), sym("hi"), 27]]
                        ],
                        [sym("set!"), sym("b"), [sym("shr"), sym("b"), 1]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("p")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aes_byte_rot",
            [[sym("x"), sym("i64")], [sym("n"), sym("i64")], [sym("mask"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("or"),
                    [sym("and"), [sym("shl"), sym("x"), sym("n")], sym("mask")],
                    [sym("and"), [sym("shr"), sym("x"), [sym("-"), 8, sym("n")]], [sym("xor"), sym("mask"), -1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aes_sub_bytes",
            [[sym("x"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("a2"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("x"), sym("x")]],
                    [sym("a3"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a2"), sym("x")]],
                    [sym("a6"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a3"), sym("a3")]],
                    [sym("a12"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a6"), sym("a6")]],
                    [sym("a15"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a12"), sym("a3")]],
                    [sym("a30"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a15"), sym("a15")]],
                    [sym("a60"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a30"), sym("a30")]],
                    [sym("a120"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a60"), sym("a60")]],
                    [sym("a240"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a120"), sym("a120")]],
                    [sym("a252"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a240"), sym("a12")]],
                    [sym("a"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a252"), sym("a2")]],
                    [sym("r1"), sym("i64"), [sym("call"), "rt_w1d_aes_byte_rot", sym("a"), 1, -72340172838076674]],
                    [sym("r2"), sym("i64"), [sym("call"), "rt_w1d_aes_byte_rot", sym("a"), 2, -217020518514230020]],
                    [sym("r3"), sym("i64"), [sym("call"), "rt_w1d_aes_byte_rot", sym("a"), 3, -506381209866536712]],
                    [sym("r4"), sym("i64"), [sym("call"), "rt_w1d_aes_byte_rot", sym("a"), 4, -1085102592571150096]]
                ],
                [
                    sym("ret"),
                    [
                        sym("xor"),
                        [sym("xor"), [sym("xor"), sym("a"), sym("r1")], [sym("xor"), sym("r2"), sym("r3")]],
                        [sym("xor"), sym("r4"), 7161677110969590627]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aes128_expand_sw",
            [[sym("kp"), sym("i64")], [sym("rk"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("rc"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_aes_rcon"]]]]],
                [sym("memcpy"), sym("rk"), [sym("i64->ptr"), sym("kp")], 16],
                [
                    sym("let"),
                    [[sym("r"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("r"), 10],
                        [
                            sym("let*"),
                            [
                                [sym("po"), sym("i64"), [sym("*"), sym("r"), 16]],
                                [sym("no"), sym("i64"), [sym("+"), sym("po"), 16]],
                                [
                                    sym("word"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("rk"), [sym("+"), sym("po"), 12]]]
                                ],
                                [sym("rot"), sym("i64"), [sym("or"), [sym("shr"), sym("word"), 8], [sym("shl"), sym("word"), 24]]],
                                [sym("sb"), sym("i64"), [sym("call"), "rt_w1d_aes_sub_bytes", sym("rot")]],
                                [
                                    sym("first"),
                                    sym("i32"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("xor"), sym("sb"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rc"), sym("r")]]]
                                    ]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("rk"),
                                sym("no"),
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [
                                        sym("xor"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("rk"), sym("po")]],
                                        [sym("zext"), sym("i64"), sym("first")]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("j"), sym("i64"), 4]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), 16],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        sym("rk"),
                                        [sym("+"), sym("no"), sym("j")],
                                        [
                                            sym("trunc"),
                                            sym("i8"),
                                            [
                                                sym("xor"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("po"), sym("j")]]],
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("no"), [sym("-"), sym("j"), 4]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aes256_expand_sw",
            [[sym("kp"), sym("i64")], [sym("rk"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("rc"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_aes_rcon"]]]]],
                [sym("memcpy"), sym("rk"), [sym("i64->ptr"), sym("kp")], 32],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), 8]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), 60],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("prev"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i32"), sym("rk"), [sym("*"), [sym("-"), sym("i"), 1], 4]]
                                    ]
                                ],
                                [sym("m"), sym("i64"), [sym("and"), sym("i"), 7]],
                                [sym("rot"), sym("i64"), [sym("or"), [sym("shr"), sym("prev"), 8], [sym("shl"), sym("prev"), 24]]],
                                [
                                    sym("tw"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("m"), 0],
                                        [
                                            sym("xor"),
                                            [sym("call"), "rt_w1d_aes_sub_bytes", sym("rot")],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), sym("rc"), [sym("-"), [sym("shr"), sym("i"), 3], 1]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("m"), 4],
                                            [sym("call"), "rt_w1d_aes_sub_bytes", sym("prev")],
                                            sym("prev")
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i32"),
                                sym("rk"),
                                [sym("*"), sym("i"), 4],
                                [
                                    sym("trunc"),
                                    sym("i32"),
                                    [
                                        sym("xor"),
                                        [
                                            sym("zext"),
                                            sym("i64"),
                                            [sym("load"), sym("i32"), sym("rk"), [sym("*"), [sym("-"), sym("i"), 8], 4]]
                                        ],
                                        sym("tw")
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aes_xtime",
            [[sym("x"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hi"), sym("i64"), [sym("and"), [sym("shr"), sym("x"), 7], 1]],
                    [sym("m"), sym("i64"), [sym("-"), 0, sym("hi")]]
                ],
                [sym("ret"), [sym("and"), [sym("xor"), [sym("shl"), sym("x"), 1], [sym("and"), sym("m"), 27]], 255]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aes_enc_sw",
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
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("ip"), sym("ptr"), [sym("i64->ptr"), sym("inp")]],
                    [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("outp")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 16],
                    [
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        sym("i"),
                        [
                            sym("trunc"),
                            sym("i8"),
                            [
                                sym("xor"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ip"), sym("i")]],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rk"), sym("i")]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("let"),
                    [[sym("r"), sym("i64"), 1]],
                    [
                        sym("while"),
                        [sym("<="), sym("r"), sym("nr")],
                        [
                            sym("let"),
                            [[sym("ro"), sym("i64"), [sym("*"), sym("r"), 16]]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("st"),
                                0,
                                [sym("call"), "rt_w1d_aes_sub_bytes", [sym("load"), sym("i64"), sym("st"), 0]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("st"),
                                8,
                                [sym("call"), "rt_w1d_aes_sub_bytes", [sym("load"), sym("i64"), sym("st"), 8]]
                            ],
                            [sym("store"), sym("i8"), sym("st"), 16, [sym("load"), sym("i8"), sym("st"), 0]],
                            [sym("store"), sym("i8"), sym("st"), 17, [sym("load"), sym("i8"), sym("st"), 5]],
                            [sym("store"), sym("i8"), sym("st"), 18, [sym("load"), sym("i8"), sym("st"), 10]],
                            [sym("store"), sym("i8"), sym("st"), 19, [sym("load"), sym("i8"), sym("st"), 15]],
                            [sym("store"), sym("i8"), sym("st"), 20, [sym("load"), sym("i8"), sym("st"), 4]],
                            [sym("store"), sym("i8"), sym("st"), 21, [sym("load"), sym("i8"), sym("st"), 9]],
                            [sym("store"), sym("i8"), sym("st"), 22, [sym("load"), sym("i8"), sym("st"), 14]],
                            [sym("store"), sym("i8"), sym("st"), 23, [sym("load"), sym("i8"), sym("st"), 3]],
                            [sym("store"), sym("i8"), sym("st"), 24, [sym("load"), sym("i8"), sym("st"), 8]],
                            [sym("store"), sym("i8"), sym("st"), 25, [sym("load"), sym("i8"), sym("st"), 13]],
                            [sym("store"), sym("i8"), sym("st"), 26, [sym("load"), sym("i8"), sym("st"), 2]],
                            [sym("store"), sym("i8"), sym("st"), 27, [sym("load"), sym("i8"), sym("st"), 7]],
                            [sym("store"), sym("i8"), sym("st"), 28, [sym("load"), sym("i8"), sym("st"), 12]],
                            [sym("store"), sym("i8"), sym("st"), 29, [sym("load"), sym("i8"), sym("st"), 1]],
                            [sym("store"), sym("i8"), sym("st"), 30, [sym("load"), sym("i8"), sym("st"), 6]],
                            [sym("store"), sym("i8"), sym("st"), 31, [sym("load"), sym("i8"), sym("st"), 11]],
                            [
                                sym("if"),
                                [sym("<"), sym("r"), sym("nr")],
                                [
                                    sym("let"),
                                    [[sym("c"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("c"), 16],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("a0"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 16, sym("c")]]]
                                                ],
                                                [
                                                    sym("a1"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 17, sym("c")]]]
                                                ],
                                                [
                                                    sym("a2"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 18, sym("c")]]]
                                                ],
                                                [
                                                    sym("a3"),
                                                    sym("i64"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 19, sym("c")]]]
                                                ],
                                                [
                                                    sym("t0"),
                                                    sym("i64"),
                                                    [sym("xor"), [sym("xor"), sym("a0"), sym("a1")], [sym("xor"), sym("a2"), sym("a3")]]
                                                ],
                                                [sym("x0"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("a0"), sym("a1")]]],
                                                [sym("x1"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("a1"), sym("a2")]]],
                                                [sym("x2"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("a2"), sym("a3")]]],
                                                [sym("x3"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("a3"), sym("a0")]]]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i8"),
                                                sym("st"),
                                                sym("c"),
                                                [
                                                    sym("trunc"),
                                                    sym("i8"),
                                                    [
                                                        sym("xor"),
                                                        [sym("xor"), sym("a0"), [sym("xor"), sym("t0"), sym("x0")]],
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("ro"), sym("c")]]]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i8"),
                                                sym("st"),
                                                [sym("+"), sym("c"), 1],
                                                [
                                                    sym("trunc"),
                                                    sym("i8"),
                                                    [
                                                        sym("xor"),
                                                        [sym("xor"), sym("a1"), [sym("xor"), sym("t0"), sym("x1")]],
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("ro"), [sym("+"), sym("c"), 1]]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i8"),
                                                sym("st"),
                                                [sym("+"), sym("c"), 2],
                                                [
                                                    sym("trunc"),
                                                    sym("i8"),
                                                    [
                                                        sym("xor"),
                                                        [sym("xor"), sym("a2"), [sym("xor"), sym("t0"), sym("x2")]],
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("ro"), [sym("+"), sym("c"), 2]]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i8"),
                                                sym("st"),
                                                [sym("+"), sym("c"), 3],
                                                [
                                                    sym("trunc"),
                                                    sym("i8"),
                                                    [
                                                        sym("xor"),
                                                        [sym("xor"), sym("a3"), [sym("xor"), sym("t0"), sym("x3")]],
                                                        [
                                                            sym("zext"),
                                                            sym("i64"),
                                                            [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("ro"), [sym("+"), sym("c"), 3]]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("c"), [sym("+"), sym("c"), 4]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("k"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("k"), 16],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            sym("op"),
                                            sym("k"),
                                            [
                                                sym("trunc"),
                                                sym("i8"),
                                                [
                                                    sym("xor"),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 16, sym("k")]]],
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("ro"), sym("k")]]]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                    ]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 32]
            ]
        ]
    ]

# Portable GHASH helpers and buffer wipe (`rt_w1d_ghash_mul_sw`, `rt_w1d_ghash_update_sw`, `rt_w1d_gcm_tag_sw`, `rt_w1d_aead_zero_buf`).
# local
def xa_air_rt_w1d_aead_ghash_sw():
    return [
        [
            sym("routine"),
            "rt_w1d_ghash_mul_sw",
            [[sym("x"), sym("ptr")], [sym("h"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("xh"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 0]],
                    [sym("xl"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 8]],
                    [sym("vh"), sym("i64"), [sym("load"), sym("i64"), sym("h"), 0]],
                    [sym("vl"), sym("i64"), [sym("load"), sym("i64"), sym("h"), 8]],
                    [sym("zh"), sym("i64"), 0],
                    [sym("zl"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 128],
                    [
                        sym("let*"),
                        [
                            [
                                sym("bit"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("<"), sym("i"), 64],
                                    [sym("and"), [sym("shr"), sym("xh"), [sym("-"), 63, sym("i")]], 1],
                                    [sym("and"), [sym("shr"), sym("xl"), [sym("-"), 127, sym("i")]], 1]
                                ]
                            ],
                            [sym("mask"), sym("i64"), [sym("-"), 0, sym("bit")]]
                        ],
                        [sym("set!"), sym("zh"), [sym("xor"), sym("zh"), [sym("and"), sym("vh"), sym("mask")]]],
                        [sym("set!"), sym("zl"), [sym("xor"), sym("zl"), [sym("and"), sym("vl"), sym("mask")]]],
                        [
                            sym("let*"),
                            [
                                [sym("lsb"), sym("i64"), [sym("and"), sym("vl"), 1]],
                                [sym("rm"), sym("i64"), [sym("-"), 0, sym("lsb")]]
                            ],
                            [sym("set!"), sym("vl"), [sym("or"), [sym("shr"), sym("vl"), 1], [sym("shl"), sym("vh"), 63]]],
                            [
                                sym("set!"),
                                sym("vh"),
                                [sym("xor"), [sym("shr"), sym("vh"), 1], [sym("and"), sym("rm"), -2233785415175766016]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("store"), sym("i64"), sym("x"), 0, sym("zh")],
                [sym("store"), sym("i64"), sym("x"), 8, sym("zl")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ghash_update_sw",
            [[sym("x"), sym("ptr")], [sym("h"), sym("ptr")], [sym("bp"), sym("i64")], [sym("blen"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("pos"), sym("i64"), 0], [sym("tmp"), sym("ptr"), [sym("alloca"), 16]]],
                [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("pos"), 16], sym("blen")],
                    [
                        sym("let*"),
                        [
                            [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), sym("pos")]]],
                            [sym("bh"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("p"), 0]]],
                            [sym("bl"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("p"), 8]]]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("x"),
                            0,
                            [sym("xor"), [sym("load"), sym("i64"), sym("x"), 0], sym("bh")]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("x"),
                            8,
                            [sym("xor"), [sym("load"), sym("i64"), sym("x"), 8], sym("bl")]
                        ],
                        [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")]
                    ],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("pos"), sym("blen")],
                    [
                        sym("let"),
                        [[sym("rem"), sym("i64"), [sym("-"), sym("blen"), sym("pos")]]],
                        [sym("store"), sym("i64"), sym("tmp"), 0, 0],
                        [sym("store"), sym("i64"), sym("tmp"), 8, 0],
                        [sym("memcpy"), sym("tmp"), [sym("i64->ptr"), [sym("+"), sym("bp"), sym("pos")]], sym("rem")],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("x"),
                            0,
                            [
                                sym("xor"),
                                [sym("load"), sym("i64"), sym("x"), 0],
                                [sym("bswap64"), [sym("load"), sym("i64"), sym("tmp"), 0]]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("x"),
                            8,
                            [
                                sym("xor"),
                                [sym("load"), sym("i64"), sym("x"), 8],
                                [sym("bswap64"), [sym("load"), sym("i64"), sym("tmp"), 8]]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_gcm_tag_sw",
            [
                [sym("x"), sym("ptr")],
                [sym("h"), sym("ptr")],
                [sym("ej0"), sym("ptr")],
                [sym("alen"), sym("i64")],
                [sym("ilen"), sym("i64")],
                [sym("tp"), sym("ptr")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("store"),
                sym("i64"),
                sym("x"),
                0,
                [sym("xor"), [sym("load"), sym("i64"), sym("x"), 0], [sym("shl"), sym("alen"), 3]]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("x"),
                8,
                [sym("xor"), [sym("load"), sym("i64"), sym("x"), 8], [sym("shl"), sym("ilen"), 3]]
            ],
            [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")],
            [
                sym("store"),
                sym("i64"),
                sym("tp"),
                0,
                [
                    sym("xor"),
                    [sym("bswap64"), [sym("load"), sym("i64"), sym("x"), 0]],
                    [sym("load"), sym("i64"), sym("ej0"), 0]
                ]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("tp"),
                8,
                [
                    sym("xor"),
                    [sym("bswap64"), [sym("load"), sym("i64"), sym("x"), 8]],
                    [sym("load"), sym("i64"), sym("ej0"), 8]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aead_zero_buf",
            [[sym("p"), sym("ptr")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("base"), sym("i64"), [sym("ptr->i64"), sym("p")]], [sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("i")]], 0, 0],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ]
            ],
            [sym("fence")]
        ]
    ]

# Portable AES-128/256-GCM fallback (`rt_w1d_aes_gcm_sw`), supporting 12-byte and SP 800-38D §7.1 arbitrary-length IVs.
# local
def xa_air_rt_w1d_aead_gcm_sw():
    return [
        [
            sym("routine"),
            "rt_w1d_aes_gcm_sw",
            [[sym("ctx"), sym("ptr")], [sym("nr"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 0]],
                    [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 8]],
                    [sym("ap"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 16]],
                    [sym("alen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 24]],
                    [sym("inp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 32]],
                    [sym("ilen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40]],
                    [sym("outp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 48]],
                    [sym("tagp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 56]],
                    [sym("isdec"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 64]],
                    [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 80]],
                    [sym("rk"), sym("ptr"), [sym("alloca"), 240]],
                    [sym("hraw"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("h"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("x"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("j0"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("ej0"), sym("ptr"), [sym("alloca"), 16]],
                    [sym("ks"), sym("ptr"), [sym("alloca"), 16]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("nr"), 14],
                    [sym("call-void"), "rt_w1d_aes256_expand_sw", sym("kp"), sym("rk")],
                    [sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")]
                ],
                [sym("store"), sym("i64"), sym("hraw"), 0, 0],
                [sym("store"), sym("i64"), sym("hraw"), 8, 0],
                [
                    sym("call-void"),
                    "rt_w1d_aes_enc_sw",
                    sym("rk"),
                    sym("nr"),
                    [sym("ptr->i64"), sym("hraw")],
                    [sym("ptr->i64"), sym("hraw")]
                ],
                [sym("store"), sym("i64"), sym("h"), 0, [sym("bswap64"), [sym("load"), sym("i64"), sym("hraw"), 0]]],
                [sym("store"), sym("i64"), sym("h"), 8, [sym("bswap64"), [sym("load"), sym("i64"), sym("hraw"), 8]]],
                [
                    sym("if"),
                    [sym("=="), sym("nlen"), 12],
                    [
                        sym("progn"),
                        [sym("memcpy"), sym("j0"), [sym("i64->ptr"), sym("np")], 12],
                        [sym("store"), sym("i32"), sym("j0"), 12, [sym("bswap32"), [sym("trunc"), sym("i32"), 1]]]
                    ],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("x"), 0, 0],
                        [sym("store"), sym("i64"), sym("x"), 8, 0],
                        [sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("np"), sym("nlen")],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("x"),
                            8,
                            [sym("xor"), [sym("load"), sym("i64"), sym("x"), 8], [sym("shl"), sym("nlen"), 3]]
                        ],
                        [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")],
                        [sym("store"), sym("i64"), sym("j0"), 0, [sym("bswap64"), [sym("load"), sym("i64"), sym("x"), 0]]],
                        [sym("store"), sym("i64"), sym("j0"), 8, [sym("bswap64"), [sym("load"), sym("i64"), sym("x"), 8]]]
                    ]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_aes_enc_sw",
                    sym("rk"),
                    sym("nr"),
                    [sym("ptr->i64"), sym("j0")],
                    [sym("ptr->i64"), sym("ej0")]
                ],
                [sym("store"), sym("i64"), sym("x"), 0, 0],
                [sym("store"), sym("i64"), sym("x"), 8, 0],
                [sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("ap"), sym("alen")],
                [
                    sym("let"),
                    [[sym("ok"), sym("i64"), 1]],
                    [
                        sym("if"),
                        [sym("!="), sym("isdec"), 0],
                        [
                            sym("let"),
                            [[sym("tag"), sym("ptr"), [sym("alloca"), 16]]],
                            [sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("inp"), sym("ilen")],
                            [
                                sym("call-void"),
                                "rt_w1d_gcm_tag_sw",
                                sym("x"),
                                sym("h"),
                                sym("ej0"),
                                sym("alen"),
                                sym("ilen"),
                                sym("tag")
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("call"), "rt_w1d_aead_tag_eq", [sym("ptr->i64"), sym("tag")], sym("tagp")], 1],
                                [sym("set!"), sym("ok"), 0]
                            ],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ok"), 1],
                        [
                            sym("progn"),
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ctr"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [sym("+"), [sym("zext"), sym("i64"), [sym("bswap32"), [sym("load"), sym("i32"), sym("j0"), 12]]], 1],
                                            4294967295
                                        ]
                                    ],
                                    [sym("pos"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("pos"), sym("ilen")],
                                    [sym("store"), sym("i32"), sym("j0"), 12, [sym("bswap32"), [sym("trunc"), sym("i32"), sym("ctr")]]],
                                    [sym("set!"), sym("ctr"), [sym("and"), [sym("+"), sym("ctr"), 1], 4294967295]],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_aes_enc_sw",
                                        sym("rk"),
                                        sym("nr"),
                                        [sym("ptr->i64"), sym("j0")],
                                        [sym("ptr->i64"), sym("ks")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("rem"), sym("i64"), [sym("-"), sym("ilen"), sym("pos")]]],
                                        [
                                            sym("if"),
                                            [sym(">="), sym("rem"), 16],
                                            [
                                                sym("let"),
                                                [
                                                    [sym("ip"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("inp"), sym("pos")]]],
                                                    [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("outp"), sym("pos")]]]
                                                ],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    sym("op"),
                                                    0,
                                                    [sym("xor"), [sym("load"), sym("i64"), sym("ip"), 0], [sym("load"), sym("i64"), sym("ks"), 0]]
                                                ],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    sym("op"),
                                                    8,
                                                    [sym("xor"), [sym("load"), sym("i64"), sym("ip"), 8], [sym("load"), sym("i64"), sym("ks"), 8]]
                                                ],
                                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                                            ],
                                            [
                                                sym("let"),
                                                [[sym("k"), sym("i64"), 0]],
                                                [
                                                    sym("while"),
                                                    [sym("<"), sym("k"), sym("rem")],
                                                    [
                                                        sym("store"),
                                                        sym("i8"),
                                                        [sym("i64->ptr"), [sym("+"), sym("outp"), [sym("+"), sym("pos"), sym("k")]]],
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
                                                                        [sym("i64->ptr"), [sym("+"), sym("inp"), [sym("+"), sym("pos"), sym("k")]]],
                                                                        0
                                                                    ]
                                                                ],
                                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ks"), sym("k")]]
                                                            ]
                                                        ]
                                                    ],
                                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                                ],
                                                [sym("set!"), sym("pos"), sym("ilen")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("isdec"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("outp"), sym("ilen")],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_gcm_tag_sw",
                                        sym("x"),
                                        sym("h"),
                                        sym("ej0"),
                                        sym("alen"),
                                        sym("ilen"),
                                        [sym("i64->ptr"), sym("tagp")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 240],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("hraw"), 16],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("h"), 16],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("j0"), 16],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ej0"), 16],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 16],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("x"), 16],
                    [sym("ret"), sym("ok")]
                ]
            ]
        ]
    ]

# Portable RFC 8439 ChaCha20 1-block and XOR stream routines (`rt_w1d_chacha20_block_sw`, `rt_w1d_chacha20_xor_sw`).
# local
def xa_air_rt_w1d_aead_chacha_sw():
    return [
        [
            sym("routine"),
            "rt_w1d_chacha20_block_sw",
            [
                [sym("kp"), sym("i64")],
                [sym("np"), sym("i64")],
                [sym("ctr"), sym("i64")],
                [sym("out64"), sym("ptr")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("k"), sym("ptr"), [sym("i64->ptr"), sym("kp")]],
                    [sym("n"), sym("ptr"), [sym("i64->ptr"), sym("np")]],
                    [sym("s0"), sym("i64"), 1634760805],
                    [sym("s1"), sym("i64"), 857760878],
                    [sym("s2"), sym("i64"), 2036477234],
                    [sym("s3"), sym("i64"), 1797285236],
                    [sym("s4"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 0]]],
                    [sym("s5"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 4]]],
                    [sym("s6"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 8]]],
                    [sym("s7"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 12]]],
                    [sym("s8"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 16]]],
                    [sym("s9"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 20]]],
                    [sym("s10"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 24]]],
                    [sym("s11"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 28]]],
                    [sym("s12"), sym("i64"), sym("ctr")],
                    [sym("s13"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("n"), 0]]],
                    [sym("s14"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("n"), 4]]],
                    [sym("s15"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("n"), 8]]],
                    [sym("x0"), sym("i64"), sym("s0")],
                    [sym("x1"), sym("i64"), sym("s1")],
                    [sym("x2"), sym("i64"), sym("s2")],
                    [sym("x3"), sym("i64"), sym("s3")],
                    [sym("x4"), sym("i64"), sym("s4")],
                    [sym("x5"), sym("i64"), sym("s5")],
                    [sym("x6"), sym("i64"), sym("s6")],
                    [sym("x7"), sym("i64"), sym("s7")],
                    [sym("x8"), sym("i64"), sym("s8")],
                    [sym("x9"), sym("i64"), sym("s9")],
                    [sym("x10"), sym("i64"), sym("s10")],
                    [sym("x11"), sym("i64"), sym("s11")],
                    [sym("x12"), sym("i64"), sym("s12")],
                    [sym("x13"), sym("i64"), sym("s13")],
                    [sym("x14"), sym("i64"), sym("s14")],
                    [sym("x15"), sym("i64"), sym("s15")],
                    [sym("r"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("r"), 10],
                    [sym("set!"), sym("x0"), [sym("+"), sym("x0"), sym("x4")]],
                    [sym("set!"), sym("x12"), [sym("rotr32"), [sym("xor"), sym("x12"), sym("x0")], 16]],
                    [sym("set!"), sym("x8"), [sym("+"), sym("x8"), sym("x12")]],
                    [sym("set!"), sym("x4"), [sym("rotr32"), [sym("xor"), sym("x4"), sym("x8")], 20]],
                    [sym("set!"), sym("x0"), [sym("+"), sym("x0"), sym("x4")]],
                    [sym("set!"), sym("x12"), [sym("rotr32"), [sym("xor"), sym("x12"), sym("x0")], 24]],
                    [sym("set!"), sym("x8"), [sym("+"), sym("x8"), sym("x12")]],
                    [sym("set!"), sym("x4"), [sym("rotr32"), [sym("xor"), sym("x4"), sym("x8")], 25]],
                    [sym("set!"), sym("x1"), [sym("+"), sym("x1"), sym("x5")]],
                    [sym("set!"), sym("x13"), [sym("rotr32"), [sym("xor"), sym("x13"), sym("x1")], 16]],
                    [sym("set!"), sym("x9"), [sym("+"), sym("x9"), sym("x13")]],
                    [sym("set!"), sym("x5"), [sym("rotr32"), [sym("xor"), sym("x5"), sym("x9")], 20]],
                    [sym("set!"), sym("x1"), [sym("+"), sym("x1"), sym("x5")]],
                    [sym("set!"), sym("x13"), [sym("rotr32"), [sym("xor"), sym("x13"), sym("x1")], 24]],
                    [sym("set!"), sym("x9"), [sym("+"), sym("x9"), sym("x13")]],
                    [sym("set!"), sym("x5"), [sym("rotr32"), [sym("xor"), sym("x5"), sym("x9")], 25]],
                    [sym("set!"), sym("x2"), [sym("+"), sym("x2"), sym("x6")]],
                    [sym("set!"), sym("x14"), [sym("rotr32"), [sym("xor"), sym("x14"), sym("x2")], 16]],
                    [sym("set!"), sym("x10"), [sym("+"), sym("x10"), sym("x14")]],
                    [sym("set!"), sym("x6"), [sym("rotr32"), [sym("xor"), sym("x6"), sym("x10")], 20]],
                    [sym("set!"), sym("x2"), [sym("+"), sym("x2"), sym("x6")]],
                    [sym("set!"), sym("x14"), [sym("rotr32"), [sym("xor"), sym("x14"), sym("x2")], 24]],
                    [sym("set!"), sym("x10"), [sym("+"), sym("x10"), sym("x14")]],
                    [sym("set!"), sym("x6"), [sym("rotr32"), [sym("xor"), sym("x6"), sym("x10")], 25]],
                    [sym("set!"), sym("x3"), [sym("+"), sym("x3"), sym("x7")]],
                    [sym("set!"), sym("x15"), [sym("rotr32"), [sym("xor"), sym("x15"), sym("x3")], 16]],
                    [sym("set!"), sym("x11"), [sym("+"), sym("x11"), sym("x15")]],
                    [sym("set!"), sym("x7"), [sym("rotr32"), [sym("xor"), sym("x7"), sym("x11")], 20]],
                    [sym("set!"), sym("x3"), [sym("+"), sym("x3"), sym("x7")]],
                    [sym("set!"), sym("x15"), [sym("rotr32"), [sym("xor"), sym("x15"), sym("x3")], 24]],
                    [sym("set!"), sym("x11"), [sym("+"), sym("x11"), sym("x15")]],
                    [sym("set!"), sym("x7"), [sym("rotr32"), [sym("xor"), sym("x7"), sym("x11")], 25]],
                    [sym("set!"), sym("x0"), [sym("+"), sym("x0"), sym("x5")]],
                    [sym("set!"), sym("x15"), [sym("rotr32"), [sym("xor"), sym("x15"), sym("x0")], 16]],
                    [sym("set!"), sym("x10"), [sym("+"), sym("x10"), sym("x15")]],
                    [sym("set!"), sym("x5"), [sym("rotr32"), [sym("xor"), sym("x5"), sym("x10")], 20]],
                    [sym("set!"), sym("x0"), [sym("+"), sym("x0"), sym("x5")]],
                    [sym("set!"), sym("x15"), [sym("rotr32"), [sym("xor"), sym("x15"), sym("x0")], 24]],
                    [sym("set!"), sym("x10"), [sym("+"), sym("x10"), sym("x15")]],
                    [sym("set!"), sym("x5"), [sym("rotr32"), [sym("xor"), sym("x5"), sym("x10")], 25]],
                    [sym("set!"), sym("x1"), [sym("+"), sym("x1"), sym("x6")]],
                    [sym("set!"), sym("x12"), [sym("rotr32"), [sym("xor"), sym("x12"), sym("x1")], 16]],
                    [sym("set!"), sym("x11"), [sym("+"), sym("x11"), sym("x12")]],
                    [sym("set!"), sym("x6"), [sym("rotr32"), [sym("xor"), sym("x6"), sym("x11")], 20]],
                    [sym("set!"), sym("x1"), [sym("+"), sym("x1"), sym("x6")]],
                    [sym("set!"), sym("x12"), [sym("rotr32"), [sym("xor"), sym("x12"), sym("x1")], 24]],
                    [sym("set!"), sym("x11"), [sym("+"), sym("x11"), sym("x12")]],
                    [sym("set!"), sym("x6"), [sym("rotr32"), [sym("xor"), sym("x6"), sym("x11")], 25]],
                    [sym("set!"), sym("x2"), [sym("+"), sym("x2"), sym("x7")]],
                    [sym("set!"), sym("x13"), [sym("rotr32"), [sym("xor"), sym("x13"), sym("x2")], 16]],
                    [sym("set!"), sym("x8"), [sym("+"), sym("x8"), sym("x13")]],
                    [sym("set!"), sym("x7"), [sym("rotr32"), [sym("xor"), sym("x7"), sym("x8")], 20]],
                    [sym("set!"), sym("x2"), [sym("+"), sym("x2"), sym("x7")]],
                    [sym("set!"), sym("x13"), [sym("rotr32"), [sym("xor"), sym("x13"), sym("x2")], 24]],
                    [sym("set!"), sym("x8"), [sym("+"), sym("x8"), sym("x13")]],
                    [sym("set!"), sym("x7"), [sym("rotr32"), [sym("xor"), sym("x7"), sym("x8")], 25]],
                    [sym("set!"), sym("x3"), [sym("+"), sym("x3"), sym("x4")]],
                    [sym("set!"), sym("x14"), [sym("rotr32"), [sym("xor"), sym("x14"), sym("x3")], 16]],
                    [sym("set!"), sym("x9"), [sym("+"), sym("x9"), sym("x14")]],
                    [sym("set!"), sym("x4"), [sym("rotr32"), [sym("xor"), sym("x4"), sym("x9")], 20]],
                    [sym("set!"), sym("x3"), [sym("+"), sym("x3"), sym("x4")]],
                    [sym("set!"), sym("x14"), [sym("rotr32"), [sym("xor"), sym("x14"), sym("x3")], 24]],
                    [sym("set!"), sym("x9"), [sym("+"), sym("x9"), sym("x14")]],
                    [sym("set!"), sym("x4"), [sym("rotr32"), [sym("xor"), sym("x4"), sym("x9")], 25]],
                    [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    0,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x0"), sym("s0")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    4,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x1"), sym("s1")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    8,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x2"), sym("s2")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    12,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x3"), sym("s3")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    16,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x4"), sym("s4")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    20,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x5"), sym("s5")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    24,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x6"), sym("s6")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    28,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x7"), sym("s7")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    32,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x8"), sym("s8")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    36,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x9"), sym("s9")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    40,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x10"), sym("s10")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    44,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x11"), sym("s11")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    48,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x12"), sym("s12")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    52,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x13"), sym("s13")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    56,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x14"), sym("s14")]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    60,
                    [sym("trunc"), sym("i32"), [sym("+"), sym("x15"), sym("s15")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_chacha20_xor_sw",
            [
                [sym("kp"), sym("i64")],
                [sym("np"), sym("i64")],
                [sym("ctr"), sym("i64")],
                [sym("inp"), sym("i64")],
                [sym("ilen"), sym("i64")],
                [sym("outp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ks"), sym("ptr"), [sym("alloca"), 64]], [sym("pos"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("pos"), sym("ilen")],
                    [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), sym("ctr"), sym("ks")],
                    [sym("set!"), sym("ctr"), [sym("and"), [sym("+"), sym("ctr"), 1], 4294967295]],
                    [
                        sym("let"),
                        [[sym("rem"), sym("i64"), [sym("-"), sym("ilen"), sym("pos")]]],
                        [
                            sym("if"),
                            [sym(">="), sym("rem"), 64],
                            [
                                sym("let"),
                                [[sym("j"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), 64],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("outp"), [sym("+"), sym("pos"), sym("j")]]],
                                        0,
                                        [
                                            sym("xor"),
                                            [
                                                sym("load"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("inp"), [sym("+"), sym("pos"), sym("j")]]],
                                                0
                                            ],
                                            [sym("load"), sym("i64"), sym("ks"), sym("j")]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                                ],
                                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 64]]
                            ],
                            [
                                sym("let"),
                                [[sym("k"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("rem")],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), [sym("+"), sym("outp"), [sym("+"), sym("pos"), sym("k")]]],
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
                                                        [sym("i64->ptr"), [sym("+"), sym("inp"), [sym("+"), sym("pos"), sym("k")]]],
                                                        0
                                                    ]
                                                ],
                                                [sym("zext"), sym("i8"), [sym("load"), sym("i8"), sym("ks"), sym("k")]]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ],
                                [sym("set!"), sym("pos"), sym("ilen")]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 64]
                ]
            ]
        ]
    ]

# Fast constant-time 5x26-bit Poly1305 (Donna layout) for RFC 8439 AEAD MAC.
# local
def xa_air_rt_w1d_aead_poly1305():
    return [
        [
            sym("routine"),
            "rt_w1d_poly1305_blk",
            [[sym("st"), sym("ptr")], [sym("bp"), sym("i64")], [sym("hibit"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [sym("t0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 0]]],
                    [sym("t1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 4]]],
                    [sym("t2"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 8]]],
                    [sym("t3"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 12]]],
                    [
                        sym("h0"),
                        sym("i64"),
                        [sym("+"), [sym("load"), sym("i64"), sym("st"), 0], [sym("and"), sym("t0"), 67108863]]
                    ],
                    [
                        sym("h1"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load"), sym("i64"), sym("st"), 8],
                            [sym("and"), [sym("or"), [sym("shr"), sym("t0"), 26], [sym("shl"), sym("t1"), 6]], 67108863]
                        ]
                    ],
                    [
                        sym("h2"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load"), sym("i64"), sym("st"), 16],
                            [sym("and"), [sym("or"), [sym("shr"), sym("t1"), 20], [sym("shl"), sym("t2"), 12]], 67108863]
                        ]
                    ],
                    [
                        sym("h3"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load"), sym("i64"), sym("st"), 24],
                            [sym("and"), [sym("or"), [sym("shr"), sym("t2"), 14], [sym("shl"), sym("t3"), 18]], 67108863]
                        ]
                    ],
                    [
                        sym("h4"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("load"), sym("i64"), sym("st"), 32],
                            [sym("or"), [sym("shr"), sym("t3"), 8], sym("hibit")]
                        ]
                    ],
                    [sym("r0"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 40]],
                    [sym("r1"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 48]],
                    [sym("r2"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 56]],
                    [sym("r3"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 64]],
                    [sym("r4"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 72]],
                    [sym("s1"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 80]],
                    [sym("s2"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 88]],
                    [sym("s3"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 96]],
                    [sym("s4"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 104]],
                    [
                        sym("d0"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), [sym("*"), sym("h0"), sym("r0")], [sym("*"), sym("h1"), sym("s4")]],
                            [
                                sym("+"),
                                [sym("+"), [sym("*"), sym("h2"), sym("s3")], [sym("*"), sym("h3"), sym("s2")]],
                                [sym("*"), sym("h4"), sym("s1")]
                            ]
                        ]
                    ],
                    [
                        sym("d1"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), [sym("*"), sym("h0"), sym("r1")], [sym("*"), sym("h1"), sym("r0")]],
                            [
                                sym("+"),
                                [sym("+"), [sym("*"), sym("h2"), sym("s4")], [sym("*"), sym("h3"), sym("s3")]],
                                [sym("*"), sym("h4"), sym("s2")]
                            ]
                        ]
                    ],
                    [
                        sym("d2"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), [sym("*"), sym("h0"), sym("r2")], [sym("*"), sym("h1"), sym("r1")]],
                            [
                                sym("+"),
                                [sym("+"), [sym("*"), sym("h2"), sym("r0")], [sym("*"), sym("h3"), sym("s4")]],
                                [sym("*"), sym("h4"), sym("s3")]
                            ]
                        ]
                    ],
                    [
                        sym("d3"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), [sym("*"), sym("h0"), sym("r3")], [sym("*"), sym("h1"), sym("r2")]],
                            [
                                sym("+"),
                                [sym("+"), [sym("*"), sym("h2"), sym("r1")], [sym("*"), sym("h3"), sym("r0")]],
                                [sym("*"), sym("h4"), sym("s4")]
                            ]
                        ]
                    ],
                    [
                        sym("d4"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), [sym("*"), sym("h0"), sym("r4")], [sym("*"), sym("h1"), sym("r3")]],
                            [
                                sym("+"),
                                [sym("+"), [sym("*"), sym("h2"), sym("r2")], [sym("*"), sym("h3"), sym("r1")]],
                                [sym("*"), sym("h4"), sym("r0")]
                            ]
                        ]
                    ],
                    [sym("c"), sym("i64"), [sym("shr"), sym("d0"), 26]]
                ],
                [sym("set!"), sym("h0"), [sym("and"), sym("d0"), 67108863]],
                [sym("set!"), sym("d1"), [sym("+"), sym("d1"), sym("c")]],
                [sym("set!"), sym("c"), [sym("shr"), sym("d1"), 26]],
                [sym("set!"), sym("h1"), [sym("and"), sym("d1"), 67108863]],
                [sym("set!"), sym("d2"), [sym("+"), sym("d2"), sym("c")]],
                [sym("set!"), sym("c"), [sym("shr"), sym("d2"), 26]],
                [sym("set!"), sym("h2"), [sym("and"), sym("d2"), 67108863]],
                [sym("set!"), sym("d3"), [sym("+"), sym("d3"), sym("c")]],
                [sym("set!"), sym("c"), [sym("shr"), sym("d3"), 26]],
                [sym("set!"), sym("h3"), [sym("and"), sym("d3"), 67108863]],
                [sym("set!"), sym("d4"), [sym("+"), sym("d4"), sym("c")]],
                [sym("set!"), sym("c"), [sym("shr"), sym("d4"), 26]],
                [sym("set!"), sym("h4"), [sym("and"), sym("d4"), 67108863]],
                [sym("set!"), sym("h0"), [sym("+"), sym("h0"), [sym("*"), sym("c"), 5]]],
                [sym("set!"), sym("c"), [sym("shr"), sym("h0"), 26]],
                [sym("set!"), sym("h0"), [sym("and"), sym("h0"), 67108863]],
                [sym("set!"), sym("h1"), [sym("+"), sym("h1"), sym("c")]],
                [sym("store"), sym("i64"), sym("st"), 0, sym("h0")],
                [sym("store"), sym("i64"), sym("st"), 8, sym("h1")],
                [sym("store"), sym("i64"), sym("st"), 16, sym("h2")],
                [sym("store"), sym("i64"), sym("st"), 24, sym("h3")],
                [sym("store"), sym("i64"), sym("st"), 32, sym("h4")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_poly1305_padded",
            [[sym("st"), sym("ptr")], [sym("bp"), sym("i64")], [sym("blen"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("pos"), sym("i64"), 0], [sym("tmp"), sym("ptr"), [sym("alloca"), 16]]],
                [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("pos"), 16], sym("blen")],
                    [sym("call-void"), "rt_w1d_poly1305_blk", sym("st"), [sym("+"), sym("bp"), sym("pos")], 16777216],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16]]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("pos"), sym("blen")],
                    [
                        sym("let"),
                        [[sym("rem"), sym("i64"), [sym("-"), sym("blen"), sym("pos")]]],
                        [sym("store"), sym("i64"), sym("tmp"), 0, 0],
                        [sym("store"), sym("i64"), sym("tmp"), 8, 0],
                        [sym("memcpy"), sym("tmp"), [sym("i64->ptr"), [sym("+"), sym("bp"), sym("pos")]], sym("rem")],
                        [sym("call-void"), "rt_w1d_poly1305_blk", sym("st"), [sym("ptr->i64"), sym("tmp")], 16777216]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_poly1305_aead",
            [
                [sym("otk"), sym("ptr")],
                [sym("ap"), sym("i64")],
                [sym("alen"), sym("i64")],
                [sym("cp"), sym("i64")],
                [sym("clen"), sym("i64")],
                [sym("tagp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 128]],
                    [sym("lb"), sym("ptr"), [sym("alloca"), 16]],
                    [
                        sym("t0"),
                        sym("i64"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 0]], 268435455]
                    ],
                    [
                        sym("t1"),
                        sym("i64"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 4]], 268435452]
                    ],
                    [
                        sym("t2"),
                        sym("i64"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 8]], 268435452]
                    ],
                    [
                        sym("t3"),
                        sym("i64"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 12]], 268435452]
                    ],
                    [sym("r0"), sym("i64"), [sym("and"), sym("t0"), 67108863]],
                    [
                        sym("r1"),
                        sym("i64"),
                        [sym("and"), [sym("or"), [sym("shr"), sym("t0"), 26], [sym("shl"), sym("t1"), 6]], 67108863]
                    ],
                    [
                        sym("r2"),
                        sym("i64"),
                        [sym("and"), [sym("or"), [sym("shr"), sym("t1"), 20], [sym("shl"), sym("t2"), 12]], 67108863]
                    ],
                    [
                        sym("r3"),
                        sym("i64"),
                        [sym("and"), [sym("or"), [sym("shr"), sym("t2"), 14], [sym("shl"), sym("t3"), 18]], 67108863]
                    ],
                    [sym("r4"), sym("i64"), [sym("shr"), sym("t3"), 8]]
                ],
                [sym("store"), sym("i64"), sym("st"), 0, 0],
                [sym("store"), sym("i64"), sym("st"), 8, 0],
                [sym("store"), sym("i64"), sym("st"), 16, 0],
                [sym("store"), sym("i64"), sym("st"), 24, 0],
                [sym("store"), sym("i64"), sym("st"), 32, 0],
                [sym("store"), sym("i64"), sym("st"), 40, sym("r0")],
                [sym("store"), sym("i64"), sym("st"), 48, sym("r1")],
                [sym("store"), sym("i64"), sym("st"), 56, sym("r2")],
                [sym("store"), sym("i64"), sym("st"), 64, sym("r3")],
                [sym("store"), sym("i64"), sym("st"), 72, sym("r4")],
                [sym("store"), sym("i64"), sym("st"), 80, [sym("*"), sym("r1"), 5]],
                [sym("store"), sym("i64"), sym("st"), 88, [sym("*"), sym("r2"), 5]],
                [sym("store"), sym("i64"), sym("st"), 96, [sym("*"), sym("r3"), 5]],
                [sym("store"), sym("i64"), sym("st"), 104, [sym("*"), sym("r4"), 5]],
                [sym("call-void"), "rt_w1d_poly1305_padded", sym("st"), sym("ap"), sym("alen")],
                [sym("call-void"), "rt_w1d_poly1305_padded", sym("st"), sym("cp"), sym("clen")],
                [sym("store"), sym("i64"), sym("lb"), 0, sym("alen")],
                [sym("store"), sym("i64"), sym("lb"), 8, sym("clen")],
                [sym("call-void"), "rt_w1d_poly1305_blk", sym("st"), [sym("ptr->i64"), sym("lb")], 16777216],
                [
                    sym("let*"),
                    [
                        [sym("h0"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0]],
                        [sym("h1"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8]],
                        [sym("h2"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16]],
                        [sym("h3"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24]],
                        [sym("h4"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32]],
                        [sym("c"), sym("i64"), [sym("shr"), sym("h1"), 26]]
                    ],
                    [sym("set!"), sym("h1"), [sym("and"), sym("h1"), 67108863]],
                    [sym("set!"), sym("h2"), [sym("+"), sym("h2"), sym("c")]],
                    [sym("set!"), sym("c"), [sym("shr"), sym("h2"), 26]],
                    [sym("set!"), sym("h2"), [sym("and"), sym("h2"), 67108863]],
                    [sym("set!"), sym("h3"), [sym("+"), sym("h3"), sym("c")]],
                    [sym("set!"), sym("c"), [sym("shr"), sym("h3"), 26]],
                    [sym("set!"), sym("h3"), [sym("and"), sym("h3"), 67108863]],
                    [sym("set!"), sym("h4"), [sym("+"), sym("h4"), sym("c")]],
                    [sym("set!"), sym("c"), [sym("shr"), sym("h4"), 26]],
                    [sym("set!"), sym("h4"), [sym("and"), sym("h4"), 67108863]],
                    [sym("set!"), sym("h0"), [sym("+"), sym("h0"), [sym("*"), sym("c"), 5]]],
                    [sym("set!"), sym("c"), [sym("shr"), sym("h0"), 26]],
                    [sym("set!"), sym("h0"), [sym("and"), sym("h0"), 67108863]],
                    [sym("set!"), sym("h1"), [sym("+"), sym("h1"), sym("c")]],
                    [
                        sym("let*"),
                        [
                            [sym("g0"), sym("i64"), [sym("+"), sym("h0"), 5]],
                            [sym("gc"), sym("i64"), [sym("shr"), sym("g0"), 26]],
                            [sym("g1"), sym("i64"), [sym("+"), sym("h1"), sym("gc")]],
                            [sym("gc1"), sym("i64"), [sym("shr"), sym("g1"), 26]],
                            [sym("g2"), sym("i64"), [sym("+"), sym("h2"), sym("gc1")]],
                            [sym("gc2"), sym("i64"), [sym("shr"), sym("g2"), 26]],
                            [sym("g3"), sym("i64"), [sym("+"), sym("h3"), sym("gc2")]],
                            [sym("gc3"), sym("i64"), [sym("shr"), sym("g3"), 26]],
                            [sym("g4"), sym("i64"), [sym("-"), [sym("+"), sym("h4"), sym("gc3")], 67108864]],
                            [sym("mask"), sym("i64"), [sym("-"), [sym("shr"), sym("g4"), 63], 1]],
                            [sym("nmask"), sym("i64"), [sym("xor"), sym("mask"), -1]]
                        ],
                        [
                            sym("set!"),
                            sym("h0"),
                            [
                                sym("or"),
                                [sym("and"), sym("h0"), sym("nmask")],
                                [sym("and"), sym("g0"), [sym("and"), sym("mask"), 67108863]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("h1"),
                            [
                                sym("or"),
                                [sym("and"), sym("h1"), sym("nmask")],
                                [sym("and"), sym("g1"), [sym("and"), sym("mask"), 67108863]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("h2"),
                            [
                                sym("or"),
                                [sym("and"), sym("h2"), sym("nmask")],
                                [sym("and"), sym("g2"), [sym("and"), sym("mask"), 67108863]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("h3"),
                            [
                                sym("or"),
                                [sym("and"), sym("h3"), sym("nmask")],
                                [sym("and"), sym("g3"), [sym("and"), sym("mask"), 67108863]]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("h4"),
                            [sym("or"), [sym("and"), sym("h4"), sym("nmask")], [sym("and"), sym("g4"), sym("mask")]]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("f0"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [sym("and"), [sym("or"), sym("h0"), [sym("shl"), sym("h1"), 26]], 4294967295],
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 16]]
                                    ]
                                ],
                                [
                                    sym("f1"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [
                                            sym("+"),
                                            [sym("and"), [sym("or"), [sym("shr"), sym("h1"), 6], [sym("shl"), sym("h2"), 20]], 4294967295],
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 20]]
                                        ],
                                        [sym("shr"), sym("f0"), 32]
                                    ]
                                ],
                                [
                                    sym("f2"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [
                                            sym("+"),
                                            [sym("and"), [sym("or"), [sym("shr"), sym("h2"), 12], [sym("shl"), sym("h3"), 14]], 4294967295],
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 24]]
                                        ],
                                        [sym("shr"), sym("f1"), 32]
                                    ]
                                ],
                                [
                                    sym("f3"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [
                                            sym("+"),
                                            [sym("and"), [sym("or"), [sym("shr"), sym("h3"), 18], [sym("shl"), sym("h4"), 8]], 4294967295],
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 28]]
                                        ],
                                        [sym("shr"), sym("f2"), 32]
                                    ]
                                ],
                                [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tagp")]]
                            ],
                            [sym("store"), sym("i32"), sym("tp"), 0, [sym("trunc"), sym("i32"), sym("f0")]],
                            [sym("store"), sym("i32"), sym("tp"), 4, [sym("trunc"), sym("i32"), sym("f1")]],
                            [sym("store"), sym("i32"), sym("tp"), 8, [sym("trunc"), sym("i32"), sym("f2")]],
                            [sym("store"), sym("i32"), sym("tp"), 12, [sym("trunc"), sym("i32"), sym("f3")]]
                        ]
                    ],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 128],
                    [sym("call-void"), "rt_w1d_aead_zero_buf", sym("lb"), 16]
                ]
            ]
        ]
    ]

# Lazy HW capability fetch, CT tag compare, GCM dispatch, and AES-128 ECB builtin entrypoint.
# local
def xa_air_rt_w1d_aead_aes_dispatch():
    return [
        [
            sym("routine"),
            "rt_w1d_aead_hw_flags",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_aead_hw_flags"]]]],
                    [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0]]
                ],
                [sym("if"), [sym("!="), sym("f"), 0], [sym("ret"), sym("f")]],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("call"), "rt_aead_hw_probe", 0]]],
                    [sym("store"), sym("i64"), sym("p"), 0, sym("v")],
                    [sym("ret"), sym("v")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aead_tag_eq",
            [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("a")]],
                    [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("b")]],
                    [
                        sym("d"),
                        sym("i64"),
                        [
                            sym("or"),
                            [sym("xor"), [sym("load"), sym("i64"), sym("pa"), 0], [sym("load"), sym("i64"), sym("pb"), 0]],
                            [sym("xor"), [sym("load"), sym("i64"), sym("pa"), 8], [sym("load"), sym("i64"), sym("pb"), 8]]
                        ]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym("=="), sym("d"), 0], 1, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aes_gcm_dispatch",
            [[sym("ctx"), sym("ptr")], [sym("nr"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("store"), sym("i64"), sym("ctx"), 72, [sym("call"), "rt_w1d_aead_hw_flags"]],
            [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("ctx"), 72], 2], 0],
                [
                    sym("if"),
                    [sym("=="), sym("nr"), 14],
                    [sym("ret"), [sym("call"), "rt_aead_aes256_gcm_hw", [sym("ptr->i64"), sym("ctx")]]],
                    [sym("ret"), [sym("call"), "rt_aead_aes128_gcm_hw", [sym("ptr->i64"), sym("ctx")]]]
                ]
            ],
            [sym("ret"), [sym("call"), "rt_w1d_aes_gcm_sw", sym("ctx"), sym("nr")]]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes128_ecb_block",
            [[sym("key"), sym("val")], [sym("blk"), sym("val")]],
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
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8], 16],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2]], 8], 16],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_blk"]],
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
                            [sym("store"), sym("i64"), sym("ctx"), 24, 0],
                            [sym("store"), sym("i64"), sym("ctx"), 32, 0],
                            [
                                sym("let"),
                                [[sym("rc"), sym("i64"), [sym("call"), "rt_aead_aes128_ecb_hw", [sym("ptr->i64"), sym("ctx")]]]],
                                [sym("set!"), sym("rc"), sym("rc")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("rk"), sym("ptr"), [sym("alloca"), 176]]],
                            [sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")],
                            [sym("call-void"), "rt_w1d_aes_enc_sw", sym("rk"), 10, sym("bp"), sym("op")],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 176]
                        ]
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ]
    ]

# AES-128/256-GCM seal/open shared helpers and strict-12-byte plus SP 800-38D §7.1 arbitrary-IV entrypoints.
# local
def xa_air_rt_w1d_aead_aes_builtins():
    return [
        [
            sym("routine"),
            "rt_w1d_aes_gcm_seal_k",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("pt"), sym("val")],
                [sym("klen"), sym("i64")],
                [sym("anyiv"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pt")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wk"), 7], 2],
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wn"), 7], 2],
                            [sym("or"), [sym("!="), [sym("and"), sym("wa"), 7], 2], [sym("!="), [sym("and"), sym("wp"), 7], 2]]
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8], sym("klen")],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("nlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2]], 8]]],
                    [
                        sym("if"),
                        [sym("=="), sym("anyiv"), 0],
                        [
                            sym("if"),
                            [sym("!="), sym("nlen"), 12],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("nlen"), 1], [sym(">"), sym("nlen"), 268435456]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("alen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8]],
                            [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 2]], 8]]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("plen"), 68719476704],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                [sym("+"), 1, [sym("shr"), [sym("+"), sym("nlen"), [sym("+"), sym("alen"), sym("plen")]], 4]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("plen"), 16]]],
                                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                                [sym("ctx"), sym("ptr"), [sym("alloca"), 112]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ctx"),
                                0,
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2], 16]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ctx"),
                                8,
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2], 16]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ctx"),
                                16,
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2], 16]
                            ],
                            [sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ctx"),
                                32,
                                [sym("+"), [sym("-"), [sym("val->i64"), sym("pt")], 2], 16]
                            ],
                            [sym("store"), sym("i64"), sym("ctx"), 40, sym("plen")],
                            [sym("store"), sym("i64"), sym("ctx"), 48, sym("op")],
                            [sym("store"), sym("i64"), sym("ctx"), 56, [sym("+"), sym("op"), sym("plen")]],
                            [sym("store"), sym("i64"), sym("ctx"), 64, 0],
                            [sym("store"), sym("i64"), sym("ctx"), 80, sym("nlen")],
                            [sym("store"), sym("i64"), sym("ctx"), 88, 0],
                            [sym("store"), sym("i64"), sym("ctx"), 96, 0],
                            [sym("store"), sym("i64"), sym("ctx"), 104, 0],
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [
                                        sym("call"),
                                        "rt_w1d_aes_gcm_dispatch",
                                        sym("ctx"),
                                        [sym("if"), [sym("=="), sym("klen"), 32], 14, 10]
                                    ],
                                    1
                                ],
                                [sym("ret"), sym("out")],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_aes_gcm_open_k",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("ct"), sym("val")],
                [sym("klen"), sym("i64")],
                [sym("anyiv"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("ct")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wk"), 7], 2],
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wn"), 7], 2],
                            [sym("or"), [sym("!="), [sym("and"), sym("wa"), 7], 2], [sym("!="), [sym("and"), sym("wc"), 7], 2]]
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8], sym("klen")],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("nlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2]], 8]]],
                    [
                        sym("if"),
                        [sym("=="), sym("anyiv"), 0],
                        [
                            sym("if"),
                            [sym("!="), sym("nlen"), 12],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("nlen"), 1], [sym(">"), sym("nlen"), 268435456]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                                [sym("ret"), [None]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("alen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8]],
                            [
                                sym("clen0"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2]], 8]
                            ]
                        ],
                        [sym("if"), [sym("<"), sym("clen0"), 16], [sym("ret"), [None]]],
                        [sym("if"), [sym(">"), sym("clen0"), 68719476720], [sym("ret"), [None]]],
                        [
                            sym("let"),
                            [[sym("clen"), sym("i64"), [sym("-"), sym("clen0"), 16]]],
                            [
                                sym("if"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    [sym("+"), 1, [sym("shr"), [sym("+"), sym("nlen"), [sym("+"), sym("alen"), sym("clen")]], 4]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("clen")]],
                                    [sym("cp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("ct")], 2], 16]],
                                    [sym("ctx"), sym("ptr"), [sym("alloca"), 112]]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    0,
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2], 16]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    8,
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2], 16]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    16,
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2], 16]
                                ],
                                [sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                                [sym("store"), sym("i64"), sym("ctx"), 32, sym("cp")],
                                [sym("store"), sym("i64"), sym("ctx"), 40, sym("clen")],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    48,
                                    [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]
                                ],
                                [sym("store"), sym("i64"), sym("ctx"), 56, [sym("+"), sym("cp"), sym("clen")]],
                                [sym("store"), sym("i64"), sym("ctx"), 64, 1],
                                [sym("store"), sym("i64"), sym("ctx"), 80, sym("nlen")],
                                [sym("store"), sym("i64"), sym("ctx"), 88, 0],
                                [sym("store"), sym("i64"), sym("ctx"), 96, 0],
                                [sym("store"), sym("i64"), sym("ctx"), 104, 0],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [
                                            sym("call"),
                                            "rt_w1d_aes_gcm_dispatch",
                                            sym("ctx"),
                                            [sym("if"), [sym("=="), sym("klen"), 32], 14, 10]
                                        ],
                                        1
                                    ],
                                    [sym("ret"), sym("out")],
                                    [sym("ret"), [None]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes128_gcm_seal",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("pt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w1d_aes_gcm_seal_k", sym("key"), sym("nonce"), sym("aad"), sym("pt"), 16, 0]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes128_gcm_open",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("ct"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w1d_aes_gcm_open_k", sym("key"), sym("nonce"), sym("aad"), sym("ct"), 16, 0]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes256_gcm_seal",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("pt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w1d_aes_gcm_seal_k", sym("key"), sym("nonce"), sym("aad"), sym("pt"), 32, 0]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes256_gcm_open",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("ct"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w1d_aes_gcm_open_k", sym("key"), sym("nonce"), sym("aad"), sym("ct"), 32, 0]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes128_gcm_seal_iv",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("pt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w1d_aes_gcm_seal_k", sym("key"), sym("nonce"), sym("aad"), sym("pt"), 16, 1]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes128_gcm_open_iv",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("ct"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w1d_aes_gcm_open_k", sym("key"), sym("nonce"), sym("aad"), sym("ct"), 16, 1]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes256_gcm_seal_iv",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("pt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w1d_aes_gcm_seal_k", sym("key"), sym("nonce"), sym("aad"), sym("pt"), 32, 1]
        ],
        [
            sym("routine"),
            "rt_b_bytes_aes256_gcm_open_iv",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("ct"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w1d_aes_gcm_open_k", sym("key"), sym("nonce"), sym("aad"), sym("ct"), 32, 1]
        ]
    ]

# ChaCha20-Poly1305 hardware-leaf adapter and seal/open builtin entrypoints.
# local
def xa_air_rt_w1d_aead_cc_builtins():
    return [
        [
            sym("routine"),
            "rt_w1d_cc_aead_hw",
            [
                [sym("ctx"), sym("ptr")],
                [sym("inp"), sym("i64")],
                [sym("ilen"), sym("i64")],
                [sym("outp"), sym("i64")],
                [sym("isdec"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("store"), sym("i64"), sym("ctx"), 32, sym("inp")],
            [sym("store"), sym("i64"), sym("ctx"), 40, sym("ilen")],
            [sym("store"), sym("i64"), sym("ctx"), 48, sym("outp")],
            [
                sym("store"),
                sym("i64"),
                sym("ctx"),
                56,
                [
                    sym("if"),
                    [sym("=="), sym("isdec"), 0],
                    [sym("+"), sym("outp"), sym("ilen")],
                    [sym("+"), sym("inp"), sym("ilen")]
                ]
            ],
            [sym("store"), sym("i64"), sym("ctx"), 64, sym("isdec")],
            [sym("store"), sym("i64"), sym("ctx"), 72, 0],
            [
                sym("let"),
                [[sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]], [sym("rc"), sym("i64"), -1]],
                [sym("store"), sym("i64"), sym("ctx"), 80, sym("fl")],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), [sym("and"), sym("fl"), 16], 0], [sym(">"), sym("ilen"), 512]],
                    [sym("set!"), sym("rc"), [sym("call"), "rt_aead_chacha20_avx512", [sym("ptr->i64"), sym("ctx")]]]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("rc"), 0],
                    [sym("set!"), sym("rc"), [sym("call"), "rt_aead_chacha20_avx2", [sym("ptr->i64"), sym("ctx")]]]
                ],
                [sym("ret"), sym("rc")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_cc_ctx_init",
            [
                [sym("ctx"), sym("ptr")],
                [sym("kp"), sym("i64")],
                [sym("np"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("alen"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
            [sym("store"), sym("i64"), sym("ctx"), 8, sym("np")],
            [sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
            [sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")]
        ],
        [
            sym("routine"),
            "rt_b_bytes_chacha20_poly1305_seal",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("pt"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pt")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wk"), 7], 2],
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wn"), 7], 2],
                            [sym("or"), [sym("!="), [sym("and"), sym("wa"), 7], 2], [sym("!="), [sym("and"), sym("wp"), 7], 2]]
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8], 32],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2]], 8], 12],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("alen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8]],
                        [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("plen"), 274877906880],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 1, [sym("shr"), [sym("+"), sym("alen"), sym("plen")], 5]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("plen"), 16]]],
                            [sym("kp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2], 16]],
                            [sym("np"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2], 16]],
                            [sym("ap"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2], 16]],
                            [sym("pp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("pt")], 2], 16]],
                            [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                            [sym("otk"), sym("ptr"), [sym("alloca"), 64]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("call"), "rt_w1d_aead_hw_flags"], 68], 0],
                            [
                                sym("let"),
                                [[sym("ctx"), sym("ptr"), [sym("alloca"), 88]]],
                                [sym("call-void"), "rt_w1d_cc_ctx_init", sym("ctx"), sym("kp"), sym("np"), sym("ap"), sym("alen")],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("pp"), sym("plen"), sym("op"), 0], 1],
                                    [sym("ret"), sym("out")],
                                    [sym("ret"), [None]]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")],
                        [
                            sym("if"),
                            [sym(">"), sym("plen"), 0],
                            [
                                sym("call-void"),
                                "rt_w1d_chacha20_xor_sw",
                                sym("kp"),
                                sym("np"),
                                1,
                                sym("pp"),
                                sym("plen"),
                                sym("op")
                            ]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_poly1305_aead",
                            sym("otk"),
                            sym("ap"),
                            sym("alen"),
                            sym("op"),
                            sym("plen"),
                            [sym("+"), sym("op"), sym("plen")]
                        ],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_chacha20_poly1305_open",
            [
                [sym("key"), sym("val")],
                [sym("nonce"), sym("val")],
                [sym("aad"), sym("val")],
                [sym("ct"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("ct")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wk"), 7], 2],
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("wn"), 7], 2],
                            [sym("or"), [sym("!="), [sym("and"), sym("wa"), 7], 2], [sym("!="), [sym("and"), sym("wc"), 7], 2]]
                        ]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2]], 8], 32],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2]], 8], 12],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("alen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2]], 8]],
                        [
                            sym("clen0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2]], 8]
                        ]
                    ],
                    [sym("if"), [sym("<"), sym("clen0"), 16], [sym("ret"), [None]]],
                    [sym("if"), [sym(">"), sym("clen0"), 274877906896], [sym("ret"), [None]]],
                    [
                        sym("let"),
                        [[sym("clen"), sym("i64"), [sym("-"), sym("clen0"), 16]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                [sym("+"), 1, [sym("shr"), [sym("+"), sym("alen"), sym("clen")], 5]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("clen")]],
                                [sym("kp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2], 16]],
                                [sym("np"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2], 16]],
                                [sym("ap"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2], 16]],
                                [sym("cp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("ct")], 2], 16]],
                                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]],
                                [sym("otk"), sym("ptr"), [sym("alloca"), 64]],
                                [sym("tag"), sym("ptr"), [sym("alloca"), 16]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("and"), [sym("call"), "rt_w1d_aead_hw_flags"], 68], 0],
                                [
                                    sym("let"),
                                    [[sym("ctx"), sym("ptr"), [sym("alloca"), 88]]],
                                    [sym("call-void"), "rt_w1d_cc_ctx_init", sym("ctx"), sym("kp"), sym("np"), sym("ap"), sym("alen")],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("cp"), sym("clen"), sym("op"), 1], 1],
                                        [sym("ret"), sym("out")],
                                        [sym("ret"), [None]]
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")],
                            [
                                sym("call-void"),
                                "rt_w1d_poly1305_aead",
                                sym("otk"),
                                sym("ap"),
                                sym("alen"),
                                sym("cp"),
                                sym("clen"),
                                [sym("ptr->i64"), sym("tag")]
                            ],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64],
                            [
                                sym("if"),
                                [
                                    sym("!="),
                                    [
                                        sym("call"),
                                        "rt_w1d_aead_tag_eq",
                                        [sym("ptr->i64"), sym("tag")],
                                        [sym("+"), sym("cp"), sym("clen")]
                                    ],
                                    1
                                ],
                                [sym("progn"), [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16], [sym("ret"), [None]]]
                            ],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16],
                            [
                                sym("if"),
                                [sym(">"), sym("clen"), 0],
                                [
                                    sym("call-void"),
                                    "rt_w1d_chacha20_xor_sw",
                                    sym("kp"),
                                    sym("np"),
                                    1,
                                    sym("cp"),
                                    sym("clen"),
                                    sym("op")
                                ]
                            ],
                            [sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# FIPS 202 iota round constants RC[0..23] as (low32 high32) halves, so Stage-0 never builds a 64-bit literal.
def xa_air_rt_w1d_kk_rc_halves():
    return [
        [1, 0],
        [32898, 0],
        [32906, 2147483648],
        [2147516416, 2147483648],
        [32907, 0],
        [2147483649, 0],
        [2147516545, 2147483648],
        [32777, 2147483648],
        [138, 0],
        [136, 0],
        [2147516425, 0],
        [2147483658, 0],
        [2147516555, 0],
        [139, 2147483648],
        [32905, 2147483648],
        [32771, 2147483648],
        [32770, 2147483648],
        [128, 2147483648],
        [32778, 0],
        [2147483658, 2147483648],
        [2147516545, 2147483648],
        [32896, 2147483648],
        [2147483649, 0],
        [2147516424, 2147483648]
    ]

# Append the 4 little-endian bytes of the 32-bit word w to the reversed byte list acc.
def xa_air_rt_w1d_kk_u32_rev(w, acc):
    return cons(((w >> 24) & 255), cons(((w >> 16) & 255), cons(((w >> 8) & 255), cons((w & 255), acc))))

# Flatten (low high) round-constant halves into the little-endian byte list of the `rt_d_keccak_rc` table.
def xa_air_rt_w1d_kk_rc_bytes(hs, acc):
    if (hs is None):
        return reverse(acc)
    else:
        return xa_air_rt_w1d_kk_rc_bytes(tail(hs), xa_air_rt_w1d_kk_u32_rev(nth(1, head(hs)), xa_air_rt_w1d_kk_u32_rev(head(head(hs)), acc)))

# Keccak rho rotation offsets for lane i = x + 5y.
def xa_air_rt_w1d_kk_rho():
    return [0, 1, 62, 28, 27, 36, 44, 6, 55, 20, 3, 10, 43, 25, 39, 41, 45, 15, 21, 8, 18, 2, 61, 56, 14]

# Local variable symbol `<p><i>` of the generated permutation.
def xa_air_rt_w1d_kk_v(p, i):
    return string_to_symbol((p + str(i)))

# 64-bit left rotation of variable v by n (0..63) in the shl/shr/or idiom the backends fuse into one rotate.
def xa_air_rt_w1d_kk_rotl(v, n):
    if al_num_eq(n, 0):
        return v
    else:
        return [sym("or"), [sym("shl"), v, n], [sym("shr"), v, (64 - n)]]

# Lane loads `(kaI i64 (load i64 st 8I))` for I in i..24, appended to the reversed list acc.
def xa_air_rt_w1d_kk_loads(i, acc):
    if (i >= 25):
        return reverse(acc)
    else:
        return xa_air_rt_w1d_kk_loads((i + 1), cons([xa_air_rt_w1d_kk_v("ka", i), sym("i64"), [sym("load"), sym("i64"), sym("st"), (8 * i)]], acc))

# Lane stores `(store i64 st 8I kaI)` for I in i..24.
def xa_air_rt_w1d_kk_stores(i, acc):
    if (i >= 25):
        return reverse(acc)
    else:
        return xa_air_rt_w1d_kk_stores((i + 1), cons([sym("store"), sym("i64"), sym("st"), (8 * i), xa_air_rt_w1d_kk_v("ka", i)], acc))

# Theta bindings: column parities kcX, then kdX = kc(X-1) ^ rotl(kc(X+1), 1), for X in x..4.
def xa_air_rt_w1d_kk_theta(x, cs, ds):
    if (x >= 5):
        return xa_append_fast(reverse(cs), reverse(ds))
    else:
        col = [
            sym("xor"),
            xa_air_rt_w1d_kk_v("ka", x),
            xa_air_rt_w1d_kk_v("ka", (x + 5)),
            xa_air_rt_w1d_kk_v("ka", (x + 10)),
            xa_air_rt_w1d_kk_v("ka", (x + 15)),
            xa_air_rt_w1d_kk_v("ka", (x + 20))
        ]
        dx = [
            sym("xor"),
            xa_air_rt_w1d_kk_v("kc", ((x + 4) % 5)),
            xa_air_rt_w1d_kk_rotl(xa_air_rt_w1d_kk_v("kc", ((x + 1) % 5)), 1)
        ]
        return xa_air_rt_w1d_kk_theta((x + 1), cons([xa_air_rt_w1d_kk_v("kc", x), sym("i64"), col], cs), cons([xa_air_rt_w1d_kk_v("kd", x), sym("i64"), dx], ds))

# Theta-apply plus rho and pi bindings: keI = kaI ^ kdX, then kbJ = rotl(keI, rho[I]) at J = y + 5((2x + 3y) mod 5).
def xa_air_rt_w1d_kk_rhopi(i, rho, acc):
    if (i >= 25):
        return reverse(acc)
    else:
        x = (i % 5)
        y = al_wrap(((i - x) // 5))
        dst = (y + (5 * (((2 * x) + (3 * y)) % 5)))
        e = xa_air_rt_w1d_kk_v("ke", i)
        be = [xa_air_rt_w1d_kk_v("kb", dst), sym("i64"), xa_air_rt_w1d_kk_rotl(e, head(rho))]
        return xa_air_rt_w1d_kk_rhopi((i + 1), tail(rho), cons(
            be,
            cons([e, sym("i64"), [sym("xor"), xa_air_rt_w1d_kk_v("ka", i), xa_air_rt_w1d_kk_v("kd", x)]], acc)
        ))

# Chi updates `(set! kaI (xor kbI (and (xor kb(I+1) -1) kb(I+2))))` within each row of 5 lanes.
def xa_air_rt_w1d_kk_chi(i, acc):
    if (i >= 25):
        return reverse(acc)
    else:
        x = (i % 5)
        row = (i - x)
        b1 = xa_air_rt_w1d_kk_v("kb", (row + ((x + 1) % 5)))
        b2 = xa_air_rt_w1d_kk_v("kb", (row + ((x + 2) % 5)))
        return xa_air_rt_w1d_kk_chi((i + 1), cons(
            [
                sym("set!"),
                xa_air_rt_w1d_kk_v("ka", i),
                [sym("xor"), xa_air_rt_w1d_kk_v("kb", i), [sym("and"), [sym("xor"), b1, -1], b2]]
            ],
            acc
        ))

# Constant-time portable `rt_w1d_keccak_f1600_sw(stp)`: 24 Keccak-f[1600] rounds in place over the 25
# little-endian lanes at address stp, one generated round per loop iteration with iota read from `rt_d_keccak_rc`.
def xa_air_rt_w1d_keccak_f1600_routine():
    return [
        sym("routine"),
        "rt_w1d_keccak_f1600_sw",
        [[sym("stp"), sym("i64")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("st"), sym("ptr"), [sym("i64->ptr"), sym("stp")]]],
            [
                sym("let"),
                xa_append_fast(
                    xa_air_rt_w1d_kk_loads(0, None),
                    [
                        [sym("rcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_keccak_rc"]]]],
                        [sym("r"), sym("i64"), 0]
                    ]
                ),
                [
                    sym("while"),
                    [sym("<"), sym("r"), 24],
                    cons(
                        sym("let*"),
                        cons(
                            xa_append_fast(
                                xa_air_rt_w1d_kk_theta(0, None, None),
                                xa_air_rt_w1d_kk_rhopi(0, xa_air_rt_w1d_kk_rho(), None)
                            ),
                            xa_append_fast(
                                xa_air_rt_w1d_kk_chi(0, None),
                                [
                                    [sym("set!"), sym("ka0"), [sym("xor"), sym("ka0"), [sym("load"), sym("i64"), sym("rcp"), 0]]],
                                    [sym("set!"), sym("rcp"), [sym("ptr+"), sym("rcp"), 8]],
                                    [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                                ]
                            )
                        )
                    )
                ],
                cons(sym("progn"), xa_air_rt_w1d_kk_stores(0, None))
            ]
        ]
    ]

# Keccak sponge helpers: permutation dispatch, absorb with FIPS 202 pad10*1 plus domain byte, and squeeze.
# local
def xa_air_rt_w1d_keccak_sponge_sw():
    return [
        [
            sym("routine"),
            "rt_w1d_keccak_p",
            [[sym("stp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_keccak_p_hw", sym("stp")], 0],
                [sym("call-void"), "rt_w1d_keccak_f1600_sw", sym("stp")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_keccak_absorb",
            [
                [sym("stp"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("rate"), sym("i64")],
                [sym("ds"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("st"), sym("ptr"), [sym("i64->ptr"), sym("stp")]],
                    [sym("i"), sym("i64"), 0],
                    [sym("pos"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 200],
                    [sym("store"), sym("i64"), sym("st"), sym("i"), 0],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [
                    sym("set!"),
                    sym("pos"),
                    [sym("call"), "rt_w1d_keccak_absorb_hw", sym("stp"), sym("mp"), sym("n"), sym("rate")]
                ],
                [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("pos"), sym("rate")], sym("n")],
                    [
                        sym("let"),
                        [[sym("j"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), sym("rate")],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("st"),
                                sym("j"),
                                [
                                    sym("xor"),
                                    [sym("load"), sym("i64"), sym("st"), sym("j")],
                                    [
                                        sym("load"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("mp"), [sym("+"), sym("pos"), sym("j")]]],
                                        0
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                        ]
                    ],
                    [sym("call-void"), "rt_w1d_keccak_p", sym("stp")],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("rate")]]
                ],
                [
                    sym("let"),
                    [[sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("pos")]], [sym("k"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), sym("rem")],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("st"),
                            sym("k"),
                            [
                                sym("trunc"),
                                sym("i8"),
                                [
                                    sym("xor"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), sym("k")]],
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [
                                            sym("load"),
                                            sym("i8"),
                                            [sym("i64->ptr"), [sym("+"), sym("mp"), [sym("+"), sym("pos"), sym("k")]]],
                                            0
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        sym("rem"),
                        [
                            sym("trunc"),
                            sym("i8"),
                            [sym("xor"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), sym("rem")]], sym("ds")]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("rem"), [sym("-"), sym("rate"), 1]],
                            [sym("!="), [sym("and"), sym("ds"), 128], 0]
                        ],
                        [sym("call-void"), "rt_w1d_keccak_p", sym("stp")]
                    ],
                    [
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        [sym("-"), sym("rate"), 1],
                        [
                            sym("trunc"),
                            sym("i8"),
                            [
                                sym("xor"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("-"), sym("rate"), 1]]],
                                128
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_w1d_keccak_p", sym("stp")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_keccak_squeeze",
            [
                [sym("stp"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("outlen"), sym("i64")],
                [sym("rate"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("pos"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("pos"), sym("outlen")],
                    [
                        sym("let"),
                        [
                            [
                                sym("k"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym(">"), [sym("-"), sym("outlen"), sym("pos")], sym("rate")],
                                    sym("rate"),
                                    [sym("-"), sym("outlen"), sym("pos")]
                                ]
                            ]
                        ],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("op"), sym("pos")]],
                            [sym("i64->ptr"), sym("stp")],
                            sym("k")
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("k")]],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), sym("outlen")],
                            [sym("call-void"), "rt_w1d_keccak_p", sym("stp")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_keccak_params_ok",
            [[sym("r"), sym("i64")], [sym("d"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("or"), [sym("u>"), [sym("-"), sym("r"), 8], 184], [sym("!="), [sym("and"), sym("r"), 7], 0]],
                [sym("ret"), 0]
            ],
            [sym("if"), [sym("u>"), [sym("-"), sym("d"), 1], 254], [sym("ret"), 0]],
            [sym("ret"), 1]
        ]
    ]

# Keccak builtin entrypoints: `bytes-keccak-f1600`, `bytes-keccak-absorb` and `bytes-keccak-sponge`.
# local
def xa_air_rt_w1d_keccak_builtins():
    return [
        [
            sym("routine"),
            "rt_b_bytes_keccak_f1600",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8], 200],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_keccak_bad"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("call-void"), "rt_w1d_sb_charge", 4]
                ],
                [
                    sym("let*"),
                    [
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 200]],
                        [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]]
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("op")],
                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], 16]],
                        200
                    ],
                    [sym("call-void"), "rt_w1d_keccak_p", sym("op")],
                    [sym("ret"), sym("out")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_keccak_absorb",
            [[sym("msg"), sym("val")], [sym("rate"), sym("val")], [sym("ds"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]],
                    [sym("wr"), sym("i64"), [sym("val->i64"), sym("rate")]],
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("ds")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wm"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("or"), [sym("and"), sym("wr"), 7], [sym("and"), sym("wd"), 7]], 0],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("r"), sym("i64"), [sym("sar"), sym("wr"), 3]],
                        [sym("d"), sym("i64"), [sym("sar"), sym("wd"), 3]],
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_w1d_keccak_params_ok", sym("r"), sym("d")], 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_keccak_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("*"), 4, [sym("+"), [sym("udiv"), sym("n"), sym("r")], 2]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 200]],
                            [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_keccak_absorb",
                            sym("op"),
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("msg")], 2], 16],
                            sym("n"),
                            sym("r"),
                            sym("d")
                        ],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_keccak_sponge",
            [
                [sym("msg"), sym("val")],
                [sym("rate"), sym("val")],
                [sym("ds"), sym("val")],
                [sym("outlen"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]],
                    [sym("wr"), sym("i64"), [sym("val->i64"), sym("rate")]],
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("ds")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("outlen")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wm"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("or"),
                            [sym("and"), sym("wr"), 7],
                            [sym("or"), [sym("and"), sym("wd"), 7], [sym("and"), sym("wo"), 7]]
                        ],
                        0
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("r"), sym("i64"), [sym("sar"), sym("wr"), 3]],
                        [sym("d"), sym("i64"), [sym("sar"), sym("wd"), 3]],
                        [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), [sym("call"), "rt_w1d_keccak_params_ok", sym("r"), sym("d")], 0],
                            [sym("u>"), sym("o"), 4294967296]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_keccak_bad"]],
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
                                sym("*"),
                                4,
                                [sym("+"), [sym("+"), [sym("udiv"), sym("n"), sym("r")], 2], [sym("udiv"), sym("o"), sym("r")]]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("o")]],
                            [sym("st"), sym("ptr"), [sym("alloca"), 200]]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_keccak_absorb",
                            [sym("ptr->i64"), sym("st")],
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("msg")], 2], 16],
                            sym("n"),
                            sym("r"),
                            sym("d")
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_keccak_squeeze",
                            [sym("ptr->i64"), sym("st")],
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16],
                            sym("o"),
                            sym("r")
                        ],
                        [sym("memset"), sym("st"), [sym("trunc"), sym("i8"), 0], 200],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# 4-way Keccak core over four interleaved 200-byte states (lane i of state j at byte 32 i + 8 j): the lazily probed
# AVX2 leaf `rt_keccak4x_hw` (x86-64, unless ALIEN_NO_HW_PQC=1), else four portable scalar permutations.
# local
def xa_air_rt_w1d_keccak4_sw():
    return [
        [
            sym("routine"),
            "rt_w1d_pqc_hw_flags",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_pqc_hw_flags"]]]],
                    [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0]]
                ],
                [sym("if"), [sym("!="), sym("f"), 0], [sym("ret"), sym("f")]],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("call"), "rt_pqc_hw_probe", 0]]],
                    [sym("store"), sym("i64"), sym("p"), 0, sym("v")],
                    [sym("ret"), sym("v")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_keccak_p4",
            [[sym("stp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("tmp"), sym("ptr"), [sym("alloca"), 200]],
                    [sym("st"), sym("ptr"), [sym("i64->ptr"), sym("stp")]],
                    [sym("done"), sym("i64"), 0],
                    [sym("j"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("call"), "rt_w1d_pqc_hw_flags"], 2], 0],
                    [
                        sym("set!"),
                        sym("done"),
                        [sym("call"), "rt_keccak4x_hw", sym("stp"), [sym("val->i64"), [sym("data"), "rt_d_keccak_rc"]]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("done"), 0],
                    [
                        sym("progn"),
                        [
                            sym("while"),
                            [sym("<"), sym("j"), 4],
                            [
                                sym("let"),
                                [[sym("i"), sym("i64"), 0], [sym("k"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), 25],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("tmp"),
                                        [sym("shl"), sym("i"), 3],
                                        [
                                            sym("load"),
                                            sym("i64"),
                                            sym("st"),
                                            [sym("+"), [sym("shl"), sym("i"), 5], [sym("shl"), sym("j"), 3]]
                                        ]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ],
                                [sym("call-void"), "rt_w1d_keccak_f1600_sw", [sym("ptr->i64"), sym("tmp")]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("k"), 25],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("st"),
                                        [sym("+"), [sym("shl"), sym("k"), 5], [sym("shl"), sym("j"), 3]],
                                        [sym("load"), sym("i64"), sym("tmp"), [sym("shl"), sym("k"), 3]]
                                    ],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ],
                        [sym("memset"), sym("tmp"), [sym("trunc"), sym("i8"), 0], 200]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_keccak_absorb4",
            [
                [sym("stp"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("rate"), sym("i64")],
                [sym("ds"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("st"), sym("ptr"), [sym("i64->ptr"), sym("stp")]],
                    [sym("i"), sym("i64"), 0],
                    [sym("pos"), sym("i64"), 0],
                    [sym("rem"), sym("i64"), 0],
                    [sym("j"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 800],
                    [sym("store"), sym("i64"), sym("st"), sym("i"), 0],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("pos"), sym("rate")], sym("n")],
                    [
                        sym("let"),
                        [[sym("jb"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("jb"), 4],
                            [
                                sym("let"),
                                [
                                    [sym("w"), sym("i64"), 0],
                                    [
                                        sym("src"),
                                        sym("i64"),
                                        [sym("+"), sym("mp"), [sym("+"), [sym("*"), sym("jb"), sym("n")], sym("pos")]]
                                    ]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("w"), sym("rate")],
                                    [
                                        sym("let"),
                                        [[sym("o"), sym("i64"), [sym("+"), [sym("shl"), sym("w"), 2], [sym("shl"), sym("jb"), 3]]]],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("st"),
                                            sym("o"),
                                            [
                                                sym("xor"),
                                                [sym("load"), sym("i64"), sym("st"), sym("o")],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("src"), sym("w")]], 0]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("w"), [sym("+"), sym("w"), 8]]
                                ]
                            ],
                            [sym("set!"), sym("jb"), [sym("+"), sym("jb"), 1]]
                        ]
                    ],
                    [sym("call-void"), "rt_w1d_keccak_p4", sym("stp")],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("rate")]]
                ],
                [sym("set!"), sym("rem"), [sym("-"), sym("n"), sym("pos")]],
                [
                    sym("while"),
                    [sym("<"), sym("j"), 4],
                    [
                        sym("let"),
                        [
                            [sym("k"), sym("i64"), 0],
                            [
                                sym("src"),
                                sym("i64"),
                                [sym("+"), sym("mp"), [sym("+"), [sym("*"), sym("j"), sym("n")], sym("pos")]]
                            ],
                            [
                                sym("o1"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("shl"), [sym("shr"), sym("rem"), 3], 5], [sym("shl"), sym("j"), 3]],
                                    [sym("and"), sym("rem"), 7]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("k"), sym("rem")],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("o"),
                                        sym("i64"),
                                        [
                                            sym("+"),
                                            [sym("+"), [sym("shl"), [sym("shr"), sym("k"), 3], 5], [sym("shl"), sym("j"), 3]],
                                            [sym("and"), sym("k"), 7]
                                        ]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    sym("st"),
                                    sym("o"),
                                    [
                                        sym("trunc"),
                                        sym("i8"),
                                        [
                                            sym("xor"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), sym("o")]],
                                            [
                                                sym("zext"),
                                                sym("i64"),
                                                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("src"), sym("k")]], 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("st"),
                            sym("o1"),
                            [
                                sym("trunc"),
                                sym("i8"),
                                [sym("xor"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), sym("o1")]], sym("ds")]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), sym("rem"), [sym("-"), sym("rate"), 1]],
                        [sym("!="), [sym("and"), sym("ds"), 128], 0]
                    ],
                    [sym("call-void"), "rt_w1d_keccak_p4", sym("stp")]
                ],
                [sym("set!"), sym("j"), 0],
                [
                    sym("while"),
                    [sym("<"), sym("j"), 4],
                    [
                        sym("let"),
                        [
                            [
                                sym("o2"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("shl"), [sym("shr"), [sym("-"), sym("rate"), 1], 3], 5], [sym("shl"), sym("j"), 3]],
                                    7
                                ]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i8"),
                            sym("st"),
                            sym("o2"),
                            [
                                sym("trunc"),
                                sym("i8"),
                                [sym("xor"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), sym("o2")]], 128]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [sym("call-void"), "rt_w1d_keccak_p4", sym("stp")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_keccak_squeeze4",
            [
                [sym("stp"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("outlen"), sym("i64")],
                [sym("rate"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("st"), sym("ptr"), [sym("i64->ptr"), sym("stp")]], [sym("pos"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("pos"), sym("outlen")],
                    [
                        sym("let"),
                        [
                            [
                                sym("k"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym(">"), [sym("-"), sym("outlen"), sym("pos")], sym("rate")],
                                    sym("rate"),
                                    [sym("-"), sym("outlen"), sym("pos")]
                                ]
                            ],
                            [sym("j"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), 4],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("dp"),
                                        sym("i64"),
                                        [sym("+"), sym("op"), [sym("+"), [sym("*"), sym("j"), sym("outlen")], sym("pos")]]
                                    ],
                                    [sym("b"), sym("i64"), 0]
                                ],
                                [
                                    sym("while"),
                                    [sym("<="), [sym("+"), sym("b"), 8], sym("k")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("dp"), sym("b")]],
                                        0,
                                        [
                                            sym("load"),
                                            sym("i64"),
                                            sym("st"),
                                            [sym("+"), [sym("shl"), sym("b"), 2], [sym("shl"), sym("j"), 3]]
                                        ]
                                    ],
                                    [sym("set!"), sym("b"), [sym("+"), sym("b"), 8]]
                                ],
                                [
                                    sym("while"),
                                    [sym("<"), sym("b"), sym("k")],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        [sym("i64->ptr"), [sym("+"), sym("dp"), sym("b")]],
                                        0,
                                        [
                                            sym("load"),
                                            sym("i8"),
                                            sym("st"),
                                            [
                                                sym("+"),
                                                [sym("+"), [sym("shl"), [sym("shr"), sym("b"), 3], 5], [sym("shl"), sym("j"), 3]],
                                                [sym("and"), sym("b"), 7]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("b"), [sym("+"), sym("b"), 1]]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("k")]],
                        [
                            sym("if"),
                            [sym("<"), sym("pos"), sym("outlen")],
                            [sym("call-void"), "rt_w1d_keccak_p4", sym("stp")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_keccak_il4",
            [[sym("il"), sym("i64")], [sym("src"), sym("i64")], [sym("dir"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ip"), sym("ptr"), [sym("i64->ptr"), sym("il")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]],
                    [sym("j"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("j"), 4],
                    [
                        sym("let"),
                        [[sym("l"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("l"), 25],
                            [
                                sym("if"),
                                [sym("=="), sym("dir"), 0],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("ip"),
                                    [sym("+"), [sym("shl"), sym("l"), 5], [sym("shl"), sym("j"), 3]],
                                    [
                                        sym("load"),
                                        sym("i64"),
                                        sym("sp"),
                                        [sym("+"), [sym("*"), sym("j"), 200], [sym("shl"), sym("l"), 3]]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("sp"),
                                    [sym("+"), [sym("*"), sym("j"), 200], [sym("shl"), sym("l"), 3]],
                                    [
                                        sym("load"),
                                        sym("i64"),
                                        sym("ip"),
                                        [sym("+"), [sym("shl"), sym("l"), 5], [sym("shl"), sym("j"), 3]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("l"), [sym("+"), sym("l"), 1]]
                        ]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ]
            ]
        ]
    ]

# 4-way Keccak builtin entrypoints: `bytes-keccak-f1600-4x` and `bytes-keccak-xof4x`.
# local
def xa_air_rt_w1d_keccak4_builtins():
    return [
        [
            sym("routine"),
            "rt_b_bytes_keccak_f1600_4x",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8], 800],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_keccak_bad"]],
                        [sym("ret"), [None]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("call-void"), "rt_w1d_sb_charge", 16]
                ],
                [
                    sym("let*"),
                    [
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 800]],
                        [sym("st"), sym("ptr"), [sym("alloca"), 800]]
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_keccak_il4",
                        [sym("ptr->i64"), sym("st")],
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], 16],
                        0
                    ],
                    [sym("call-void"), "rt_w1d_keccak_p4", [sym("ptr->i64"), sym("st")]],
                    [
                        sym("call-void"),
                        "rt_w1d_keccak_il4",
                        [sym("ptr->i64"), sym("st")],
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16],
                        1
                    ],
                    [sym("memset"), sym("st"), [sym("trunc"), sym("i8"), 0], 800],
                    [sym("ret"), sym("out")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_keccak_xof4x",
            [
                [sym("msg"), sym("val")],
                [sym("rate"), sym("val")],
                [sym("ds"), sym("val")],
                [sym("outlen"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]],
                    [sym("wr"), sym("i64"), [sym("val->i64"), sym("rate")]],
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("ds")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("outlen")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wm"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("or"),
                            [sym("and"), sym("wr"), 7],
                            [sym("or"), [sym("and"), sym("wd"), 7], [sym("and"), sym("wo"), 7]]
                        ],
                        0
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("r"), sym("i64"), [sym("sar"), sym("wr"), 3]],
                        [sym("d"), sym("i64"), [sym("sar"), sym("wd"), 3]],
                        [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("n4"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2]], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), [sym("call"), "rt_w1d_keccak_params_ok", sym("r"), sym("d")], 0],
                            [sym("or"), [sym("u>"), sym("o"), 1073741824], [sym("!="), [sym("and"), sym("n4"), 3], 0]]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_keccak_bad"]],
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
                                sym("*"),
                                16,
                                [
                                    sym("+"),
                                    [sym("+"), [sym("udiv"), [sym("shr"), sym("n4"), 2], sym("r")], 2],
                                    [sym("udiv"), sym("o"), sym("r")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), [sym("shl"), sym("o"), 2], 800]]],
                            [sym("st"), sym("ptr"), [sym("alloca"), 800]],
                            [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16]]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_keccak_absorb4",
                            [sym("ptr->i64"), sym("st")],
                            [sym("+"), [sym("-"), [sym("val->i64"), sym("msg")], 2], 16],
                            [sym("shr"), sym("n4"), 2],
                            sym("r"),
                            sym("d")
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_keccak_squeeze4",
                            [sym("ptr->i64"), sym("st")],
                            sym("op"),
                            sym("o"),
                            sym("r")
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_keccak_il4",
                            [sym("ptr->i64"), sym("st")],
                            [sym("+"), sym("op"), [sym("shl"), sym("o"), 2]],
                            1
                        ],
                        [sym("memset"), sym("st"), [sym("trunc"), sym("i8"), 0], 800],
                        [sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]

# Complete Keccak routine list merged into `xa-air-rt-w1d-aead-routines`.
def xa_air_rt_w1d_keccak_routines():
    return cons(
        xa_air_rt_w1d_keccak_f1600_routine(),
        xa_append_fast(
            xa_air_rt_w1d_keccak_sponge_sw(),
            xa_append_fast(
                xa_air_rt_w1d_keccak_builtins(),
                xa_append_fast(xa_air_rt_w1d_keccak4_sw(), xa_air_rt_w1d_keccak4_builtins())
            )
        )
    )

# FIPS 204 centered Montgomery twiddles 1753^BitRev8(i) * 2^32 mod q (index 0 unused), as in crypto_mldsa_ntt.
def xa_air_rt_w1d_pq_mldsa_zetas():
    return [
        -4186625,
        25847,
        -2608894,
        -518909,
        237124,
        -777960,
        -876248,
        466468,
        1826347,
        2353451,
        -359251,
        -2091905,
        3119733,
        -2884855,
        3111497,
        2680103,
        2725464,
        1024112,
        -1079900,
        3585928,
        -549488,
        -1119584,
        2619752,
        -2108549,
        -2118186,
        -3859737,
        -1399561,
        -3277672,
        1757237,
        -19422,
        4010497,
        280005,
        2706023,
        95776,
        3077325,
        3530437,
        -1661693,
        -3592148,
        -2537516,
        3915439,
        -3861115,
        -3043716,
        3574422,
        -2867647,
        3539968,
        -300467,
        2348700,
        -539299,
        -1699267,
        -1643818,
        3505694,
        -3821735,
        3507263,
        -2140649,
        -1600420,
        3699596,
        811944,
        531354,
        954230,
        3881043,
        3900724,
        -2556880,
        2071892,
        -2797779,
        -3930395,
        -1528703,
        -3677745,
        -3041255,
        -1452451,
        3475950,
        2176455,
        -1585221,
        -1257611,
        1939314,
        -4083598,
        -1000202,
        -3190144,
        -3157330,
        -3632928,
        126922,
        3412210,
        -983419,
        2147896,
        2715295,
        -2967645,
        -3693493,
        -411027,
        -2477047,
        -671102,
        -1228525,
        -22981,
        -1308169,
        -381987,
        1349076,
        1852771,
        -1430430,
        -3343383,
        264944,
        508951,
        3097992,
        44288,
        -1100098,
        904516,
        3958618,
        -3724342,
        -8578,
        1653064,
        -3249728,
        2389356,
        -210977,
        759969,
        -1316856,
        189548,
        -3553272,
        3159746,
        -1851402,
        -2409325,
        -177440,
        1315589,
        1341330,
        1285669,
        -1584928,
        -812732,
        -1439742,
        -3019102,
        -3881060,
        -3628969,
        3839961,
        2091667,
        3407706,
        2316500,
        3817976,
        -3342478,
        2244091,
        -2446433,
        -3562462,
        266997,
        2434439,
        -1235728,
        3513181,
        -3520352,
        -3759364,
        -1197226,
        -3193378,
        900702,
        1859098,
        909542,
        819034,
        495491,
        -1613174,
        -43260,
        -522500,
        -655327,
        -3122442,
        2031748,
        3207046,
        -3556995,
        -525098,
        -768622,
        -3595838,
        342297,
        286988,
        -2437823,
        4108315,
        3437287,
        -3342277,
        1735879,
        203044,
        2842341,
        2691481,
        -2590150,
        1265009,
        4055324,
        1247620,
        2486353,
        1595974,
        -3767016,
        1250494,
        2635921,
        -3548272,
        -2994039,
        1869119,
        1903435,
        -1050970,
        -1333058,
        1237275,
        -3318210,
        -1430225,
        -451100,
        1312455,
        3306115,
        -1962642,
        -1279661,
        1917081,
        -2546312,
        -1374803,
        1500165,
        777191,
        2235880,
        3406031,
        -542412,
        -2831860,
        -1671176,
        -1846953,
        -2584293,
        -3724270,
        594136,
        -3776993,
        -2013608,
        2432395,
        2454455,
        -164721,
        1957272,
        3369112,
        185531,
        -1207385,
        -3183426,
        162844,
        1616392,
        3014001,
        810149,
        1652634,
        -3694233,
        -1799107,
        -3038916,
        3523897,
        3866901,
        269760,
        2213111,
        -975884,
        1717735,
        472078,
        -426683,
        1723600,
        -1803090,
        1910376,
        -1667432,
        -1104333,
        -260646,
        -3833893,
        -2939036,
        -2235985,
        -420899,
        -2286327,
        183443,
        -976891,
        1612842,
        -3545687,
        -554416,
        3919660,
        -48306,
        -1362209,
        3937738,
        1400424,
        -846154,
        1976782
    ]

# FIPS 203 centered Montgomery twiddles 17^BitRev7(i) * 2^16 mod q, as in crypto_mlkem_ntt.
def xa_air_rt_w1d_pq_mlkem_zetas():
    return [
        -1044,
        -758,
        -359,
        -1517,
        1493,
        1422,
        287,
        202,
        -171,
        622,
        1577,
        182,
        962,
        -1202,
        -1474,
        1468,
        573,
        -1325,
        264,
        383,
        -829,
        1458,
        -1602,
        -130,
        -681,
        1017,
        732,
        608,
        -1542,
        411,
        -205,
        -1571,
        1223,
        652,
        -552,
        1015,
        -1293,
        1491,
        -282,
        -1544,
        516,
        -8,
        -320,
        -666,
        -1618,
        -1162,
        126,
        1469,
        -853,
        -90,
        -271,
        830,
        107,
        -1421,
        -247,
        -951,
        -398,
        961,
        -1508,
        -725,
        448,
        -1065,
        677,
        -1275,
        -1103,
        430,
        555,
        843,
        -1251,
        871,
        1550,
        105,
        422,
        587,
        177,
        -235,
        -291,
        -460,
        1574,
        1653,
        -246,
        778,
        1159,
        -147,
        -777,
        1483,
        -602,
        1119,
        -1590,
        644,
        -872,
        349,
        418,
        329,
        -156,
        -75,
        817,
        1097,
        603,
        610,
        1322,
        -1285,
        -1465,
        384,
        -1215,
        -136,
        1218,
        -1335,
        -874,
        220,
        -1187,
        -1659,
        -1185,
        -1530,
        -1278,
        794,
        -1510,
        -854,
        -870,
        478,
        -108,
        -308,
        996,
        991,
        958,
        -1460,
        1522,
        1628
    ]

# Little-endian i32 bytes of the signed integers xs, appended to the reversed byte list acc.
def xa_air_rt_w1d_pq_i32_bytes(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        return xa_air_rt_w1d_pq_i32_bytes(tail(xs), xa_air_rt_w1d_kk_u32_rev(((head(xs) + 4294967296) if (head(xs) < 0) else head(xs)), acc))

# The four twiddles (z0, z1, z2, z3) of one AVX2 small-step vector, appended reversed to acc.
def xa_air_rt_w1d_pq_aux4(z0, z1, z2, z3, acc):
    return cons(z3, cons(z2, cons(z1, cons(z0, acc))))

# Signed twiddle s * zs[k] of the table zs.
def xa_air_rt_w1d_pq_zs(zs, k, s):
    return (s * nth(k, zs))

# One 32-vector AVX2 small-step twiddle table (reversed onto acc): kind 0 = step 2 forward ([k k k+1 k+1] with
# k = 64 + 2m), 1 = step 1 forward ([k k+2 k+1 k+3], k = 128 + 4m), 2 = step 1 inverse ([k k-2 k-1 k-3], k = 255 - 4m),
# 3 = step 2 inverse ([k k k-1 k-1], k = 127 - 2m); s is the sign applied to every twiddle.
def xa_air_rt_w1d_pq_aux_tbl(zs, kind, s, m, acc):
    if (m >= 32):
        return acc
    else:
        return xa_air_rt_w1d_pq_aux_tbl(zs, kind, s, (m + 1), ((
            lambda k:
                xa_air_rt_w1d_pq_aux4(xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, (k + 1), s), xa_air_rt_w1d_pq_zs(zs, (k + 1), s), acc)
        )((64 + (2 * m))) if al_num_eq(kind, 0) else ((
            lambda k:
                xa_air_rt_w1d_pq_aux4(xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, (k + 2), s), xa_air_rt_w1d_pq_zs(zs, (k + 1), s), xa_air_rt_w1d_pq_zs(zs, (k + 3), s), acc)
        )((128 + (4 * m))) if al_num_eq(kind, 1) else ((
            lambda k:
                xa_air_rt_w1d_pq_aux4(xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, (k - 2), s), xa_air_rt_w1d_pq_zs(zs, (k - 1), s), xa_air_rt_w1d_pq_zs(zs, (k - 3), s), acc)
        )((255 - (4 * m))) if al_num_eq(kind, 2) else (
            lambda k:
                xa_air_rt_w1d_pq_aux4(xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, (k - 1), s), xa_air_rt_w1d_pq_zs(zs, (k - 1), s), acc)
        )((127 - (2 * m)))))))

# The six 512-byte AVX2 small-step twiddle tables of `rt_ntt_avx2`, as i32 values in order: ML-DSA forward step 2
# and step 1, ML-DSA inverse step 1 and step 2 (negated twiddles), ML-KEM forward step 2 and inverse step 2.
def xa_air_rt_w1d_pq_aux_vals():
    d = xa_air_rt_w1d_pq_mldsa_zetas()
    k = xa_air_rt_w1d_pq_mlkem_zetas()
    __th_1 = None
    __th_2 = xa_air_rt_w1d_pq_aux_tbl(d, 0, 1, 0, __th_1)
    __th_3 = xa_air_rt_w1d_pq_aux_tbl(d, 1, 1, 0, __th_2)
    __th_4 = xa_air_rt_w1d_pq_aux_tbl(d, 2, -1, 0, __th_3)
    __th_5 = xa_air_rt_w1d_pq_aux_tbl(d, 3, -1, 0, __th_4)
    __th_6 = xa_air_rt_w1d_pq_aux_tbl(k, 0, 1, 0, __th_5)
    __th_7 = xa_air_rt_w1d_pq_aux_tbl(k, 3, 1, 0, __th_6)
    return reverse(__th_7)

# The AVX2 ML-KEM BaseCaseMultiply twiddles (reversed onto acc): for each 4-coefficient vector v (pairs 2v, 2v + 1)
# the lanes [z 0 -z 0] with z = zetas[64 + v].
def xa_air_rt_w1d_pq_mul_zetas(zs, v, acc):
    if (v >= 64):
        return acc
    else:
        return xa_air_rt_w1d_pq_mul_zetas(zs, (v + 1), xa_air_rt_w1d_pq_aux4(nth((64 + v), zs), 0, (0 - nth((64 + v), zs)), 0, acc))

# NTT data: both twiddle tables and the AVX2 small-step tables as little-endian i32 slots, and the error string.
def xa_air_rt_w1d_pq_data():
    return [
        [
            sym("data"),
            "rt_d_mldsa_zeta",
            "raw",
            xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_mldsa_zetas(), None)
        ],
        [
            sym("data"),
            "rt_d_mlkem_zeta",
            "raw",
            xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_mlkem_zetas(), None)
        ],
        [
            sym("data"),
            "rt_d_pq_ntt_aux",
            "raw",
            xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_aux_vals(), None)
        ],
        [
            sym("data"),
            "rt_d_pq_mul_zeta",
            "raw",
            xa_air_rt_w1d_pq_i32_bytes(reverse(xa_air_rt_w1d_pq_mul_zetas(xa_air_rt_w1d_pq_mlkem_zetas(), 0, None)), None)
        ],
        [
            sym("data"),
            "rt_d_pq_ntt_bad",
            "string",
            "i64-vec-ntt: invalid mode, offset or polynomial count\n"
        ],
        [sym("data"), "rt_d_pq_mul_bad", "string", "i64-vec-pqmul: invalid spec or polynomial index\n"]
    ]

# Portable constant-time transforms over one 256-coefficient polynomial of raw i64 lanes at vp. Every loop bound,
# index and twiddle depends only on public layer counters; the arithmetic is the exact sequence of the matching
# crypto_mldsa_ntt / crypto_mlkem_ntt functions, so the results are bit-identical.
# local
def xa_air_rt_w1d_pq_ntt_sw():
    return [
        [
            sym("routine"),
            "rt_w1d_mldsa_ntt",
            [[sym("vp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
                    [sym("zt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_mldsa_zeta"]]]],
                    [sym("k"), sym("i64"), 1],
                    [sym("step"), sym("i64"), 128]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("step"), 0],
                    [
                        sym("let"),
                        [[sym("start"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("start"), 256],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("z"),
                                        sym("i64"),
                                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("zt"), [sym("shl"), sym("k"), 2]]]
                                    ],
                                    [sym("j"), sym("i64"), sym("start")]
                                ],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), [sym("+"), sym("start"), sym("step")]],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3]]],
                                            [
                                                sym("x"),
                                                sym("i64"),
                                                [
                                                    sym("*"),
                                                    sym("z"),
                                                    [sym("load"), sym("i64"), sym("p"), [sym("shl"), [sym("+"), sym("j"), sym("step")], 3]]
                                                ]
                                            ],
                                            [
                                                sym("t0"),
                                                sym("i64"),
                                                [
                                                    sym("sext"),
                                                    sym("i64"),
                                                    [
                                                        sym("trunc"),
                                                        sym("i32"),
                                                        [sym("*"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("x")]], 58728449]
                                                    ]
                                                ]
                                            ],
                                            [sym("b"), sym("i64"), [sym("sar"), [sym("-"), sym("x"), [sym("*"), sym("t0"), 8380417]], 32]],
                                            [sym("s"), sym("i64"), [sym("+"), sym("a"), sym("b")]],
                                            [sym("d"), sym("i64"), [sym("-"), sym("a"), sym("b")]]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            [sym("shl"), sym("j"), 3],
                                            [sym("-"), sym("s"), [sym("*"), [sym("sar"), [sym("+"), sym("s"), 4194304], 23], 8380417]]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            [sym("shl"), [sym("+"), sym("j"), sym("step")], 3],
                                            [sym("-"), sym("d"), [sym("*"), [sym("sar"), [sym("+"), sym("d"), 4194304], 23], 8380417]]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ]
                            ],
                            [sym("set!"), sym("start"), [sym("+"), sym("start"), [sym("shl"), sym("step"), 1]]]
                        ]
                    ],
                    [sym("set!"), sym("step"), [sym("shr"), sym("step"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_mldsa_invntt",
            [[sym("vp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
                    [sym("zt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_mldsa_zeta"]]]],
                    [sym("k0"), sym("i64"), 255],
                    [sym("step"), sym("i64"), 1],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("step"), 256],
                    [
                        sym("let"),
                        [[sym("start"), sym("i64"), 0], [sym("k"), sym("i64"), sym("k0")]],
                        [
                            sym("while"),
                            [sym("<"), sym("start"), 256],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("z"),
                                        sym("i64"),
                                        [
                                            sym("-"),
                                            0,
                                            [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("zt"), [sym("shl"), sym("k"), 2]]]
                                        ]
                                    ],
                                    [sym("j"), sym("i64"), sym("start")]
                                ],
                                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), [sym("+"), sym("start"), sym("step")]],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3]]],
                                            [
                                                sym("b"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), sym("p"), [sym("shl"), [sym("+"), sym("j"), sym("step")], 3]]
                                            ],
                                            [sym("s"), sym("i64"), [sym("+"), sym("a"), sym("b")]],
                                            [sym("x"), sym("i64"), [sym("*"), sym("z"), [sym("-"), sym("a"), sym("b")]]],
                                            [
                                                sym("t0"),
                                                sym("i64"),
                                                [
                                                    sym("sext"),
                                                    sym("i64"),
                                                    [
                                                        sym("trunc"),
                                                        sym("i32"),
                                                        [sym("*"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("x")]], 58728449]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            [sym("shl"), sym("j"), 3],
                                            [sym("-"), sym("s"), [sym("*"), [sym("sar"), [sym("+"), sym("s"), 4194304], 23], 8380417]]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            [sym("shl"), [sym("+"), sym("j"), sym("step")], 3],
                                            [sym("sar"), [sym("-"), sym("x"), [sym("*"), sym("t0"), 8380417]], 32]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ]
                            ],
                            [sym("set!"), sym("start"), [sym("+"), sym("start"), [sym("shl"), sym("step"), 1]]]
                        ]
                    ],
                    [sym("set!"), sym("k0"), [sym("shr"), sym("k0"), 1]],
                    [sym("set!"), sym("step"), [sym("shl"), sym("step"), 1]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 256],
                    [
                        sym("let*"),
                        [
                            [
                                sym("x"),
                                sym("i64"),
                                [sym("*"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("i"), 3]], 41978]
                            ],
                            [
                                sym("t0"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [
                                        sym("trunc"),
                                        sym("i32"),
                                        [sym("*"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("x")]], 58728449]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            [sym("shl"), sym("i"), 3],
                            [sym("sar"), [sym("-"), sym("x"), [sym("*"), sym("t0"), 8380417]], 32]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_mlkem_ntt",
            [[sym("vp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
                    [sym("zt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_mlkem_zeta"]]]],
                    [sym("k"), sym("i64"), 1],
                    [sym("step"), sym("i64"), 128],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("step"), 1],
                    [
                        sym("let"),
                        [[sym("start"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("start"), 256],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("z"),
                                        sym("i64"),
                                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("zt"), [sym("shl"), sym("k"), 2]]]
                                    ],
                                    [sym("j"), sym("i64"), sym("start")]
                                ],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), [sym("+"), sym("start"), sym("step")]],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3]]],
                                            [
                                                sym("x"),
                                                sym("i64"),
                                                [
                                                    sym("*"),
                                                    sym("z"),
                                                    [sym("load"), sym("i64"), sym("p"), [sym("shl"), [sym("+"), sym("j"), sym("step")], 3]]
                                                ]
                                            ],
                                            [
                                                sym("tt"),
                                                sym("i64"),
                                                [
                                                    sym("sar"),
                                                    [
                                                        sym("-"),
                                                        sym("x"),
                                                        [sym("*"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i16"), [sym("*"), sym("x"), 62209]]], 3329]
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ],
                                        [sym("store"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3], [sym("+"), sym("a"), sym("tt")]],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            [sym("shl"), [sym("+"), sym("j"), sym("step")], 3],
                                            [sym("-"), sym("a"), sym("tt")]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ]
                            ],
                            [sym("set!"), sym("start"), [sym("+"), sym("start"), [sym("shl"), sym("step"), 1]]]
                        ]
                    ],
                    [sym("set!"), sym("step"), [sym("shr"), sym("step"), 1]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 256],
                    [
                        sym("let"),
                        [[sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("i"), 3]]]],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            [sym("shl"), sym("i"), 3],
                            [
                                sym("-"),
                                sym("x"),
                                [sym("*"), [sym("sar"), [sym("+"), [sym("*"), sym("x"), 20159], 33554432], 26], 3329]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_mlkem_invntt",
            [[sym("vp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
                    [sym("zt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_mlkem_zeta"]]]],
                    [sym("k0"), sym("i64"), 127],
                    [sym("step"), sym("i64"), 2],
                    [sym("j"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("step"), 128],
                    [
                        sym("let"),
                        [
                            [sym("start"), sym("i64"), 0],
                            [sym("k"), sym("i64"), sym("k0")],
                            [
                                sym("red"),
                                sym("i64"),
                                [sym("if"), [sym("or"), [sym("=="), sym("step"), 8], [sym("=="), sym("step"), 32]], 1, 0]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("start"), 256],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("z"),
                                        sym("i64"),
                                        [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("zt"), [sym("shl"), sym("k"), 2]]]
                                    ],
                                    [sym("jj"), sym("i64"), sym("start")]
                                ],
                                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("jj"), [sym("+"), sym("start"), sym("step")]],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("jj"), 3]]],
                                            [
                                                sym("b"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), sym("p"), [sym("shl"), [sym("+"), sym("jj"), sym("step")], 3]]
                                            ],
                                            [sym("s"), sym("i64"), [sym("+"), sym("a"), sym("b")]],
                                            [sym("x"), sym("i64"), [sym("*"), sym("z"), [sym("-"), sym("b"), sym("a")]]]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            [sym("shl"), sym("jj"), 3],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("red"), 0],
                                                sym("s"),
                                                [
                                                    sym("-"),
                                                    sym("s"),
                                                    [sym("*"), [sym("sar"), [sym("+"), [sym("*"), sym("s"), 20159], 33554432], 26], 3329]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            [sym("shl"), [sym("+"), sym("jj"), sym("step")], 3],
                                            [
                                                sym("sar"),
                                                [
                                                    sym("-"),
                                                    sym("x"),
                                                    [sym("*"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i16"), [sym("*"), sym("x"), 62209]]], 3329]
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("jj"), [sym("+"), sym("jj"), 1]]
                                ]
                            ],
                            [sym("set!"), sym("start"), [sym("+"), sym("start"), [sym("shl"), sym("step"), 1]]]
                        ]
                    ],
                    [sym("set!"), sym("k0"), [sym("shr"), sym("k0"), 1]],
                    [sym("set!"), sym("step"), [sym("shl"), sym("step"), 1]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("j"), 128],
                    [
                        sym("let*"),
                        [
                            [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3]]],
                            [
                                sym("b"),
                                sym("i64"),
                                [sym("load"), sym("i64"), sym("p"), [sym("shl"), [sym("+"), sym("j"), 128], 3]]
                            ],
                            [sym("x"), sym("i64"), [sym("*"), 1441, [sym("+"), sym("a"), sym("b")]]],
                            [sym("y"), sym("i64"), [sym("*"), 1397, [sym("-"), sym("b"), sym("a")]]]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            [sym("shl"), sym("j"), 3],
                            [
                                sym("sar"),
                                [
                                    sym("-"),
                                    sym("x"),
                                    [sym("*"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i16"), [sym("*"), sym("x"), 62209]]], 3329]
                                ],
                                16
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            [sym("shl"), [sym("+"), sym("j"), 128], 3],
                            [
                                sym("sar"),
                                [
                                    sym("-"),
                                    sym("y"),
                                    [sym("*"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i16"), [sym("*"), sym("y"), 62209]]], 3329]
                                ],
                                16
                            ]
                        ]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ]
            ]
        ]
    ]

# AVX2 NTT dispatch: the leaf's exact 32-bit lane arithmetic matches the scalar routines bit for bit while every input
# lane x satisfies -2^b <= x < 2^b (b = 30, 29, 15, 13 for modes 0..3; valid FIPS 203 / 204 operands always do). The
# leaf checks that range itself (OR-accumulated over all lanes, one branch on the aggregate) and returns 0 untouched
# otherwise; its outputs are sign-extended in-range lanes, so they need no fixnum normalization.
# local
def xa_air_rt_w1d_pq_ntt_hw():
    return [
        [
            sym("routine"),
            "rt_w1d_pq_ntt_run",
            [[sym("vp"), sym("i64")], [sym("mode"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("i"), sym("i64"), 0],
                    [sym("hw"), sym("i64"), [sym("and"), [sym("call"), "rt_w1d_pqc_hw_flags"], 2]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let"),
                        [
                            [sym("q"), sym("i64"), [sym("+"), sym("vp"), [sym("shl"), sym("i"), 11]]],
                            [sym("done"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("hw"), 0],
                            [sym("set!"), sym("done"), [sym("call"), "rt_w1d_pq_ntt_hw", sym("q"), sym("mode")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("done"), 0],
                            [
                                sym("let"),
                                [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("q")]], [sym("j"), sym("i64"), 0]],
                                [sym("if"), [sym("=="), sym("mode"), 0], [sym("call-void"), "rt_w1d_mldsa_ntt", sym("q")]],
                                [sym("if"), [sym("=="), sym("mode"), 1], [sym("call-void"), "rt_w1d_mldsa_invntt", sym("q")]],
                                [sym("if"), [sym("=="), sym("mode"), 2], [sym("call-void"), "rt_w1d_mlkem_ntt", sym("q")]],
                                [sym("if"), [sym("=="), sym("mode"), 3], [sym("call-void"), "rt_w1d_mlkem_invntt", sym("q")]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), 256],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("p"),
                                        [sym("shl"), sym("j"), 3],
                                        [sym("sar"), [sym("shl"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3]], 3], 3]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_pq_ntt_hw",
            [[sym("q"), sym("i64")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("call"),
                    "rt_ntt_avx2",
                    sym("q"),
                    sym("mode"),
                    [
                        sym("if"),
                        [sym("<"), sym("mode"), 2],
                        [sym("val->i64"), [sym("data"), "rt_d_mldsa_zeta"]],
                        [sym("val->i64"), [sym("data"), "rt_d_mlkem_zeta"]]
                    ],
                    [sym("val->i64"), [sym("data"), "rt_d_pq_ntt_aux"]]
                ]
            ]
        ]
    ]

# `i64-vec-ntt` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form.
# local
def xa_air_rt_w1d_pq_ntt_builtins():
    return [
        [
            sym("routine"),
            "rt_w1d_pq_ntt_chk",
            [[sym("v"), sym("val")], [sym("mode"), sym("val")], [sym("o"), sym("val")], [sym("n"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("mode")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("o")]],
                    [sym("wn"), sym("i64"), [sym("val->i64"), sym("n")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wv"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5], 248], 136]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("wv")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("or"), sym("wm"), [sym("or"), sym("wo"), sym("wn")]], 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let"),
                    [
                        [sym("m"), sym("i64"), [sym("sar"), sym("wm"), 3]],
                        [sym("off"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("cnt"), sym("i64"), [sym("sar"), sym("wn"), 3]],
                        [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("m"), 3],
                            [
                                sym("or"),
                                [sym("u>"), sym("off"), sym("len")],
                                [sym("u>"), sym("cnt"), [sym("shr"), [sym("-"), sym("len"), sym("off")], 8]]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_pq_ntt_bad"]],
                            [sym("ret"), 0]
                        ]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_i64v_inplace",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("!="), [sym("and"), sym("wv"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5], 248], 136]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("ret"), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("wv"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_i64_vec_ntt",
            [[sym("v"), sym("val")], [sym("mode"), sym("val")], [sym("o"), sym("val")], [sym("n"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_pq_ntt_chk", sym("v"), sym("mode"), sym("o"), sym("n")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    [sym("+"), 1, [sym("shl"), [sym("sar"), [sym("val->i64"), sym("n")], 3], 5]]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("cnt"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], 3]
                    ],
                    [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("cnt"), 3]]],
                    [sym("pc"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), sym("pc")],
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]],
                    sym("totb")
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("pc")],
                    0,
                    [
                        sym("and"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5]], 0],
                        -5
                    ]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_pq_ntt_run",
                    [sym("+"), [sym("+"), sym("pc"), 16], [sym("shl"), [sym("sar"), [sym("val->i64"), sym("o")], 3], 3]],
                    [sym("sar"), [sym("val->i64"), sym("mode")], 3],
                    [sym("sar"), [sym("val->i64"), sym("n")], 3]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("pc"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_i64_vec_ntt",
            [[sym("v"), sym("val")], [sym("mode"), sym("val")], [sym("o"), sym("val")], [sym("n"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_i64v_inplace", sym("v")], 0],
                [sym("tailcall"), "rt_b_i64_vec_ntt", sym("v"), sym("mode"), sym("o"), sym("n")]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_pq_ntt_chk", sym("v"), sym("mode"), sym("o"), sym("n")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("call-void"),
                "rt_w1d_pq_ntt_run",
                [
                    sym("+"),
                    [sym("+"), [sym("val->i64"), sym("v")], 11],
                    [sym("shl"), [sym("sar"), [sym("val->i64"), sym("o")], 3], 3]
                ],
                [sym("sar"), [sym("val->i64"), sym("mode")], 3],
                [sym("sar"), [sym("val->i64"), sym("n")], 3]
            ],
            [sym("ret"), sym("v")]
        ]
    ]

# NTT-domain products (`i64-vec-pqmul`): every i64 product and sum is wrapped to 61 bits (sar (shl x 3) 3) before each
# shift, so the results equal the wrapping fixnum arithmetic of crypto_mldsa_ntt/product-at and the deferred
# BaseCaseMultiply of crypto_mlkem_ntt/basemul-acc-at bit for bit on every input; loop bounds, offsets and twiddles
# are public.
# local
def xa_air_rt_w1d_pqmul_sw():
    return [
        [
            sym("routine"),
            "rt_w1d_pqmul_dsa",
            [
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("acc"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 2048],
                    [
                        sym("let*"),
                        [
                            [
                                sym("p"),
                                sym("i64"),
                                [
                                    sym("*"),
                                    [sym("load"), sym("i64"), sym("a"), sym("i")],
                                    [sym("load"), sym("i64"), sym("b"), sym("i")]
                                ]
                            ],
                            [
                                sym("s"),
                                sym("i64"),
                                [sym("-"), [sym("xor"), [sym("and"), sym("p"), 4294967295], 2147483648], 2147483648]
                            ],
                            [
                                sym("t0"),
                                sym("i64"),
                                [
                                    sym("-"),
                                    [sym("xor"), [sym("and"), [sym("*"), sym("s"), 58728449], 4294967295], 2147483648],
                                    2147483648
                                ]
                            ],
                            [
                                sym("m"),
                                sym("i64"),
                                [
                                    sym("sar"),
                                    [sym("sar"), [sym("shl"), [sym("-"), sym("p"), [sym("*"), sym("t0"), 8380417]], 3], 3],
                                    32
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("acc"), 0],
                            [sym("store"), sym("i64"), sym("d"), sym("i"), sym("m")],
                            [
                                sym("let*"),
                                [
                                    [sym("x"), sym("i64"), [sym("+"), sym("m"), [sym("load"), sym("i64"), sym("d"), sym("i")]]],
                                    [
                                        sym("q"),
                                        sym("i64"),
                                        [sym("sar"), [sym("sar"), [sym("shl"), [sym("+"), sym("x"), 4194304], 3], 3], 23]
                                    ]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("d"),
                                    sym("i"),
                                    [sym("sar"), [sym("shl"), [sym("-"), sym("x"), [sym("*"), sym("q"), 8380417]], 3], 3]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_pqmul_kem",
            [
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("k"), sym("i64")],
                [sym("asb"), sym("i64")],
                [sym("zt"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("z"), sym("ptr"), [sym("i64->ptr"), sym("zt")]],
                    [sym("p"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("p"), 128],
                    [
                        sym("let*"),
                        [
                            [
                                sym("zz"),
                                sym("i64"),
                                [
                                    sym("sext"),
                                    sym("i64"),
                                    [sym("load"), sym("i32"), sym("z"), [sym("shl"), [sym("+"), 64, [sym("shr"), sym("p"), 1]], 2]]
                                ]
                            ],
                            [
                                sym("zv"),
                                sym("i64"),
                                [sym("if"), [sym("=="), [sym("and"), sym("p"), 1], 0], sym("zz"), [sym("-"), 0, sym("zz")]]
                            ],
                            [sym("off"), sym("i64"), [sym("shl"), sym("p"), 4]],
                            [sym("s00"), sym("i64"), 0],
                            [sym("s11"), sym("i64"), 0],
                            [sym("s01"), sym("i64"), 0],
                            [sym("j"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), sym("k")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("aj"),
                                        sym("ptr"),
                                        [sym("i64->ptr"), [sym("+"), sym("ap"), [sym("+"), [sym("*"), sym("j"), sym("asb")], sym("off")]]]
                                    ],
                                    [
                                        sym("bj"),
                                        sym("ptr"),
                                        [sym("i64->ptr"), [sym("+"), sym("bp"), [sym("+"), [sym("shl"), sym("j"), 11], sym("off")]]]
                                    ],
                                    [sym("a0"), sym("i64"), [sym("load"), sym("i64"), sym("aj"), 0]],
                                    [sym("a1"), sym("i64"), [sym("load"), sym("i64"), sym("aj"), 8]],
                                    [sym("b0"), sym("i64"), [sym("load"), sym("i64"), sym("bj"), 0]],
                                    [sym("b1"), sym("i64"), [sym("load"), sym("i64"), sym("bj"), 8]]
                                ],
                                [sym("set!"), sym("s00"), [sym("+"), sym("s00"), [sym("*"), sym("a0"), sym("b0")]]],
                                [sym("set!"), sym("s11"), [sym("+"), sym("s11"), [sym("*"), sym("a1"), sym("b1")]]],
                                [
                                    sym("set!"),
                                    sym("s01"),
                                    [
                                        sym("+"),
                                        sym("s01"),
                                        [sym("+"), [sym("*"), sym("a0"), sym("b1")], [sym("*"), sym("a1"), sym("b0")]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("x1"), sym("i64"), [sym("sar"), [sym("shl"), sym("s01"), 3], 3]],
                                [
                                    sym("t1"),
                                    sym("i64"),
                                    [sym("-"), [sym("xor"), [sym("and"), [sym("*"), sym("x1"), 62209], 65535], 32768], 32768]
                                ],
                                [sym("y"), sym("i64"), [sym("sar"), [sym("shl"), sym("s11"), 3], 3]],
                                [
                                    sym("ty"),
                                    sym("i64"),
                                    [sym("-"), [sym("xor"), [sym("and"), [sym("*"), sym("y"), 62209], 65535], 32768], 32768]
                                ],
                                [
                                    sym("my"),
                                    sym("i64"),
                                    [
                                        sym("sar"),
                                        [sym("sar"), [sym("shl"), [sym("-"), sym("y"), [sym("*"), sym("ty"), 3329]], 3], 3],
                                        16
                                    ]
                                ],
                                [
                                    sym("x0"),
                                    sym("i64"),
                                    [sym("sar"), [sym("shl"), [sym("+"), sym("s00"), [sym("*"), sym("my"), sym("zv")]], 3], 3]
                                ],
                                [
                                    sym("t0"),
                                    sym("i64"),
                                    [sym("-"), [sym("xor"), [sym("and"), [sym("*"), sym("x0"), 62209], 65535], 32768], 32768]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                sym("off"),
                                [
                                    sym("sar"),
                                    [sym("sar"), [sym("shl"), [sym("-"), sym("x0"), [sym("*"), sym("t0"), 3329]], 3], 3],
                                    16
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                [sym("+"), sym("off"), 8],
                                [
                                    sym("sar"),
                                    [sym("sar"), [sym("shl"), [sym("-"), sym("x1"), [sym("*"), sym("t1"), 3329]], 3], 3],
                                    16
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_pqmul_run",
            [
                [sym("dl"), sym("i64")],
                [sym("al"), sym("i64")],
                [sym("bl"), sym("i64")],
                [sym("spec"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("mode"), sym("i64"), [sym("and"), sym("spec"), 3]],
                    [sym("k"), sym("i64"), [sym("and"), [sym("shr"), sym("spec"), 2], 7]],
                    [sym("asb"), sym("i64"), [sym("shl"), [sym("and"), [sym("shr"), sym("spec"), 21], 255], 11]],
                    [
                        sym("dp"),
                        sym("i64"),
                        [sym("+"), sym("dl"), [sym("shl"), [sym("and"), [sym("shr"), sym("spec"), 5], 255], 11]]
                    ],
                    [
                        sym("ap"),
                        sym("i64"),
                        [sym("+"), sym("al"), [sym("shl"), [sym("and"), [sym("shr"), sym("spec"), 13], 255], 11]]
                    ],
                    [
                        sym("bp"),
                        sym("i64"),
                        [sym("+"), sym("bl"), [sym("shl"), [sym("and"), [sym("shr"), sym("spec"), 29], 255], 11]]
                    ],
                    [sym("done"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("call"), "rt_w1d_pqc_hw_flags"], 2], 0],
                    [
                        sym("set!"),
                        sym("done"),
                        [
                            sym("call"),
                            "rt_pqmul_avx2",
                            sym("dp"),
                            sym("ap"),
                            sym("bp"),
                            [sym("if"), [sym("<"), sym("mode"), 2], sym("mode"), [sym("or"), 2, [sym("shl"), sym("k"), 2]]],
                            sym("asb"),
                            [sym("val->i64"), [sym("data"), "rt_d_pq_mul_zeta"]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("done"), 0],
                    [
                        sym("if"),
                        [sym("<"), sym("mode"), 2],
                        [sym("call-void"), "rt_w1d_pqmul_dsa", sym("dp"), sym("ap"), sym("bp"), sym("mode")],
                        [
                            sym("call-void"),
                            "rt_w1d_pqmul_kem",
                            sym("dp"),
                            sym("ap"),
                            sym("bp"),
                            sym("k"),
                            sym("asb"),
                            [sym("val->i64"), [sym("data"), "rt_d_mlkem_zeta"]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# `i64-vec-pqmul` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form.
# local
def xa_air_rt_w1d_pqmul_builtins():
    return [
        [
            sym("routine"),
            "rt_w1d_pqmul_chk",
            [[sym("d"), sym("val")], [sym("a"), sym("val")], [sym("b"), sym("val")], [sym("spec"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("d")]],
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("spec")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wd"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wd")], -5], 248], 136]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("wd")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wa"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5], 248], 136]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("wa")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wb"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5], 248], 136]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("wb")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("sp"), sym("i64"), [sym("sar"), sym("ws"), 3]],
                        [sym("mode"), sym("i64"), [sym("and"), sym("sp"), 3]],
                        [
                            sym("k"),
                            sym("i64"),
                            [sym("if"), [sym("<"), sym("mode"), 2], 1, [sym("and"), [sym("shr"), sym("sp"), 2], 7]]
                        ],
                        [sym("o"), sym("i64"), [sym("shl"), [sym("and"), [sym("shr"), sym("sp"), 5], 255], 8]],
                        [sym("ao"), sym("i64"), [sym("shl"), [sym("and"), [sym("shr"), sym("sp"), 13], 255], 8]],
                        [sym("as"), sym("i64"), [sym("shl"), [sym("and"), [sym("shr"), sym("sp"), 21], 255], 8]],
                        [sym("bo"), sym("i64"), [sym("shl"), [sym("and"), [sym("shr"), sym("sp"), 29], 255], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), sym("sp"), 137438953471],
                            [sym("or"), [sym("=="), sym("mode"), 3], [sym("=="), sym("k"), 0]]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_pq_mul_bad"]],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("u>"), [sym("+"), sym("o"), 256], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wd")], 3]],
                            [
                                sym("or"),
                                [
                                    sym("u>"),
                                    [sym("+"), sym("ao"), [sym("+"), [sym("*"), [sym("-"), sym("k"), 1], sym("as")], 256]],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3]
                                ],
                                [
                                    sym("u>"),
                                    [sym("+"), sym("bo"), [sym("shl"), sym("k"), 8]],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3]
                                ]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_pq_mul_bad"]],
                            [sym("ret"), 0]
                        ]
                    ],
                    [sym("ret"), 1]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_i64_vec_pqmul",
            [[sym("d"), sym("val")], [sym("a"), sym("val")], [sym("b"), sym("val")], [sym("spec"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_pqmul_chk", sym("d"), sym("a"), sym("b"), sym("spec")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("call-void"), "rt_w1d_sb_charge", 64]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("cnt"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("d")]], 3]
                    ],
                    [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("cnt"), 3]]],
                    [sym("pc"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), sym("pc")],
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("d")], 5]],
                    sym("totb")
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("pc")],
                    0,
                    [
                        sym("and"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("d")], 5]], 0],
                        -5
                    ]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_pqmul_run",
                    [sym("+"), sym("pc"), 16],
                    [sym("+"), [sym("val->i64"), sym("a")], 11],
                    [sym("+"), [sym("val->i64"), sym("b")], 11],
                    [sym("sar"), [sym("val->i64"), sym("spec")], 3]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("pc"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_i64_vec_pqmul",
            [[sym("d"), sym("val")], [sym("a"), sym("val")], [sym("b"), sym("val")], [sym("spec"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_i64v_inplace", sym("d")], 0],
                [sym("tailcall"), "rt_b_i64_vec_pqmul", sym("d"), sym("a"), sym("b"), sym("spec")]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_pqmul_chk", sym("d"), sym("a"), sym("b"), sym("spec")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("call-void"),
                "rt_w1d_pqmul_run",
                [sym("+"), [sym("val->i64"), sym("d")], 11],
                [sym("+"), [sym("val->i64"), sym("a")], 11],
                [sym("+"), [sym("val->i64"), sym("b")], 11],
                [sym("sar"), [sym("val->i64"), sym("spec")], 3]
            ],
            [sym("ret"), sym("d")]
        ]
    ]

# Complete NTT and NTT-domain product routine list merged into `xa-air-rt-w1d-aead-routines`.
def xa_air_rt_w1d_pq_ntt_routines():
    return xa_append_fast(
        xa_air_rt_w1d_pq_ntt_sw(),
        xa_append_fast(
            xa_air_rt_w1d_pq_ntt_hw(),
            xa_append_fast(
                xa_air_rt_w1d_pq_ntt_builtins(),
                xa_append_fast(xa_air_rt_w1d_pqmul_sw(), xa_air_rt_w1d_pqmul_builtins())
            )
        )
    )

# FIPS 180-4 SHA-512 round constants K[0..79] as (low32 high32) halves (Stage-0 never builds a 64-bit literal).
def xa_air_rt_w1d_sha512_k_halves():
    return [
        [3609767458, 1116352408],
        [602891725, 1899447441],
        [3964484399, 3049323471],
        [2173295548, 3921009573],
        [4081628472, 961987163],
        [3053834265, 1508970993],
        [2937671579, 2453635748],
        [3664609560, 2870763221],
        [2734883394, 3624381080],
        [1164996542, 310598401],
        [1323610764, 607225278],
        [3590304994, 1426881987],
        [4068182383, 1925078388],
        [991336113, 2162078206],
        [633803317, 2614888103],
        [3479774868, 3248222580],
        [2666613458, 3835390401],
        [944711139, 4022224774],
        [2341262773, 264347078],
        [2007800933, 604807628],
        [1495990901, 770255983],
        [1856431235, 1249150122],
        [3175218132, 1555081692],
        [2198950837, 1996064986],
        [3999719339, 2554220882],
        [766784016, 2821834349],
        [2566594879, 2952996808],
        [3203337956, 3210313671],
        [1034457026, 3336571891],
        [2466948901, 3584528711],
        [3758326383, 113926993],
        [168717936, 338241895],
        [1188179964, 666307205],
        [1546045734, 773529912],
        [1522805485, 1294757372],
        [2643833823, 1396182291],
        [2343527390, 1695183700],
        [1014477480, 1986661051],
        [1206759142, 2177026350],
        [344077627, 2456956037],
        [1290863460, 2730485921],
        [3158454273, 2820302411],
        [3505952657, 3259730800],
        [106217008, 3345764771],
        [3606008344, 3516065817],
        [1432725776, 3600352804],
        [1467031594, 4094571909],
        [851169720, 275423344],
        [3100823752, 430227734],
        [1363258195, 506948616],
        [3750685593, 659060556],
        [3785050280, 883997877],
        [3318307427, 958139571],
        [3812723403, 1322822218],
        [2003034995, 1537002063],
        [3602036899, 1747873779],
        [1575990012, 1955562222],
        [1125592928, 2024104815],
        [2716904306, 2227730452],
        [442776044, 2361852424],
        [593698344, 2428436474],
        [3733110249, 2756734187],
        [2999351573, 3204031479],
        [3815920427, 3329325298],
        [3928383900, 3391569614],
        [566280711, 3515267271],
        [3454069534, 3940187606],
        [4000239992, 4118630271],
        [1914138554, 116418474],
        [2731055270, 174292421],
        [3203993006, 289380356],
        [320620315, 460393269],
        [587496836, 685471733],
        [1086792851, 852142971],
        [365543100, 1017036298],
        [2618297676, 1126000580],
        [3409855158, 1288033470],
        [4234509866, 1501505948],
        [987167468, 1607167915],
        [1246189591, 1816402316]
    ]

# SHA-512 initial hash value H(0) as (low32 high32) halves.
def xa_air_rt_w1d_sha512_iv_halves():
    return [
        [4089235720, 1779033703],
        [2227873595, 3144134277],
        [4271175723, 1013904242],
        [1595750129, 2773480762],
        [2917565137, 1359893119],
        [725511199, 2600822924],
        [4215389547, 528734635],
        [327033209, 1541459225]
    ]

# SHA-384 initial hash value H(0) as (low32 high32) halves.
def xa_air_rt_w1d_sha384_iv_halves():
    return [
        [3238371032, 3418070365],
        [914150663, 1654270250],
        [812702999, 2438529370],
        [4144912697, 355462360],
        [4290775857, 1731405415],
        [1750603025, 2394180231],
        [1694076839, 3675008525],
        [3204075428, 1203062813]
    ]

# SHA-512 data: round constants, both initial hash values (little-endian u64 slots) and the lazy HW flag word.
def xa_air_rt_w1d_sha512_data():
    return [
        [
            sym("data"),
            "rt_d_sha512_k",
            "raw",
            xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha512_k_halves(), None)
        ],
        [
            sym("data"),
            "rt_d_sha512_iv",
            "raw",
            xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha512_iv_halves(), None)
        ],
        [
            sym("data"),
            "rt_d_sha384_iv",
            "raw",
            xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha384_iv_halves(), None)
        ],
        [sym("data"), "rt_d_sha512_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]]
    ]

# 64-bit rotate right of the expression `x` by the constant `n`.
def xa_air_rt_w1d_rotr64(x, n):
    return [sym("or"), [sym("shr"), x, n], [sym("shl"), x, (64 - n)]]

# Bindings producing the message word `w0` for round position `idx` (0..15): a big-endian block load, or with
# `is-sched` the schedule W[t] = s1(W[t-2]) + W[t-7] + s0(W[t-15]) + W[t-16] over the rolling 16-word buffer `wp`.
def xa_air_rt_w1d_sha512_w(idx, is_sched):
    if al_truthy(is_sched):
        return [
            [sym("y15"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), (8 * ((idx + 1) % 16))]],
            [sym("y2"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), (8 * ((idx + 14) % 16))]],
            [
                sym("w0"),
                sym("i64"),
                [
                    sym("+"),
                    [sym("load"), sym("i64"), sym("wp"), (8 * idx)],
                    [sym("load"), sym("i64"), sym("wp"), (8 * ((idx + 9) % 16))],
                    [
                        sym("xor"),
                        xa_air_rt_w1d_rotr64(sym("y15"), 1),
                        xa_air_rt_w1d_rotr64(sym("y15"), 8),
                        [sym("shr"), sym("y15"), 7]
                    ],
                    [
                        sym("xor"),
                        xa_air_rt_w1d_rotr64(sym("y2"), 19),
                        xa_air_rt_w1d_rotr64(sym("y2"), 61),
                        [sym("shr"), sym("y2"), 6]
                    ]
                ]
            ]
        ]
    else:
        return [[sym("w0"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), (8 * idx)]]]]

# One unrolled SHA-512 round at position `idx` over the rotating state variable names `sv` (a..h).
def xa_air_rt_w1d_sha512_round_form(idx, is_sched, sv):
    va = nth(0, sv)
    vb = nth(1, sv)
    vc = nth(2, sv)
    vd = nth(3, sv)
    ve = nth(4, sv)
    vf = nth(5, sv)
    vg = nth(6, sv)
    vh = nth(7, sv)
    return [
        sym("let*"),
        append(
            xa_air_rt_w1d_sha512_w(idx, is_sched),
            [
                [
                    sym("t1"),
                    sym("i64"),
                    [
                        sym("+"),
                        vh,
                        [
                            sym("xor"),
                            xa_air_rt_w1d_rotr64(ve, 14),
                            xa_air_rt_w1d_rotr64(ve, 18),
                            xa_air_rt_w1d_rotr64(ve, 41)
                        ]
                    ]
                ]
            ]
        ),
        [sym("store"), sym("i64"), sym("wp"), (idx * 8), sym("w0")],
        [
            sym("set!"),
            sym("t1"),
            [
                sym("+"),
                sym("t1"),
                [sym("xor"), vg, [sym("and"), ve, [sym("xor"), vf, vg]]],
                [sym("load"), sym("i64"), sym("kp"), (idx * 8)],
                sym("w0")
            ]
        ],
        [sym("set!"), vd, [sym("+"), vd, sym("t1")]],
        [
            sym("set!"),
            vh,
            [
                sym("+"),
                sym("t1"),
                [
                    sym("xor"),
                    xa_air_rt_w1d_rotr64(va, 28),
                    xa_air_rt_w1d_rotr64(va, 34),
                    xa_air_rt_w1d_rotr64(va, 39)
                ],
                [sym("or"), [sym("and"), va, vb], [sym("and"), vc, [sym("or"), va, vb]]]
            ]
        ]
    ]

# 16 consecutive SHA-512 round forms from position `idx`, rotating the state variable names each round.
def xa_air_rt_w1d_sha512_rounds(idx, is_sched, sv, acc):
    if (idx >= 16):
        return reverse(acc)
    else:
        return xa_air_rt_w1d_sha512_rounds((idx + 1), is_sched, [nth(7, sv), nth(0, sv), nth(1, sv), nth(2, sv), nth(3, sv), nth(4, sv), nth(5, sv), nth(6, sv)], cons(xa_air_rt_w1d_sha512_round_form(idx, is_sched, sv), acc))

# Portable `rt_w1d_sha512_block_sw(st, blk, kp)`: one 128-byte block, rounds 0..15 from the block then 4 x 16
# scheduled rounds, with the round constants at `kp`.
def xa_air_rt_w1d_sha512_block_routine():
    sv = [sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g"), sym("h")]
    return [
        sym("routine"),
        "rt_w1d_sha512_block_sw",
        [[sym("st"), sym("ptr")], [sym("blk"), sym("i64")], [sym("kp0"), sym("ptr")]],
        sym("->"),
        None,
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [
                [sym("wp"), sym("ptr"), [sym("alloca"), 128]],
                [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
                [sym("kp"), sym("ptr"), sym("kp0")],
                [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0]],
                [sym("b"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8]],
                [sym("c"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16]],
                [sym("d"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24]],
                [sym("e"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32]],
                [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 40]],
                [sym("g"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 48]],
                [sym("h"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 56]],
                [sym("rem"), sym("i64"), 4]
            ],
            cons(sym("progn"), xa_air_rt_w1d_sha512_rounds(0, None, sv, None)),
            [
                sym("while"),
                [sym(">"), sym("rem"), 0],
                cons(
                    sym("progn"),
                    cons(
                        [sym("set!"), sym("kp"), [sym("ptr+"), sym("kp"), 128]],
                        append(
                            xa_air_rt_w1d_sha512_rounds(0, True, sv, None),
                            [[sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1]]]
                        )
                    )
                )
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                0,
                [sym("+"), [sym("load"), sym("i64"), sym("st"), 0], sym("a")]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                8,
                [sym("+"), [sym("load"), sym("i64"), sym("st"), 8], sym("b")]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                16,
                [sym("+"), [sym("load"), sym("i64"), sym("st"), 16], sym("c")]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                24,
                [sym("+"), [sym("load"), sym("i64"), sym("st"), 24], sym("d")]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                32,
                [sym("+"), [sym("load"), sym("i64"), sym("st"), 32], sym("e")]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                40,
                [sym("+"), [sym("load"), sym("i64"), sym("st"), 40], sym("f")]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                48,
                [sym("+"), [sym("load"), sym("i64"), sym("st"), 48], sym("g")]
            ],
            [
                sym("store"),
                sym("i64"),
                sym("st"),
                56,
                [sym("+"), [sym("load"), sym("i64"), sym("st"), 56], sym("h")]
            ],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("wp"), 128]
        ]
    ]

# SHA-512 multi-block driver, padding/finalization and the `bytes-sha512` / `bytes-sha384` builtin entrypoints.
# local
def xa_air_rt_w1d_sha512_drivers():
    return [
        [
            sym("routine"),
            "rt_w1d_sha512_hw_flags",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha512_hw_flags"]]]],
                    [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0]]
                ],
                [sym("if"), [sym("!="), sym("f"), 0], [sym("ret"), sym("f")]],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("call"), "rt_sha512_hw_probe", 0]]],
                    [sym("store"), sym("i64"), sym("p"), 0, sym("v")],
                    [sym("ret"), sym("v")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sha512_blocks",
            [[sym("st"), sym("ptr")], [sym("blk"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("kp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha512_k"]]]],
                    [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_sha512_hw_flags"]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym(">"), sym("n"), 0], [sym("!="), [sym("and"), sym("fl"), 4], 0]],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_sha512_blocks_avx512",
                                [sym("ptr->i64"), sym("st")],
                                sym("blk"),
                                sym("n"),
                                [sym("ptr->i64"), sym("kp")]
                            ],
                            1
                        ],
                        [sym("set!"), sym("i"), sym("n")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("<"), sym("i"), sym("n")], [sym("!="), [sym("and"), sym("fl"), 2], 0]],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [
                                sym("call"),
                                "rt_sha512_blocks_hw",
                                [sym("ptr->i64"), sym("st")],
                                sym("blk"),
                                sym("n"),
                                [sym("ptr->i64"), sym("kp")]
                            ],
                            1
                        ],
                        [sym("set!"), sym("i"), sym("n")]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("call-void"),
                        "rt_w1d_sha512_block_sw",
                        sym("st"),
                        [sym("+"), sym("blk"), [sym("shl"), sym("i"), 7]],
                        sym("kp")
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sha512_raw",
            [
                [sym("mp"), sym("i64")],
                [sym("mlen"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("olen"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("iv"),
                        sym("ptr"),
                        [
                            sym("i64->ptr"),
                            [
                                sym("if"),
                                [sym("=="), sym("olen"), 48],
                                [sym("val->i64"), [sym("data"), "rt_d_sha384_iv"]],
                                [sym("val->i64"), [sym("data"), "rt_d_sha512_iv"]]
                            ]
                        ]
                    ],
                    [sym("scr"), sym("ptr"), [sym("alloca"), 320]],
                    [sym("st"), sym("ptr"), sym("scr")],
                    [sym("blk"), sym("ptr"), [sym("ptr+"), sym("scr"), 64]],
                    [sym("nfull"), sym("i64"), [sym("shr"), sym("mlen"), 7]],
                    [sym("rem"), sym("i64"), [sym("and"), sym("mlen"), 127]],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("memcpy"), sym("st"), sym("iv"), 64],
                [sym("call-void"), "rt_w1d_sha512_blocks", sym("st"), sym("mp"), sym("nfull")],
                [sym("memset"), sym("blk"), [sym("trunc"), sym("i8"), 0], 256],
                [
                    sym("memcpy"),
                    sym("blk"),
                    [sym("i64->ptr"), [sym("+"), sym("mp"), [sym("shl"), sym("nfull"), 7]]],
                    sym("rem")
                ],
                [sym("store"), sym("i8"), sym("blk"), sym("rem"), [sym("trunc"), sym("i8"), 128]],
                [
                    sym("let"),
                    [[sym("nb"), sym("i64"), [sym("if"), [sym(">="), sym("rem"), 112], 2, 1]]],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("blk"),
                        [sym("-"), [sym("shl"), sym("nb"), 7], 16],
                        [sym("bswap64"), [sym("shr"), sym("mlen"), 61]]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("blk"),
                        [sym("-"), [sym("shl"), sym("nb"), 7], 8],
                        [sym("bswap64"), [sym("shl"), sym("mlen"), 3]]
                    ],
                    [sym("call-void"), "rt_w1d_sha512_blocks", sym("st"), [sym("ptr->i64"), sym("blk")], sym("nb")]
                ],
                [
                    sym("let"),
                    [[sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("olen")],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("o"),
                            sym("i"),
                            [sym("bswap64"), [sym("load"), sym("i64"), sym("st"), sym("i")]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                    ]
                ],
                [sym("memset"), sym("scr"), [sym("trunc"), sym("i8"), 0], 320]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sha512_str",
            [[sym("s"), sym("val")], [sym("olen"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 2],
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
                            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2]], 8], 7]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("olen")]],
                        [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]]
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_sha512_raw",
                        [sym("+"), sym("os"), 16],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8],
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2], 16],
                        sym("olen")
                    ],
                    [sym("ret"), sym("out")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_sha512",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w1d_sha512_str", sym("s"), 64]
        ],
        [
            sym("routine"),
            "rt_b_bytes_sha384",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_w1d_sha512_str", sym("s"), 48]
        ]
    ]

# Complete SHA-512 / SHA-384 routine list merged into `xa-air-rt-w1d-aead-routines`.
def xa_air_rt_w1d_sha512_routines():
    return cons(xa_air_rt_w1d_sha512_block_routine(), xa_air_rt_w1d_sha512_drivers())

# The cached ECC HW flag word and the field VM error string.
def xa_air_rt_w1d_ecc_data():
    return [
        [sym("data"), "rt_d_ecc_hw_flags", "raw", [0, 0, 0, 0, 0, 0, 0, 0]],
        [
            sym("data"),
            "rt_d_ecc_bad",
            "string",
            "i64-vec-ecc: invalid instruction, lane range or code range\n"
        ]
    ]

# Portable 4 x 64-bit field arithmetic (part 1): 8-word schoolbook product and GF(2^255 - 19) fold/reduce.
# local
def xa_air_rt_w1d_ecc_arith_lo():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_prod",
            [[sym("tp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [True, sym("ptr"), [sym("i64->ptr"), sym("tp")]],
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("store"), sym("i64"), True, 0, 0],
                [sym("store"), sym("i64"), True, 8, 0],
                [sym("store"), sym("i64"), True, 16, 0],
                [sym("store"), sym("i64"), True, 24, 0],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 32],
                    [
                        sym("let"),
                        [
                            [sym("bi"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("i")]],
                            [sym("c"), sym("i64"), 0],
                            [sym("j"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), 32],
                            [
                                sym("let*"),
                                [
                                    [sym("aj"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("j")]],
                                    [sym("x"), sym("i64"), [sym("load"), sym("i64"), True, [sym("+"), sym("i"), sym("j")]]],
                                    [sym("s"), sym("i64"), [sym("+"), sym("x"), [sym("*"), sym("aj"), sym("bi")]]],
                                    [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
                                ],
                                [sym("store"), sym("i64"), True, [sym("+"), sym("i"), sym("j")], sym("s2")],
                                [
                                    sym("set!"),
                                    sym("c"),
                                    [
                                        sym("+"),
                                        [sym("umulh"), sym("aj"), sym("bi")],
                                        [
                                            sym("+"),
                                            [sym("select"), [sym("u<"), sym("s"), sym("x")], 1, 0],
                                            [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                        ],
                        [sym("store"), sym("i64"), True, [sym("+"), sym("i"), 32], sym("c")]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_fold25519",
            [[sym("dp"), sym("i64")], [sym("k"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("c"), sym("i64"), sym("k")],
                    [sym("r"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("r"), 2],
                    [
                        sym("let"),
                        [[sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 32],
                            [
                                sym("let"),
                                [[sym("s"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("d"), sym("i")], sym("c")]]],
                                [sym("store"), sym("i64"), sym("d"), sym("i"), sym("s")],
                                [sym("set!"), sym("c"), [sym("select"), [sym("u<"), sym("s"), sym("c")], 1, 0]]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                        ]
                    ],
                    [sym("set!"), sym("c"), [sym("*"), sym("c"), 38]],
                    [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_unfold25519",
            [[sym("dp"), sym("i64")], [sym("k"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("c"), sym("i64"), sym("k")],
                    [sym("r"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("r"), 2],
                    [
                        sym("let"),
                        [[sym("i"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 32],
                            [
                                sym("let"),
                                [[sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("i")]]],
                                [sym("store"), sym("i64"), sym("d"), sym("i"), [sym("-"), sym("x"), sym("c")]],
                                [sym("set!"), sym("c"), [sym("select"), [sym("u<"), sym("x"), sym("c")], 1, 0]]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                        ]
                    ],
                    [sym("set!"), sym("c"), [sym("*"), sym("c"), 38]],
                    [sym("set!"), sym("r"), [sym("+"), sym("r"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_red25519",
            [[sym("dp"), sym("i64")], [sym("tp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [True, sym("ptr"), [sym("i64->ptr"), sym("tp")]],
                    [sym("c"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 32],
                    [
                        sym("let*"),
                        [
                            [sym("h"), sym("i64"), [sym("load"), sym("i64"), True, [sym("+"), sym("i"), 32]]],
                            [sym("x"), sym("i64"), [sym("load"), sym("i64"), True, sym("i")]],
                            [sym("s"), sym("i64"), [sym("+"), sym("x"), [sym("*"), sym("h"), 38]]],
                            [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
                        ],
                        [sym("store"), sym("i64"), sym("d"), sym("i"), sym("s2")],
                        [
                            sym("set!"),
                            sym("c"),
                            [
                                sym("+"),
                                [sym("umulh"), sym("h"), 38],
                                [
                                    sym("+"),
                                    [sym("select"), [sym("u<"), sym("s"), sym("x")], 1, 0],
                                    [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1, 0]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [sym("call-void"), "rt_w1d_ecc_fold25519", sym("dp"), [sym("*"), sym("c"), 38]]
            ]
        ]
    ]

# Portable 4 x 64-bit field arithmetic (part 2): P-256 Montgomery reduction (m = t[i] since -p^-1 = 1 mod 2^64)
# and portable add, sub, mul, sqr entrypoints.
# local
def xa_air_rt_w1d_ecc_arith_hi():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_pw",
            [[sym("i"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("select"),
                    [sym("=="), sym("i"), 0],
                    -1,
                    [
                        sym("select"),
                        [sym("=="), sym("i"), 1],
                        4294967295,
                        [sym("select"), [sym("=="), sym("i"), 2], 0, -4294967295]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_csubp",
            [[sym("dp"), sym("i64")], [sym("sp"), sym("i64")], [sym("top"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("s"), sym("ptr"), [sym("i64->ptr"), sym("sp")]],
                    [sym("u"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("w"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 4],
                    [
                        sym("let*"),
                        [
                            [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("s"), [sym("shl"), sym("i"), 3]]],
                            [sym("pj"), sym("i64"), [sym("call"), "rt_w1d_ecc_pw", sym("i")]],
                            [sym("y"), sym("i64"), [sym("-"), sym("x"), sym("pj")]]
                        ],
                        [sym("store"), sym("i64"), sym("u"), [sym("shl"), sym("i"), 3], [sym("-"), sym("y"), sym("w")]],
                        [
                            sym("set!"),
                            sym("w"),
                            [
                                sym("+"),
                                [sym("select"), [sym("u<"), sym("x"), sym("pj")], 1, 0],
                                [sym("select"), [sym("u<"), sym("y"), sym("w")], 1, 0]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("let"),
                    [
                        [sym("keep"), sym("i64"), [sym("-"), 0, [sym("select"), [sym("u<"), sym("top"), sym("w")], 1, 0]]],
                        [sym("j"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), 32],
                        [
                            sym("let"),
                            [
                                [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("s"), sym("j")]],
                                [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("u"), sym("j")]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                sym("j"),
                                [sym("xor"), sym("y"), [sym("and"), sym("keep"), [sym("xor"), sym("x"), sym("y")]]]
                            ],
                            [sym("store"), sym("i64"), sym("u"), sym("j"), 0]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_redp256",
            [[sym("dp"), sym("i64")], [sym("tp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [True, sym("ptr"), [sym("i64->ptr"), sym("tp")]],
                    [sym("top"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 4],
                    [
                        sym("let"),
                        [
                            [sym("m"), sym("i64"), [sym("load"), sym("i64"), True, [sym("shl"), sym("i"), 3]]],
                            [sym("c"), sym("i64"), 0],
                            [sym("j"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), 4],
                            [
                                sym("let*"),
                                [
                                    [sym("pj"), sym("i64"), [sym("call"), "rt_w1d_ecc_pw", sym("j")]],
                                    [sym("o"), sym("i64"), [sym("shl"), [sym("+"), sym("i"), sym("j")], 3]],
                                    [sym("x"), sym("i64"), [sym("load"), sym("i64"), True, sym("o")]],
                                    [sym("s"), sym("i64"), [sym("+"), sym("x"), [sym("*"), sym("m"), sym("pj")]]],
                                    [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
                                ],
                                [sym("store"), sym("i64"), True, sym("o"), sym("s2")],
                                [
                                    sym("set!"),
                                    sym("c"),
                                    [
                                        sym("+"),
                                        [sym("umulh"), sym("m"), sym("pj")],
                                        [
                                            sym("+"),
                                            [sym("select"), [sym("u<"), sym("s"), sym("x")], 1, 0],
                                            [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ],
                        [
                            sym("let"),
                            [[sym("k"), sym("i64"), [sym("shl"), [sym("+"), sym("i"), 4], 3]]],
                            [
                                sym("while"),
                                [sym("<"), sym("k"), 64],
                                [
                                    sym("let"),
                                    [[sym("s"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), True, sym("k")], sym("c")]]],
                                    [sym("store"), sym("i64"), True, sym("k"), sym("s")],
                                    [sym("set!"), sym("c"), [sym("select"), [sym("u<"), sym("s"), sym("c")], 1, 0]]
                                ],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 8]]
                            ]
                        ],
                        [sym("set!"), sym("top"), [sym("+"), sym("top"), sym("c")]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("call-void"), "rt_w1d_ecc_csubp", sym("dp"), [sym("+"), sym("tp"), 32], sym("top")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_add",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("f"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [sym("c"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 32],
                    [
                        sym("let*"),
                        [
                            [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("i")]],
                            [sym("s"), sym("i64"), [sym("+"), sym("x"), [sym("load"), sym("i64"), sym("b"), sym("i")]]],
                            [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
                        ],
                        [sym("store"), sym("i64"), sym("d"), sym("i"), sym("s2")],
                        [
                            sym("set!"),
                            sym("c"),
                            [
                                sym("+"),
                                [sym("select"), [sym("u<"), sym("s"), sym("x")], 1, 0],
                                [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1, 0]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("f"), 0],
                    [sym("call-void"), "rt_w1d_ecc_fold25519", sym("dp"), [sym("*"), sym("c"), 38]],
                    [sym("call-void"), "rt_w1d_ecc_csubp", sym("dp"), sym("dp"), sym("c")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_sub",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("f"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [sym("w"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 32],
                    [
                        sym("let*"),
                        [
                            [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("i")]],
                            [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("i")]],
                            [sym("z"), sym("i64"), [sym("-"), sym("x"), sym("y")]]
                        ],
                        [sym("store"), sym("i64"), sym("d"), sym("i"), [sym("-"), sym("z"), sym("w")]],
                        [
                            sym("set!"),
                            sym("w"),
                            [
                                sym("+"),
                                [sym("select"), [sym("u<"), sym("x"), sym("y")], 1, 0],
                                [sym("select"), [sym("u<"), sym("z"), sym("w")], 1, 0]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("f"), 0],
                    [sym("call-void"), "rt_w1d_ecc_unfold25519", sym("dp"), [sym("*"), sym("w"), 38]],
                    [
                        sym("let"),
                        [
                            [sym("m"), sym("i64"), [sym("-"), 0, sym("w")]],
                            [sym("c"), sym("i64"), 0],
                            [sym("j"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), 4],
                            [
                                sym("let*"),
                                [
                                    [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("d"), [sym("shl"), sym("j"), 3]]],
                                    [
                                        sym("s"),
                                        sym("i64"),
                                        [sym("+"), sym("x"), [sym("and"), sym("m"), [sym("call"), "rt_w1d_ecc_pw", sym("j")]]]
                                    ],
                                    [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
                                ],
                                [sym("store"), sym("i64"), sym("d"), [sym("shl"), sym("j"), 3], sym("s2")],
                                [
                                    sym("set!"),
                                    sym("c"),
                                    [
                                        sym("+"),
                                        [sym("select"), [sym("u<"), sym("s"), sym("x")], 1, 0],
                                        [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1, 0]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_mul",
            [
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("f"), sym("i64")],
                [sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_w1d_ecc_prod", sym("tp"), sym("ap"), sym("bp")],
            [
                sym("if"),
                [sym("=="), sym("f"), 0],
                [sym("call-void"), "rt_w1d_ecc_red25519", sym("dp"), sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_redp256", sym("dp"), sym("tp")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_sqr",
            [
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("f"), sym("i64")],
                [sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("src"), sym("i64"), sym("ap")], [sym("k"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("k"), sym("n")],
                    [sym("call-void"), "rt_w1d_ecc_prod", sym("tp"), sym("src"), sym("src")],
                    [
                        sym("if"),
                        [sym("=="), sym("f"), 0],
                        [sym("call-void"), "rt_w1d_ecc_red25519", sym("dp"), sym("tp")],
                        [sym("call-void"), "rt_w1d_ecc_redp256", sym("dp"), sym("tp")]
                    ],
                    [sym("set!"), sym("src"), sym("dp")],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ]
            ]
        ]
    ]

# Slot moves and conversions of the field VM: masked swap / move / table scan, limb packing and canonical unpacking.
# local
def xa_air_rt_w1d_ecc_moves():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_cswap",
            [[sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("n"), sym("i64")], [sym("m"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let*"),
                        [
                            [sym("o"), sym("i64"), [sym("shl"), sym("i"), 3]],
                            [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("o")]],
                            [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("o")]],
                            [sym("z"), sym("i64"), [sym("and"), sym("m"), [sym("xor"), sym("x"), sym("y")]]]
                        ],
                        [sym("store"), sym("i64"), sym("a"), sym("o"), [sym("xor"), sym("x"), sym("z")]],
                        [sym("store"), sym("i64"), sym("b"), sym("o"), [sym("xor"), sym("y"), sym("z")]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_cmov",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")], [sym("m"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let*"),
                        [
                            [sym("o"), sym("i64"), [sym("shl"), sym("i"), 3]],
                            [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("o")]]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("d"),
                            sym("o"),
                            [
                                sym("xor"),
                                sym("x"),
                                [sym("and"), sym("m"), [sym("xor"), sym("x"), [sym("load"), sym("i64"), sym("a"), sym("o")]]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_lookup",
            [
                [sym("dp"), sym("i64")],
                [sym("tp"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("e"), sym("i64")],
                [sym("k"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]], [sym("j"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("j"), sym("n")],
                    [sym("store"), sym("i64"), sym("d"), [sym("shl"), sym("j"), 3], 0],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                ],
                [
                    sym("let"),
                    [[sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("e")],
                        [
                            sym("let*"),
                            [
                                [sym("x"), sym("i64"), [sym("xor"), sym("i"), sym("k")]],
                                [
                                    sym("m"),
                                    sym("i64"),
                                    [sym("-"), [sym("shr"), [sym("or"), sym("x"), [sym("-"), 0, sym("x")]], 63], 1]
                                ],
                                [
                                    sym("a"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("+"), sym("tp"), [sym("shl"), [sym("*"), sym("i"), sym("n")], 3]]]
                                ],
                                [sym("q"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("q"), sym("n")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("o"), sym("i64"), [sym("shl"), sym("q"), 3]],
                                        [sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("o")]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("d"),
                                        sym("o"),
                                        [
                                            sym("xor"),
                                            sym("v"),
                                            [sym("and"), sym("m"), [sym("xor"), sym("v"), [sym("load"), sym("i64"), sym("a"), sym("o")]]]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("q"), [sym("+"), sym("q"), 1]]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_pack",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("f"), sym("i64")], [sym("tp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("w"), sym("ptr"), [sym("i64->ptr"), sym("tp")]],
                    [sym("r"), sym("i64"), [sym("+"), 51, sym("f")]],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("store"), sym("i64"), sym("w"), 0, 0],
                [sym("store"), sym("i64"), sym("w"), 8, 0],
                [sym("store"), sym("i64"), sym("w"), 16, 0],
                [sym("store"), sym("i64"), sym("w"), 24, 0],
                [sym("store"), sym("i64"), sym("w"), 32, 0],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 5],
                    [
                        sym("let*"),
                        [
                            [
                                sym("x"),
                                sym("i64"),
                                [sym("and"), [sym("load"), sym("i64"), sym("a"), [sym("shl"), sym("i"), 3]], 4503599627370495]
                            ],
                            [sym("s"), sym("i64"), [sym("*"), sym("i"), sym("r")]],
                            [sym("o"), sym("i64"), [sym("and"), sym("s"), 63]],
                            [sym("k"), sym("i64"), [sym("shl"), [sym("shr"), sym("s"), 6], 3]],
                            [sym("lo"), sym("i64"), [sym("shl"), sym("x"), sym("o")]],
                            [sym("hi"), sym("i64"), [sym("shr"), [sym("shr"), sym("x"), 1], [sym("-"), 63, sym("o")]]],
                            [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("w"), sym("k")]],
                            [sym("s1"), sym("i64"), [sym("+"), sym("y"), sym("lo")]],
                            [
                                sym("c"),
                                sym("i64"),
                                [sym("+"), sym("hi"), [sym("select"), [sym("u<"), sym("s1"), sym("y")], 1, 0]]
                            ],
                            [sym("q"), sym("i64"), [sym("+"), sym("k"), 8]]
                        ],
                        [sym("store"), sym("i64"), sym("w"), sym("k"), sym("s1")],
                        [
                            sym("while"),
                            [sym("<"), sym("q"), 40],
                            [
                                sym("let"),
                                [[sym("z"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("w"), sym("q")], sym("c")]]],
                                [sym("store"), sym("i64"), sym("w"), sym("q"), sym("z")],
                                [sym("set!"), sym("c"), [sym("select"), [sym("u<"), sym("z"), sym("c")], 1, 0]]
                            ],
                            [sym("set!"), sym("q"), [sym("+"), sym("q"), 8]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("f"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("h"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [sym("shr"), [sym("load"), sym("i64"), sym("w"), 24], 63],
                                    [sym("shl"), [sym("load"), sym("i64"), sym("w"), 32], 1]
                                ]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("w"),
                            24,
                            [sym("and"), [sym("load"), sym("i64"), sym("w"), 24], 9223372036854775807]
                        ],
                        [sym("call-void"), "rt_w1d_ecc_fold25519", sym("tp"), [sym("*"), sym("h"), 19]]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("h"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 32]],
                            [sym("c"), sym("i64"), 0],
                            [sym("j"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("j"), 4],
                            [
                                sym("let*"),
                                [
                                    [sym("pj"), sym("i64"), [sym("call"), "rt_w1d_ecc_pw", sym("j")]],
                                    [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("w"), [sym("shl"), sym("j"), 3]]],
                                    [sym("lo"), sym("i64"), [sym("*"), sym("h"), sym("pj")]],
                                    [sym("y"), sym("i64"), [sym("-"), sym("x"), sym("lo")]]
                                ],
                                [sym("store"), sym("i64"), sym("w"), [sym("shl"), sym("j"), 3], [sym("-"), sym("y"), sym("c")]],
                                [
                                    sym("set!"),
                                    sym("c"),
                                    [
                                        sym("+"),
                                        [sym("umulh"), sym("h"), sym("pj")],
                                        [
                                            sym("+"),
                                            [sym("select"), [sym("u<"), sym("x"), sym("lo")], 1, 0],
                                            [sym("select"), [sym("u<"), sym("y"), sym("c")], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ],
                        [sym("call-void"), "rt_w1d_ecc_csubp", sym("tp"), sym("tp"), [sym("-"), sym("h"), sym("c")]]
                    ]
                ],
                [sym("memcpy"), sym("d"), sym("w"), 32],
                [sym("store"), sym("i64"), sym("w"), 32, 0]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_unpack",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("f"), sym("i64")], [sym("tp"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("w"), sym("ptr"), [sym("i64->ptr"), sym("tp")]]
                ],
                [sym("memcpy"), sym("w"), [sym("i64->ptr"), sym("ap")], 32],
                [
                    sym("if"),
                    [sym("=="), sym("f"), 0],
                    [
                        sym("let"),
                        [[sym("h"), sym("i64"), [sym("shr"), [sym("load"), sym("i64"), sym("w"), 24], 63]]],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("w"),
                            24,
                            [sym("and"), [sym("load"), sym("i64"), sym("w"), 24], 9223372036854775807]
                        ],
                        [sym("call-void"), "rt_w1d_ecc_fold25519", sym("tp"), [sym("*"), sym("h"), 19]],
                        [
                            sym("let*"),
                            [
                                [sym("v0"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 0]],
                                [sym("v1"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 8]],
                                [sym("v2"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 16]],
                                [sym("v3"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 24]],
                                [sym("s0"), sym("i64"), [sym("+"), sym("v0"), 19]],
                                [sym("c0"), sym("i64"), [sym("select"), [sym("u<"), sym("s0"), sym("v0")], 1, 0]],
                                [sym("s1"), sym("i64"), [sym("+"), sym("v1"), sym("c0")]],
                                [sym("c1"), sym("i64"), [sym("select"), [sym("u<"), sym("s1"), sym("v1")], 1, 0]],
                                [sym("s2"), sym("i64"), [sym("+"), sym("v2"), sym("c1")]],
                                [sym("c2"), sym("i64"), [sym("select"), [sym("u<"), sym("s2"), sym("v2")], 1, 0]],
                                [sym("s3"), sym("i64"), [sym("+"), sym("v3"), sym("c2")]],
                                [sym("m"), sym("i64"), [sym("-"), 0, [sym("shr"), sym("s3"), 63]]],
                                [
                                    sym("x0"),
                                    sym("i64"),
                                    [sym("xor"), sym("v0"), [sym("and"), sym("m"), [sym("xor"), sym("v0"), sym("s0")]]]
                                ],
                                [
                                    sym("x1"),
                                    sym("i64"),
                                    [sym("xor"), sym("v1"), [sym("and"), sym("m"), [sym("xor"), sym("v1"), sym("s1")]]]
                                ],
                                [
                                    sym("x2"),
                                    sym("i64"),
                                    [sym("xor"), sym("v2"), [sym("and"), sym("m"), [sym("xor"), sym("v2"), sym("s2")]]]
                                ],
                                [
                                    sym("x3"),
                                    sym("i64"),
                                    [
                                        sym("and"),
                                        [sym("xor"), sym("v3"), [sym("and"), sym("m"), [sym("xor"), sym("v3"), sym("s3")]]],
                                        9223372036854775807
                                    ]
                                ],
                                [sym("k"), sym("i64"), 2251799813685247]
                            ],
                            [sym("store"), sym("i64"), sym("d"), 0, [sym("and"), sym("x0"), sym("k")]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                8,
                                [sym("and"), [sym("or"), [sym("shr"), sym("x0"), 51], [sym("shl"), sym("x1"), 13]], sym("k")]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                16,
                                [sym("and"), [sym("or"), [sym("shr"), sym("x1"), 38], [sym("shl"), sym("x2"), 26]], sym("k")]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                24,
                                [sym("and"), [sym("or"), [sym("shr"), sym("x2"), 25], [sym("shl"), sym("x3"), 39]], sym("k")]
                            ],
                            [sym("store"), sym("i64"), sym("d"), 32, [sym("shr"), sym("x3"), 12]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("v0"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 0]],
                            [sym("v1"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 8]],
                            [sym("v2"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 16]],
                            [sym("v3"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 24]],
                            [sym("k"), sym("i64"), 4503599627370495]
                        ],
                        [sym("store"), sym("i64"), sym("d"), 0, [sym("and"), sym("v0"), sym("k")]],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("d"),
                            8,
                            [sym("and"), [sym("or"), [sym("shr"), sym("v0"), 52], [sym("shl"), sym("v1"), 12]], sym("k")]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("d"),
                            16,
                            [sym("and"), [sym("or"), [sym("shr"), sym("v1"), 40], [sym("shl"), sym("v2"), 24]], sym("k")]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("d"),
                            24,
                            [sym("and"), [sym("or"), [sym("shr"), sym("v2"), 28], [sym("shl"), sym("v3"), 36]], sym("k")]
                        ],
                        [sym("store"), sym("i64"), sym("d"), 32, [sym("shr"), sym("v3"), 16]]
                    ]
                ]
            ]
        ]
    ]

# Field VM HW flag cache and non-arithmetic op dispatcher (ops 4..11).
# local
def xa_air_rt_w1d_ecc_vm_ops():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_hw_flags",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_ecc_hw_flags"]]]],
                    [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0]]
                ],
                [sym("if"), [sym("!="), sym("f"), 0], [sym("ret"), sym("f")]],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), [sym("call"), "rt_ecc_hw_probe", 0]]],
                    [sym("store"), sym("i64"), sym("p"), 0, sym("v")],
                    [sym("ret"), sym("v")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_ok",
            [[sym("w"), sym("i64")], [sym("n"), sym("i64")], [sym("cl"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("op"), sym("i64"), [sym("and"), sym("w"), 31]],
                    [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6], 8191]],
                    [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19], 65535]],
                    [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35], 8191]],
                    [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48], 255]],
                    [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56]],
                    [
                        sym("cn"),
                        sym("i64"),
                        [sym("shl"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0], 1, 0]], 2]
                    ],
                    [
                        sym("dn"),
                        sym("i64"),
                        [
                            sym("select"),
                            [sym("=="), sym("op"), 4],
                            1,
                            [
                                sym("select"),
                                [sym("=="), sym("op"), 7],
                                5,
                                [
                                    sym("select"),
                                    [
                                        sym("or"),
                                        [sym("=="), sym("op"), 5],
                                        [
                                            sym("or"),
                                            [sym("=="), sym("op"), 8],
                                            [sym("or"), [sym("=="), sym("op"), 9], [sym("=="), sym("op"), 10]]
                                        ]
                                    ],
                                    sym("cn"),
                                    4
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("an"),
                        sym("i64"),
                        [
                            sym("select"),
                            [
                                sym("or"),
                                [sym("=="), sym("op"), 4],
                                [sym("or"), [sym("=="), sym("op"), 5], [sym("=="), sym("op"), 10]]
                            ],
                            sym("cn"),
                            [sym("select"), [sym("=="), sym("op"), 6], 5, 4]
                        ]
                    ],
                    [
                        sym("bn"),
                        sym("i64"),
                        [
                            sym("select"),
                            [sym("=="), sym("op"), 4],
                            sym("cn"),
                            [
                                sym("select"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("op"), 5],
                                    [sym("or"), [sym("=="), sym("op"), 9], [sym("=="), sym("op"), 11]]
                                ],
                                1,
                                0
                            ]
                        ]
                    ],
                    [
                        sym("cv"),
                        sym("i64"),
                        [
                            sym("shl"),
                            [
                                sym("+"),
                                sym("a"),
                                [sym("*"), [sym("shr"), sym("cn"), 2], [sym("select"), [sym("=="), sym("op"), 9], sym("e"), 1]]
                            ],
                            5
                        ]
                    ],
                    [
                        sym("aok"),
                        sym("i64"),
                        [
                            sym("select"),
                            [sym("or"), [sym("=="), sym("op"), 8], [sym("=="), sym("op"), 9]],
                            [sym("select"), [sym("u<="), sym("cv"), sym("cl")], 1, 0],
                            [sym("select"), [sym("u<="), [sym("+"), sym("a"), sym("an")], sym("n")], 1, 0]
                        ]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("and"),
                        [sym("select"), [sym("and"), [sym("u<"), sym("op"), 12], [sym("u>="), sym("op"), 4]], 1, 0],
                        [
                            sym("and"),
                            [sym("select"), [sym("u<="), [sym("+"), sym("d"), sym("dn")], sym("n")], 1, 0],
                            [
                                sym("and"),
                                sym("aok"),
                                [sym("select"), [sym("u<="), [sym("+"), sym("b"), sym("bn")], sym("n")], 1, 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Portable point-doubling and mixed-addition fallbacks for `pdbl` (op 12) and `pmadd` (op 13).
# local
def xa_air_rt_w1d_ecc_pt_sw():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_p256_dbl_sw",
            [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 288]],
                    [sym("t0"), sym("i64"), [sym("ptr->i64"), sym("st")]],
                    [sym("t1"), sym("i64"), [sym("+"), sym("t0"), 32]],
                    [sym("t2"), sym("i64"), [sym("+"), sym("t0"), 64]],
                    [sym("t3"), sym("i64"), [sym("+"), sym("t0"), 96]],
                    [sym("t4"), sym("i64"), [sym("+"), sym("t0"), 128]],
                    [sym("t5"), sym("i64"), [sym("+"), sym("t0"), 160]],
                    [sym("t6"), sym("i64"), [sym("+"), sym("t0"), 192]],
                    [sym("tp"), sym("i64"), [sym("+"), sym("t0"), 224]],
                    [sym("px"), sym("i64"), sym("pp")],
                    [sym("py"), sym("i64"), [sym("+"), sym("pp"), 32]],
                    [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 64]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("t0"), sym("pz"), 1, 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("t1"), sym("py"), 1, 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("t2"), sym("px"), sym("t1"), 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_sub", sym("t3"), sym("px"), sym("t0"), 1],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("px"), sym("t0"), 1],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("t3"), sym("t3"), sym("t4"), 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("t3"), sym("t3"), 1],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("t3"), sym("t4"), sym("t3"), 1],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("t2"), sym("t2"), 1],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("t4"), sym("t4"), 1],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("t5"), sym("t4"), sym("t4"), 1],
                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("t6"), sym("t3"), 1, 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_sub", sym("px"), sym("t6"), sym("t5"), 1],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("t5"), sym("py"), sym("pz"), 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("pz"), sym("t5"), sym("t5"), 1],
                    [sym("call-void"), "rt_w1d_ecc_sub", sym("t5"), sym("t4"), sym("px"), 1],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("t5"), sym("t3"), sym("t5"), 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("t6"), sym("t1"), 1, 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t6"), sym("t6"), 1],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t6"), sym("t6"), 1],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t6"), sym("t6"), 1],
                    [sym("call-void"), "rt_w1d_ecc_sub", sym("py"), sym("t5"), sym("t6"), 1],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("memset"), sym("st"), 0, 288]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p256_madd_sw",
            [
                [sym("pp"), sym("i64")],
                [sym("qp"), sym("i64")],
                [sym("neg"), sym("i64")],
                [sym("out_r"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 352]],
                    [sym("t0"), sym("i64"), [sym("ptr->i64"), sym("st")]],
                    [sym("t1"), sym("i64"), [sym("+"), sym("t0"), 32]],
                    [sym("t2"), sym("i64"), [sym("+"), sym("t0"), 64]],
                    [sym("t3"), sym("i64"), [sym("+"), sym("t0"), 96]],
                    [sym("t4"), sym("i64"), [sym("+"), sym("t0"), 128]],
                    [sym("t5"), sym("i64"), [sym("+"), sym("t0"), 160]],
                    [sym("t6"), sym("i64"), [sym("+"), sym("t0"), 192]],
                    [sym("qye"), sym("i64"), [sym("+"), sym("t0"), 224]],
                    [sym("z0"), sym("i64"), [sym("+"), sym("t0"), 256]],
                    [sym("tp"), sym("i64"), [sym("+"), sym("t0"), 288]],
                    [sym("px"), sym("i64"), sym("pp")],
                    [sym("py"), sym("i64"), [sym("+"), sym("pp"), 32]],
                    [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 64]],
                    [sym("qx"), sym("i64"), sym("qp")],
                    [sym("qy"), sym("i64"), [sym("+"), sym("qp"), 32]],
                    [sym("m"), sym("i64"), [sym("-"), 0, [sym("and"), sym("neg"), 1]]]
                ],
                [sym("memset"), [sym("i64->ptr"), sym("z0")], 0, 32],
                [sym("call-void"), "rt_w1d_ecc_sub", sym("t0"), sym("z0"), sym("qy"), 1],
                [sym("memcpy"), [sym("i64->ptr"), sym("qye")], [sym("i64->ptr"), sym("qy")], 32],
                [sym("call-void"), "rt_w1d_ecc_cmov", sym("qye"), sym("t0"), 4, sym("m")],
                [sym("call-void"), "rt_w1d_ecc_sqr", sym("t0"), sym("pz"), 1, 1, sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_mul", sym("t1"), sym("qx"), sym("t0"), 1, sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_mul", sym("t2"), sym("pz"), sym("t0"), 1, sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_mul", sym("t2"), sym("qye"), sym("t2"), 1, sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_sub", sym("t0"), sym("t1"), sym("px"), 1],
                [sym("call-void"), "rt_w1d_ecc_sub", sym("t1"), sym("t2"), sym("py"), 1],
                [
                    sym("let"),
                    [
                        [
                            sym("rnz"),
                            sym("i64"),
                            [
                                sym("or"),
                                [
                                    sym("or"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("t1")], 0],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("t1")], 8]
                                ],
                                [
                                    sym("or"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("t1")], 16],
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("t1")], 24]
                                ]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("t2"), sym("t0"), 1, 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("t3"), sym("t0"), sym("t2"), 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("t4"), sym("px"), sym("t2"), 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("t5"), sym("t1"), 1, 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_sub", sym("t5"), sym("t5"), sym("t3"), 1],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t4"), sym("t4"), 1],
                    [sym("call-void"), "rt_w1d_ecc_sub", sym("px"), sym("t5"), sym("t6"), 1],
                    [sym("call-void"), "rt_w1d_ecc_sub", sym("t5"), sym("t4"), sym("px"), 1],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("t5"), sym("t1"), sym("t5"), 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("t6"), sym("py"), sym("t3"), 1, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_sub", sym("py"), sym("t5"), sym("t6"), 1],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("pz"), sym("pz"), sym("t0"), 1, sym("tp")],
                    [
                        sym("let*"),
                        [
                            [
                                sym("znz"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [
                                        sym("or"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pz")], 0],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pz")], 8]
                                    ],
                                    [
                                        sym("or"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pz")], 16],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pz")], 24]
                                    ]
                                ]
                            ],
                            [
                                sym("zz"),
                                sym("i64"),
                                [sym("xor"), [sym("shr"), [sym("or"), sym("znz"), [sym("-"), 0, sym("znz")]], 63], 1]
                            ],
                            [
                                sym("rz"),
                                sym("i64"),
                                [sym("xor"), [sym("shr"), [sym("or"), sym("rnz"), [sym("-"), 0, sym("rnz")]], 63], 1]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("out_r")],
                            0,
                            [sym("or"), sym("zz"), [sym("shl"), sym("rz"), 1]]
                        ]
                    ]
                ],
                [sym("memset"), sym("st"), 0, 352]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_ed_dbl_sw",
            [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")], [sym("want_t"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 288]],
                    [sym("ta"), sym("i64"), [sym("ptr->i64"), sym("st")]],
                    [sym("tb"), sym("i64"), [sym("+"), sym("ta"), 32]],
                    [sym("tc"), sym("i64"), [sym("+"), sym("ta"), 64]],
                    [sym("te"), sym("i64"), [sym("+"), sym("ta"), 96]],
                    [sym("tf"), sym("i64"), [sym("+"), sym("ta"), 128]],
                    [sym("tg"), sym("i64"), [sym("+"), sym("ta"), 160]],
                    [sym("th"), sym("i64"), [sym("+"), sym("ta"), 192]],
                    [sym("tp"), sym("i64"), [sym("+"), sym("ta"), 224]],
                    [sym("px"), sym("i64"), sym("pp")],
                    [sym("py"), sym("i64"), [sym("+"), sym("pp"), 32]],
                    [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 64]],
                    [sym("pt"), sym("i64"), [sym("+"), sym("pp"), 96]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("ta"), sym("px"), 1, 0, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("tb"), sym("py"), 1, 0, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("tc"), sym("pz"), 1, 0, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("tc"), sym("tc"), sym("tc"), 0],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("th"), sym("ta"), sym("tb"), 0],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("te"), sym("px"), sym("py"), 0],
                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("te"), sym("te"), 1, 0, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_sub", sym("te"), sym("th"), sym("te"), 0],
                    [sym("call-void"), "rt_w1d_ecc_sub", sym("tg"), sym("ta"), sym("tb"), 0],
                    [sym("call-void"), "rt_w1d_ecc_add", sym("tf"), sym("tc"), sym("tg"), 0],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("px"), sym("te"), sym("tf"), 0, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("py"), sym("tg"), sym("th"), 0, sym("tp")],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("pz"), sym("tf"), sym("tg"), 0, sym("tp")],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("want_t"), 0],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("pt"), sym("te"), sym("th"), 0, sym("tp")]
                ],
                [sym("memset"), sym("st"), 0, 288]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_ed_add_sw",
            [
                [sym("pp"), sym("i64")],
                [sym("qp"), sym("i64")],
                [sym("neg"), sym("i64")],
                [sym("flags"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 384]],
                    [sym("ta"), sym("i64"), [sym("ptr->i64"), sym("st")]],
                    [sym("tb"), sym("i64"), [sym("+"), sym("ta"), 32]],
                    [sym("tc"), sym("i64"), [sym("+"), sym("ta"), 64]],
                    [sym("td"), sym("i64"), [sym("+"), sym("ta"), 96]],
                    [sym("te"), sym("i64"), [sym("+"), sym("ta"), 128]],
                    [sym("tf"), sym("i64"), [sym("+"), sym("ta"), 160]],
                    [sym("tg"), sym("i64"), [sym("+"), sym("ta"), 192]],
                    [sym("th"), sym("i64"), [sym("+"), sym("ta"), 224]],
                    [sym("q0"), sym("i64"), [sym("+"), sym("ta"), 256]],
                    [sym("q1"), sym("i64"), [sym("+"), sym("ta"), 288]],
                    [sym("tp"), sym("i64"), [sym("+"), sym("ta"), 320]],
                    [sym("px"), sym("i64"), sym("pp")],
                    [sym("py"), sym("i64"), [sym("+"), sym("pp"), 32]],
                    [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 64]],
                    [sym("pt"), sym("i64"), [sym("+"), sym("pp"), 96]],
                    [sym("m"), sym("i64"), [sym("-"), 0, [sym("and"), sym("neg"), 1]]]
                ],
                [sym("memcpy"), [sym("i64->ptr"), sym("q0")], [sym("i64->ptr"), sym("qp")], 32],
                [sym("memcpy"), [sym("i64->ptr"), sym("q1")], [sym("i64->ptr"), [sym("+"), sym("qp"), 32]], 32],
                [sym("call-void"), "rt_w1d_ecc_cswap", sym("q0"), sym("q1"), 4, sym("m")],
                [sym("call-void"), "rt_w1d_ecc_sub", sym("ta"), sym("py"), sym("px"), 0],
                [sym("call-void"), "rt_w1d_ecc_add", sym("tb"), sym("py"), sym("px"), 0],
                [sym("call-void"), "rt_w1d_ecc_mul", sym("ta"), sym("ta"), sym("q1"), 0, sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_mul", sym("tb"), sym("tb"), sym("q0"), 0, sym("tp")],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("flags"), 2], 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w1d_ecc_mul", sym("tc"), sym("pt"), [sym("+"), sym("qp"), 96], 0, sym("tp")],
                        [sym("call-void"), "rt_w1d_ecc_mul", sym("td"), sym("pz"), [sym("+"), sym("qp"), 64], 0, sym("tp")]
                    ],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_w1d_ecc_mul", sym("tc"), sym("pt"), [sym("+"), sym("qp"), 64], 0, sym("tp")],
                        [sym("call-void"), "rt_w1d_ecc_add", sym("td"), sym("pz"), sym("pz"), 0]
                    ]
                ],
                [sym("call-void"), "rt_w1d_ecc_sub", sym("te"), sym("tb"), sym("ta"), 0],
                [sym("call-void"), "rt_w1d_ecc_add", sym("th"), sym("tb"), sym("ta"), 0],
                [sym("call-void"), "rt_w1d_ecc_sub", sym("tf"), sym("td"), sym("tc"), 0],
                [sym("call-void"), "rt_w1d_ecc_add", sym("tg"), sym("td"), sym("tc"), 0],
                [sym("call-void"), "rt_w1d_ecc_cswap", sym("tf"), sym("tg"), 4, sym("m")],
                [sym("call-void"), "rt_w1d_ecc_mul", sym("px"), sym("te"), sym("tf"), 0, sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_mul", sym("py"), sym("tg"), sym("th"), 0, sym("tp")],
                [sym("call-void"), "rt_w1d_ecc_mul", sym("pz"), sym("tf"), sym("tg"), 0, sym("tp")],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("flags"), 1], 0],
                    [sym("call-void"), "rt_w1d_ecc_mul", sym("pt"), sym("te"), sym("th"), 0, sym("tp")]
                ],
                [sym("memset"), sym("st"), 0, 384]
            ]
        ]
    ]

# Constant-time safegcd scalar inversion mod P-256 group order N (op 14).
# local
def xa_air_rt_w1d_ecc_inv():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_inv_n",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("st"), sym("ptr"), [sym("alloca"), 400]],
                    [sym("fp"), sym("ptr"), sym("st")],
                    [sym("gp"), sym("ptr"), [sym("ptr+"), sym("st"), 80]],
                    [sym("dv"), sym("ptr"), [sym("ptr+"), sym("st"), 160]],
                    [sym("ev"), sym("ptr"), [sym("ptr+"), sym("st"), 240]],
                    [sym("mp"), sym("ptr"), [sym("ptr+"), sym("st"), 320]],
                    [sym("src"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("dst"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("mask"), sym("i64"), 67108863],
                    [sym("delta"), sym("i64"), 1],
                    [sym("k"), sym("i64"), 0]
                ],
                [sym("memset"), sym("st"), 0, 400],
                [sym("store"), sym("i64"), sym("mp"), 0, 6497617],
                [sym("store"), sym("i64"), sym("mp"), 8, 41070783],
                [sym("store"), sym("i64"), sym("mp"), 16, 32001851],
                [sym("store"), sym("i64"), sym("mp"), 24, 45522014],
                [sym("store"), sym("i64"), sym("mp"), 32, 62711546],
                [sym("store"), sym("i64"), sym("mp"), 40, sym("mask")],
                [sym("store"), sym("i64"), sym("mp"), 48, sym("mask")],
                [sym("store"), sym("i64"), sym("mp"), 56, 1023],
                [sym("store"), sym("i64"), sym("mp"), 64, 67043328],
                [sym("store"), sym("i64"), sym("mp"), 72, 4194303],
                [sym("memcpy"), sym("fp"), sym("mp"), 80],
                [sym("store"), sym("i64"), sym("ev"), 0, 1],
                [
                    sym("let"),
                    [[sym("j"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), 5],
                        [
                            sym("let"),
                            [
                                [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("src"), [sym("shl"), sym("j"), 3]]],
                                [sym("o"), sym("i64"), [sym("shl"), sym("j"), 4]]
                            ],
                            [sym("store"), sym("i64"), sym("gp"), sym("o"), [sym("and"), sym("w"), sym("mask")]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("gp"),
                                [sym("+"), sym("o"), 8],
                                [sym("and"), [sym("shr"), sym("w"), 26], sym("mask")]
                            ]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("k"), 23],
                    [
                        sym("let"),
                        [
                            [sym("f0"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), 0]],
                            [sym("g0"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), 0]],
                            [sym("u"), sym("i64"), 1],
                            [sym("v"), sym("i64"), 0],
                            [sym("q"), sym("i64"), 0],
                            [sym("r"), sym("i64"), 1],
                            [sym("i"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("i"), 26],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("x"),
                                        sym("i64"),
                                        [
                                            sym("and"),
                                            [sym("sar"), [sym("-"), 0, sym("delta")], 63],
                                            [sym("-"), 0, [sym("and"), sym("g0"), 1]]
                                        ]
                                    ],
                                    [
                                        sym("nf"),
                                        sym("i64"),
                                        [sym("xor"), sym("f0"), [sym("and"), sym("x"), [sym("xor"), sym("f0"), sym("g0")]]]
                                    ],
                                    [
                                        sym("ng"),
                                        sym("i64"),
                                        [sym("xor"), sym("g0"), [sym("and"), sym("x"), [sym("xor"), sym("g0"), [sym("-"), 0, sym("f0")]]]]
                                    ],
                                    [
                                        sym("nu"),
                                        sym("i64"),
                                        [sym("xor"), sym("u"), [sym("and"), sym("x"), [sym("xor"), sym("u"), sym("q")]]]
                                    ],
                                    [
                                        sym("nv"),
                                        sym("i64"),
                                        [sym("xor"), sym("v"), [sym("and"), sym("x"), [sym("xor"), sym("v"), sym("r")]]]
                                    ],
                                    [
                                        sym("nq"),
                                        sym("i64"),
                                        [sym("xor"), sym("q"), [sym("and"), sym("x"), [sym("xor"), sym("q"), [sym("-"), 0, sym("u")]]]]
                                    ],
                                    [
                                        sym("nr"),
                                        sym("i64"),
                                        [sym("xor"), sym("r"), [sym("and"), sym("x"), [sym("xor"), sym("r"), [sym("-"), 0, sym("v")]]]]
                                    ],
                                    [sym("c"), sym("i64"), [sym("-"), 0, [sym("and"), sym("ng"), 1]]]
                                ],
                                [
                                    sym("set!"),
                                    sym("delta"),
                                    [
                                        sym("+"),
                                        [
                                            sym("xor"),
                                            sym("delta"),
                                            [sym("and"), sym("x"), [sym("xor"), sym("delta"), [sym("-"), 0, sym("delta")]]]
                                        ],
                                        2
                                    ]
                                ],
                                [sym("set!"), sym("f0"), sym("nf")],
                                [sym("set!"), sym("g0"), [sym("sar"), [sym("+"), sym("ng"), [sym("and"), sym("nf"), sym("c")]], 1]],
                                [sym("set!"), sym("u"), [sym("shl"), sym("nu"), 1]],
                                [sym("set!"), sym("v"), [sym("shl"), sym("nv"), 1]],
                                [sym("set!"), sym("q"), [sym("+"), sym("nq"), [sym("and"), sym("nu"), sym("c")]]],
                                [sym("set!"), sym("r"), [sym("+"), sym("nr"), [sym("and"), sym("nv"), sym("c")]]]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("cf"),
                                    sym("i64"),
                                    [
                                        sym("sar"),
                                        [
                                            sym("+"),
                                            [sym("*"), sym("u"), [sym("load"), sym("i64"), sym("fp"), 0]],
                                            [sym("*"), sym("v"), [sym("load"), sym("i64"), sym("gp"), 0]]
                                        ],
                                        26
                                    ]
                                ],
                                [
                                    sym("cg"),
                                    sym("i64"),
                                    [
                                        sym("sar"),
                                        [
                                            sym("+"),
                                            [sym("*"), sym("q"), [sym("load"), sym("i64"), sym("fp"), 0]],
                                            [sym("*"), sym("r"), [sym("load"), sym("i64"), sym("gp"), 0]]
                                        ],
                                        26
                                    ]
                                ],
                                [sym("j"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("j"), 9],
                                [
                                    sym("let*"),
                                    [
                                        [sym("o"), sym("i64"), [sym("shl"), sym("j"), 3]],
                                        [sym("o1"), sym("i64"), [sym("+"), sym("o"), 8]],
                                        [sym("fj"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), sym("o1")]],
                                        [sym("gj"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), sym("o1")]],
                                        [
                                            sym("af"),
                                            sym("i64"),
                                            [sym("+"), [sym("+"), [sym("*"), sym("u"), sym("fj")], [sym("*"), sym("v"), sym("gj")]], sym("cf")]
                                        ],
                                        [
                                            sym("ag"),
                                            sym("i64"),
                                            [sym("+"), [sym("+"), [sym("*"), sym("q"), sym("fj")], [sym("*"), sym("r"), sym("gj")]], sym("cg")]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), sym("fp"), sym("o"), [sym("and"), sym("af"), sym("mask")]],
                                    [sym("store"), sym("i64"), sym("gp"), sym("o"), [sym("and"), sym("ag"), sym("mask")]],
                                    [sym("set!"), sym("cf"), [sym("sar"), sym("af"), 26]],
                                    [sym("set!"), sym("cg"), [sym("sar"), sym("ag"), 26]]
                                ],
                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                            ],
                            [sym("store"), sym("i64"), sym("fp"), 72, sym("cf")],
                            [sym("store"), sym("i64"), sym("gp"), 72, sym("cg")]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("sd"), sym("i64"), [sym("sar"), [sym("load"), sym("i64"), sym("dv"), 72], 63]],
                                [sym("se"), sym("i64"), [sym("sar"), [sym("load"), sym("i64"), sym("ev"), 72], 63]],
                                [sym("d0"), sym("i64"), [sym("load"), sym("i64"), sym("dv"), 0]],
                                [sym("e0"), sym("i64"), [sym("load"), sym("i64"), sym("ev"), 0]],
                                [
                                    sym("md0"),
                                    sym("i64"),
                                    [sym("+"), [sym("and"), sym("u"), sym("sd")], [sym("and"), sym("v"), sym("se")]]
                                ],
                                [
                                    sym("me0"),
                                    sym("i64"),
                                    [sym("+"), [sym("and"), sym("q"), sym("sd")], [sym("and"), sym("r"), sym("se")]]
                                ],
                                [
                                    sym("ud0"),
                                    sym("i64"),
                                    [sym("+"), [sym("*"), sym("u"), sym("d0")], [sym("*"), sym("v"), sym("e0")]]
                                ],
                                [
                                    sym("qd0"),
                                    sym("i64"),
                                    [sym("+"), [sym("*"), sym("q"), sym("d0")], [sym("*"), sym("r"), sym("e0")]]
                                ],
                                [
                                    sym("md"),
                                    sym("i64"),
                                    [
                                        sym("-"),
                                        sym("md0"),
                                        [
                                            sym("and"),
                                            [sym("+"), [sym("*"), 33506225, [sym("and"), sym("ud0"), sym("mask")]], sym("md0")],
                                            sym("mask")
                                        ]
                                    ]
                                ],
                                [
                                    sym("me"),
                                    sym("i64"),
                                    [
                                        sym("-"),
                                        sym("me0"),
                                        [
                                            sym("and"),
                                            [sym("+"), [sym("*"), 33506225, [sym("and"), sym("qd0"), sym("mask")]], sym("me0")],
                                            sym("mask")
                                        ]
                                    ]
                                ],
                                [sym("cd"), sym("i64"), [sym("sar"), [sym("+"), sym("ud0"), [sym("*"), sym("md"), 6497617]], 26]],
                                [sym("ce"), sym("i64"), [sym("sar"), [sym("+"), sym("qd0"), [sym("*"), sym("me"), 6497617]], 26]],
                                [sym("j"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("j"), 9],
                                [
                                    sym("let*"),
                                    [
                                        [sym("o"), sym("i64"), [sym("shl"), sym("j"), 3]],
                                        [sym("o1"), sym("i64"), [sym("+"), sym("o"), 8]],
                                        [sym("dj"), sym("i64"), [sym("load"), sym("i64"), sym("dv"), sym("o1")]],
                                        [sym("ej"), sym("i64"), [sym("load"), sym("i64"), sym("ev"), sym("o1")]],
                                        [sym("mj"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), sym("o1")]],
                                        [
                                            sym("ad"),
                                            sym("i64"),
                                            [
                                                sym("+"),
                                                [sym("+"), [sym("*"), sym("u"), sym("dj")], [sym("*"), sym("v"), sym("ej")]],
                                                [sym("+"), [sym("*"), sym("md"), sym("mj")], sym("cd")]
                                            ]
                                        ],
                                        [
                                            sym("ae"),
                                            sym("i64"),
                                            [
                                                sym("+"),
                                                [sym("+"), [sym("*"), sym("q"), sym("dj")], [sym("*"), sym("r"), sym("ej")]],
                                                [sym("+"), [sym("*"), sym("me"), sym("mj")], sym("ce")]
                                            ]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), sym("dv"), sym("o"), [sym("and"), sym("ad"), sym("mask")]],
                                    [sym("store"), sym("i64"), sym("ev"), sym("o"), [sym("and"), sym("ae"), sym("mask")]],
                                    [sym("set!"), sym("cd"), [sym("sar"), sym("ad"), 26]],
                                    [sym("set!"), sym("ce"), [sym("sar"), sym("ae"), 26]]
                                ],
                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                            ],
                            [sym("store"), sym("i64"), sym("dv"), 72, sym("cd")],
                            [sym("store"), sym("i64"), sym("ev"), 72, sym("ce")]
                        ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ],
                [
                    sym("let"),
                    [
                        [sym("sf"), sym("i64"), [sym("sar"), [sym("load"), sym("i64"), sym("fp"), 72], 63]],
                        [sym("pass"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("pass"), 3],
                        [
                            sym("let"),
                            [
                                [
                                    sym("m"),
                                    sym("i64"),
                                    [
                                        sym("select"),
                                        [sym("=="), sym("pass"), 1],
                                        sym("sf"),
                                        [sym("sar"), [sym("load"), sym("i64"), sym("dv"), 72], 63]
                                    ]
                                ],
                                [sym("c"), sym("i64"), 0],
                                [sym("j"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("j"), 10],
                                [
                                    sym("let*"),
                                    [
                                        [sym("o"), sym("i64"), [sym("shl"), sym("j"), 3]],
                                        [sym("dj"), sym("i64"), [sym("load"), sym("i64"), sym("dv"), sym("o")]],
                                        [
                                            sym("tv"),
                                            sym("i64"),
                                            [
                                                sym("+"),
                                                sym("c"),
                                                [
                                                    sym("select"),
                                                    [sym("=="), sym("pass"), 1],
                                                    [sym("-"), [sym("xor"), sym("dj"), sym("m")], sym("m")],
                                                    [sym("+"), sym("dj"), [sym("and"), [sym("load"), sym("i64"), sym("mp"), sym("o")], sym("m")]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("dv"),
                                        sym("o"),
                                        [sym("select"), [sym("=="), sym("j"), 9], sym("tv"), [sym("and"), sym("tv"), sym("mask")]]
                                    ],
                                    [sym("set!"), sym("c"), [sym("sar"), sym("tv"), 26]]
                                ],
                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                            ]
                        ],
                        [sym("set!"), sym("pass"), [sym("+"), sym("pass"), 1]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("j"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), 5],
                        [
                            sym("let"),
                            [[sym("o"), sym("i64"), [sym("shl"), sym("j"), 4]]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("dst"),
                                [sym("shl"), sym("j"), 3],
                                [
                                    sym("or"),
                                    [sym("load"), sym("i64"), sym("dv"), sym("o")],
                                    [sym("shl"), [sym("load"), sym("i64"), sym("dv"), [sym("+"), sym("o"), 8]], 26]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                    ]
                ],
                [sym("memset"), sym("st"), 0, 400]
            ]
        ]
    ]

# Public-data binary extended GCD mod P-256 order N (op 14, f = 0; verify only).
# local
def xa_air_rt_w1d_ecc_inv_pub():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_halve_n",
            [[sym("p"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("x0"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0]],
                    [sym("x1"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 8]],
                    [sym("x2"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 16]],
                    [sym("x3"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 24]],
                    [sym("odd"), sym("i64"), [sym("and"), sym("x0"), 1]],
                    [sym("r0"), sym("i64"), [sym("or"), [sym("shr"), sym("x0"), 1], [sym("shl"), sym("x1"), 63]]],
                    [sym("r1"), sym("i64"), [sym("or"), [sym("shr"), sym("x1"), 1], [sym("shl"), sym("x2"), 63]]],
                    [sym("r2"), sym("i64"), [sym("or"), [sym("shr"), sym("x2"), 1], [sym("shl"), sym("x3"), 63]]],
                    [sym("r3"), sym("i64"), [sym("shr"), sym("x3"), 1]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("odd"), 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("t0"),
                                sym("i64"),
                                [sym("+"), sym("r0"), [sym("or"), [sym("shl"), 2044519777, 32], 2117178025]]
                            ],
                            [sym("c0"), sym("i64"), [sym("select"), [sym("u<"), sym("t0"), sym("r0")], 1, 0]],
                            [
                                sym("t1a"),
                                sym("i64"),
                                [sym("+"), sym("r1"), [sym("or"), [sym("shl"), 3732110678, 32], 3549155138]]
                            ],
                            [sym("t1"), sym("i64"), [sym("+"), sym("t1a"), sym("c0")]],
                            [
                                sym("c1"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [sym("select"), [sym("u<"), sym("t1a"), sym("r1")], 1, 0],
                                    [sym("select"), [sym("u<"), sym("t1"), sym("c0")], 1, 0]
                                ]
                            ],
                            [sym("t2a"), sym("i64"), [sym("+"), sym("r2"), [sym("shr"), -1, 1]]],
                            [sym("t2"), sym("i64"), [sym("+"), sym("t2a"), sym("c1")]],
                            [
                                sym("c2"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [sym("select"), [sym("u<"), sym("t2a"), sym("r2")], 1, 0],
                                    [sym("select"), [sym("u<"), sym("t2"), sym("c1")], 1, 0]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("r0"), sym("t0")],
                        [sym("set!"), sym("r1"), sym("t1")],
                        [sym("set!"), sym("r2"), sym("t2")],
                        [
                            sym("set!"),
                            sym("r3"),
                            [sym("+"), [sym("+"), sym("r3"), [sym("or"), [sym("shl"), 2147483647, 32], 2147483648]], sym("c2")]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), sym("p"), 0, sym("r0")],
                [sym("store"), sym("i64"), sym("p"), 8, sym("r1")],
                [sym("store"), sym("i64"), sym("p"), 16, sym("r2")],
                [sym("store"), sym("i64"), sym("p"), 24, sym("r3")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_sub_n",
            [[sym("a"), sym("ptr")], [sym("b"), sym("ptr")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("a0"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 0]],
                    [sym("a1"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 8]],
                    [sym("a2"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 16]],
                    [sym("a3"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 24]],
                    [sym("b0"), sym("i64"), [sym("load"), sym("i64"), sym("b"), 0]],
                    [sym("b1"), sym("i64"), [sym("load"), sym("i64"), sym("b"), 8]],
                    [sym("b2"), sym("i64"), [sym("load"), sym("i64"), sym("b"), 16]],
                    [sym("b3"), sym("i64"), [sym("load"), sym("i64"), sym("b"), 24]],
                    [sym("e0"), sym("i64"), [sym("select"), [sym("u<"), sym("a0"), sym("b0")], 1, 0]],
                    [sym("r0"), sym("i64"), [sym("-"), sym("a0"), sym("b0")]],
                    [sym("r1a"), sym("i64"), [sym("-"), sym("a1"), sym("b1")]],
                    [
                        sym("e1"),
                        sym("i64"),
                        [
                            sym("or"),
                            [sym("select"), [sym("u<"), sym("a1"), sym("b1")], 1, 0],
                            [sym("select"), [sym("u<"), sym("r1a"), sym("e0")], 1, 0]
                        ]
                    ],
                    [sym("r1"), sym("i64"), [sym("-"), sym("r1a"), sym("e0")]],
                    [sym("r2a"), sym("i64"), [sym("-"), sym("a2"), sym("b2")]],
                    [
                        sym("e2"),
                        sym("i64"),
                        [
                            sym("or"),
                            [sym("select"), [sym("u<"), sym("a2"), sym("b2")], 1, 0],
                            [sym("select"), [sym("u<"), sym("r2a"), sym("e1")], 1, 0]
                        ]
                    ],
                    [sym("r2"), sym("i64"), [sym("-"), sym("r2a"), sym("e1")]],
                    [sym("r3a"), sym("i64"), [sym("-"), sym("a3"), sym("b3")]],
                    [
                        sym("e3"),
                        sym("i64"),
                        [
                            sym("or"),
                            [sym("select"), [sym("u<"), sym("a3"), sym("b3")], 1, 0],
                            [sym("select"), [sym("u<"), sym("r3a"), sym("e2")], 1, 0]
                        ]
                    ],
                    [sym("r3"), sym("i64"), [sym("-"), sym("r3a"), sym("e2")]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("e3"), 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("t0"),
                                sym("i64"),
                                [sym("+"), sym("r0"), [sym("or"), [sym("shl"), 4089039554, 32], 4234356049]]
                            ],
                            [sym("c0"), sym("i64"), [sym("select"), [sym("u<"), sym("t0"), sym("r0")], 1, 0]],
                            [
                                sym("t1a"),
                                sym("i64"),
                                [sym("+"), sym("r1"), [sym("or"), [sym("shl"), 3169254061, 32], 2803342980]]
                            ],
                            [sym("t1"), sym("i64"), [sym("+"), sym("t1a"), sym("c0")]],
                            [
                                sym("c1"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [sym("select"), [sym("u<"), sym("t1a"), sym("r1")], 1, 0],
                                    [sym("select"), [sym("u<"), sym("t1"), sym("c0")], 1, 0]
                                ]
                            ],
                            [sym("t2a"), sym("i64"), [sym("+"), sym("r2"), -1]],
                            [sym("t2"), sym("i64"), [sym("+"), sym("t2a"), sym("c1")]],
                            [
                                sym("c2"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [sym("select"), [sym("u<"), sym("t2a"), sym("r2")], 1, 0],
                                    [sym("select"), [sym("u<"), sym("t2"), sym("c1")], 1, 0]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("r0"), sym("t0")],
                        [sym("set!"), sym("r1"), sym("t1")],
                        [sym("set!"), sym("r2"), sym("t2")],
                        [sym("set!"), sym("r3"), [sym("+"), [sym("+"), sym("r3"), -4294967296], sym("c2")]]
                    ]
                ],
                [sym("store"), sym("i64"), sym("a"), 0, sym("r0")],
                [sym("store"), sym("i64"), sym("a"), 8, sym("r1")],
                [sym("store"), sym("i64"), sym("a"), 16, sym("r2")],
                [sym("store"), sym("i64"), sym("a"), 24, sym("r3")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_inv_n_pub",
            [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("xy"), sym("ptr"), [sym("alloca"), 64]],
                    [sym("xp"), sym("ptr"), sym("xy")],
                    [sym("yp"), sym("ptr"), [sym("ptr+"), sym("xy"), 32]],
                    [sym("s"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
                    [sym("dst"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
                    [sym("a0"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 0]],
                    [sym("a1"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 8]],
                    [sym("a2"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 16]],
                    [sym("a3"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 24]],
                    [sym("a4"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 32]],
                    [sym("u0"), sym("i64"), [sym("or"), sym("a0"), [sym("shl"), sym("a1"), 52]]],
                    [sym("u1"), sym("i64"), [sym("or"), [sym("shr"), sym("a1"), 12], [sym("shl"), sym("a2"), 40]]],
                    [sym("u2"), sym("i64"), [sym("or"), [sym("shr"), sym("a2"), 24], [sym("shl"), sym("a3"), 28]]],
                    [sym("u3"), sym("i64"), [sym("or"), [sym("shr"), sym("a3"), 36], [sym("shl"), sym("a4"), 16]]],
                    [sym("v0"), sym("i64"), [sym("or"), [sym("shl"), 4089039554, 32], 4234356049]],
                    [sym("v1"), sym("i64"), [sym("or"), [sym("shl"), 3169254061, 32], 2803342980]],
                    [sym("v2"), sym("i64"), -1],
                    [sym("v3"), sym("i64"), -4294967296]
                ],
                [sym("memset"), sym("xy"), 0, 64],
                [sym("store"), sym("i64"), sym("xp"), 0, 1],
                [
                    sym("if"),
                    [sym("!="), [sym("or"), sym("u0"), [sym("or"), sym("u1"), [sym("or"), sym("u2"), sym("u3")]]], 0],
                    [
                        sym("while"),
                        [
                            sym("and"),
                            [
                                sym("and"),
                                [sym("!="), [sym("or"), sym("u0"), [sym("or"), sym("u1"), [sym("or"), sym("u2"), sym("u3")]]], 0],
                                [sym("!="), [sym("or"), sym("v0"), [sym("or"), sym("v1"), [sym("or"), sym("v2"), sym("v3")]]], 0]
                            ],
                            [
                                sym("and"),
                                [
                                    sym("or"),
                                    [sym("!="), sym("u0"), 1],
                                    [sym("!="), [sym("or"), sym("u1"), [sym("or"), sym("u2"), sym("u3")]], 0]
                                ],
                                [
                                    sym("or"),
                                    [sym("!="), sym("v0"), 1],
                                    [sym("!="), [sym("or"), sym("v1"), [sym("or"), sym("v2"), sym("v3")]], 0]
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [
                                sym("and"),
                                [sym("=="), [sym("and"), sym("u0"), 1], 0],
                                [sym("!="), [sym("or"), sym("u0"), [sym("or"), sym("u1"), [sym("or"), sym("u2"), sym("u3")]]], 0]
                            ],
                            [sym("set!"), sym("u0"), [sym("or"), [sym("shr"), sym("u0"), 1], [sym("shl"), sym("u1"), 63]]],
                            [sym("set!"), sym("u1"), [sym("or"), [sym("shr"), sym("u1"), 1], [sym("shl"), sym("u2"), 63]]],
                            [sym("set!"), sym("u2"), [sym("or"), [sym("shr"), sym("u2"), 1], [sym("shl"), sym("u3"), 63]]],
                            [sym("set!"), sym("u3"), [sym("shr"), sym("u3"), 1]],
                            [sym("call-void"), "rt_w1d_ecc_halve_n", sym("xp")]
                        ],
                        [
                            sym("while"),
                            [
                                sym("and"),
                                [sym("=="), [sym("and"), sym("v0"), 1], 0],
                                [sym("!="), [sym("or"), sym("v0"), [sym("or"), sym("v1"), [sym("or"), sym("v2"), sym("v3")]]], 0]
                            ],
                            [sym("set!"), sym("v0"), [sym("or"), [sym("shr"), sym("v0"), 1], [sym("shl"), sym("v1"), 63]]],
                            [sym("set!"), sym("v1"), [sym("or"), [sym("shr"), sym("v1"), 1], [sym("shl"), sym("v2"), 63]]],
                            [sym("set!"), sym("v2"), [sym("or"), [sym("shr"), sym("v2"), 1], [sym("shl"), sym("v3"), 63]]],
                            [sym("set!"), sym("v3"), [sym("shr"), sym("v3"), 1]],
                            [sym("call-void"), "rt_w1d_ecc_halve_n", sym("yp")]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ge"),
                                    sym("i64"),
                                    [
                                        sym("select"),
                                        [sym("!="), sym("u3"), sym("v3")],
                                        [sym("select"), [sym("u>"), sym("u3"), sym("v3")], 1, 0],
                                        [
                                            sym("select"),
                                            [sym("!="), sym("u2"), sym("v2")],
                                            [sym("select"), [sym("u>"), sym("u2"), sym("v2")], 1, 0],
                                            [
                                                sym("select"),
                                                [sym("!="), sym("u1"), sym("v1")],
                                                [sym("select"), [sym("u>"), sym("u1"), sym("v1")], 1, 0],
                                                [sym("select"), [sym("u>="), sym("u0"), sym("v0")], 1, 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("ge"), 0],
                                [
                                    sym("let*"),
                                    [
                                        [sym("b0"), sym("i64"), [sym("select"), [sym("u<"), sym("u0"), sym("v0")], 1, 0]],
                                        [sym("d0"), sym("i64"), [sym("-"), sym("u0"), sym("v0")]],
                                        [sym("d1a"), sym("i64"), [sym("-"), sym("u1"), sym("v1")]],
                                        [
                                            sym("b1"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [sym("select"), [sym("u<"), sym("u1"), sym("v1")], 1, 0],
                                                [sym("select"), [sym("u<"), sym("d1a"), sym("b0")], 1, 0]
                                            ]
                                        ],
                                        [sym("d1"), sym("i64"), [sym("-"), sym("d1a"), sym("b0")]],
                                        [sym("d2a"), sym("i64"), [sym("-"), sym("u2"), sym("v2")]],
                                        [
                                            sym("b2"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [sym("select"), [sym("u<"), sym("u2"), sym("v2")], 1, 0],
                                                [sym("select"), [sym("u<"), sym("d2a"), sym("b1")], 1, 0]
                                            ]
                                        ],
                                        [sym("d2"), sym("i64"), [sym("-"), sym("d2a"), sym("b1")]]
                                    ],
                                    [sym("set!"), sym("u0"), sym("d0")],
                                    [sym("set!"), sym("u1"), sym("d1")],
                                    [sym("set!"), sym("u2"), sym("d2")],
                                    [sym("set!"), sym("u3"), [sym("-"), [sym("-"), sym("u3"), sym("v3")], sym("b2")]],
                                    [sym("call-void"), "rt_w1d_ecc_sub_n", sym("xp"), sym("yp")]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("b0"), sym("i64"), [sym("select"), [sym("u<"), sym("v0"), sym("u0")], 1, 0]],
                                        [sym("d0"), sym("i64"), [sym("-"), sym("v0"), sym("u0")]],
                                        [sym("d1a"), sym("i64"), [sym("-"), sym("v1"), sym("u1")]],
                                        [
                                            sym("b1"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [sym("select"), [sym("u<"), sym("v1"), sym("u1")], 1, 0],
                                                [sym("select"), [sym("u<"), sym("d1a"), sym("b0")], 1, 0]
                                            ]
                                        ],
                                        [sym("d1"), sym("i64"), [sym("-"), sym("d1a"), sym("b0")]],
                                        [sym("d2a"), sym("i64"), [sym("-"), sym("v2"), sym("u2")]],
                                        [
                                            sym("b2"),
                                            sym("i64"),
                                            [
                                                sym("or"),
                                                [sym("select"), [sym("u<"), sym("v2"), sym("u2")], 1, 0],
                                                [sym("select"), [sym("u<"), sym("d2a"), sym("b1")], 1, 0]
                                            ]
                                        ],
                                        [sym("d2"), sym("i64"), [sym("-"), sym("d2a"), sym("b1")]]
                                    ],
                                    [sym("set!"), sym("v0"), sym("d0")],
                                    [sym("set!"), sym("v1"), sym("d1")],
                                    [sym("set!"), sym("v2"), sym("d2")],
                                    [sym("set!"), sym("v3"), [sym("-"), [sym("-"), sym("v3"), sym("u3")], sym("b2")]],
                                    [sym("call-void"), "rt_w1d_ecc_sub_n", sym("yp"), sym("xp")]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("rp"),
                            sym("ptr"),
                            [
                                sym("select"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("u0"), 1],
                                    [sym("=="), [sym("or"), sym("u1"), [sym("or"), sym("u2"), sym("u3")]], 0]
                                ],
                                sym("xp"),
                                sym("yp")
                            ]
                        ],
                        [sym("r0"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 0]],
                        [sym("r1"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 8]],
                        [sym("r2"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 16]],
                        [sym("r3"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 24]],
                        [sym("m52"), sym("i64"), 4503599627370495]
                    ],
                    [sym("store"), sym("i64"), sym("dst"), 0, [sym("and"), sym("r0"), sym("m52")]],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("dst"),
                        8,
                        [sym("and"), [sym("or"), [sym("shr"), sym("r0"), 52], [sym("shl"), sym("r1"), 12]], sym("m52")]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("dst"),
                        16,
                        [sym("and"), [sym("or"), [sym("shr"), sym("r1"), 40], [sym("shl"), sym("r2"), 24]], sym("m52")]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("dst"),
                        24,
                        [sym("and"), [sym("or"), [sym("shr"), sym("r2"), 28], [sym("shl"), sym("r3"), 36]], sym("m52")]
                    ],
                    [sym("store"), sym("i64"), sym("dst"), 32, [sym("shr"), sym("r3"), 16]]
                ]
            ]
        ]
    ]

# Public-data P-256 and Ed25519 double-scalar Straus loops (op 15).
# local
def xa_air_rt_w1d_ecc_straus():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_wnaf52",
            [[sym("out"), sym("ptr")], [sym("lp"), sym("ptr")], [sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("l0"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 0]],
                    [sym("l1"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 8]],
                    [sym("l2"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 16]],
                    [sym("l3"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 24]],
                    [sym("l4"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 32]],
                    [sym("m52"), sym("i64"), 4503599627370495],
                    [sym("full"), sym("i64"), [sym("shl"), 1, sym("w")]],
                    [sym("half"), sym("i64"), [sym("shl"), 1, [sym("-"), sym("w"), 1]]],
                    [sym("mask"), sym("i64"), [sym("-"), [sym("shl"), 1, sym("w")], 1]],
                    [sym("i"), sym("i64"), 0]
                ],
                [sym("memset"), sym("out"), 0, 2064],
                [
                    sym("while"),
                    [
                        sym("and"),
                        [sym("<="), sym("i"), 256],
                        [
                            sym("!="),
                            [
                                sym("or"),
                                [sym("or"), sym("l0"), sym("l1")],
                                [sym("or"), sym("l2"), [sym("or"), sym("l3"), sym("l4")]]
                            ],
                            0
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("l0"), 1], 0],
                        [
                            sym("let"),
                            [[sym("u"), sym("i64"), [sym("and"), sym("l0"), sym("mask")]]],
                            [
                                sym("if"),
                                [sym(">="), sym("u"), sym("half")],
                                [
                                    sym("let*"),
                                    [
                                        [sym("t0"), sym("i64"), [sym("+"), sym("l0"), [sym("-"), sym("full"), sym("u")]]],
                                        [sym("c0"), sym("i64"), [sym("shr"), sym("t0"), 52]],
                                        [sym("t1"), sym("i64"), [sym("+"), sym("l1"), sym("c0")]],
                                        [sym("c1"), sym("i64"), [sym("shr"), sym("t1"), 52]],
                                        [sym("t2"), sym("i64"), [sym("+"), sym("l2"), sym("c1")]],
                                        [sym("c2"), sym("i64"), [sym("shr"), sym("t2"), 52]],
                                        [sym("t3"), sym("i64"), [sym("+"), sym("l3"), sym("c2")]],
                                        [sym("c3"), sym("i64"), [sym("shr"), sym("t3"), 52]]
                                    ],
                                    [sym("store"), sym("i64"), sym("out"), [sym("shl"), sym("i"), 3], [sym("-"), sym("u"), sym("full")]],
                                    [sym("set!"), sym("l0"), [sym("and"), sym("t0"), sym("m52")]],
                                    [sym("set!"), sym("l1"), [sym("and"), sym("t1"), sym("m52")]],
                                    [sym("set!"), sym("l2"), [sym("and"), sym("t2"), sym("m52")]],
                                    [sym("set!"), sym("l3"), [sym("and"), sym("t3"), sym("m52")]],
                                    [sym("set!"), sym("l4"), [sym("+"), sym("l4"), sym("c3")]]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("out"), [sym("shl"), sym("i"), 3], sym("u")],
                                    [sym("set!"), sym("l0"), [sym("-"), sym("l0"), sym("u")]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("set!"),
                        sym("l0"),
                        [sym("or"), [sym("shr"), sym("l0"), 1], [sym("shl"), [sym("and"), sym("l1"), 1], 51]]
                    ],
                    [
                        sym("set!"),
                        sym("l1"),
                        [sym("or"), [sym("shr"), sym("l1"), 1], [sym("shl"), [sym("and"), sym("l2"), 1], 51]]
                    ],
                    [
                        sym("set!"),
                        sym("l2"),
                        [sym("or"), [sym("shr"), sym("l2"), 1], [sym("shl"), [sym("and"), sym("l3"), 1], 51]]
                    ],
                    [
                        sym("set!"),
                        sym("l3"),
                        [sym("or"), [sym("shr"), sym("l3"), 1], [sym("shl"), [sym("and"), sym("l4"), 1], 51]]
                    ],
                    [sym("set!"), sym("l4"), [sym("shr"), sym("l4"), 1]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p256_set",
            [
                [sym("sb"), sym("i64")],
                [sym("qp"), sym("i64")],
                [sym("neg"), sym("i64")],
                [sym("z0"), sym("i64")],
                [sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("memcpy"), [sym("i64->ptr"), sym("sb")], [sym("i64->ptr"), sym("qp")], 64],
            [
                sym("if"),
                [sym("!="), sym("neg"), 0],
                [
                    sym("if"),
                    [sym("!="), sym("hw"), 0],
                    [
                        sym("call-void"),
                        "rt_p256_sub_hw",
                        [sym("+"), sym("sb"), 32],
                        sym("z0"),
                        [sym("+"), sym("sb"), 32]
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_ecc_sub",
                        [sym("+"), sym("sb"), 32],
                        sym("z0"),
                        [sym("+"), sym("sb"), 32],
                        1
                    ]
                ]
            ],
            [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("sb"), 64]],
                [sym("i64->ptr"), [sym("+"), sym("sb"), 672]],
                32
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_p256_straus",
            [
                [sym("sb"), sym("i64")],
                [sym("gp"), sym("i64")],
                [sym("u2p"), sym("i64")],
                [sym("u1p"), sym("i64")],
                [sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("wq"), sym("ptr"), [sym("alloca"), 2064]],
                    [sym("wg"), sym("ptr"), [sym("alloca"), 2064]],
                    [sym("z0"), sym("ptr"), [sym("alloca"), 32]],
                    [sym("z0i"), sym("i64"), [sym("ptr->i64"), sym("z0")]],
                    [sym("stf"), sym("i64"), [sym("+"), sym("sb"), 320]],
                    [sym("inf"), sym("i64"), 1],
                    [sym("drun"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 256]
                ],
                [sym("call-void"), "rt_w1d_ecc_wnaf52", sym("wq"), [sym("i64->ptr"), sym("u2p")], 5],
                [sym("call-void"), "rt_w1d_ecc_wnaf52", sym("wg"), [sym("i64->ptr"), sym("u1p")], 8],
                [sym("memset"), sym("z0"), 0, 32],
                [
                    sym("while"),
                    [sym(">="), sym("i"), 0],
                    [
                        sym("let"),
                        [
                            [sym("dq"), sym("i64"), [sym("load"), sym("i64"), sym("wq"), [sym("shl"), sym("i"), 3]]],
                            [sym("dg"), sym("i64"), [sym("load"), sym("i64"), sym("wg"), [sym("shl"), sym("i"), 3]]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("dq"), 0], [sym("=="), sym("dg"), 0]],
                            [sym("if"), [sym("=="), sym("inf"), 0], [sym("set!"), sym("drun"), [sym("+"), sym("drun"), 1]]],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("inf"), 0],
                                    [
                                        sym("let"),
                                        [[sym("dn"), sym("i64"), [sym("+"), sym("drun"), 1]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("hw"), 0],
                                            [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), sym("dn")],
                                            [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), sym("dn")]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("drun"), 0],
                                [
                                    sym("if"),
                                    [sym("!="), sym("dq"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("neg"), sym("i64"), [sym("select"), [sym("<"), sym("dq"), 0], 1, 0]],
                                            [
                                                sym("idx"),
                                                sym("i64"),
                                                [
                                                    sym("and"),
                                                    [sym("shr"), [sym("select"), [sym("<"), sym("dq"), 0], [sym("-"), 0, sym("dq")], sym("dq")], 1],
                                                    7
                                                ]
                                            ],
                                            [
                                                sym("qp"),
                                                sym("i64"),
                                                [sym("+"), sym("sb"), [sym("shl"), [sym("+"), 100, [sym("*"), 12, sym("idx")]], 3]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("inf"), 0],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_w1d_ecc_p256_set", sym("sb"), sym("qp"), sym("neg"), sym("z0i"), sym("hw")],
                                                [sym("set!"), sym("inf"), 0]
                                            ],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("hw"), 0],
                                                    [sym("call-void"), "rt_p256_madd_hw", sym("sb"), sym("qp"), sym("neg"), sym("stf")],
                                                    [sym("call-void"), "rt_w1d_ecc_p256_madd_sw", sym("sb"), sym("qp"), sym("neg"), sym("stf")]
                                                ],
                                                [
                                                    sym("let"),
                                                    [[sym("s"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stf")], 0]]],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), [sym("and"), sym("s"), 1], 0],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("s"), 3],
                                                            [
                                                                sym("progn"),
                                                                [sym("call-void"), "rt_w1d_ecc_p256_set", sym("sb"), sym("qp"), sym("neg"), sym("z0i"), sym("hw")],
                                                                [
                                                                    sym("if"),
                                                                    [sym("!="), sym("hw"), 0],
                                                                    [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 1],
                                                                    [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 1]
                                                                ]
                                                            ],
                                                            [sym("set!"), sym("inf"), 1]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("dg"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("neg"), sym("i64"), [sym("select"), [sym("<"), sym("dg"), 0], 1, 0]],
                                            [
                                                sym("idx"),
                                                sym("i64"),
                                                [
                                                    sym("and"),
                                                    [sym("shr"), [sym("select"), [sym("<"), sym("dg"), 0], [sym("-"), 0, sym("dg")], sym("dg")], 1],
                                                    63
                                                ]
                                            ],
                                            [sym("qp"), sym("i64"), [sym("+"), sym("gp"), [sym("shl"), sym("idx"), 6]]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("inf"), 0],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_w1d_ecc_p256_set", sym("sb"), sym("qp"), sym("neg"), sym("z0i"), sym("hw")],
                                                [sym("set!"), sym("inf"), 0]
                                            ],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("hw"), 0],
                                                    [sym("call-void"), "rt_p256_madd_hw", sym("sb"), sym("qp"), sym("neg"), sym("stf")],
                                                    [sym("call-void"), "rt_w1d_ecc_p256_madd_sw", sym("sb"), sym("qp"), sym("neg"), sym("stf")]
                                                ],
                                                [
                                                    sym("let"),
                                                    [[sym("s"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stf")], 0]]],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), [sym("and"), sym("s"), 1], 0],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("s"), 3],
                                                            [
                                                                sym("progn"),
                                                                [sym("call-void"), "rt_w1d_ecc_p256_set", sym("sb"), sym("qp"), sym("neg"), sym("z0i"), sym("hw")],
                                                                [
                                                                    sym("if"),
                                                                    [sym("!="), sym("hw"), 0],
                                                                    [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 1],
                                                                    [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 1]
                                                                ]
                                                            ],
                                                            [sym("set!"), sym("inf"), 1]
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
                    [sym("set!"), sym("i"), [sym("-"), sym("i"), 1]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("inf"), 0], [sym(">"), sym("drun"), 0]],
                    [
                        sym("if"),
                        [sym("!="), sym("hw"), 0],
                        [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), sym("drun")],
                        [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), sym("drun")]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 2024, sym("inf")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_ed_straus",
            [
                [sym("sb"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("nsp"), sym("i64")],
                [sym("nkp"), sym("i64")],
                [sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ns"), sym("ptr"), [sym("i64->ptr"), sym("nsp")]],
                    [sym("nk"), sym("ptr"), [sym("i64->ptr"), sym("nkp")]],
                    [sym("first"), sym("i64"), 1],
                    [sym("drun"), sym("i64"), 0],
                    [sym("i"), sym("i64"), 255]
                ],
                [
                    sym("while"),
                    [sym(">="), sym("i"), 0],
                    [
                        sym("let"),
                        [
                            [sym("ds"), sym("i64"), [sym("load"), sym("i64"), sym("ns"), [sym("shl"), sym("i"), 3]]],
                            [sym("dk"), sym("i64"), [sym("load"), sym("i64"), sym("nk"), [sym("shl"), sym("i"), 3]]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("ds"), 0], [sym("=="), sym("dk"), 0]],
                            [sym("if"), [sym("=="), sym("first"), 0], [sym("set!"), sym("drun"), [sym("+"), sym("drun"), 1]]],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("first"), 0],
                                    [
                                        sym("let"),
                                        [[sym("dn"), sym("i64"), [sym("+"), sym("drun"), 1]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("hw"), 0],
                                            [sym("call-void"), "rt_fe25519_ed_dbl_hw", sym("sb"), sym("dn"), 1],
                                            [sym("call-void"), "rt_w1d_ecc_ed_dbl_sw", sym("sb"), sym("dn"), 1]
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("first"), 0],
                                [sym("set!"), sym("drun"), 0],
                                [
                                    sym("if"),
                                    [sym("!="), sym("ds"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("neg"), sym("i64"), [sym("select"), [sym("<"), sym("ds"), 0], 1, 0]],
                                            [
                                                sym("idx"),
                                                sym("i64"),
                                                [
                                                    sym("and"),
                                                    [sym("shr"), [sym("select"), [sym("<"), sym("ds"), 0], [sym("-"), 0, sym("ds")], sym("ds")], 1],
                                                    31
                                                ]
                                            ],
                                            [sym("qp"), sym("i64"), [sym("+"), sym("bp"), [sym("*"), sym("idx"), 96]]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("hw"), 0],
                                            [sym("call-void"), "rt_fe25519_ed_add_hw", sym("sb"), sym("qp"), sym("neg"), 1],
                                            [sym("call-void"), "rt_w1d_ecc_ed_add_sw", sym("sb"), sym("qp"), sym("neg"), 1]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("dk"), 0],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("neg"), sym("i64"), [sym("select"), [sym("<"), sym("dk"), 0], 1, 0]],
                                            [
                                                sym("idx"),
                                                sym("i64"),
                                                [
                                                    sym("and"),
                                                    [sym("shr"), [sym("select"), [sym("<"), sym("dk"), 0], [sym("-"), 0, sym("dk")], sym("dk")], 1],
                                                    7
                                                ]
                                            ],
                                            [
                                                sym("qp"),
                                                sym("i64"),
                                                [sym("+"), sym("sb"), [sym("shl"), [sym("+"), 120, [sym("shl"), sym("idx"), 4]], 3]]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("hw"), 0],
                                            [sym("call-void"), "rt_fe25519_ed_add_hw", sym("sb"), sym("qp"), sym("neg"), 2],
                                            [sym("call-void"), "rt_w1d_ecc_ed_add_sw", sym("sb"), sym("qp"), sym("neg"), 2]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("-"), sym("i"), 1]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("first"), 0], [sym(">"), sym("drun"), 0]],
                    [
                        sym("if"),
                        [sym("!="), sym("hw"), 0],
                        [sym("call-void"), "rt_fe25519_ed_dbl_hw", sym("sb"), sym("drun"), 0],
                        [sym("call-void"), "rt_w1d_ecc_ed_dbl_sw", sym("sb"), sym("drun"), 0]
                    ]
                ]
            ]
        ]
    ]

# Field VM non-arithmetic op dispatcher (ops 4..15).
# local
def xa_air_rt_w1d_ecc_dispatch():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_op",
            [
                [sym("w"), sym("i64")],
                [sym("dp"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("bp"), sym("i64")],
                [sym("tp"), sym("i64")],
                [sym("sb"), sym("i64")],
                [sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("op"), sym("i64"), [sym("and"), sym("w"), 31]],
                    [sym("f"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 5], 1]],
                    [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48], 255]],
                    [sym("c"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0], 1, 0]]],
                    [sym("cn"), sym("i64"), [sym("shl"), sym("c"), 2]],
                    [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 4],
                    [
                        sym("call-void"),
                        "rt_w1d_ecc_cswap",
                        sym("ap"),
                        sym("bp"),
                        sym("cn"),
                        [sym("-"), 0, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], 0], 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 5],
                    [
                        sym("call-void"),
                        "rt_w1d_ecc_cmov",
                        sym("dp"),
                        sym("ap"),
                        sym("cn"),
                        [sym("-"), 0, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0], 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 10],
                    [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("ap"), sym("cn"), -1]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 6],
                    [sym("call-void"), "rt_w1d_ecc_pack", sym("dp"), sym("ap"), sym("f"), sym("tp")]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 7],
                    [sym("call-void"), "rt_w1d_ecc_unpack", sym("dp"), sym("ap"), sym("f"), sym("tp")]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 8],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("dp")],
                        [sym("i64->ptr"), sym("ap")],
                        [sym("shl"), sym("c"), 5]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 9],
                    [
                        sym("let"),
                        [[sym("k"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("hw"), 0],
                                [sym("or"), [sym("=="), sym("c"), 2], [sym("=="), sym("c"), 3]]
                            ],
                            [sym("call-void"), "rt_ecc_lookup_hw", sym("dp"), sym("ap"), sym("c"), sym("e"), sym("k")],
                            [sym("call-void"), "rt_w1d_ecc_lookup", sym("dp"), sym("ap"), sym("cn"), sym("e"), sym("k")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 11],
                    [
                        sym("let"),
                        [
                            [
                                sym("m"),
                                sym("i64"),
                                [sym("-"), 0, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0], 1]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("hw"), 0],
                            [
                                sym("if"),
                                [sym("=="), sym("f"), 0],
                                [sym("call-void"), "rt_fe25519_sub_hw", sym("tp"), [sym("+"), sym("tp"), 64], sym("ap")],
                                [sym("call-void"), "rt_p256_sub_hw", sym("tp"), [sym("+"), sym("tp"), 64], sym("ap")]
                            ],
                            [sym("call-void"), "rt_w1d_ecc_sub", sym("tp"), [sym("+"), sym("tp"), 64], sym("ap"), sym("f")]
                        ],
                        [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("ap"), 4, -1],
                        [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("tp"), 4, sym("m")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_slow",
            [[sym("w"), sym("i64")], [sym("cx"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("cx")]],
                    [sym("sb"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 0]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 8]],
                    [sym("cb"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 16]],
                    [sym("cl"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 24]],
                    [sym("hw"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 128]],
                    [sym("op"), sym("i64"), [sym("and"), sym("w"), 31]],
                    [sym("f"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 5], 1]],
                    [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6], 8191]],
                    [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19], 65535]],
                    [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35], 8191]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 12],
                    [
                        sym("let"),
                        [[sym("dn"), sym("i64"), [sym("select"), [sym("=="), sym("f"), 0], 16, 12]]],
                        [
                            sym("if"),
                            [sym("and"), [sym("u<="), [sym("+"), sym("d"), sym("dn")], sym("n")], [sym("!="), sym("b"), 0]],
                            [
                                sym("let"),
                                [
                                    [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]]],
                                    [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("f"), 0],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hw"), 0],
                                        [sym("call-void"), "rt_fe25519_ed_dbl_hw", sym("dp"), sym("b"), sym("e")],
                                        [sym("call-void"), "rt_w1d_ecc_ed_dbl_sw", sym("dp"), sym("b"), sym("e")]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hw"), 0],
                                        [sym("call-void"), "rt_p256_dbl_hw", sym("dp"), sym("b")],
                                        [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("dp"), sym("b")]
                                    ]
                                ],
                                [sym("ret"), 1]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 13],
                    [
                        sym("let*"),
                        [
                            [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56]],
                            [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48], 255]],
                            [sym("dn"), sym("i64"), [sym("select"), [sym("=="), sym("f"), 0], 16, 12]],
                            [
                                sym("an"),
                                sym("i64"),
                                [
                                    sym("select"),
                                    [sym("=="), sym("f"), 0],
                                    [sym("select"), [sym("!="), [sym("and"), sym("e"), 2], 0], 16, 12],
                                    8
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<="), [sym("+"), sym("d"), sym("dn")], sym("n")],
                                [sym("u<="), [sym("+"), sym("a"), sym("an")], sym("n")],
                                [sym("or"), [sym("u>="), sym("b"), 8190], [sym("u<"), sym("b"), sym("n")]],
                                [sym("or"), [sym("=="), sym("f"), 0], [sym("u<"), sym("c0"), sym("n")]]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]]],
                                    [sym("ap"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3]]],
                                    [
                                        sym("neg"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("b"), 8191],
                                            0,
                                            [
                                                sym("if"),
                                                [sym("=="), sym("b"), 8190],
                                                1,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]]], 0]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("f"), 0],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hw"), 0],
                                        [sym("call-void"), "rt_fe25519_ed_add_hw", sym("dp"), sym("ap"), sym("neg"), sym("e")],
                                        [sym("call-void"), "rt_w1d_ecc_ed_add_sw", sym("dp"), sym("ap"), sym("neg"), sym("e")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("rp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("c0"), 3]]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("hw"), 0],
                                            [sym("call-void"), "rt_p256_madd_hw", sym("dp"), sym("ap"), sym("neg"), sym("rp")],
                                            [sym("call-void"), "rt_w1d_ecc_p256_madd_sw", sym("dp"), sym("ap"), sym("neg"), sym("rp")]
                                        ]
                                    ]
                                ],
                                [sym("ret"), 1]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("op"), 9], [sym("!="), sym("hw"), 0]],
                    [
                        sym("let*"),
                        [
                            [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48], 255]],
                            [sym("c1"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0], 1, 0]]],
                            [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("or"), [sym("=="), sym("c1"), 2], [sym("=="), sym("c1"), 3]],
                                [sym("u<="), [sym("+"), sym("d"), [sym("shl"), sym("c1"), 2]], sym("n")],
                                [sym("u<"), sym("b"), sym("n")],
                                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), [sym("*"), sym("c1"), sym("e")]], 5], sym("cl")]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_ecc_lookup_hw",
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5]],
                                    sym("c1"),
                                    sym("e"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]]], 0]
                                ],
                                [sym("ret"), 1]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 14],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("u<="), [sym("+"), sym("d"), 5], sym("n")],
                            [sym("u<="), [sym("+"), sym("a"), 5], sym("n")]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [sym("=="), sym("f"), 1],
                                [
                                    sym("call-void"),
                                    "rt_w1d_ecc_inv_n",
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3]]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1d_ecc_inv_n_pub",
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3]]
                                ]
                            ],
                            [sym("ret"), 1]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 15],
                    [
                        sym("if"),
                        [sym("=="), sym("f"), 1],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<="), 256, sym("n")],
                                [sym("u<="), [sym("+"), sym("d"), 5], sym("n")],
                                [sym("u<="), [sym("+"), sym("b"), 5], sym("n")],
                                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 128], 5], sym("cl")]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_w1d_ecc_p256_straus",
                                    sym("sb"),
                                    [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]],
                                    sym("hw")
                                ],
                                [sym("ret"), 1]
                            ],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("u<="), 310, sym("n")],
                                [sym("u<="), [sym("+"), sym("d"), 256], sym("n")],
                                [sym("u<="), [sym("+"), sym("b"), 256], sym("n")],
                                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 96], 5], sym("cl")]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_w1d_ecc_ed_straus",
                                    sym("sb"),
                                    [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]],
                                    sym("hw")
                                ],
                                [sym("ret"), 1]
                            ],
                            [sym("ret"), 0]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("op"), 16],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("f"), 1],
                            [sym("u<="), 220, sym("n")],
                            [sym("u<="), [sym("+"), sym("d"), 5], sym("n")]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("shr"), sym("w"), 56], 0],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_w1d_ecc_p256_vmul",
                                    sym("sb"),
                                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                    sym("hw")
                                ],
                                [sym("ret"), 1]
                            ],
                            [
                                sym("if"),
                                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 1024], 5], sym("cl")],
                                [
                                    sym("progn"),
                                    [
                                        sym("call-void"),
                                        "rt_w1d_ecc_p256_comb",
                                        sym("sb"),
                                        [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5]],
                                        [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                                        sym("hw")
                                    ],
                                    [sym("ret"), 1]
                                ],
                                [sym("ret"), 0]
                            ]
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("code"),
                            sym("i64"),
                            [sym("select"), [sym("or"), [sym("=="), sym("op"), 8], [sym("=="), sym("op"), 9]], 1, 0]
                        ],
                        [sym("ok"), sym("i64"), [sym("call"), "rt_w1d_ecc_ok", sym("w"), sym("n"), sym("cl")]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("ok"), 0],
                        [
                            sym("call-void"),
                            "rt_w1d_ecc_op",
                            sym("w"),
                            [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]],
                            [
                                sym("select"),
                                [sym("=="), sym("code"), 1],
                                [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5]],
                                [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3]]
                            ],
                            [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]],
                            [sym("+"), sym("cx"), 32],
                            sym("sb"),
                            sym("hw")
                        ]
                    ],
                    [sym("ret"), sym("ok")]
                ]
            ]
        ]
    ]

# Field VM main interpreter loop and the `i64-vec-ecc` entrypoints.
# local
def xa_air_rt_w1d_ecc_vm_entry():
    return [
        [
            sym("routine"),
            "rt_w1d_ecc_run",
            [
                [sym("sb"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("cb"), sym("i64")],
                [sym("cl"), sym("i64")],
                [sym("lo"), sym("i64")],
                [sym("hi"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cx"), sym("ptr"), [sym("alloca"), 136]],
                    [sym("tp"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("cx")], 32]],
                    [sym("n4"), sym("i64"), [sym("-"), sym("n"), 4]],
                    [sym("pc"), sym("i64"), sym("lo")],
                    [sym("ok"), sym("i64"), 1],
                    [sym("hw"), sym("i64"), [sym("and"), [sym("call"), "rt_w1d_ecc_hw_flags"], 2]]
                ],
                [sym("memset"), [sym("i64->ptr"), [sym("+"), sym("tp"), 64]], 0, 32],
                [sym("store"), sym("i64"), sym("cx"), 0, sym("sb")],
                [sym("store"), sym("i64"), sym("cx"), 8, sym("n")],
                [sym("store"), sym("i64"), sym("cx"), 16, sym("cb")],
                [sym("store"), sym("i64"), sym("cx"), 24, sym("cl")],
                [sym("store"), sym("i64"), sym("cx"), 128, sym("hw")],
                [
                    sym("while"),
                    [sym("and"), [sym("<"), sym("pc"), sym("hi")], [sym("!="), sym("ok"), 0]],
                    [
                        sym("let*"),
                        [
                            [
                                sym("w"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cb")], [sym("shl"), sym("pc"), 3]]
                            ],
                            [sym("op"), sym("i64"), [sym("and"), sym("w"), 63]],
                            [sym("k"), sym("i64"), [sym("and"), sym("w"), 31]],
                            [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6], 8191]],
                            [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19], 65535]],
                            [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35], 8191]]
                        ],
                        [
                            sym("if"),
                            [sym("u<"), sym("k"), 4],
                            [
                                sym("if"),
                                [sym(">="), sym("n4"), 0],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("u<="), sym("d"), sym("n4")],
                                        [
                                            sym("and"),
                                            [sym("u<="), sym("a"), sym("n4")],
                                            [sym("if"), [sym("=="), sym("k"), 1], [sym("!="), sym("b"), 0], [sym("u<="), sym("b"), sym("n4")]]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3]]],
                                            [sym("ap"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3]]],
                                            [sym("bp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3]]],
                                            [sym("f"), sym("i64"), [sym("shr"), sym("op"), 5]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("k"), 0],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("hw"), 0],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("f"), 0],
                                                    [sym("call-void"), "rt_fe25519_mul_hw", sym("dp"), sym("ap"), sym("bp")],
                                                    [sym("call-void"), "rt_p256_mont_mul_hw", sym("dp"), sym("ap"), sym("bp")]
                                                ],
                                                [sym("call-void"), "rt_w1d_ecc_mul", sym("dp"), sym("ap"), sym("bp"), sym("f"), sym("tp")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("k"), 1],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("hw"), 0],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("f"), 0],
                                                        [sym("call-void"), "rt_fe25519_sq_hw", sym("dp"), sym("ap"), sym("b")],
                                                        [sym("call-void"), "rt_p256_mont_sq_hw", sym("dp"), sym("ap"), sym("b")]
                                                    ],
                                                    [sym("call-void"), "rt_w1d_ecc_sqr", sym("dp"), sym("ap"), sym("b"), sym("f"), sym("tp")]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("hw"), 0],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("k"), 2],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("f"), 0],
                                                            [sym("call-void"), "rt_fe25519_add_hw", sym("dp"), sym("ap"), sym("bp")],
                                                            [sym("call-void"), "rt_p256_add_hw", sym("dp"), sym("ap"), sym("bp")]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("f"), 0],
                                                            [sym("call-void"), "rt_fe25519_sub_hw", sym("dp"), sym("ap"), sym("bp")],
                                                            [sym("call-void"), "rt_p256_sub_hw", sym("dp"), sym("ap"), sym("bp")]
                                                        ]
                                                    ],
                                                    [
                                                        sym("progn"),
                                                        [
                                                            sym("if"),
                                                            [sym("=="), sym("k"), 2],
                                                            [sym("call-void"), "rt_w1d_ecc_add", sym("tp"), sym("ap"), sym("bp"), sym("f")],
                                                            [sym("call-void"), "rt_w1d_ecc_sub", sym("tp"), sym("ap"), sym("bp"), sym("f")]
                                                        ],
                                                        [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("tp")], 32]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("ok"), 0]
                                ],
                                [sym("set!"), sym("ok"), 0]
                            ],
                            [sym("set!"), sym("ok"), [sym("call"), "rt_w1d_ecc_slow", sym("w"), [sym("ptr->i64"), sym("cx")]]]
                        ],
                        [sym("set!"), sym("pc"), [sym("+"), sym("pc"), 1]]
                    ]
                ],
                [sym("memset"), [sym("i64->ptr"), sym("tp")], 0, 64],
                [sym("ret"), sym("ok")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_san",
            [[sym("sb"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("sb")]], [sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let"),
                        [[sym("o"), sym("i64"), [sym("shl"), sym("i"), 3]]],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            sym("o"),
                            [sym("and"), [sym("load"), sym("i64"), sym("p"), sym("o")], 4503599627370495]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_chk",
            [
                [sym("st"), sym("val")],
                [sym("code"), sym("val")],
                [sym("lo"), sym("val")],
                [sym("hi"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("st")]],
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("code")]],
                    [sym("wl"), sym("i64"), [sym("val->i64"), sym("lo")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hi")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("ws"), 7], 5],
                        [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5], 248], 136]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("ws")], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wc"), 7], 2],
                    [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), 0]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("or"), [sym("and"), sym("wl"), 7], [sym("and"), sym("wh"), 7]], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("u_lo"), sym("i64"), [sym("sar"), sym("wl"), 3]],
                        [sym("u_hi"), sym("i64"), [sym("sar"), sym("wh"), 3]],
                        [sym("r_hi"), sym("i64"), [sym("and"), sym("u_hi"), 4095]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("u_lo"), 0],
                            [sym("<"), sym("u_hi"), 0],
                            [sym(">="), sym("u_hi"), 8192],
                            [sym(">"), sym("u_lo"), sym("r_hi")],
                            [
                                sym("u>"),
                                sym("r_hi"),
                                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2]], 8], 3]
                            ]
                        ],
                        [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_ecc_bad"]], [sym("ret"), 0]]
                    ]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_exec",
            [
                [sym("ws"), sym("i64")],
                [sym("code"), sym("val")],
                [sym("lo"), sym("val")],
                [sym("hi"), sym("val")]
            ],
            sym("->"),
            None,
            [
                sym("let*"),
                [
                    [sym("wc"), sym("i64"), [sym("val->i64"), sym("code")]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3]],
                    [sym("u_hi"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("hi")], 3]],
                    [sym("r_hi"), sym("i64"), [sym("and"), sym("u_hi"), 4095]]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("call"),
                            "rt_w1d_ecc_run",
                            [sym("+"), sym("ws"), 11],
                            sym("n"),
                            [sym("+"), sym("wc"), 14],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2]], 8],
                            [sym("sar"), [sym("val->i64"), sym("lo")], 3],
                            sym("r_hi")
                        ],
                        0
                    ],
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_ecc_bad"]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("u_hi"), 4096], 0],
                    [sym("call-void"), "rt_w1d_ecc_san", [sym("+"), sym("ws"), 11], sym("n")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_ecc_fuel",
            [
                [sym("code"), sym("val")],
                [sym("lo"), sym("val")],
                [sym("hi"), sym("val")],
                [sym("n"), sym("i64")]
            ],
            sym("->"),
            None,
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("code")], 14]]],
                    [sym("pc"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("lo")], 3]],
                    [sym("flags"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("hi")], 3]],
                    [sym("end"), sym("i64"), [sym("and"), sym("flags"), 4095]],
                    [
                        sym("cost"),
                        sym("i64"),
                        [
                            sym("+"),
                            1,
                            [
                                sym("select"),
                                [sym("=="), [sym("and"), sym("flags"), 4096], 0],
                                sym("n"),
                                [sym("shl"), sym("n"), 1]
                            ]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("pc"), sym("end")],
                    [
                        sym("let*"),
                        [
                            [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("pc"), 3]]],
                            [sym("op"), sym("i64"), [sym("and"), sym("w"), 31]],
                            [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48], 255]],
                            [sym("c"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0], 1, 0]]]
                        ],
                        [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 4]],
                        [
                            sym("if"),
                            [sym("=="), sym("op"), 1],
                            [
                                sym("set!"),
                                sym("cost"),
                                [sym("+"), sym("cost"), [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 35], 8191], 2]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("op"), 12],
                            [
                                sym("set!"),
                                sym("cost"),
                                [sym("+"), sym("cost"), [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 35], 8191], 6]]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("op"), 13], [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 64]]],
                        [sym("if"), [sym("=="), sym("op"), 14], [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 128]]],
                        [sym("if"), [sym("=="), sym("op"), 15], [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 24576]]],
                        [
                            sym("if"),
                            [sym("=="), sym("op"), 16],
                            [
                                sym("set!"),
                                sym("cost"),
                                [sym("+"), sym("cost"), [sym("select"), [sym("=="), [sym("shr"), sym("w"), 56], 0], 16384, 24576]]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("op"), 4],
                                [
                                    sym("or"),
                                    [sym("=="), sym("op"), 5],
                                    [
                                        sym("or"),
                                        [sym("=="), sym("op"), 8],
                                        [sym("or"), [sym("=="), sym("op"), 9], [sym("=="), sym("op"), 10]]
                                    ]
                                ]
                            ],
                            [
                                sym("set!"),
                                sym("cost"),
                                [
                                    sym("+"),
                                    sym("cost"),
                                    [
                                        sym("shl"),
                                        [
                                            sym("*"),
                                            sym("c"),
                                            [sym("select"), [sym("=="), sym("op"), 9], [sym("+"), 1, [sym("shr"), sym("w"), 56]], 1]
                                        ],
                                        2
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("pc"), [sym("+"), sym("pc"), 1]]
                ],
                [sym("call-void"), "rt_w1d_sb_charge", sym("cost")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_i64_vec_ecc",
            [
                [sym("st"), sym("val")],
                [sym("code"), sym("val")],
                [sym("lo"), sym("val")],
                [sym("hi"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_ecc_chk", sym("st"), sym("code"), sym("lo"), sym("hi")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("call-void"),
                    "rt_w1d_ecc_fuel",
                    sym("code"),
                    sym("lo"),
                    sym("hi"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("st")]], 3]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("cnt"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("st")]], 3]
                    ],
                    [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("cnt"), 3]]],
                    [sym("pc"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), sym("pc")],
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 5]],
                    sym("totb")
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("pc")],
                    0,
                    [
                        sym("and"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 5]], 0],
                        -5
                    ]
                ],
                [sym("call-void"), "rt_w1d_ecc_exec", [sym("+"), sym("pc"), 5], sym("code"), sym("lo"), sym("hi")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("pc"), 5]]]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_i64_vec_ecc",
            [
                [sym("st"), sym("val")],
                [sym("code"), sym("val")],
                [sym("lo"), sym("val")],
                [sym("hi"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("and"), [sym("sar"), [sym("val->i64"), sym("hi")], 3], 4096], 0],
                    [sym("=="), [sym("call"), "rt_w1d_i64v_inplace", sym("st")], 0]
                ],
                [sym("tailcall"), "rt_b_i64_vec_ecc", sym("st"), sym("code"), sym("lo"), sym("hi")]
            ],
            [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_ecc_chk", sym("st"), sym("code"), sym("lo"), sym("hi")], 0],
                [sym("ret"), [None]]
            ],
            [
                sym("call-void"),
                "rt_w1d_ecc_exec",
                [sym("val->i64"), sym("st")],
                sym("code"),
                sym("lo"),
                sym("hi")
            ],
            [sym("ret"), sym("st")]
        ]
    ]

# Complete field VM routine list merged into `xa-air-rt-w1d-aead-routines`.
def xa_air_rt_w1d_ecc_routines():
    return xa_append_fast(
        xa_air_rt_w1d_ecc_arith_lo(),
        xa_append_fast(
            xa_air_rt_w1d_ecc_arith_hi(),
            xa_append_fast(
                xa_air_rt_w1d_ecc_moves(),
                xa_append_fast(
                    xa_air_rt_w1d_ecc_vm_ops(),
                    xa_append_fast(
                        xa_air_rt_w1d_ecc_pt_sw(),
                        xa_append_fast(
                            xa_air_rt_w1d_ecc_inv(),
                            xa_append_fast(
                                xa_air_rt_w1d_ecc_inv_pub(),
                                xa_append_fast(
                                    xa_air_rt_w1d_ecc_straus(),
                                    xa_append_fast(xa_air_rt_w1d_ecc_dispatch(), xa_air_rt_w1d_ecc_vm_entry())
                                )
                            )
                        )
                    )
                )
            )
        )
    )

# Portable stubs for the 24 x86-64 HW leaf labels on targets without hand-written leaves (Apple, WASM, Windows).
def xa_air_rt_w1d_aead_nonx64_stubs():
    return xa_append_fast(
        xa_append_fast(xa_air_rt_w1d_simd_x64_stubs(), xa_air_rt_w1d_aes_blk_stubs(None)),
        [
            [
                sym("routine"),
                "rt_sha512_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 1]
            ],
            [
                sym("routine"),
                "rt_sha512_blocks_hw",
                [[sym("st"), sym("i64")], [sym("blk"), sym("i64")], [sym("n"), sym("i64")], [sym("kp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 1]
            ],
            [
                sym("routine"),
                "rt_aead_aes128_ecb_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_aes128_gcm_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_aes256_gcm_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_chacha20_avx2",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_pqc_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 1]
            ],
            [
                sym("routine"),
                "rt_keccak4x_hw",
                [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_keccak1x_hw",
                [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_ntt_avx2",
                [
                    [sym("vp"), sym("i64")],
                    [sym("mode"), sym("i64")],
                    [sym("zt"), sym("i64")],
                    [sym("aux"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_pqmul_avx2",
                [
                    [sym("dp"), sym("i64")],
                    [sym("ap"), sym("i64")],
                    [sym("bp"), sym("i64")],
                    [sym("ctl"), sym("i64")],
                    [sym("asb"), sym("i64")],
                    [sym("zt"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_ecc_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 1]
            ],
            [
                sym("routine"),
                "rt_fe25519_mul_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_sq_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_mont_mul_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_mont_sq_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_add_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_sub_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_add_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_sub_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_dbl_hw",
                [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_madd_hw",
                [
                    [sym("pp"), sym("i64")],
                    [sym("qp"), sym("i64")],
                    [sym("neg"), sym("i64")],
                    [sym("rp"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_ed_dbl_hw",
                [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")], [sym("wt"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_ed_add_hw",
                [
                    [sym("pp"), sym("i64")],
                    [sym("qp"), sym("i64")],
                    [sym("neg"), sym("i64")],
                    [sym("fl"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_ecc_lookup_hw",
                [
                    [sym("dp"), sym("i64")],
                    [sym("tp"), sym("i64")],
                    [sym("c"), sym("i64")],
                    [sym("e"), sym("i64")],
                    [sym("k"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ]
        ]
    )

# Linux AArch64 HW leaf stubs: the `a64-aead-hw` attribute makes the AArch64 backend replace each body with the
# hand-written AESE/AESMC + PMULL/PMULL2, NEON ChaCha20 or SHA512H leaf from `xa_comp_aead_a64.aln` (tree-shaken
# with the builtins that call them).
def xa_air_rt_w1d_aead_a64_stubs():
    return xa_append_fast(
        xa_append_fast(xa_air_rt_w1d_simd_x64_stubs(), xa_air_rt_w1d_aes_blk_stubs(True)),
        [
            [
                sym("routine"),
                "rt_sha512_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 1]
            ],
            [
                sym("routine"),
                "rt_sha512_blocks_hw",
                [[sym("st"), sym("i64")], [sym("blk"), sym("i64")], [sym("n"), sym("i64")], [sym("kp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 1]
            ],
            [
                sym("routine"),
                "rt_aead_aes128_ecb_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_aes128_gcm_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_aes256_gcm_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_chacha20_avx2",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_pqc_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 1]
            ],
            [
                sym("routine"),
                "rt_keccak4x_hw",
                [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_keccak1x_hw",
                [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_ntt_avx2",
                [
                    [sym("vp"), sym("i64")],
                    [sym("mode"), sym("i64")],
                    [sym("zt"), sym("i64")],
                    [sym("aux"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_pqmul_avx2",
                [
                    [sym("dp"), sym("i64")],
                    [sym("ap"), sym("i64")],
                    [sym("bp"), sym("i64")],
                    [sym("ctl"), sym("i64")],
                    [sym("asb"), sym("i64")],
                    [sym("zt"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_ecc_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 1]
            ],
            [
                sym("routine"),
                "rt_fe25519_mul_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_sq_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_mont_mul_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_mont_sq_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_add_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_sub_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_add_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_sub_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_dbl_hw",
                [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_madd_hw",
                [
                    [sym("pp"), sym("i64")],
                    [sym("qp"), sym("i64")],
                    [sym("neg"), sym("i64")],
                    [sym("rp"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_ed_dbl_hw",
                [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")], [sym("wt"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_ed_add_hw",
                [
                    [sym("pp"), sym("i64")],
                    [sym("qp"), sym("i64")],
                    [sym("neg"), sym("i64")],
                    [sym("fl"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_ecc_lookup_hw",
                [
                    [sym("dp"), sym("i64")],
                    [sym("tp"), sym("i64")],
                    [sym("c"), sym("i64")],
                    [sym("e"), sym("i64")],
                    [sym("k"), sym("i64")]
                ],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard")],
                [sym("ret"), 0]
            ]
        ]
    )

# Complete AEAD routine list merged into `xa-air-rt-w1d-routines`.
def xa_air_rt_w1d_aead_routines():
    return xa_append_fast(
        xa_air_rt_w1d_aead_aes_sw(),
        xa_append_fast(
            xa_air_rt_w1d_aead_ghash_sw(),
            xa_append_fast(
                xa_air_rt_w1d_aead_gcm_sw(),
                xa_append_fast(
                    xa_air_rt_w1d_aead_chacha_sw(),
                    xa_append_fast(
                        xa_air_rt_w1d_aead_poly1305(),
                        xa_append_fast(
                            xa_air_rt_w1d_aead_aes_dispatch(),
                            xa_append_fast(
                                xa_air_rt_w1d_aead_aes_builtins(),
                                xa_append_fast(
                                    xa_air_rt_w1d_aead_cc_builtins(),
                                    xa_append_fast(
                                        xa_air_rt_w1d_keccak_routines(),
                                        xa_append_fast(
                                            xa_air_rt_w1d_pq_ntt_routines(),
                                            xa_append_fast(xa_air_rt_w1d_sha512_routines(), xa_air_rt_w1d_ecc_routines())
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

