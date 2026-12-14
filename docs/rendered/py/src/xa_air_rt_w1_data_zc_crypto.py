# [Alien pure view (python) | 17 fns, 0 structs | 4 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
class AlienError(RuntimeError): pass
def raise_err(message): raise AlienError(message)
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_or(a, b): return a if al_truthy(a) else b()  # Alien `or`: first non-nil operand
def al_equal(a, b):  # equal: structural (bool != int, int != float, NaN != NaN, type-exact dict keys); returns True or None
    if (a is None or a is False) and (b is None or b is False): return True
    if type(a) is not type(b): return None
    if type(a) is float: return True if a == b else None
    if isinstance(a, (list, tuple)): return True if len(a) == len(b) and all(al_equal(x, y) is True for x, y in zip(a, b)) else None
    if isinstance(a, dict):
        if len(a) != len(b): return None
        bm = {(type(bk), bk): (bk, bv) for bk, bv in b.items()}
        for k, v in a.items():
            hit = bm.get((type(k), k))
            if hit is None or al_equal(k, hit[0]) is not True or al_equal(v, hit[1]) is not True: return None
        return True
    if hasattr(a, "__dataclass_fields__"): return True if all(al_equal(getattr(a, f), getattr(b, f)) is True for f in a.__dataclass_fields__) else None
    return True if (a is b or a == b) else None

# Lazy thread-safe no-TC hardware capability probes for AEAD (`rt_w1d_aead_hw_flags`) and SHA-256/SHA-1
# (`rt_w1d_sha256_hw_flag`), supporting static ELFs (zero libc), Linux/Android `--lib` (getauxval + getenv),
# and Apple arm64 (mandatory ARMv8.0-Crypto baseline + getenv).
# local
def xa_air_rt_w1d_zc_hw_probes():
    return [
        [
            sym("routine"),
            "rt_w1d_aead_hw_flags",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_aead_hw_flags"]]]],
                    [sym("f"), sym("i64"), [sym("load-acq"), sym("i64"), sym("p"), 0]]
                ],
                [sym("if"), [sym("!="), sym("f"), 0], [sym("ret"), sym("f")]],
                [
                    sym("let"),
                    [[sym("v"), sym("i64"), 1]],
                    [
                        sym("impl"),
                        [sym("wasm32"), [sym("set!"), sym("v"), 1]],
                        [sym("windows"), [sym("set!"), sym("v"), 1]],
                        [sym("x86-64-none"), [sym("set!"), sym("v"), [sym("call"), "rt_aead_hw_probe", 0]]],
                        [sym("freestanding"), [sym("set!"), sym("v"), 1]],
                        [sym("static"), [sym("set!"), sym("v"), [sym("call"), "rt_aead_hw_probe", 0]]],
                        [
                            sym("apple"),
                            [
                                sym("let"),
                                [
                                    [
                                        sym("p_no"),
                                        sym("i64"),
                                        [
                                            sym("call-ext-raw"),
                                            "getenv",
                                            0,
                                            [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_aead_no_hw"]], 14]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("p_no"), 0],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 0]],
                                            49
                                        ],
                                        [
                                            sym("=="),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 1]],
                                            0
                                        ]
                                    ],
                                    [sym("set!"), sym("v"), 1],
                                    [sym("set!"), sym("v"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 67, 1]]
                                ]
                            ]
                        ],
                        [
                            sym("aarch64"),
                            [
                                sym("let"),
                                [
                                    [
                                        sym("envp"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("envp"), 0],
                                    [sym("set!"), sym("v"), [sym("call"), "rt_aead_hw_probe", 0]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("p_no"),
                                                sym("i64"),
                                                [
                                                    sym("call-ext-raw"),
                                                    "getenv",
                                                    0,
                                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_aead_no_hw"]], 14]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("p_no"), 0],
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 0]],
                                                    49
                                                ],
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 1]],
                                                    0
                                                ]
                                            ],
                                            [sym("set!"), sym("v"), 1],
                                            [
                                                sym("let"),
                                                [[sym("hw"), sym("i64"), [sym("call-ext-raw"), "getauxval", 0, 16]]],
                                                [
                                                    sym("set!"),
                                                    sym("v"),
                                                    [sym("call"), "rt_aead_hw_probe", [sym("or"), [sym("shl"), sym("hw"), 1], 1]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("x86-64"),
                            [
                                sym("let"),
                                [
                                    [
                                        sym("envp"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("envp"), 0],
                                    [sym("set!"), sym("v"), [sym("call"), "rt_aead_hw_probe", 0]],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("p_no"),
                                                sym("i64"),
                                                [
                                                    sym("call-ext-raw"),
                                                    "getenv",
                                                    0,
                                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_aead_no_hw"]], 14]
                                                ]
                                            ],
                                            [
                                                sym("c0"),
                                                sym("i64"),
                                                [
                                                    sym("if"),
                                                    [sym("!="), sym("p_no"), 0],
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 0]],
                                                    0
                                                ]
                                            ],
                                            [
                                                sym("c1"),
                                                sym("i64"),
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym(">="), sym("c0"), 49], [sym("<="), sym("c0"), 52]],
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_no")], 1]],
                                                    1
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("and"), [sym("=="), sym("c0"), 49], [sym("=="), sym("c1"), 0]],
                                            [sym("set!"), sym("v"), 1],
                                            [
                                                sym("let"),
                                                [[sym("hw"), sym("i64"), [sym("call"), "rt_aead_hw_probe", 0]]],
                                                [
                                                    sym("if"),
                                                    [sym("and"), [sym("=="), sym("c0"), 50], [sym("=="), sym("c1"), 0]],
                                                    [sym("set!"), sym("v"), [sym("and"), sym("hw"), -217]],
                                                    [
                                                        sym("if"),
                                                        [sym("and"), [sym("=="), sym("c0"), 51], [sym("=="), sym("c1"), 0]],
                                                        [sym("set!"), sym("v"), [sym("and"), sym("hw"), -193]],
                                                        [
                                                            sym("if"),
                                                            [sym("and"), [sym("=="), sym("c0"), 52], [sym("=="), sym("c1"), 0]],
                                                            [sym("set!"), sym("v"), [sym("and"), sym("hw"), -129]],
                                                            [sym("set!"), sym("v"), sym("hw")]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("portable"), [sym("set!"), sym("v"), [sym("call"), "rt_aead_hw_probe", 0]]]
                    ],
                    [sym("store-rel"), sym("i64"), sym("p"), 0, sym("v")],
                    [sym("ret"), sym("v")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sha256_hw_flag",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("impl"),
                [
                    sym("static"),
                    [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0]]
                ],
                [sym("wasm32"), [sym("ret"), 0]],
                [sym("windows"), [sym("ret"), 0]],
                [sym("freestanding"), [sym("ret"), 0]],
                [
                    sym("apple"),
                    [
                        sym("let"),
                        [
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_hw_probed"]]]],
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load-acq"), sym("i64"), sym("pp"), 0], 0],
                            [sym("ret"), [sym("load-acq"), sym("i64"), sym("sp"), 0]]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("p_ns"),
                                    sym("i64"),
                                    [
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sha_ni"]], 14]
                                    ]
                                ],
                                [
                                    sym("p_s2"),
                                    sym("i64"),
                                    [
                                        sym("call-ext-raw"),
                                        "getenv",
                                        0,
                                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_a64_sha2"]], 14]
                                    ]
                                ],
                                [
                                    sym("off1"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("p_ns"), 0],
                                            [
                                                sym("=="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ns")], 0]],
                                                49
                                            ],
                                            [
                                                sym("=="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ns")], 1]],
                                                0
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    sym("off2"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("p_s2"), 0],
                                            [
                                                sym("=="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_s2")], 0]],
                                                48
                                            ],
                                            [
                                                sym("=="),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_s2")], 1]],
                                                0
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ],
                                [
                                    sym("v"),
                                    sym("i64"),
                                    [sym("if"), [sym("or"), [sym("!="), sym("off1"), 0], [sym("!="), sym("off2"), 0]], 0, 1]
                                ]
                            ],
                            [sym("store-rel"), sym("i64"), sym("sp"), 0, sym("v")],
                            [sym("store-rel"), sym("i64"), sym("pp"), 0, 1],
                            [sym("ret"), sym("v")]
                        ]
                    ]
                ],
                [
                    sym("aarch64"),
                    [
                        sym("let"),
                        [
                            [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_hw_probed"]]]],
                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load-acq"), sym("i64"), sym("pp"), 0], 0],
                            [sym("ret"), [sym("load-acq"), sym("i64"), sym("sp"), 0]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("envp"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("envp"), 0],
                                [
                                    sym("let"),
                                    [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0]]],
                                    [sym("store-rel"), sym("i64"), sym("pp"), 0, 1],
                                    [sym("ret"), sym("cur")]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("p_ns"),
                                        sym("i64"),
                                        [
                                            sym("call-ext-raw"),
                                            "getenv",
                                            0,
                                            [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_pal_no_sha_ni"]], 14]
                                        ]
                                    ],
                                    [
                                        sym("p_s2"),
                                        sym("i64"),
                                        [
                                            sym("call-ext-raw"),
                                            "getenv",
                                            0,
                                            [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_a64_sha2"]], 14]
                                        ]
                                    ],
                                    [
                                        sym("off1"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("p_ns"), 0],
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ns")], 0]],
                                                    49
                                                ],
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_ns")], 1]],
                                                    0
                                                ]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [
                                        sym("off2"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("p_s2"), 0],
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_s2")], 0]],
                                                    48
                                                ],
                                                [
                                                    sym("=="),
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p_s2")], 1]],
                                                    0
                                                ]
                                            ],
                                            1,
                                            0
                                        ]
                                    ],
                                    [sym("v"), sym("i64"), 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("off1"), 0], [sym("=="), sym("off2"), 0]],
                                    [
                                        sym("let"),
                                        [[sym("hw"), sym("i64"), [sym("call-ext-raw"), "getauxval", 0, 16]]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("and"), sym("hw"), 64], 0],
                                            [sym("set!"), sym("v"), [sym("if"), [sym("!="), [sym("and"), sym("hw"), 32], 0], 1, 2]]
                                        ]
                                    ]
                                ],
                                [sym("store-rel"), sym("i64"), sym("sp"), 0, sym("v")],
                                [sym("store-rel"), sym("i64"), sym("pp"), 0, 1],
                                [sym("ret"), sym("v")]
                            ]
                        ]
                    ]
                ],
                [
                    sym("portable"),
                    [
                        sym("ret"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ]
                ]
            ]
        ]
    ]

# Apple arm64 AEAD HW leaf stubs: mandatory ARMv8.0-Crypto AES/PMULL/NEON leaves use `a64-aead-hw` replacement,
# while optional ARMv8.2 SHA-512/SHA3 and x64-only leaves remain portable stubs for full minos compatibility.
def xa_air_rt_w1d_aead_apple_stubs():
    return xa_append_fast(
        xa_append_fast(xa_air_rt_w1d_simd_x64_stubs(), xa_air_rt_w1d_aes_blk_stubs(True)),
        [
            [
                sym("routine"),
                "rt_sha512_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 1]
            ],
            [
                sym("routine"),
                "rt_sha512_blocks_hw",
                [[sym("st"), sym("i64")], [sym("blk"), sym("i64")], [sym("n"), sym("i64")], [sym("kp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 67]
            ],
            [
                sym("routine"),
                "rt_aead_aes128_ecb_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_aes128_gcm_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_aes256_gcm_hw",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_aead_chacha20_avx2",
                [[sym("ctx"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_pqc_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 1]
            ],
            [
                sym("routine"),
                "rt_keccak4x_hw",
                [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_keccak1x_hw",
                [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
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
                [sym("attrs"), sym("noguard"), sym("no-tc")],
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
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_ecc_hw_probe",
                [[sym("dummy"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 1]
            ],
            [
                sym("routine"),
                "rt_fe25519_mul_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_sq_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_mont_mul_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_mont_sq_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_add_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_sub_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_add_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_sub_hw",
                [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_p256_dbl_hw",
                [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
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
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ],
            [
                sym("routine"),
                "rt_fe25519_ed_dbl_hw",
                [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")], [sym("wt"), sym("i64")]],
                sym("->"),
                [sym("i64")],
                [sym("attrs"), sym("noguard"), sym("no-tc")],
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
                [sym("attrs"), sym("noguard"), sym("no-tc")],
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
                [sym("attrs"), sym("noguard"), sym("no-tc")],
                [sym("ret"), 0]
            ]
        ]
    )

# Validation, overlap, and DSE-immune zeroing helpers for borrowed-buffer zero-copy crypto kernels.
# local
def xa_air_rt_w1d_zc_helpers():
    return [
        [
            sym("routine"),
            "rt_zc_span_bad",
            [
                [sym("p"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("max_n"), sym("i64")],
                [sym("req_nonnull"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [sym("or"), [sym("<"), sym("n"), 0], [sym(">"), sym("n"), sym("max_n")]],
                [sym("ret"), 1]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("=="), sym("p"), 0],
                    [sym("or"), [sym("!="), sym("req_nonnull"), 0], [sym(">"), sym("n"), 0]]
                ],
                [sym("ret"), 1]
            ],
            [
                sym("if"),
                [sym("and"), [sym(">"), sym("n"), 0], [sym("u<"), [sym("+"), sym("p"), sym("n")], sym("p")]],
                [sym("ret"), 1]
            ],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_zc_overlaps",
            [
                [sym("a"), sym("i64")],
                [sym("alen"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("blen"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym(">"), sym("alen"), 0],
                    [sym(">"), sym("blen"), 0],
                    [sym("u<"), sym("a"), [sym("+"), sym("b"), sym("blen")]],
                    [sym("u<"), sym("b"), [sym("+"), sym("a"), sym("alen")]]
                ],
                [sym("ret"), 1]
            ],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_zc_zero_bytes",
            [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline")],
            [sym("if"), [sym("or"), [sym("<="), sym("n"), 0], [sym("=="), sym("p"), 0]], [sym("ret")]],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [
                        sym("and"),
                        [sym("<"), sym("i"), sym("n")],
                        [sym("!="), [sym("and"), [sym("+"), sym("p"), sym("i")], 7], 0]
                    ],
                    [
                        sym("store-rel"),
                        sym("i8"),
                        [sym("i64->ptr"), [sym("+"), sym("p"), sym("i")]],
                        0,
                        [sym("trunc"), sym("i8"), 0]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("i"), 8], sym("n")],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("i")]], 0, 0],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("store-rel"),
                        sym("i8"),
                        [sym("i64->ptr"), [sym("+"), sym("p"), sym("i")]],
                        0,
                        [sym("trunc"), sym("i8"), 0]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ],
            [sym("fence")]
        ],
        [
            sym("routine"),
            "rt_zc_aead_check_seal",
            [[sym("args"), sym("ptr")], [sym("req_klen"), sym("i64")], [sym("ctx"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), [sym("ptr->i64"), sym("args")], 0], [sym("ret"), -1]],
            [
                sym("let*"),
                [
                    [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 0]],
                    [sym("klen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 8]],
                    [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 16]],
                    [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 24]],
                    [sym("ap"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 32]],
                    [sym("alen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 40]],
                    [sym("sp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 48]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 56]],
                    [sym("dp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 64]],
                    [sym("dcap"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 72]],
                    [sym("tp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 80]],
                    [sym("tlen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 88]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), sym("klen"), sym("req_klen")],
                        [sym("!="), sym("nlen"), 12],
                        [sym("!="), sym("tlen"), 16]
                    ],
                    [sym("ret"), -1]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("kp"), sym("klen"), 32, 1], 0],
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("np"), sym("nlen"), 12, 1], 0],
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("ap"), sym("alen"), 1073741824, 0], 0],
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("sp"), sym("slen"), 1073741824, 0], 0],
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("dp"), sym("dcap"), 1073741824, 0], 0],
                        [sym("<"), sym("dcap"), sym("slen")],
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("tp"), sym("tlen"), 16, 1], 0]
                    ],
                    [sym("ret"), -1]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("dp"), sym("sp")],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("sp"), sym("slen")], 0]
                    ],
                    [sym("ret"), -1]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("kp"), sym("klen")], 0],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("np"), 12], 0],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("ap"), sym("alen")], 0],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("tp"), 16], 0],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("tp"), 16, sym("sp"), sym("slen")], 0],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("tp"), 16, sym("kp"), sym("klen")], 0],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("tp"), 16, sym("np"), 12], 0],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("tp"), 16, sym("ap"), sym("alen")], 0]
                    ],
                    [sym("ret"), -1]
                ],
                [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                [sym("store"), sym("i64"), sym("ctx"), 8, sym("np")],
                [sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
                [sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                [sym("store"), sym("i64"), sym("ctx"), 32, sym("sp")],
                [sym("store"), sym("i64"), sym("ctx"), 40, sym("slen")],
                [sym("store"), sym("i64"), sym("ctx"), 48, sym("dp")],
                [sym("store"), sym("i64"), sym("ctx"), 56, sym("tp")],
                [sym("ret"), 0]
            ]
        ],
        [
            sym("routine"),
            "rt_zc_aead_check_open",
            [[sym("args"), sym("ptr")], [sym("req_klen"), sym("i64")], [sym("ctx"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("if"), [sym("=="), [sym("ptr->i64"), sym("args")], 0], [sym("ret"), -1]],
            [
                sym("let*"),
                [
                    [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 0]],
                    [sym("klen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 8]],
                    [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 16]],
                    [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 24]],
                    [sym("ap"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 32]],
                    [sym("alen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 40]],
                    [sym("sp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 48]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 56]],
                    [sym("tp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 64]],
                    [sym("tlen"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 72]],
                    [sym("dp"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 80]],
                    [sym("dcap"), sym("i64"), [sym("load"), sym("i64"), sym("args"), 88]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), sym("klen"), sym("req_klen")],
                        [sym("!="), sym("nlen"), 12],
                        [sym("!="), sym("tlen"), 16]
                    ],
                    [sym("ret"), -1]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("kp"), sym("klen"), 32, 1], 0],
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("np"), sym("nlen"), 12, 1], 0],
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("ap"), sym("alen"), 1073741824, 0], 0],
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("sp"), sym("slen"), 1073741824, 0], 0],
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("tp"), sym("tlen"), 16, 1], 0],
                        [sym("!="), [sym("call"), "rt_zc_span_bad", sym("dp"), sym("dcap"), 1073741824, 0], 0],
                        [sym("<"), sym("dcap"), sym("slen")]
                    ],
                    [sym("ret"), -1]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("dp"), sym("sp")],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("sp"), sym("slen")], 0]
                    ],
                    [sym("ret"), -1]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("kp"), sym("klen")], 0],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("np"), 12], 0],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("ap"), sym("alen")], 0],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("dp"), sym("slen"), sym("tp"), 16], 0]
                    ],
                    [sym("ret"), -1]
                ],
                [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                [sym("store"), sym("i64"), sym("ctx"), 8, sym("np")],
                [sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
                [sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                [sym("store"), sym("i64"), sym("ctx"), 32, sym("sp")],
                [sym("store"), sym("i64"), sym("ctx"), 40, sym("slen")],
                [sym("store"), sym("i64"), sym("ctx"), 48, sym("dp")],
                [sym("store"), sym("i64"), sym("ctx"), 56, sym("tp")],
                [sym("ret"), 0]
            ]
        ]
    ]

# Borrowed-buffer zero-copy AES-128/256-GCM seal and open kernels (zero GC/TC/alloc).
# local
def xa_air_rt_w1d_zc_gcm_kernels():
    return [
        [
            sym("routine"),
            "rt_zc_aes_gcm_seal_k",
            [[sym("args"), sym("ptr")], [sym("klen"), sym("i64")], [sym("nr"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("ctx"), sym("ptr"), [sym("alloca"), 112]]],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_zc_aead_check_seal", sym("args"), sym("klen"), sym("ctx")], 0],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40]]],
                    [sym("store"), sym("i64"), sym("ctx"), 64, 0],
                    [sym("store"), sym("i64"), sym("ctx"), 80, 12],
                    [sym("store"), sym("i64"), sym("ctx"), 88, 0],
                    [sym("store"), sym("i64"), sym("ctx"), 96, 0],
                    [sym("store"), sym("i64"), sym("ctx"), 104, 0],
                    [
                        sym("let"),
                        [[sym("ok"), sym("i64"), [sym("call"), "rt_w1d_aes_gcm_dispatch", sym("ctx"), sym("nr")]]],
                        [sym("ret"), [sym("select"), [sym("=="), sym("ok"), 1], sym("slen"), -1]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_zc_aes_gcm_open_k",
            [[sym("args"), sym("ptr")], [sym("klen"), sym("i64")], [sym("nr"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("ctx"), sym("ptr"), [sym("alloca"), 112]]],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_zc_aead_check_open", sym("args"), sym("klen"), sym("ctx")], 0],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40]],
                        [sym("dp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 48]],
                        [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
                    ],
                    [sym("store"), sym("i64"), sym("ctx"), 64, 1],
                    [sym("store"), sym("i64"), sym("ctx"), 72, sym("fl")],
                    [sym("store"), sym("i64"), sym("ctx"), 80, 12],
                    [sym("store"), sym("i64"), sym("ctx"), 88, 0],
                    [sym("store"), sym("i64"), sym("ctx"), 96, 0],
                    [sym("store"), sym("i64"), sym("ctx"), 104, 0],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 2], 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ok"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("=="), sym("nr"), 14],
                                        [sym("call"), "rt_aead_aes256_gcm_hw", [sym("ptr->i64"), sym("ctx")]],
                                        [sym("call"), "rt_aead_aes128_gcm_hw", [sym("ptr->i64"), sym("ctx")]]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("ok"), 1], [sym("ret"), sym("slen")]],
                            [
                                sym("if"),
                                [sym(">"), sym("slen"), 0],
                                [sym("call-void"), "rt_zc_zero_bytes", sym("dp"), sym("slen")]
                            ],
                            [sym("ret"), -2]
                        ],
                        [
                            sym("let"),
                            [[sym("ok"), sym("i64"), [sym("call"), "rt_w1d_aes_gcm_sw", sym("ctx"), sym("nr")]]],
                            [sym("ret"), [sym("select"), [sym("=="), sym("ok"), 1], sym("slen"), -2]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_zc_aes128_gcm_seal_ctx",
            [[sym("args"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("tailcall"), "rt_zc_aes_gcm_seal_k", sym("args"), 16, 10]
        ],
        [
            sym("routine"),
            "rt_zc_aes128_gcm_open_ctx",
            [[sym("args"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("tailcall"), "rt_zc_aes_gcm_open_k", sym("args"), 16, 10]
        ],
        [
            sym("routine"),
            "rt_zc_aes256_gcm_seal_ctx",
            [[sym("args"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("tailcall"), "rt_zc_aes_gcm_seal_k", sym("args"), 32, 14]
        ],
        [
            sym("routine"),
            "rt_zc_aes256_gcm_open_ctx",
            [[sym("args"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("tailcall"), "rt_zc_aes_gcm_open_k", sym("args"), 32, 14]
        ]
    ]

# Borrowed-buffer zero-copy ChaCha20-Poly1305 seal and open kernels (zero GC/TC/alloc).
# local
def xa_air_rt_w1d_zc_chacha_kernels():
    return [
        [
            sym("routine"),
            "rt_zc_cc_aead_hw",
            [[sym("ctx"), sym("ptr")], [sym("isdec"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [sym("store"), sym("i64"), sym("ctx"), 64, sym("isdec")],
            [sym("store"), sym("i64"), sym("ctx"), 72, 0],
            [
                sym("let"),
                [
                    [sym("fl"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 80]],
                    [sym("ilen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), [sym("and"), sym("fl"), 16], 0], [sym(">"), sym("ilen"), 512]],
                    [sym("ret"), [sym("call"), "rt_aead_chacha20_avx512", [sym("ptr->i64"), sym("ctx")]]],
                    [sym("ret"), [sym("call"), "rt_aead_chacha20_avx2", [sym("ptr->i64"), sym("ctx")]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_zc_chacha20_poly1305_seal_ctx",
            [[sym("args"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("ctx"), sym("ptr"), [sym("alloca"), 88]]],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_zc_aead_check_seal", sym("args"), 32, sym("ctx")], 0],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40]],
                        [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 68], 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("ctx"), 80, sym("fl")],
                            [
                                sym("let"),
                                [[sym("ok"), sym("i64"), [sym("call"), "rt_zc_cc_aead_hw", sym("ctx"), 0]]],
                                [sym("ret"), [sym("select"), [sym("=="), sym("ok"), 1], sym("slen"), -1]]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("otk"), sym("ptr"), [sym("alloca"), 64]],
                            [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 0]],
                            [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 8]],
                            [sym("dp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 48]]
                        ],
                        [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")],
                        [
                            sym("if"),
                            [sym(">"), sym("slen"), 0],
                            [
                                sym("call-void"),
                                "rt_w1d_chacha20_xor_sw",
                                sym("kp"),
                                sym("np"),
                                1,
                                [sym("load"), sym("i64"), sym("ctx"), 32],
                                sym("slen"),
                                sym("dp")
                            ]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_poly1305_aead",
                            sym("otk"),
                            [sym("load"), sym("i64"), sym("ctx"), 16],
                            [sym("load"), sym("i64"), sym("ctx"), 24],
                            sym("dp"),
                            sym("slen"),
                            [sym("load"), sym("i64"), sym("ctx"), 56]
                        ],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64],
                        [sym("ret"), sym("slen")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_zc_chacha20_poly1305_open_ctx",
            [[sym("args"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let"),
                [[sym("ctx"), sym("ptr"), [sym("alloca"), 88]]],
                [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_zc_aead_check_open", sym("args"), 32, sym("ctx")], 0],
                    [sym("ret"), -1]
                ],
                [
                    sym("let"),
                    [
                        [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40]],
                        [sym("dp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 48]],
                        [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 68], 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("ctx"), 80, sym("fl")],
                            [
                                sym("if"),
                                [sym("=="), [sym("call"), "rt_zc_cc_aead_hw", sym("ctx"), 1], 1],
                                [sym("ret"), sym("slen")]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("slen"), 0],
                                [sym("call-void"), "rt_zc_zero_bytes", sym("dp"), sym("slen")]
                            ],
                            [sym("ret"), -2]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("otk"), sym("ptr"), [sym("alloca"), 64]],
                            [sym("ctag"), sym("ptr"), [sym("alloca"), 16]],
                            [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 0]],
                            [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 8]],
                            [sym("sp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 32]]
                        ],
                        [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")],
                        [
                            sym("call-void"),
                            "rt_w1d_poly1305_aead",
                            sym("otk"),
                            [sym("load"), sym("i64"), sym("ctx"), 16],
                            [sym("load"), sym("i64"), sym("ctx"), 24],
                            sym("sp"),
                            sym("slen"),
                            [sym("ptr->i64"), sym("ctag")]
                        ],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("ok"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1d_aead_tag_eq",
                                        [sym("ptr->i64"), sym("ctag")],
                                        [sym("load"), sym("i64"), sym("ctx"), 56]
                                    ]
                                ],
                                [sym("mask"), sym("i64"), [sym("-"), 0, sym("ok")]]
                            ],
                            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ctag"), 16],
                            [
                                sym("if"),
                                [sym(">"), sym("slen"), 0],
                                [
                                    sym("call-void"),
                                    "rt_w1d_chacha20_xor_open_sw",
                                    sym("kp"),
                                    sym("np"),
                                    sym("sp"),
                                    sym("slen"),
                                    sym("dp"),
                                    sym("mask")
                                ]
                            ],
                            [sym("ret"), [sym("select"), [sym("=="), sym("ok"), 1], sym("slen"), -2]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Borrowed-buffer zero-copy SHA-256 and HMAC-SHA256 kernels (register-arg no-TC entries, zero GC/alloc).
# local
def xa_air_rt_w1d_zc_hash_kernels():
    return [
        [
            sym("routine"),
            "rt_zc_sha256_raw",
            [
                [sym("mp"), sym("i64")],
                [sym("mlen"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("ocap"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("call"), "rt_zc_span_bad", sym("mp"), sym("mlen"), 1073741824, 0], 0],
                    [sym("!="), [sym("call"), "rt_zc_span_bad", sym("op"), sym("ocap"), 1073741824, 1], 0],
                    [sym("<"), sym("ocap"), 32]
                ],
                [sym("ret"), -1]
            ],
            [
                sym("if"),
                [
                    sym("and"),
                    [sym("!="), sym("op"), sym("mp")],
                    [sym("!="), [sym("call"), "rt_zc_overlaps", sym("op"), 32, sym("mp"), sym("mlen")], 0]
                ],
                [sym("ret"), -1]
            ],
            [sym("call-void"), "rt_sha256_raw", sym("mp"), sym("mlen"), sym("op")],
            [sym("ret"), 32]
        ],
        [
            sym("routine"),
            "rt_zc_hmac_sha256_raw",
            [
                [sym("kp"), sym("i64")],
                [sym("klen"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("mlen"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("ocap"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("call"), "rt_zc_span_bad", sym("kp"), sym("klen"), 1073741824, 0], 0],
                    [sym("!="), [sym("call"), "rt_zc_span_bad", sym("mp"), sym("mlen"), 1073741824, 0], 0],
                    [sym("!="), [sym("call"), "rt_zc_span_bad", sym("op"), sym("ocap"), 1073741824, 1], 0],
                    [sym("<"), sym("ocap"), 32]
                ],
                [sym("ret"), -1]
            ],
            [
                sym("if"),
                [
                    sym("or"),
                    [
                        sym("and"),
                        [sym("!="), sym("op"), sym("mp")],
                        [sym("!="), [sym("call"), "rt_zc_overlaps", sym("op"), 32, sym("mp"), sym("mlen")], 0]
                    ],
                    [sym("!="), [sym("call"), "rt_zc_overlaps", sym("op"), 32, sym("kp"), sym("klen")], 0]
                ],
                [sym("ret"), -1]
            ],
            [sym("call-void"), "rt_hmac_sha256_raw", sym("kp"), sym("klen"), sym("mp"), sym("mlen"), sym("op")],
            [sym("ret"), 32]
        ]
    ]

# Boxed !ffi fallback helpers and hash wrappers (`rt_ffi_zc_sha256`, `rt_ffi_zc_hmac_sha256`), with Tier-1 sandbox -3
# denial and live Wasm32 linear-memory bounds validation.
# local
def xa_air_rt_w1d_zc_ffi_hash_wrappers():
    return [
        [
            sym("routine"),
            "rt_ffi_zc_wasm_span_ok",
            [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [
                    sym("wasm32"),
                    [sym("if"), [sym("or"), [sym("<"), sym("n"), 0], [sym(">"), sym("n"), 1073741824]], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [[sym("top"), sym("i64"), [sym("shl"), [sym("call"), "rt_wasm_memory_size"], 16]]],
                        [
                            sym("if"),
                            [sym("=="), sym("n"), 0],
                            [sym("ret"), [sym("if"), [sym("u<="), sym("p"), sym("top")], 1, 0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("p"), 0],
                                [sym("u>"), sym("p"), sym("top")],
                                [sym("u>"), sym("n"), [sym("-"), sym("top"), sym("p")]]
                            ],
                            [sym("ret"), 0]
                        ],
                        [sym("ret"), 1]
                    ]
                ],
                [sym("portable"), [sym("ret"), 1]]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_zc_pack2",
            [
                [sym("args"), sym("ptr")],
                [sym("off"), sym("i64")],
                [sym("pv"), sym("val")],
                [sym("nv"), sym("val")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    [sym("n"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                [sym("store"), sym("i64"), sym("args"), sym("off"), sym("p")],
                [sym("store"), sym("i64"), sym("args"), [sym("+"), sym("off"), 8], sym("n")],
                [sym("tailcall"), "rt_ffi_zc_wasm_span_ok", sym("p"), sym("n")]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_zc_sha256",
            [[sym("mp"), sym("val")], [sym("ml"), sym("val")], [sym("op"), sym("val")], [sym("oc"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("m"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("mp")]],
                    [sym("mn"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ml")]],
                    [sym("o"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("op")]],
                    [sym("on"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("oc")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("call"), "rt_ffi_zc_wasm_span_ok", sym("m"), sym("mn")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_wasm_span_ok", sym("o"), sym("on")], 0]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
                ],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_sha256_raw", sym("m"), sym("mn"), sym("o"), sym("on")]]],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_zc_hmac_sha256",
            [
                [sym("kp"), sym("val")],
                [sym("kl"), sym("val")],
                [sym("mp"), sym("val")],
                [sym("ml"), sym("val")],
                [sym("op"), sym("val")],
                [sym("oc"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let*"),
                [
                    [sym("k"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("kp")]],
                    [sym("kn"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("kl")]],
                    [sym("m"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("mp")]],
                    [sym("mn"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("ml")]],
                    [sym("o"), sym("i64"), [sym("call"), "rt_ffi_val_to_u64", sym("op")]],
                    [sym("on"), sym("i64"), [sym("call"), "rt_ffi_val_to_i64", sym("oc")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("call"), "rt_ffi_zc_wasm_span_ok", sym("k"), sym("kn")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_wasm_span_ok", sym("m"), sym("mn")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_wasm_span_ok", sym("o"), sym("on")], 0]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("rc"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_zc_hmac_sha256_raw",
                                sym("k"),
                                sym("kn"),
                                sym("m"),
                                sym("mn"),
                                sym("o"),
                                sym("on")
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ]
    ]

# Boxed !ffi fallback wrappers for the 6 zero-copy 12-arg AEAD builtins (per-algorithm direct dispatch for shaking).
# local
def xa_air_rt_w1d_zc_ffi_aead_wrappers():
    return [
        [
            sym("routine"),
            "rt_ffi_zc_aes128_gcm_seal",
            [
                [sym("kp"), sym("val")],
                [sym("kl"), sym("val")],
                [sym("np"), sym("val")],
                [sym("nl"), sym("val")],
                [sym("ap"), sym("val")],
                [sym("al"), sym("val")],
                [sym("sp"), sym("val")],
                [sym("sl"), sym("val")],
                [sym("dp"), sym("val")],
                [sym("dc"), sym("val")],
                [sym("tp"), sym("val")],
                [sym("tl"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("args"), sym("ptr"), [sym("alloca"), 96]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("dp"), sym("dc")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("tp"), sym("tl")], 0]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
                ],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_aes128_gcm_seal_ctx", sym("args")]]],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_zc_aes128_gcm_open",
            [
                [sym("kp"), sym("val")],
                [sym("kl"), sym("val")],
                [sym("np"), sym("val")],
                [sym("nl"), sym("val")],
                [sym("ap"), sym("val")],
                [sym("al"), sym("val")],
                [sym("sp"), sym("val")],
                [sym("sl"), sym("val")],
                [sym("tp"), sym("val")],
                [sym("tl"), sym("val")],
                [sym("dp"), sym("val")],
                [sym("dc"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("args"), sym("ptr"), [sym("alloca"), 96]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("tp"), sym("tl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("dp"), sym("dc")], 0]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
                ],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_aes128_gcm_open_ctx", sym("args")]]],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_zc_aes256_gcm_seal",
            [
                [sym("kp"), sym("val")],
                [sym("kl"), sym("val")],
                [sym("np"), sym("val")],
                [sym("nl"), sym("val")],
                [sym("ap"), sym("val")],
                [sym("al"), sym("val")],
                [sym("sp"), sym("val")],
                [sym("sl"), sym("val")],
                [sym("dp"), sym("val")],
                [sym("dc"), sym("val")],
                [sym("tp"), sym("val")],
                [sym("tl"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("args"), sym("ptr"), [sym("alloca"), 96]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("dp"), sym("dc")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("tp"), sym("tl")], 0]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
                ],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_aes256_gcm_seal_ctx", sym("args")]]],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_zc_aes256_gcm_open",
            [
                [sym("kp"), sym("val")],
                [sym("kl"), sym("val")],
                [sym("np"), sym("val")],
                [sym("nl"), sym("val")],
                [sym("ap"), sym("val")],
                [sym("al"), sym("val")],
                [sym("sp"), sym("val")],
                [sym("sl"), sym("val")],
                [sym("tp"), sym("val")],
                [sym("tl"), sym("val")],
                [sym("dp"), sym("val")],
                [sym("dc"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("args"), sym("ptr"), [sym("alloca"), 96]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("tp"), sym("tl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("dp"), sym("dc")], 0]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
                ],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_aes256_gcm_open_ctx", sym("args")]]],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_zc_chacha20_poly1305_seal",
            [
                [sym("kp"), sym("val")],
                [sym("kl"), sym("val")],
                [sym("np"), sym("val")],
                [sym("nl"), sym("val")],
                [sym("ap"), sym("val")],
                [sym("al"), sym("val")],
                [sym("sp"), sym("val")],
                [sym("sl"), sym("val")],
                [sym("dp"), sym("val")],
                [sym("dc"), sym("val")],
                [sym("tp"), sym("val")],
                [sym("tl"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("args"), sym("ptr"), [sym("alloca"), 96]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("dp"), sym("dc")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("tp"), sym("tl")], 0]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
                ],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_chacha20_poly1305_seal_ctx", sym("args")]]],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ffi_zc_chacha20_poly1305_open",
            [
                [sym("kp"), sym("val")],
                [sym("kl"), sym("val")],
                [sym("np"), sym("val")],
                [sym("nl"), sym("val")],
                [sym("ap"), sym("val")],
                [sym("al"), sym("val")],
                [sym("sp"), sym("val")],
                [sym("sl"), sym("val")],
                [sym("tp"), sym("val")],
                [sym("tl"), sym("val")],
                [sym("dp"), sym("val")],
                [sym("dc"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            [
                sym("let"),
                [[sym("args"), sym("ptr"), [sym("alloca"), 96]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 0, sym("kp"), sym("kl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 16, sym("np"), sym("nl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 32, sym("ap"), sym("al")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 48, sym("sp"), sym("sl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 64, sym("tp"), sym("tl")], 0],
                        [sym("=="), [sym("call"), "rt_ffi_zc_pack2", sym("args"), 80, sym("dp"), sym("dc")], 0]
                    ],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), -1, 3]]]
                ],
                [
                    sym("let"),
                    [[sym("rc"), sym("i64"), [sym("call"), "rt_zc_chacha20_poly1305_open_ctx", sym("args")]]],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("rc"), 3]]]
                ]
            ]
        ]
    ]

# Exported Wave 1 Data zero-copy borrowed-buffer crypto and lazy HW probe routines.
def xa_air_rt_w1d_zc_crypto_routines():
    return xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_zc_hw_probes(),
            xa_air_rt_w1d_zc_helpers(),
            xa_air_rt_w1d_zc_gcm_kernels(),
            xa_air_rt_w1d_zc_chacha_kernels(),
            xa_air_rt_w1d_zc_hash_kernels(),
            xa_air_rt_w1d_zc_ffi_hash_wrappers(),
            xa_air_rt_w1d_zc_ffi_aead_wrappers()
        ]
    )

# Runtime symbols rooted and exported by the zero-copy crypto verification `.o` emitter.
# local
def xa_air_rt_w1d_zc_test_roots():
    return [
        "rt_zc_aes128_gcm_seal_ctx",
        "rt_zc_aes128_gcm_open_ctx",
        "rt_zc_aes256_gcm_seal_ctx",
        "rt_zc_aes256_gcm_open_ctx",
        "rt_zc_chacha20_poly1305_seal_ctx",
        "rt_zc_chacha20_poly1305_open_ctx",
        "rt_zc_sha256_raw",
        "rt_zc_hmac_sha256_raw",
        "rt_zc_zero_bytes",
        "rt_w1d_aead_hw_flags",
        "rt_w1d_sha256_hw_flag",
        "rt_w1d_aead_tag_eq"
    ]

# Emit a standalone verified x86-64 ELF64 `.o` containing only the `rt_zc_*` no-TC call tree and HW leaves.
# local
# !caps: (!io !fs-rw)
def xa_air_rt_w1d_zc_emit_x64(td, lmod, rt_lmap, cmod1, o2_p, out_path):
    cr = xa_be_x64_compile_mod_full_opts(
        lmod,
        rt_lmap,
        cmod1,
        al_bool((not al_truthy(o2_p))),
        True,
        True,
        True
    )
    _chk = (raise_err(("zc-emit-x64: " + str(tail(cr)))) if al_truthy(xa_air_err_p(cr)) else True)
    irs = head(tail(cr))
    cmod2 = head(tail(tail(cr)))
    hw_ir = xa_append_fast(
        xa_rt_aead_x64_ir(),
        xa_append_fast(
            reverse(xa_air_m4b_tramp_shani_only_ir(None)),
            reverse(xa_rt_x64_detect_sse41_onto(None))
        )
    )
    code = xa_norm_insts(xa_append_fast(hw_ir, xa_obj_flatten_irs_rev(irs, None)))
    rtd = reverse(
        xa_asm(
            xa_rt_data_q(
                "rt_has_sse41",
                0,
                xa_rt_data_q("rt_has_sha_ni", 0, xa_rt_data_q("rt_cli_envp", 0, None))
            ),
            align16(),
            label("m4b_shani_shuf"),
            xa_rt_act_emit_u32s_onto([66051, 67438087, 134810123, 202182159]),
            align16(),
            label("m4b_shani_k32"),
            xa_rt_act_emit_u32s_onto(xa_rt_act_sha_k_list()),
            align8()
        )
    )
    dat = xa_norm_insts(xa_append_fast(rtd, xa_build_user_data(cmod2)))
    gdefs = cons("rt_x64_detect_sha_ni", cons("rt_has_sha_ni", xa_air_rt_w1d_zc_test_roots()))
    defs = xa_obj_x64_collect_defs(dat, xa_obj_x64_collect_defs(code, {}))
    exts = xa_obj_x64_collect_exts(code, defs, {}, None)
    bundle = xa_emit_x64_obj_bundle(code, dat, 0, gdefs, exts, [cons(sym("target"), td)])
    return xa_obj_write_file(out_path, xa_obj_elf_emit(bundle))

# Emit a standalone verified AArch64 ELF64 or Apple Mach-O `.o` containing only the `rt_zc_*` no-TC call tree.
# local
# !caps: (!io !fs-rw)
def xa_air_rt_w1d_zc_emit_a64(td, lmod, rt_lmap, cmod1, o2_p, out_path):
    cr = xa_be_a64_compile_mod_full_opts(
        lmod,
        rt_lmap,
        cmod1,
        al_bool((not al_truthy(o2_p))),
        True,
        True,
        True
    )
    _chk = (raise_err(("zc-emit-a64: " + str(tail(cr)))) if al_truthy(xa_air_err_p(cr)) else True)
    irs = head(tail(cr))
    cmod2 = head(tail(tail(cr)))
    code = xa_append_fast(xa_be_a64_tramp_sb_raw_ir(None, True, None, None), xa_obj_flatten_irs_rev(irs, None))
    udata = xa_be_a64_x86data_to_a64_loop(xa_build_user_data(cmod2), None)
    refs = xa_obj_a64_collect_ref_lbls(udata, xa_obj_a64_collect_ref_lbls(code, {}))
    rtd = xa_obj_a64_shake_rt_data_loop(
        xa_be_a64_rt_data_globals_base_tgt(td, None),
        refs,
        None,
        None,
        None,
        None
    )
    dat = xa_append_fast(rtd, udata)
    gdefs = cons("rt_has_sha_ni", xa_air_rt_w1d_zc_test_roots())
    bundle = xa_be_a64_emit_obj_bundle(code, dat, 0, gdefs, None, td, [cons(sym("lib-p"), True)])
    return xa_obj_write_file(
        out_path,
        (xa_obj_macho_emit(bundle) if al_truthy(xa_tgt_apple_p(td)) else xa_obj_elf_emit(bundle))
    )

# Shake `forms` to ONLY the transitive call tree of `roots` (zero GC/PAL/error roots), returning `(lmod . lmap)`.
# local
def xa_air_rt_w1d_zc_shake_mod(td, roots):
    forms = xa_air_rt_full_merged_forms_for(td)
    maps = xa_air_rt_raw_build_maps_and_lbls(forms, {}, {}, xa_air_rt_default_sigs(), None, {})
    body_m = nth(0, maps)
    alias_m = nth(1, maps)
    sigs = nth(2, maps)
    lmap = xa_air_rt_add_tramp_lbls(nth(4, maps))
    visited = xa_air_rt_raw_worklist_indexed(roots, {}, alias_m, body_m, td, xa_air_rt_bclo_table(), None)
    kept = xa_air_rt_raw_filter_forms(forms, visited, None)
    dr = xa_air_rt_split_mod_items(kept, None, None)
    data = xa_air_rt_raw_live_data(head(dr), visited, None)
    fns = xa_air_l_fix_effects_opts(xa_air_rt_lower_routines(tail(dr), td, sigs), True)
    return cons(xa_air_mk_mod("xa_rt_zc_test", data, fns, ["privileged"]), lmap)

# Compiler CLI entry (`--call xa-air-rt-w1d-zc-emit-test-obj-cli -- <target> <-O1|-O2> <out.o>`) for Wave 1 runtime tests.
# !caps: (!io !fs-rw)
def xa_air_rt_w1d_zc_emit_test_obj_cli():
    args = xa_obj_cli_after_dd(sys_argv())
    tname = head(args)
    o2_p = al_equal(head(tail(args)), "-O2")
    out_path = nth(2, args)
    td = xa_tgt_lookup(tname)
    _tchk = (raise_err(("zc-emit: unknown target " + tname)) if (td is None) else True)
    shk = xa_air_rt_w1d_zc_shake_mod(td, xa_air_rt_w1d_zc_test_roots())
    lmod0 = head(shk)
    lmodr = (xa_air_opt_l_mod(lmod0) if al_truthy(o2_p) else xa_air_ok(lmod0))
    lmod = (
        raise_err(("zc-emit opt: " + str(tail(lmodr))))
        if al_truthy(xa_air_err_p(lmodr))
        else tail(lmodr)
    )
    cmod0 = (xa_cmod_set_o2(xa_cmod_new(), [True, None, None, None]) if al_truthy(o2_p) else xa_cmod_new())
    cmod1 = xa_air_preintern_data_loop(xa_air_mod_data(lmod), cmod0)
    if al_truthy(xa_tgt_x64_p(td)):
        xa_air_rt_w1d_zc_emit_x64(td, lmod, tail(shk), cmod1, o2_p, out_path)
    else:
        xa_air_rt_w1d_zc_emit_a64(td, lmod, tail(shk), cmod1, o2_p, out_path)
    return 0

# True when AIR-L routine `afn` is a hand-emitted HW leaf stub (replaced by native asm at link time) to keep external
# in CT dumps so `alien-ir-verify --ct-check --ct-rt` applies the audited HW leaf summaries instead of dummy `(ret 0)`.
# local
def xa_air_rt_w1d_zc_hw_stub_p(afn):
    nm = str(xa_air_fn_name(afn))
    return al_or(
        xa_air_v_has_attr_p(xa_air_fn_attrs(afn), "a64-aead-hw"),
        lambda: (
            al_equal(nm, "rt_aead_hw_probe") or
            (
                al_equal(nm, "rt_aead_aes128_gcm_hw") or
                (
                    al_equal(nm, "rt_aead_aes256_gcm_hw") or
                    (
                        al_equal(nm, "rt_aead_chacha20_avx2") or
                        (al_equal(nm, "rt_aead_chacha20_avx512") or al_equal(nm, "rt_sha256_blocks_shani"))
                    )
                )
            )
        )
    )

# Filter out HW leaf stub functions from `fns` in order so CT dumps keep HW leaves external.
# local
def xa_air_rt_w1d_zc_filter_stubs(fns, acc):
    if (fns is None):
        return reverse(acc)
    elif al_truthy(xa_air_rt_w1d_zc_hw_stub_p(head(fns))):
        return xa_air_rt_w1d_zc_filter_stubs(tail(fns), acc)
    else:
        return xa_air_rt_w1d_zc_filter_stubs(tail(fns), cons(head(fns), acc))

# Compiler CLI entry (`--call xa-air-rt-w1d-zc-dump-mir-cli -- <target> <-O1|-O2> <out.airdump>`) dumping the exact
# shaken `rt_zc_*` AIR-L and post-RA x86-64/AArch64 MIR for `alien-ir-verify --ct-check --ct-rt`.
# !caps: (!io !fs-rw !try)
def xa_air_rt_w1d_zc_dump_mir_cli():
    args = xa_obj_cli_after_dd(sys_argv())
    tname = head(args)
    o2_p = al_equal(head(tail(args)), "-O2")
    out_path = nth(2, args)
    td = xa_tgt_lookup(tname)
    _tchk = (raise_err(("zc-dump: unknown target " + tname)) if (td is None) else True)
    shk = xa_air_rt_w1d_zc_shake_mod(td, xa_air_rt_w1d_zc_test_roots())
    lmod0 = head(shk)
    lmod1 = xa_air_mk_mod(
        xa_air_mod_name(lmod0),
        xa_air_mod_data(lmod0),
        xa_air_rt_w1d_zc_filter_stubs(xa_air_mod_funcs(lmod0), None),
        xa_air_mod_attrs(lmod0)
    )
    lmodr = (xa_air_opt_l_mod(lmod1) if al_truthy(o2_p) else xa_air_ok(lmod1))
    lmod = (
        raise_err(("zc-dump opt: " + str(tail(lmodr))))
        if al_truthy(xa_air_err_p(lmodr))
        else tail(lmodr)
    )
    vres = xa_air_verify_mod_opts(lmod, True)
    _vchk = (raise_err(("zc-dump verify: " + str(nth(1, vres)))) if (nth(0, vres) is None) else True)
    cmod0 = (xa_cmod_set_o2(xa_cmod_new(), [True, None, None, None]) if al_truthy(o2_p) else xa_cmod_new())
    cmod1 = xa_air_preintern_data_loop(xa_air_mod_data(lmod), cmod0)
    dm = xa_be_x64_build_data_map_loop(xa_air_mod_data(lmod), {})
    lfuncs = xa_air_mod_funcs(lmod)
    lmap = tail(shk)
    sl = xa_air_print_mod(lmod)
    x64_p = xa_tgt_x64_p(td)
    root = (xa_be_x64_mir_dump_root() if al_truthy(x64_p) else xa_be_a64_mir_dump_root())
    mstr = (("\"rt-zc-o2\"" if al_truthy(o2_p) else "\"rt-zc-o1\"") if al_truthy(x64_p) else ("\"rt-zc-a64-o2\"" if al_truthy(o2_p) else "\"rt-zc-a64-o1\""))
    smir = (
        xa_dump_air_mir_fns_loop(lfuncs, lmap, dm, cmod1, None, None, cons("(\n", None))
        if al_truthy(x64_p)
        else xa_dump_air_a64_fns_loop(
            lfuncs,
            lmap,
            dm,
            cmod1,
            xa_air_ra_target_a64(),
            {},
            None,
            cons("(\n", None)
        )
    )
    xa_dump_air_a64_write(out_path, [xa_cat5("(", root, " ", mstr, "\nnil\n"), sl, "\n", smir, ")\n"])
    return 0

