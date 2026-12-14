# [Alien pure view (python) | 16 fns, 0 structs | 0 effectful]
from __future__ import annotations
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Static error strings for invalid midstate/block arguments passed to HMAC-SHA256 and SHA-256 midstate builtins.
def xa_air_rt_w1d_hmac_data():
    return [
        [
            sym("data"),
            "rt_d_hmac_sha256_bad_st",
            "string",
            "bytes-hmac-sha256-mac: state must be 64 bytes\n"
        ],
        [
            sym("data"),
            "rt_d_sha256_mid_bad_blk",
            "string",
            "bytes-sha256-midstate: input length must be a positive multiple of 64\n"
        ],
        [
            sym("data"),
            "rt_d_sha256_mid_bad_arg",
            "string",
            "bytes-sha256-from-midstate: invalid state, prefix, or output length\n"
        ],
        [
            sym("data"),
            "rt_d_sha256_slice_bad_arg",
            "string",
            "bytes-sha256-slice: invalid offset, length, or total size\n"
        ]
    ]

# Precompute 64-byte opaque HMAC-SHA256 midstate `ipad_st[32] || opad_st[32]` into `out_obj + 16`, wiping scratch.
# local
def xa_air_rt_w1d_hmac_init_raw_routine():
    return [
        [
            sym("routine"),
            "rt_w1d_hmac_sha256_init_raw",
            [[sym("kp"), sym("i64")], [sym("klen"), sym("i64")], [sym("out_obj"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("scratch"), sym("ptr"), [sym("alloca"), 128]],
                    [sym("opad"), sym("ptr"), [sym("ptr+"), sym("scratch"), 64]],
                    [
                        sym("shani"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("klen"), 32],
                    [
                        sym("let*"),
                        [
                            [sym("kptr"), sym("ptr"), [sym("i64->ptr"), sym("kp")]],
                            [sym("k0"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 0]],
                            [sym("k1"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 8]],
                            [sym("k2"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 16]],
                            [sym("k3"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 24]],
                            [sym("hcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_hmac_consts"]]]],
                            [
                                sym("ip16"),
                                [sym("vec"), sym("i8"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 0]
                            ],
                            [
                                sym("op16"),
                                [sym("vec"), sym("i8"), 16],
                                [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 16]
                            ]
                        ],
                        [sym("store"), sym("i64"), sym("scratch"), 0, [sym("xor"), sym("k0"), 3906369333256140342]],
                        [sym("store"), sym("i64"), sym("scratch"), 8, [sym("xor"), sym("k1"), 3906369333256140342]],
                        [sym("store"), sym("i64"), sym("scratch"), 16, [sym("xor"), sym("k2"), 3906369333256140342]],
                        [sym("store"), sym("i64"), sym("scratch"), 24, [sym("xor"), sym("k3"), 3906369333256140342]],
                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 32, sym("ip16")],
                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 48, sym("ip16")],
                        [sym("store"), sym("i64"), sym("scratch"), 64, [sym("xor"), sym("k0"), 6655295901103053916]],
                        [sym("store"), sym("i64"), sym("scratch"), 72, [sym("xor"), sym("k1"), 6655295901103053916]],
                        [sym("store"), sym("i64"), sym("scratch"), 80, [sym("xor"), sym("k2"), 6655295901103053916]],
                        [sym("store"), sym("i64"), sym("scratch"), 88, [sym("xor"), sym("k3"), 6655295901103053916]],
                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 96, sym("op16")],
                        [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 112, sym("op16")]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("klen"), 64],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_sha256_raw", sym("kp"), sym("klen"), [sym("ptr->i64"), sym("scratch")]],
                            [
                                sym("let*"),
                                [
                                    [sym("k0"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 0]],
                                    [sym("k1"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 8]],
                                    [sym("k2"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 16]],
                                    [sym("k3"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 24]],
                                    [sym("hcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_hmac_consts"]]]],
                                    [
                                        sym("ip16"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 0]
                                    ],
                                    [
                                        sym("op16"),
                                        [sym("vec"), sym("i8"), 16],
                                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 16]
                                    ]
                                ],
                                [sym("store"), sym("i64"), sym("scratch"), 0, [sym("xor"), sym("k0"), 3906369333256140342]],
                                [sym("store"), sym("i64"), sym("scratch"), 8, [sym("xor"), sym("k1"), 3906369333256140342]],
                                [sym("store"), sym("i64"), sym("scratch"), 16, [sym("xor"), sym("k2"), 3906369333256140342]],
                                [sym("store"), sym("i64"), sym("scratch"), 24, [sym("xor"), sym("k3"), 3906369333256140342]],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 32, sym("ip16")],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 48, sym("ip16")],
                                [sym("store"), sym("i64"), sym("scratch"), 64, [sym("xor"), sym("k0"), 6655295901103053916]],
                                [sym("store"), sym("i64"), sym("scratch"), 72, [sym("xor"), sym("k1"), 6655295901103053916]],
                                [sym("store"), sym("i64"), sym("scratch"), 80, [sym("xor"), sym("k2"), 6655295901103053916]],
                                [sym("store"), sym("i64"), sym("scratch"), 88, [sym("xor"), sym("k3"), 6655295901103053916]],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 96, sym("op16")],
                                [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("scratch"), 112, sym("op16")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("kptr"), sym("ptr"), [sym("i64->ptr"), sym("kp")]], [sym("i"), sym("i64"), 0]],
                            [sym("store"), sym("i64"), sym("scratch"), 0, 0],
                            [sym("store"), sym("i64"), sym("scratch"), 8, 0],
                            [sym("store"), sym("i64"), sym("scratch"), 16, 0],
                            [sym("store"), sym("i64"), sym("scratch"), 24, 0],
                            [sym("store"), sym("i64"), sym("scratch"), 32, 0],
                            [sym("store"), sym("i64"), sym("scratch"), 40, 0],
                            [sym("store"), sym("i64"), sym("scratch"), 48, 0],
                            [sym("store"), sym("i64"), sym("scratch"), 56, 0],
                            [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("i"), 8], sym("klen")],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("scratch"),
                                    sym("i"),
                                    [sym("load"), sym("i64"), sym("kptr"), sym("i")]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("klen")],
                                [sym("store"), sym("i8"), sym("scratch"), sym("i"), [sym("load"), sym("i8"), sym("kptr"), sym("i")]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [
                                sym("let"),
                                [[sym("j"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), 8],
                                    [
                                        sym("let"),
                                        [[sym("kw"), sym("i64"), [sym("loadx"), sym("i64"), sym("scratch"), sym("j"), 8, 0]]],
                                        [
                                            sym("storex"),
                                            sym("i64"),
                                            sym("scratch"),
                                            sym("j"),
                                            8,
                                            0,
                                            [sym("xor"), sym("kw"), 3906369333256140342]
                                        ],
                                        [
                                            sym("storex"),
                                            sym("i64"),
                                            sym("opad"),
                                            sym("j"),
                                            8,
                                            0,
                                            [sym("xor"), sym("kw"), 6655295901103053916]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("h0p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]]]],
                        [
                            sym("h0a"),
                            [sym("vec"), sym("i8"), 16],
                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("h0p"), 0]
                        ],
                        [
                            sym("h0b"),
                            [sym("vec"), sym("i8"), 16],
                            [sym("vload"), [sym("vec"), sym("i8"), 16], sym("h0p"), 16]
                        ],
                        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("out_obj"), 16]]]
                    ],
                    [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("op"), 0, sym("h0a")],
                    [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("op"), 16, sym("h0b")],
                    [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("op"), 32, sym("h0a")],
                    [sym("vstore"), [sym("vec"), sym("i8"), 16], sym("op"), 48, sym("h0b")],
                    [
                        sym("if"),
                        [sym("!="), sym("shani"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_sha256_blocks_shani", sym("op"), [sym("ptr->i64"), sym("scratch")], 1],
                            [
                                sym("call-void"),
                                "rt_sha256_blocks_shani",
                                [sym("ptr+"), sym("op"), 32],
                                [sym("+"), [sym("ptr->i64"), sym("scratch")], 64],
                                1
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("op"), [sym("ptr->i64"), sym("scratch")], 1],
                            [
                                sym("call-void"),
                                "rt_w1d_sha256_blocks_scalar",
                                [sym("ptr+"), sym("op"), 32],
                                [sym("+"), [sym("ptr->i64"), sym("scratch")], 64],
                                1
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("base"), sym("i64"), [sym("ptr->i64"), sym("scratch")]], [sym("wi"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("wi"), 128],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("wi")]], 0, 0],
                        [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 8]]
                    ]
                ],
                [sym("fence")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("out_obj"), 2]]]
            ]
        ]
    ]

# Frameless tailcall entrypoint `bytes-hmac-sha256-init(key) -> str(64)` plus GC-safe slow/sandbox helper.
# local
def xa_air_rt_w1d_hmac_init_builtin():
    return [
        [
            sym("routine"),
            "rt_w1d_hmac_sha256_init_slow",
            [[sym("key"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("let*"),
                    [
                        [
                            sym("klen0"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("key")], 2]], 8]
                        ],
                        [sym("kcost"), sym("i64"), [sym("select"), [sym(">"), sym("klen0"), 64], sym("klen0"), 0]]
                    ],
                    [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 2, [sym("shr"), sym("kcost"), 6]]]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 64]],
                    [sym("ok"), sym("i64"), [sym("-"), [sym("val->i64"), sym("key")], 2]],
                    [sym("klen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ok")], 8]],
                    [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                ],
                [sym("tailcall"), "rt_w1d_hmac_sha256_init_raw", [sym("+"), sym("ok"), 16], sym("klen"), sym("oo")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_hmac_sha256_init",
            [[sym("key"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("wk"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                [
                    sym("let*"),
                    [
                        [sym("hp0"), sym("i64"), [sym("hp-get")]],
                        [sym("lim"), sym("i64"), [sym("hl-get")]],
                        [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 88]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                            [sym("!="), [sym("tc-load"), sym("arena-depth")], 0],
                            [sym("u<"), sym("nxt"), sym("hp0")],
                            [sym("u>"), sym("nxt"), sym("lim")]
                        ],
                        [sym("tailcall"), "rt_w1d_hmac_sha256_init_slow", sym("key")]
                    ],
                    [sym("hp-set"), sym("nxt")],
                    [
                        sym("let*"),
                        [
                            [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]],
                            [sym("ok"), sym("i64"), [sym("-"), sym("wk"), 2]],
                            [sym("klen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ok")], 8]]
                        ],
                        [sym("store"), sym("i64"), sym("op"), 0, 22544],
                        [sym("store"), sym("i64"), sym("op"), 8, 64],
                        [sym("store"), sym("i64"), sym("op"), 80, 0],
                        [sym("tailcall"), "rt_w1d_hmac_sha256_init_raw", [sym("+"), sym("ok"), 16], sym("klen"), sym("hp0")]
                    ]
                ]
            ]
        ]
    ]

# Compute 32-byte HMAC-SHA256 tag from precomputed 64-byte midstate `stp` into `out_obj + 16`, wiping scratch.
# local
def xa_air_rt_w1d_hmac_mac_raw_routine():
    return [
        [
            sym("routine"),
            "rt_w1d_hmac_sha256_mac_raw",
            [
                [sym("stp"), sym("i64")],
                [sym("mp"), sym("i64")],
                [sym("mlen"), sym("i64")],
                [sym("out_obj"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("scratch"), sym("ptr"), [sym("alloca"), 160]],
                    [sym("mblk"), sym("ptr"), [sym("ptr+"), sym("scratch"), 32]],
                    [sym("sptr"), sym("ptr"), [sym("i64->ptr"), sym("stp")]],
                    [
                        sym("shani"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ],
                    [sym("pos"), sym("i64"), 0]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("scratch"),
                    0,
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sptr"), 0]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("scratch"),
                    16,
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sptr"), 16]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("mlen"), 64],
                    [
                        sym("let"),
                        [[sym("nblks"), sym("i64"), [sym("shr"), sym("mlen"), 6]]],
                        [
                            sym("if"),
                            [sym("!="), sym("shani"), 0],
                            [sym("call-void"), "rt_sha256_blocks_shani", sym("scratch"), sym("mp"), sym("nblks")],
                            [sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("scratch"), sym("mp"), sym("nblks")]
                        ],
                        [sym("set!"), sym("pos"), [sym("shl"), sym("nblks"), 6]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("rem"), sym("i64"), [sym("-"), sym("mlen"), sym("pos")]],
                        [sym("mptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("mp"), sym("pos")]]]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("rem"), 56],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("mblk"), 0, [sym("load"), sym("i64"), sym("mptr"), 0]],
                            [sym("store"), sym("i64"), sym("mblk"), 8, [sym("load"), sym("i64"), sym("mptr"), 8]],
                            [sym("store"), sym("i64"), sym("mblk"), 16, [sym("load"), sym("i64"), sym("mptr"), 16]],
                            [sym("store"), sym("i64"), sym("mblk"), 24, [sym("load"), sym("i64"), sym("mptr"), 24]],
                            [sym("store"), sym("i64"), sym("mblk"), 32, [sym("load"), sym("i64"), sym("mptr"), 32]],
                            [sym("store"), sym("i64"), sym("mblk"), 40, [sym("load"), sym("i64"), sym("mptr"), 40]],
                            [sym("store"), sym("i64"), sym("mblk"), 48, [sym("load"), sym("i64"), sym("mptr"), 48]],
                            [sym("store"), sym("i64"), sym("mblk"), 56, 0],
                            [
                                sym("let"),
                                [[sym("i"), sym("i64"), 56]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("i"), sym("rem")],
                                    [sym("store"), sym("i8"), sym("mblk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ],
                            [sym("store"), sym("i8"), sym("mblk"), sym("rem"), [sym("trunc"), sym("i8"), 128]],
                            [sym("store"), sym("i64"), sym("mblk"), 64, 0],
                            [sym("store"), sym("i64"), sym("mblk"), 72, 0],
                            [sym("store"), sym("i64"), sym("mblk"), 80, 0],
                            [sym("store"), sym("i64"), sym("mblk"), 88, 0],
                            [sym("store"), sym("i64"), sym("mblk"), 96, 0],
                            [sym("store"), sym("i64"), sym("mblk"), 104, 0],
                            [sym("store"), sym("i64"), sym("mblk"), 112, 0],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("mblk"),
                                120,
                                [sym("bswap64"), [sym("shl"), [sym("+"), 64, sym("mlen")], 3]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("shani"), 0],
                                [
                                    sym("call-void"),
                                    "rt_sha256_blocks_shani",
                                    sym("scratch"),
                                    [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                    2
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1d_sha256_blocks_scalar",
                                    sym("scratch"),
                                    [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                    2
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("i"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("i"), 8], sym("rem")],
                                [sym("store"), sym("i64"), sym("mblk"), sym("i"), [sym("load"), sym("i64"), sym("mptr"), sym("i")]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                            ],
                            [
                                sym("let"),
                                [[sym("z"), sym("i64"), sym("i")]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("z"), 56],
                                    [sym("store"), sym("i64"), sym("mblk"), sym("z"), 0],
                                    [sym("set!"), sym("z"), [sym("+"), sym("z"), 8]]
                                ]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("rem")],
                                [sym("store"), sym("i8"), sym("mblk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [sym("store"), sym("i8"), sym("mblk"), sym("rem"), [sym("trunc"), sym("i8"), 128]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("mblk"),
                                56,
                                [sym("bswap64"), [sym("shl"), [sym("+"), 64, sym("mlen")], 3]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("shani"), 0],
                                [
                                    sym("call-void"),
                                    "rt_sha256_blocks_shani",
                                    sym("scratch"),
                                    [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                    1
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1d_sha256_blocks_scalar",
                                    sym("scratch"),
                                    [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                    1
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    32,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 0]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    36,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 4]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    40,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 8]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    44,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 12]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    48,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 16]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    52,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 20]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    56,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 24]]
                ],
                [
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    60,
                    [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 28]]
                ],
                [
                    sym("let"),
                    [[sym("hcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_hmac_consts"]]]]],
                    [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16],
                        sym("scratch"),
                        64,
                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 32]
                    ],
                    [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16],
                        sym("scratch"),
                        80,
                        [sym("vload"), [sym("vec"), sym("i8"), 16], sym("hcp"), 48]
                    ]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("scratch"),
                    0,
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sptr"), 32]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("scratch"),
                    16,
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("sptr"), 48]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("shani"), 0],
                    [
                        sym("call-void"),
                        "rt_sha256_blocks_shani",
                        sym("scratch"),
                        [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                        1
                    ],
                    [
                        sym("call-void"),
                        "rt_w1d_sha256_blocks_scalar",
                        sym("scratch"),
                        [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                        1
                    ]
                ],
                [
                    sym("let"),
                    [[sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("out_obj"), 16]]]],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        0,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 0]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        4,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 4]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        8,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 8]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        12,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 12]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        16,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 16]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        20,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 20]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        24,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 24]]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        28,
                        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 28]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("base"), sym("i64"), [sym("ptr->i64"), sym("scratch")]], [sym("wi"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("wi"), 160],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("wi")]], 0, 0],
                        [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 8]]
                    ]
                ],
                [sym("fence")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("out_obj"), 2]]]
            ]
        ]
    ]

# Frameless tailcall entrypoint `bytes-hmac-sha256-mac(state64, msg) -> str(32)` plus error and GC-safe slow helpers.
# local
def xa_air_rt_w1d_hmac_mac_builtin():
    return [
        [
            sym("routine"),
            "rt_w1d_hmac_sha256_bad_st",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_hmac_sha256_bad_st"]],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_hmac_sha256_mac_slow",
            [[sym("state64"), sym("val")], [sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    [
                        sym("+"),
                        2,
                        [
                            sym("shr"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("msg")], 2]], 8],
                            6
                        ]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 32]],
                    [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("state64")], 2]],
                    [sym("om"), sym("i64"), [sym("-"), [sym("val->i64"), sym("msg")], 2]],
                    [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om")], 8]],
                    [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                ],
                [
                    sym("tailcall"),
                    "rt_w1d_hmac_sha256_mac_raw",
                    [sym("+"), sym("os"), 16],
                    [sym("+"), sym("om"), 16],
                    sym("mlen"),
                    sym("oo")
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_hmac_sha256_mac",
            [[sym("state64"), sym("val")], [sym("msg"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("state64")]],
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("ws"), 7], 2], [sym("!="), [sym("and"), sym("wm"), 7], 2]],
                    [sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                [
                    sym("let"),
                    [
                        [sym("os0"), sym("i64"), [sym("-"), sym("ws"), 2]],
                        [sym("om0"), sym("i64"), [sym("-"), sym("wm"), 2]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os0")], 8], 64],
                        [sym("tailcall"), "rt_w1d_hmac_sha256_bad_st"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("hp0"), sym("i64"), [sym("hp-get")]],
                            [sym("lim"), sym("i64"), [sym("hl-get")]],
                            [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 56]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("!="), [sym("tc-load"), sym("arena-depth")], 0],
                                [sym("u<"), sym("nxt"), sym("hp0")],
                                [sym("u>"), sym("nxt"), sym("lim")]
                            ],
                            [sym("tailcall"), "rt_w1d_hmac_sha256_mac_slow", sym("state64"), sym("msg")]
                        ],
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [
                                [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]],
                                [sym("mlen0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om0")], 8]]
                            ],
                            [sym("store"), sym("i64"), sym("op"), 0, 14352],
                            [sym("store"), sym("i64"), sym("op"), 8, 32],
                            [sym("store"), sym("i64"), sym("op"), 48, 0],
                            [
                                sym("tailcall"),
                                "rt_w1d_hmac_sha256_mac_raw",
                                [sym("+"), sym("os0"), 16],
                                [sym("+"), sym("om0"), 16],
                                sym("mlen0"),
                                sym("hp0")
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Compress `nblks` 64-byte blocks starting from SHA-256 IV into raw 32-byte midstate `out_obj + 16`.
# local
def xa_air_rt_w1d_sha256_midstate_routines():
    return [
        [
            sym("routine"),
            "rt_w1d_sha256_mid_bad_blk",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sha256_mid_bad_blk"]],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_sha256_midstate_raw",
            [[sym("bp"), sym("i64")], [sym("nblks"), sym("i64")], [sym("out_obj"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("h0p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]]]],
                    [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("out_obj"), 16]]],
                    [
                        sym("shani"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("op"),
                    0,
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("h0p"), 0]
                ],
                [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16],
                    sym("op"),
                    16,
                    [sym("vload"), [sym("vec"), sym("i8"), 16], sym("h0p"), 16]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("shani"), 0],
                    [sym("call-void"), "rt_sha256_blocks_shani", sym("op"), sym("bp"), sym("nblks")],
                    [sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("op"), sym("bp"), sym("nblks")]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("out_obj"), 2]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sha256_midstate_slow",
            [[sym("blk"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    [
                        sym("shr"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("blk")], 2]], 8],
                        6
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 32]],
                    [sym("ob"), sym("i64"), [sym("-"), [sym("val->i64"), sym("blk")], 2]],
                    [
                        sym("nblks"),
                        sym("i64"),
                        [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob")], 8], 6]
                    ],
                    [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                ],
                [sym("tailcall"), "rt_w1d_sha256_midstate_raw", [sym("+"), sym("ob"), 16], sym("nblks"), sym("oo")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_sha256_midstate",
            [[sym("blk"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("wb"), sym("i64"), [sym("val->i64"), sym("blk")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("wb"), 7], 2], [sym("tailcall"), "rt_w1d_err_not_str_val"]],
                [
                    sym("let*"),
                    [
                        [sym("ob"), sym("i64"), [sym("-"), sym("wb"), 2]],
                        [sym("blen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob")], 8]]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("blen"), 0], [sym("!="), [sym("and"), sym("blen"), 63], 0]],
                        [sym("tailcall"), "rt_w1d_sha256_mid_bad_blk"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("hp0"), sym("i64"), [sym("hp-get")]],
                            [sym("lim"), sym("i64"), [sym("hl-get")]],
                            [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 56]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("!="), [sym("tc-load"), sym("arena-depth")], 0],
                                [sym("u<"), sym("nxt"), sym("hp0")],
                                [sym("u>"), sym("nxt"), sym("lim")]
                            ],
                            [sym("tailcall"), "rt_w1d_sha256_midstate_slow", sym("blk")]
                        ],
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [[sym("op"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]]],
                            [sym("store"), sym("i64"), sym("op"), 0, 14352],
                            [sym("store"), sym("i64"), sym("op"), 8, 32],
                            [sym("store"), sym("i64"), sym("op"), 48, 0],
                            [
                                sym("tailcall"),
                                "rt_w1d_sha256_midstate_raw",
                                [sym("+"), sym("ob"), 16],
                                [sym("shr"), sym("blen"), 6],
                                sym("hp0")
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Finalize SHA-256 from precomputed 32-byte midstate over `hdr || span[mp_i64..mp_i64+mlen)` with total byte length
# `pfx + len(hdr) + mlen`, writing `out_len` (`1..32`) bytes into `out_obj + 16` and scrubbing stack scratch.
# local
def xa_air_rt_w1d_sha256_from_mid_raw_routine():
    return [
        [
            sym("routine"),
            "rt_w1d_sha256_from_mid_raw",
            [
                [sym("st_p"), sym("i64")],
                [sym("hdr_obj"), sym("i64")],
                [sym("mp_i64"), sym("i64")],
                [sym("mlen"), sym("i64")],
                [sym("pfx"), sym("i64")],
                [sym("out_obj"), sym("i64")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("scratch"), sym("ptr"), [sym("alloca"), 160]],
                    [sym("mblk"), sym("ptr"), [sym("ptr+"), sym("scratch"), 32]],
                    [sym("sptr"), sym("ptr"), [sym("i64->ptr"), sym("st_p")]],
                    [sym("hp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("hdr_obj"), 16]]],
                    [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hdr_obj")], 8]],
                    [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("mp_i64")]],
                    [sym("olen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("out_obj")], 8]],
                    [sym("tot_tail"), sym("i64"), [sym("+"), sym("hlen"), sym("mlen")]],
                    [
                        sym("tot_bits_be"),
                        sym("i64"),
                        [sym("bswap64"), [sym("shl"), [sym("+"), sym("pfx"), sym("tot_tail")], 3]]
                    ],
                    [
                        sym("shani"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ],
                    [sym("wipe_n"), sym("i64"), 96]
                ],
                [sym("store"), sym("i64"), sym("scratch"), 0, [sym("load"), sym("i64"), sym("sptr"), 0]],
                [sym("store"), sym("i64"), sym("scratch"), 8, [sym("load"), sym("i64"), sym("sptr"), 8]],
                [sym("store"), sym("i64"), sym("scratch"), 16, [sym("load"), sym("i64"), sym("sptr"), 16]],
                [sym("store"), sym("i64"), sym("scratch"), 24, [sym("load"), sym("i64"), sym("sptr"), 24]],
                [
                    sym("if"),
                    [sym("<"), sym("tot_tail"), 56],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("mblk"), 0, 0],
                        [sym("store"), sym("i64"), sym("mblk"), 8, 0],
                        [sym("store"), sym("i64"), sym("mblk"), 16, 0],
                        [sym("store"), sym("i64"), sym("mblk"), 24, 0],
                        [sym("store"), sym("i64"), sym("mblk"), 32, 0],
                        [sym("store"), sym("i64"), sym("mblk"), 40, 0],
                        [sym("store"), sym("i64"), sym("mblk"), 48, 0],
                        [
                            sym("let"),
                            [[sym("i"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("i"), 8], sym("hlen")],
                                [sym("store"), sym("i64"), sym("mblk"), sym("i"), [sym("load"), sym("i64"), sym("hp"), sym("i")]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("hlen")],
                                [sym("store"), sym("i8"), sym("mblk"), sym("i"), [sym("load"), sym("i8"), sym("hp"), sym("i")]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("j"), sym("i64"), 0], [sym("dst"), sym("ptr"), [sym("ptr+"), sym("mblk"), sym("hlen")]]],
                            [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("j"), 8], sym("mlen")],
                                [sym("store"), sym("i64"), sym("dst"), sym("j"), [sym("load"), sym("i64"), sym("mp"), sym("j")]],
                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 8]]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("j"), sym("mlen")],
                                [sym("store"), sym("i8"), sym("dst"), sym("j"), [sym("load"), sym("i8"), sym("mp"), sym("j")]],
                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                            ]
                        ],
                        [sym("store"), sym("i8"), sym("mblk"), sym("tot_tail"), [sym("trunc"), sym("i8"), 128]],
                        [sym("store"), sym("i64"), sym("mblk"), 56, sym("tot_bits_be")],
                        [
                            sym("if"),
                            [sym("!="), sym("shani"), 0],
                            [
                                sym("call-void"),
                                "rt_sha256_blocks_shani",
                                sym("scratch"),
                                [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                1
                            ],
                            [
                                sym("call-void"),
                                "rt_w1d_sha256_blocks_scalar",
                                sym("scratch"),
                                [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                1
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("fill"), sym("i64"), 0], [sym("hpos"), sym("i64"), 0], [sym("mpos"), sym("i64"), 0]],
                        [sym("set!"), sym("wipe_n"), 160],
                        [
                            sym("if"),
                            [sym(">="), sym("hlen"), 64],
                            [
                                sym("let"),
                                [[sym("nb"), sym("i64"), [sym("shr"), sym("hlen"), 6]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("shani"), 0],
                                    [
                                        sym("call-void"),
                                        "rt_sha256_blocks_shani",
                                        sym("scratch"),
                                        [sym("+"), sym("hdr_obj"), 16],
                                        sym("nb")
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_sha256_blocks_scalar",
                                        sym("scratch"),
                                        [sym("+"), sym("hdr_obj"), 16],
                                        sym("nb")
                                    ]
                                ],
                                [sym("set!"), sym("hpos"), [sym("shl"), sym("nb"), 6]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("hrem"), sym("i64"), [sym("-"), sym("hlen"), sym("hpos")]],
                                [sym("hsrc"), sym("ptr"), [sym("ptr+"), sym("hp"), sym("hpos")]],
                                [sym("hi"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("hi"), sym("hrem")],
                                [sym("store"), sym("i8"), sym("mblk"), sym("hi"), [sym("load"), sym("i8"), sym("hsrc"), sym("hi")]],
                                [sym("set!"), sym("hi"), [sym("+"), sym("hi"), 1]]
                            ],
                            [sym("set!"), sym("fill"), sym("hrem")]
                        ],
                        [
                            sym("if"),
                            [sym(">"), sym("fill"), 0],
                            [
                                sym("let"),
                                [[sym("need"), sym("i64"), [sym("-"), 64, sym("fill")]]],
                                [
                                    sym("if"),
                                    [sym(">="), sym("mlen"), sym("need")],
                                    [
                                        sym("let"),
                                        [[sym("k"), sym("i64"), 0], [sym("dst"), sym("ptr"), [sym("ptr+"), sym("mblk"), sym("fill")]]],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), sym("need")],
                                            [sym("store"), sym("i8"), sym("dst"), sym("k"), [sym("load"), sym("i8"), sym("mp"), sym("k")]],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("shani"), 0],
                                            [
                                                sym("call-void"),
                                                "rt_sha256_blocks_shani",
                                                sym("scratch"),
                                                [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                                1
                                            ],
                                            [
                                                sym("call-void"),
                                                "rt_w1d_sha256_blocks_scalar",
                                                sym("scratch"),
                                                [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                                1
                                            ]
                                        ],
                                        [sym("set!"), sym("fill"), 0],
                                        [sym("set!"), sym("mpos"), sym("need")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("k"), sym("i64"), 0], [sym("dst"), sym("ptr"), [sym("ptr+"), sym("mblk"), sym("fill")]]],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), sym("mlen")],
                                            [sym("store"), sym("i8"), sym("dst"), sym("k"), [sym("load"), sym("i8"), sym("mp"), sym("k")]],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [sym("set!"), sym("fill"), [sym("+"), sym("fill"), sym("mlen")]],
                                        [sym("set!"), sym("mpos"), sym("mlen")]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), [sym("-"), sym("mlen"), sym("mpos")], 64],
                            [
                                sym("let"),
                                [[sym("nb"), sym("i64"), [sym("shr"), [sym("-"), sym("mlen"), sym("mpos")], 6]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("shani"), 0],
                                    [
                                        sym("call-void"),
                                        "rt_sha256_blocks_shani",
                                        sym("scratch"),
                                        [sym("+"), sym("mp_i64"), sym("mpos")],
                                        sym("nb")
                                    ],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_sha256_blocks_scalar",
                                        sym("scratch"),
                                        [sym("+"), sym("mp_i64"), sym("mpos")],
                                        sym("nb")
                                    ]
                                ],
                                [sym("set!"), sym("mpos"), [sym("+"), sym("mpos"), [sym("shl"), sym("nb"), 6]]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("mrem"), sym("i64"), [sym("-"), sym("mlen"), sym("mpos")]],
                                [sym("msrc"), sym("ptr"), [sym("ptr+"), sym("mp"), sym("mpos")]],
                                [sym("mi"), sym("i64"), 0]
                            ],
                            [
                                sym("while"),
                                [sym("<"), sym("mi"), sym("mrem")],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    sym("mblk"),
                                    [sym("+"), sym("fill"), sym("mi")],
                                    [sym("load"), sym("i8"), sym("msrc"), sym("mi")]
                                ],
                                [sym("set!"), sym("mi"), [sym("+"), sym("mi"), 1]]
                            ],
                            [sym("set!"), sym("fill"), [sym("+"), sym("fill"), sym("mrem")]]
                        ],
                        [sym("store"), sym("i8"), sym("mblk"), sym("fill"), [sym("trunc"), sym("i8"), 128]],
                        [
                            sym("let"),
                            [[sym("zi"), sym("i64"), [sym("+"), sym("fill"), 1]]],
                            [
                                sym("if"),
                                [sym(">="), sym("fill"), 56],
                                [
                                    sym("progn"),
                                    [
                                        sym("while"),
                                        [sym("<"), sym("zi"), 120],
                                        [sym("store"), sym("i8"), sym("mblk"), sym("zi"), [sym("trunc"), sym("i8"), 0]],
                                        [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 1]]
                                    ],
                                    [sym("store"), sym("i64"), sym("mblk"), 120, sym("tot_bits_be")],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("shani"), 0],
                                        [
                                            sym("call-void"),
                                            "rt_sha256_blocks_shani",
                                            sym("scratch"),
                                            [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                            2
                                        ],
                                        [
                                            sym("call-void"),
                                            "rt_w1d_sha256_blocks_scalar",
                                            sym("scratch"),
                                            [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                            2
                                        ]
                                    ]
                                ],
                                [
                                    sym("progn"),
                                    [
                                        sym("while"),
                                        [sym("<"), sym("zi"), 56],
                                        [sym("store"), sym("i8"), sym("mblk"), sym("zi"), [sym("trunc"), sym("i8"), 0]],
                                        [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 1]]
                                    ],
                                    [sym("store"), sym("i64"), sym("mblk"), 56, sym("tot_bits_be")],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("shani"), 0],
                                        [
                                            sym("call-void"),
                                            "rt_sha256_blocks_shani",
                                            sym("scratch"),
                                            [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                            1
                                        ],
                                        [
                                            sym("call-void"),
                                            "rt_w1d_sha256_blocks_scalar",
                                            sym("scratch"),
                                            [sym("+"), [sym("ptr->i64"), sym("scratch")], 32],
                                            1
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("out_obj"), 16]]],
                        [sym("wi"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<="), [sym("+"), sym("wi"), 4], sym("olen")],
                        [
                            sym("store"),
                            sym("i32"),
                            sym("op"),
                            sym("wi"),
                            [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), sym("wi")]]
                        ],
                        [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 4]]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("wi"), sym("olen")],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i32"),
                                sym("mblk"),
                                0,
                                [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), sym("wi")]]
                            ],
                            [
                                sym("let"),
                                [[sym("bi"), sym("i64"), 0], [sym("rem"), sym("i64"), [sym("-"), sym("olen"), sym("wi")]]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("bi"), sym("rem")],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        sym("op"),
                                        [sym("+"), sym("wi"), sym("bi")],
                                        [sym("load"), sym("i8"), sym("mblk"), sym("bi")]
                                    ],
                                    [sym("set!"), sym("bi"), [sym("+"), sym("bi"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("base"), sym("i64"), [sym("ptr->i64"), sym("scratch")]], [sym("zi"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("zi"), sym("wipe_n")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("zi")]], 0, 0],
                        [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 8]]
                    ]
                ],
                [sym("fence")],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("out_obj"), 2]]]
            ]
        ]
    ]

# Frameless tailcall entrypoint `bytes-sha256-from-midstate(st32, hdr, msg, prefix_bytes, out_len)` plus slow/error helpers.
# local
def xa_air_rt_w1d_sha256_from_mid_builtin():
    return [
        [
            sym("routine"),
            "rt_w1d_sha256_mid_bad_arg",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sha256_mid_bad_arg"]],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_sha256_from_mid_slow",
            [
                [sym("st32"), sym("val")],
                [sym("hdr"), sym("val")],
                [sym("msg"), sym("val")],
                [sym("pfx_v"), sym("val")],
                [sym("olen_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("pfx"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("pfx_v")], 3]],
                    [sym("olen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("olen_v")], 3]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("let"),
                        [
                            [
                                sym("hl"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hdr")], 2]], 8]
                            ],
                            [
                                sym("ml"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("msg")], 2]], 8]
                            ]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 1, [sym("shr"), [sym("+"), [sym("+"), sym("hl"), sym("ml")], 8], 6]]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("olen")]],
                        [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("st32")], 2]],
                        [sym("oh"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hdr")], 2]],
                        [sym("om"), sym("i64"), [sym("-"), [sym("val->i64"), sym("msg")], 2]],
                        [sym("ml"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om")], 8]],
                        [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_sha256_from_mid_raw",
                        [sym("+"), sym("os"), 16],
                        sym("oh"),
                        [sym("+"), sym("om"), 16],
                        sym("ml"),
                        sym("pfx"),
                        sym("oo")
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_sha256_from_midstate",
            [
                [sym("st32"), sym("val")],
                [sym("hdr"), sym("val")],
                [sym("msg"), sym("val")],
                [sym("pfx_v"), sym("val")],
                [sym("olen_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("st32")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hdr")]],
                    [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]],
                    [sym("wp"), sym("i64"), [sym("val->i64"), sym("pfx_v")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("olen_v")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("ws"), 7], 2],
                        [sym("!="), [sym("and"), sym("wh"), 7], 2],
                        [sym("!="), [sym("and"), sym("wm"), 7], 2]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wp"), 7], 0], [sym("!="), [sym("and"), sym("wo"), 7], 0]],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("os0"), sym("i64"), [sym("-"), sym("ws"), 2]],
                        [sym("oh0"), sym("i64"), [sym("-"), sym("wh"), 2]],
                        [sym("om0"), sym("i64"), [sym("-"), sym("wm"), 2]],
                        [sym("pfx"), sym("i64"), [sym("sar"), sym("wp"), 3]],
                        [sym("olen"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oh0")], 8]],
                        [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om0")], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os0")], 8], 32],
                            [sym("<"), sym("pfx"), 0],
                            [sym("!="), [sym("and"), sym("pfx"), 63], 0],
                            [sym(">"), sym("pfx"), 72057594037927936],
                            [sym("<"), sym("olen"), 1],
                            [sym(">"), sym("olen"), 32],
                            [sym(">"), [sym("+"), sym("hlen"), sym("mlen")], 536870912]
                        ],
                        [sym("tailcall"), "rt_w1d_sha256_mid_bad_arg"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("olen"), 24], -8]],
                            [sym("hp0"), sym("i64"), [sym("hp-get")]],
                            [sym("lim"), sym("i64"), [sym("hl-get")]],
                            [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), sym("totb")]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("!="), [sym("tc-load"), sym("arena-depth")], 0],
                                [sym("u<"), sym("nxt"), sym("hp0")],
                                [sym("u>"), sym("nxt"), sym("lim")]
                            ],
                            [
                                sym("tailcall"),
                                "rt_w1d_sha256_from_mid_slow",
                                sym("st32"),
                                sym("hdr"),
                                sym("msg"),
                                sym("pfx_v"),
                                sym("olen_v")
                            ]
                        ],
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [[sym("op"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]]],
                            [sym("store"), sym("i64"), sym("op"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 16]],
                            [sym("store"), sym("i64"), sym("op"), 8, sym("olen")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], -8, 0],
                            [
                                sym("tailcall"),
                                "rt_w1d_sha256_from_mid_raw",
                                [sym("+"), sym("os0"), 16],
                                sym("oh0"),
                                [sym("+"), sym("om0"), 16],
                                sym("mlen"),
                                sym("pfx"),
                                sym("hp0")
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Frameless tailcall entrypoint `bytes-sha256-slice(hdr, data, off, slen) -> str(32)` computing zero-copy
# SHA-256(hdr || data[off..off+slen)) via the shared SHA-NI / scalar streaming core.
# local
def xa_air_rt_w1d_sha256_slice_builtin():
    return [
        [
            sym("routine"),
            "rt_w1d_sha256_slice_bad_arg",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sha256_slice_bad_arg"]],
            [sym("ret"), [None]]
        ],
        [
            sym("routine"),
            "rt_w1d_sha256_slice_slow",
            [
                [sym("hdr"), sym("val")],
                [sym("data"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("slen_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3]],
                    [sym("slen"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("slen_v")], 3]]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [
                        sym("let"),
                        [
                            [
                                sym("hl"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hdr")], 2]], 8]
                            ]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            [sym("+"), 1, [sym("shr"), [sym("+"), [sym("+"), sym("hl"), sym("slen")], 8], 6]]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 32]],
                        [sym("oh"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hdr")], 2]],
                        [sym("od"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data")], 2]],
                        [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2]]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_sha256_from_mid_raw",
                        [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]],
                        sym("oh"),
                        [sym("+"), [sym("+"), sym("od"), 16], sym("off")],
                        sym("slen"),
                        0,
                        sym("oo")
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bytes_sha256_slice",
            [
                [sym("hdr"), sym("val")],
                [sym("data"), sym("val")],
                [sym("off_v"), sym("val")],
                [sym("slen_v"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hdr")]],
                    [sym("wd"), sym("i64"), [sym("val->i64"), sym("data")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("off_v")]],
                    [sym("wl"), sym("i64"), [sym("val->i64"), sym("slen_v")]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wh"), 7], 2], [sym("!="), [sym("and"), sym("wd"), 7], 2]],
                    [sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("and"), sym("wo"), 7], 0], [sym("!="), [sym("and"), sym("wl"), 7], 0]],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                [
                    sym("let*"),
                    [
                        [sym("oh0"), sym("i64"), [sym("-"), sym("wh"), 2]],
                        [sym("od0"), sym("i64"), [sym("-"), sym("wd"), 2]],
                        [sym("off"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("slen"), sym("i64"), [sym("sar"), sym("wl"), 3]],
                        [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oh0")], 8]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("od0")], 8]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("off"), 0],
                            [sym("<"), sym("slen"), 0],
                            [sym(">"), sym("off"), sym("dlen")],
                            [sym(">"), sym("slen"), [sym("-"), sym("dlen"), sym("off")]],
                            [sym(">"), [sym("+"), sym("hlen"), sym("slen")], 536870912]
                        ],
                        [sym("tailcall"), "rt_w1d_sha256_slice_bad_arg"]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("hp0"), sym("i64"), [sym("hp-get")]],
                            [sym("lim"), sym("i64"), [sym("hl-get")]],
                            [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 56]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                                [sym("!="), [sym("tc-load"), sym("arena-depth")], 0],
                                [sym("u<"), sym("nxt"), sym("hp0")],
                                [sym("u>"), sym("nxt"), sym("lim")]
                            ],
                            [sym("tailcall"), "rt_w1d_sha256_slice_slow", sym("hdr"), sym("data"), sym("off_v"), sym("slen_v")]
                        ],
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("let"),
                            [[sym("op"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]]],
                            [sym("store"), sym("i64"), sym("op"), 0, 14352],
                            [sym("store"), sym("i64"), sym("op"), 8, 32],
                            [sym("store"), sym("i64"), sym("op"), 48, 0],
                            [
                                sym("tailcall"),
                                "rt_w1d_sha256_from_mid_raw",
                                [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]],
                                sym("oh0"),
                                [sym("+"), [sym("+"), sym("od0"), 16], sym("off")],
                                sym("slen"),
                                0,
                                sym("hp0")
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Sharded MADV_DONTDUMP cache acquisition and rollback helpers for QUIC v1 packet protection SecretSlots.
# Bundle layout in SecretSlot `h`: `aead_key(16/32) || iv(12) || hp_key(16/32)` (44 B suite 1, 76 B suites 2..3).
# local
def xa_air_rt_w1d_sslot_quic_cache():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_gcm_abort",
            [[sym("ep"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("ep"), 0], [sym("ret")]],
            [
                sym("let"),
                [[sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]]],
                [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                [sym("store-rel"), sym("i64"), sym("e"), 0, 0],
                [sym("store-rel"), sym("i64"), sym("e"), 16, 0],
                [
                    sym("let"),
                    [[sym("u"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("e"), 32], 1]]],
                    [sym("store"), sym("i64"), sym("e"), 32, sym("u")],
                    [sym("if"), [sym("=="), sym("u"), 0], [sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]]
                ],
                [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_quic_acquire",
            [
                [sym("h"), sym("i64")],
                [sym("suite"), sym("i64")],
                [sym("fl"), sym("i64")],
                [sym("rawbuf"), sym("ptr")],
                [sym("info"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("store"), sym("i64"), sym("info"), 0, 0],
            [sym("store"), sym("i64"), sym("info"), 8, 0],
            [sym("store"), sym("i64"), sym("info"), 16, 0],
            [sym("if"), [sym("<="), sym("h"), 0], [sym("ret"), -1]],
            [
                sym("let*"),
                [
                    [sym("kl"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 1], 16, 32]],
                    [sym("want"), sym("i64"), [sym("+"), [sym("+"), sym("kl"), 12], sym("kl")]],
                    [sym("calg"), sym("i64"), [sym("+"), 30, sym("suite")]],
                    [sym("idx"), sym("i64"), [sym("and"), sym("h"), 4095]],
                    [sym("gen"), sym("i64"), [sym("shr"), sym("h"), 12]],
                    [sym("hdr"), sym("ptr"), [sym("i64->ptr"), [sym("call"), "rt_w1d_sslot_hdr"]]],
                    [sym("tbl"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 8]],
                    [sym("hasc"), sym("i64"), 0],
                    [sym("x64p"), sym("i64"), 0]
                ],
                [
                    sym("impl"),
                    [sym("x86-64"), [sym("progn"), [sym("set!"), sym("hasc"), 1], [sym("set!"), sym("x64p"), 1]]],
                    [sym("aarch64"), [sym("set!"), sym("hasc"), 1]],
                    [sym("portable"), [sym("set!"), sym("hasc"), 0]]
                ],
                [sym("if"), [sym("or"), [sym("<="), sym("gen"), 0], [sym("=="), sym("tbl"), 0]], [sym("ret"), -1]],
                [
                    sym("let"),
                    [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 7]]]]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("or"), [sym("=="), sym("suite"), 1], [sym("=="), sym("suite"), 2]],
                            [sym("and"), [sym("!="), sym("hasc"), 0], [sym("!="), [sym("and"), sym("fl"), 2], 0]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("c0"), sym("i64"), [sym("load-acq"), sym("i64"), sym("hdr"), 32]],
                                [
                                    sym("ctbl"),
                                    sym("i64"),
                                    [sym("if"), [sym("!="), sym("c0"), 0], sym("c0"), [sym("call"), "rt_w1d_sslot_gcm_table"]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("ctbl"), 0],
                                [
                                    sym("let"),
                                    [[sym("sh"), sym("i64"), 0], [sym("st_p"), sym("i64"), 1], [sym("k"), sym("i64"), 0]],
                                    [
                                        sym("impl"),
                                        [sym("wasm32"), [sym("progn")]],
                                        [
                                            sym("portable"),
                                            [
                                                sym("let"),
                                                [[sym("b"), sym("i64"), [sym("tc-load"), sym("base")]]],
                                                [
                                                    sym("set!"),
                                                    sym("sh"),
                                                    [sym("and"), [sym("+"), [sym("shr"), sym("b"), 14], [sym("shr"), sym("b"), 18]], 15]
                                                ]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("!="),
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0],
                                                    0
                                                ],
                                                [sym("set!"), sym("st_p"), 0]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("sbase"), sym("i64"), [sym("+"), sym("ctbl"), [sym("shl"), sym("sh"), 15]]]],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), 4],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("ep"),
                                                        sym("i64"),
                                                        [
                                                            sym("+"),
                                                            sym("sbase"),
                                                            [sym("shl"), [sym("and"), [sym("+"), [sym("+"), sym("h"), sym("calg")], sym("k")], 15], 11]
                                                        ]
                                                    ],
                                                    [sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("and"),
                                                        [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 0], sym("h")],
                                                        [
                                                            sym("and"),
                                                            [sym("=="), [sym("load"), sym("i64"), sym("e"), 8], sym("calg")],
                                                            [
                                                                sym("and"),
                                                                [sym("=="), [sym("load"), sym("i64"), sym("e"), 24], sym("fl")],
                                                                [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 16], 2]
                                                            ]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), sym("st_p"), 0],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), [sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                                            [
                                                                sym("progn"),
                                                                [sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                [sym("store"), sym("i64"), sym("info"), 8, 2],
                                                                [sym("ret"), 1]
                                                            ],
                                                            [sym("ret"), -1]
                                                        ],
                                                        [
                                                            sym("progn"),
                                                            [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                                                            [
                                                                sym("if"),
                                                                [
                                                                    sym("and"),
                                                                    [sym("=="), [sym("load"), sym("i64"), sym("e"), 0], sym("h")],
                                                                    [
                                                                        sym("and"),
                                                                        [sym("=="), [sym("load"), sym("i64"), sym("e"), 8], sym("calg")],
                                                                        [
                                                                            sym("and"),
                                                                            [sym("=="), [sym("load"), sym("i64"), sym("e"), 24], sym("fl")],
                                                                            [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 16], 2]
                                                                        ]
                                                                    ]
                                                                ],
                                                                [
                                                                    sym("if"),
                                                                    [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0], sym("gen")],
                                                                    [
                                                                        sym("progn"),
                                                                        [sym("store"), sym("i64"), sym("e"), 32, [sym("+"), [sym("load"), sym("i64"), sym("e"), 32], 1]],
                                                                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        [sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                        [sym("store"), sym("i64"), sym("info"), 8, 2],
                                                                        [sym("ret"), 1]
                                                                    ],
                                                                    [sym("progn"), [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")], [sym("ret"), -1]]
                                                                ]
                                                            ],
                                                            [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("call"), "rt_w1d_sslot_meta_len", sym("h")], sym("want")],
                                            [sym("ret"), -1]
                                        ],
                                        [sym("call-void"), "rt_w1d_sslot_mark_shard", sym("sh")],
                                        [sym("set!"), sym("k"), 0],
                                        [
                                            sym("while"),
                                            [sym("<"), sym("k"), 4],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("ep"),
                                                        sym("i64"),
                                                        [
                                                            sym("+"),
                                                            sym("sbase"),
                                                            [sym("shl"), [sym("and"), [sym("+"), [sym("+"), sym("h"), sym("calg")], sym("k")], 15], 11]
                                                        ]
                                                    ],
                                                    [sym("e"), sym("ptr"), [sym("i64->ptr"), sym("ep")]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), [sym("load-acq"), sym("i64"), sym("e"), 32], 0],
                                                    [
                                                        sym("progn"),
                                                        [sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                                                        [
                                                            sym("if"),
                                                            [sym("=="), [sym("load"), sym("i64"), sym("e"), 32], 0],
                                                            [
                                                                sym("let"),
                                                                [[sym("got"), sym("i64"), [sym("call"), "rt_w1d_sslot_read", sym("h"), sym("rawbuf")]]],
                                                                [
                                                                    sym("if"),
                                                                    [
                                                                        sym("and"),
                                                                        [sym("=="), sym("got"), sym("want")],
                                                                        [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0], sym("gen")]
                                                                    ],
                                                                    [
                                                                        sym("progn"),
                                                                        [
                                                                            sym("if"),
                                                                            [sym("!="), [sym("load"), sym("i64"), sym("e"), 16], 0],
                                                                            [sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]
                                                                        ],
                                                                        [sym("store"), sym("i64"), sym("e"), 8, sym("calg")],
                                                                        [sym("store"), sym("i64"), sym("e"), 24, sym("fl")],
                                                                        [sym("store"), sym("i64"), sym("e"), 32, 1],
                                                                        [sym("memcpy"), [sym("ptr+"), sym("e"), 40], [sym("ptr+"), sym("rawbuf"), sym("kl")], 12],
                                                                        [
                                                                            sym("if"),
                                                                            [sym("or"), [sym("=="), sym("suite"), 2], [sym("=="), sym("x64p"), 0]],
                                                                            [
                                                                                sym("memcpy"),
                                                                                [sym("ptr+"), sym("e"), 1600],
                                                                                [sym("ptr+"), sym("rawbuf"), [sym("+"), sym("kl"), 12]],
                                                                                sym("kl")
                                                                            ]
                                                                        ],
                                                                        [sym("store-rel"), sym("i64"), sym("e"), 16, 1],
                                                                        [sym("store-rel"), sym("i64"), sym("e"), 0, sym("h")],
                                                                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        [sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                        [sym("store"), sym("i64"), sym("info"), 8, 1],
                                                                        [sym("store"), sym("i64"), sym("info"), 16, [sym("ptr->i64"), sym("rawbuf")]],
                                                                        [sym("ret"), 1]
                                                                    ],
                                                                    [
                                                                        sym("progn"),
                                                                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rawbuf"), 96],
                                                                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        [sym("ret"), -1]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        [sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("bp"), sym("i64"), [sym("call"), "rt_w1d_sslot_borrow", sym("h"), sym("want"), sym("rawbuf")]]],
                        [sym("if"), [sym("=="), sym("bp"), 0], [sym("ret"), -1]],
                        [sym("store"), sym("i64"), sym("info"), 16, sym("bp")],
                        [sym("ret"), 1]
                    ]
                ]
            ]
        ]
    ]

# RFC 9001 Section 5 header protection (AES-128/256-ECB & ChaCha20), AEAD slow dispatch, and RFC 9000 App A.3 PN.
# local
def xa_air_rt_w1d_sslot_quic_ops():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_quic_decode_pn",
            [[sym("largest"), sym("i64")], [sym("trunc_pn"), sym("i64")], [sym("pn_len"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("exp_pn"), sym("i64"), [sym("+"), sym("largest"), 1]],
                    [sym("pn_win"), sym("i64"), [sym("shl"), 1, [sym("shl"), sym("pn_len"), 3]]],
                    [sym("pn_hwin"), sym("i64"), [sym("shr"), sym("pn_win"), 1]],
                    [sym("pn_mask"), sym("i64"), [sym("-"), sym("pn_win"), 1]],
                    [sym("lim"), sym("i64"), [sym("shl"), 1, 62]],
                    [
                        sym("cand"),
                        sym("i64"),
                        [
                            sym("or"),
                            [sym("and"), sym("exp_pn"), [sym("xor"), sym("pn_mask"), -1]],
                            [sym("and"), sym("trunc_pn"), sym("pn_mask")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("<="), sym("cand"), [sym("-"), sym("exp_pn"), sym("pn_hwin")]],
                        [sym("<"), sym("cand"), [sym("-"), sym("lim"), sym("pn_win")]]
                    ],
                    [sym("ret"), [sym("+"), sym("cand"), sym("pn_win")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym(">"), sym("cand"), [sym("+"), sym("exp_pn"), sym("pn_hwin")]],
                        [sym(">="), sym("cand"), sym("pn_win")]
                    ],
                    [sym("ret"), [sym("-"), sym("cand"), sym("pn_win")]]
                ],
                [sym("ret"), sym("cand")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_quic_hp",
            [
                [sym("suite"), sym("i64")],
                [sym("fl"), sym("i64")],
                [sym("hpp"), sym("i64")],
                [sym("cep"), sym("i64")],
                [sym("cmode"), sym("i64")],
                [sym("samplep"), sym("i64")],
                [sym("maskp"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("suite"), 1],
                [
                    sym("let"),
                    [[sym("c5"), sym("i64"), 0]],
                    [
                        sym("impl"),
                        [sym("x86-64"), [sym("set!"), sym("c5"), 1]],
                        [sym("portable"), [sym("set!"), sym("c5"), 0]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), [sym("and"), sym("fl"), 2], 0],
                            [sym("!="), sym("c5"), 0],
                            [sym("!="), sym("cep"), 0]
                        ],
                        [
                            sym("let"),
                            [[sym("ctx"), sym("ptr"), [sym("alloca"), 40]]],
                            [sym("store"), sym("i64"), sym("ctx"), 0, sym("hpp")],
                            [sym("store"), sym("i64"), sym("ctx"), 8, sym("samplep")],
                            [sym("store"), sym("i64"), sym("ctx"), 16, sym("maskp")],
                            [sym("store"), sym("i64"), sym("ctx"), 24, [sym("+"), sym("cep"), 1536]],
                            [sym("store"), sym("i64"), sym("ctx"), 32, sym("cmode")],
                            [sym("call"), "rt_aead_aes128_ecb_hw", [sym("ptr->i64"), sym("ctx")]],
                            [sym("ret")]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("kp_use"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("cep"), 0], [sym("=="), sym("cmode"), 2]],
                                    [sym("+"), sym("cep"), 1600],
                                    sym("hpp")
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("fl"), 2], 0],
                            [
                                sym("let"),
                                [[sym("ctx"), sym("ptr"), [sym("alloca"), 40]]],
                                [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp_use")],
                                [sym("store"), sym("i64"), sym("ctx"), 8, sym("samplep")],
                                [sym("store"), sym("i64"), sym("ctx"), 16, sym("maskp")],
                                [sym("store"), sym("i64"), sym("ctx"), 24, 0],
                                [sym("store"), sym("i64"), sym("ctx"), 32, 0],
                                [sym("call"), "rt_aead_aes128_ecb_hw", [sym("ptr->i64"), sym("ctx")]]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_w1d_aes_ecb_enc_sw_run", sym("kp_use"), 10, sym("samplep"), sym("maskp")],
                                [sym("call-void"), "rt_w1d_aes_scrub_stack"]
                            ]
                        ]
                    ],
                    [sym("ret")]
                ]
            ],
            [
                sym("if"),
                [sym("=="), sym("suite"), 2],
                [
                    sym("let"),
                    [
                        [
                            sym("kp_use"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("cep"), 0], [sym("=="), sym("cmode"), 2]],
                                [sym("+"), sym("cep"), 1600],
                                sym("hpp")
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 2], 0],
                        [
                            sym("let"),
                            [[sym("ctx"), sym("ptr"), [sym("alloca"), 40]]],
                            [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp_use")],
                            [sym("store"), sym("i64"), sym("ctx"), 8, sym("samplep")],
                            [sym("store"), sym("i64"), sym("ctx"), 16, sym("maskp")],
                            [sym("store"), sym("i64"), sym("ctx"), 24, 14],
                            [sym("store"), sym("i64"), sym("ctx"), 32, 0],
                            [sym("call"), "rt_aead_aes_ecb_hw", [sym("ptr->i64"), sym("ctx")]]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_w1d_aes_ecb_enc_sw_run", sym("kp_use"), 14, sym("samplep"), sym("maskp")],
                            [sym("call-void"), "rt_w1d_aes_scrub_stack"]
                        ]
                    ],
                    [sym("ret")]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("ctr"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("samplep")], 0]]
                    ],
                    [sym("blk"), sym("ptr"), [sym("alloca"), 64]]
                ],
                [
                    sym("call-void"),
                    "rt_w1d_chacha20_block_sw",
                    sym("hpp"),
                    [sym("+"), sym("samplep"), 4],
                    sym("ctr"),
                    sym("blk")
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("maskp")],
                    0,
                    [sym("load"), sym("i64"), sym("blk"), 0]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("blk"), 64]
            ]
        ],
        [
            sym("routine"),
            "rt_w1d_sslot_quic_aead",
            [
                [sym("suite"), sym("i64")],
                [sym("fl"), sym("i64")],
                [sym("kp"), sym("i64")],
                [sym("cep"), sym("i64")],
                [sym("cmode"), sym("i64")],
                [sym("np"), sym("i64")],
                [sym("ap"), sym("i64")],
                [sym("alen"), sym("i64")],
                [sym("ip"), sym("i64")],
                [sym("plen"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("tagp"), sym("i64")],
                [sym("isdec"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("or"), [sym("=="), sym("suite"), 1], [sym("=="), sym("suite"), 2]],
                [
                    sym("let"),
                    [[sym("ctx"), sym("ptr"), [sym("alloca"), 112]]],
                    [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                    [sym("store"), sym("i64"), sym("ctx"), 8, sym("np")],
                    [sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
                    [sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                    [sym("store"), sym("i64"), sym("ctx"), 32, sym("ip")],
                    [sym("store"), sym("i64"), sym("ctx"), 40, sym("plen")],
                    [sym("store"), sym("i64"), sym("ctx"), 48, sym("op")],
                    [sym("store"), sym("i64"), sym("ctx"), 56, sym("tagp")],
                    [sym("store"), sym("i64"), sym("ctx"), 64, sym("isdec")],
                    [sym("store"), sym("i64"), sym("ctx"), 72, sym("fl")],
                    [sym("store"), sym("i64"), sym("ctx"), 80, 12],
                    [sym("store"), sym("i64"), sym("ctx"), 88, sym("cep")],
                    [sym("store"), sym("i64"), sym("ctx"), 96, sym("cmode")],
                    [sym("store"), sym("i64"), sym("ctx"), 104, 0],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("fl"), 2], 0],
                        [
                            sym("if"),
                            [sym("=="), sym("suite"), 1],
                            [sym("ret"), [sym("call"), "rt_aead_aes128_gcm_hw", [sym("ptr->i64"), sym("ctx")]]],
                            [sym("ret"), [sym("call"), "rt_aead_aes256_gcm_hw", [sym("ptr->i64"), sym("ctx")]]]
                        ],
                        [
                            sym("ret"),
                            [sym("call"), "rt_w1d_aes_gcm_sw", sym("ctx"), [sym("if"), [sym("=="), sym("suite"), 1], 10, 14]]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("fl"), 68], 0],
                [
                    sym("let"),
                    [[sym("ctx"), sym("ptr"), [sym("alloca"), 88]]],
                    [sym("call-void"), "rt_w1d_cc_ctx_init", sym("ctx"), sym("kp"), sym("np"), sym("ap"), sym("alen")],
                    [
                        sym("ret"),
                        [sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("ip"), sym("plen"), sym("op"), sym("isdec")]
                    ]
                ]
            ],
            [
                sym("let"),
                [[sym("otk"), sym("ptr"), [sym("alloca"), 64]], [sym("ok"), sym("i64"), 0]],
                [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")],
                [
                    sym("if"),
                    [sym("=="), sym("isdec"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym(">"), sym("plen"), 0],
                            [
                                sym("call-void"),
                                "rt_w1d_chacha20_xor_sw",
                                sym("kp"),
                                sym("np"),
                                1,
                                sym("ip"),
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
                            sym("tagp")
                        ],
                        [sym("set!"), sym("ok"), 1]
                    ],
                    [
                        sym("let"),
                        [[sym("tag"), sym("ptr"), [sym("alloca"), 16]]],
                        [
                            sym("call-void"),
                            "rt_w1d_poly1305_aead",
                            sym("otk"),
                            sym("ap"),
                            sym("alen"),
                            sym("ip"),
                            sym("plen"),
                            [sym("ptr->i64"), sym("tag")]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("call"), "rt_w1d_aead_tag_eq", [sym("ptr->i64"), sym("tag")], sym("tagp")], 1],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym(">"), sym("plen"), 0],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_chacha20_xor_sw",
                                        sym("kp"),
                                        sym("np"),
                                        1,
                                        sym("ip"),
                                        sym("plen"),
                                        sym("op")
                                    ]
                                ],
                                [sym("set!"), sym("ok"), 1]
                            ]
                        ],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16]
                    ]
                ],
                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64],
                [sym("ret"), sym("ok")]
            ]
        ]
    ]

# Raw-pointer QUIC v1 packet seal executor (`rt_w1d_sslot_quic_seal_exec`).
# local
def xa_air_rt_w1d_sslot_quic_seal_exec():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_quic_seal_exec",
            [
                [sym("suite"), sym("i64")],
                [sym("h"), sym("i64")],
                [sym("pn"), sym("i64")],
                [sym("pn_off"), sym("i64")],
                [sym("pn_len"), sym("i64")],
                [sym("ip"), sym("i64")],
                [sym("pt_len"), sym("i64")],
                [sym("op"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline")],
            [
                sym("let*"),
                [
                    [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]],
                    [sym("rawbuf"), sym("ptr"), [sym("alloca"), 96]],
                    [sym("info"), sym("ptr"), [sym("alloca"), 24]],
                    [
                        sym("acq"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_w1d_sslot_quic_acquire",
                            sym("h"),
                            sym("suite"),
                            sym("fl"),
                            sym("rawbuf"),
                            sym("info")
                        ]
                    ]
                ],
                [sym("if"), [sym("<"), sym("acq"), 0], [sym("ret"), -1]],
                [
                    sym("let*"),
                    [
                        [sym("cep"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0]],
                        [sym("cmode"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 8]],
                        [sym("basep"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 16]],
                        [sym("kl"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 1], 16, 32]],
                        [sym("kp"), sym("i64"), [sym("if"), [sym("=="), sym("cmode"), 2], 0, sym("basep")]],
                        [
                            sym("ivp"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("cmode"), 2],
                                [sym("+"), sym("cep"), 40],
                                [sym("+"), sym("basep"), sym("kl")]
                            ]
                        ],
                        [
                            sym("hpp"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("cmode"), 2],
                                [sym("+"), sym("cep"), 1600],
                                [sym("+"), sym("basep"), [sym("+"), sym("kl"), 12]]
                            ]
                        ],
                        [sym("hdr_len"), sym("i64"), [sym("+"), sym("pn_off"), sym("pn_len")]],
                        [sym("optr"), sym("ptr"), [sym("i64->ptr"), sym("op")]],
                        [sym("iv"), sym("ptr"), [sym("i64->ptr"), sym("ivp")]],
                        [
                            sym("b0"),
                            sym("i64"),
                            [
                                sym("or"),
                                [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("optr"), 0]], 252],
                                [sym("-"), sym("pn_len"), 1]
                            ]
                        ],
                        [sym("nonce"), sym("ptr"), [sym("alloca"), 16]],
                        [sym("mask"), sym("ptr"), [sym("alloca"), 16]],
                        [sym("ok"), sym("i64"), 0],
                        [sym("mc"), sym("i64"), 0]
                    ],
                    [sym("store"), sym("i8"), sym("optr"), 0, [sym("trunc"), sym("i8"), sym("b0")]],
                    [
                        sym("if"),
                        [sym("=="), sym("pn_len"), 4],
                        [
                            sym("store"),
                            sym("i32"),
                            [sym("i64->ptr"), [sym("+"), sym("op"), sym("pn_off")]],
                            0,
                            [sym("bswap32"), [sym("trunc"), sym("i32"), sym("pn")]]
                        ],
                        [
                            sym("let"),
                            [[sym("j"), sym("i64"), 0]],
                            [
                                sym("while"),
                                [sym("<"), sym("j"), sym("pn_len")],
                                [
                                    sym("store"),
                                    sym("i8"),
                                    [sym("i64->ptr"), [sym("+"), sym("op"), [sym("+"), sym("pn_off"), sym("j")]]],
                                    0,
                                    [
                                        sym("trunc"),
                                        sym("i8"),
                                        [
                                            sym("and"),
                                            [sym("shr"), sym("pn"), [sym("shl"), [sym("-"), [sym("-"), sym("pn_len"), 1], sym("j")], 3]],
                                            255
                                        ]
                                    ]
                                ],
                                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i32"), sym("nonce"), 0, [sym("load"), sym("i32"), sym("iv"), 0]],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("nonce"),
                        4,
                        [
                            sym("trunc"),
                            sym("i32"),
                            [
                                sym("xor"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("iv"), 4]],
                                [sym("zext"), sym("i64"), [sym("bswap32"), [sym("trunc"), sym("i32"), [sym("shr"), sym("pn"), 32]]]]
                            ]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i32"),
                        sym("nonce"),
                        8,
                        [
                            sym("trunc"),
                            sym("i32"),
                            [
                                sym("xor"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("iv"), 8]],
                                [sym("zext"), sym("i64"), [sym("bswap32"), [sym("trunc"), sym("i32"), sym("pn")]]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("or"), [sym("=="), sym("suite"), 1], [sym("=="), sym("suite"), 2]],
                            [sym("!="), [sym("and"), sym("fl"), 2], 0]
                        ],
                        [
                            sym("let"),
                            [[sym("ctx"), sym("ptr"), [sym("alloca"), 112]]],
                            [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                            [sym("store"), sym("i64"), sym("ctx"), 8, [sym("ptr->i64"), sym("nonce")]],
                            [sym("store"), sym("i64"), sym("ctx"), 16, sym("op")],
                            [sym("store"), sym("i64"), sym("ctx"), 24, sym("hdr_len")],
                            [sym("store"), sym("i64"), sym("ctx"), 32, sym("ip")],
                            [sym("store"), sym("i64"), sym("ctx"), 40, sym("pt_len")],
                            [sym("store"), sym("i64"), sym("ctx"), 48, [sym("+"), sym("op"), sym("hdr_len")]],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("ctx"),
                                56,
                                [sym("+"), sym("op"), [sym("+"), sym("hdr_len"), sym("pt_len")]]
                            ],
                            [sym("store"), sym("i64"), sym("ctx"), 64, 0],
                            [sym("store"), sym("i64"), sym("ctx"), 72, sym("fl")],
                            [sym("store"), sym("i64"), sym("ctx"), 80, 12],
                            [sym("store"), sym("i64"), sym("ctx"), 88, sym("cep")],
                            [sym("store"), sym("i64"), sym("ctx"), 96, sym("cmode")],
                            [sym("store"), sym("i64"), sym("ctx"), 104, 0],
                            [
                                sym("set!"),
                                sym("ok"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("suite"), 1],
                                    [sym("call"), "rt_aead_aes128_gcm_hw", [sym("ptr->i64"), sym("ctx")]],
                                    [sym("call"), "rt_aead_aes256_gcm_hw", [sym("ptr->i64"), sym("ctx")]]
                                ]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("ok"),
                            [
                                sym("call"),
                                "rt_w1d_sslot_quic_aead",
                                sym("suite"),
                                sym("fl"),
                                sym("kp"),
                                sym("cep"),
                                sym("cmode"),
                                [sym("ptr->i64"), sym("nonce")],
                                sym("op"),
                                sym("hdr_len"),
                                sym("ip"),
                                sym("pt_len"),
                                [sym("+"), sym("op"), sym("hdr_len")],
                                [sym("+"), sym("op"), [sym("+"), sym("hdr_len"), sym("pt_len")]],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("ok"), 1],
                        [
                            sym("let"),
                            [
                                [sym("b0_mask"), sym("i64"), [sym("-"), 31, [sym("and"), [sym("shr"), sym("b0"), 3], 16]]],
                                [sym("c5"), sym("i64"), 0]
                            ],
                            [
                                sym("impl"),
                                [sym("x86-64"), [sym("set!"), sym("c5"), 1]],
                                [sym("portable"), [sym("set!"), sym("c5"), 0]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("suite"), 1],
                                    [
                                        sym("and"),
                                        [sym("!="), [sym("and"), sym("fl"), 2], 0],
                                        [sym("and"), [sym("!="), sym("c5"), 0], [sym("!="), sym("cep"), 0]]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("ectx"), sym("ptr"), [sym("alloca"), 40]]],
                                    [sym("store"), sym("i64"), sym("ectx"), 0, sym("hpp")],
                                    [sym("store"), sym("i64"), sym("ectx"), 8, [sym("+"), sym("op"), [sym("+"), sym("pn_off"), 4]]],
                                    [sym("store"), sym("i64"), sym("ectx"), 16, [sym("ptr->i64"), sym("mask")]],
                                    [sym("store"), sym("i64"), sym("ectx"), 24, [sym("+"), sym("cep"), 1536]],
                                    [sym("store"), sym("i64"), sym("ectx"), 32, sym("cmode")],
                                    [sym("call"), "rt_aead_aes128_ecb_hw", [sym("ptr->i64"), sym("ectx")]]
                                ],
                                [
                                    sym("call-void"),
                                    "rt_w1d_sslot_quic_hp",
                                    sym("suite"),
                                    sym("fl"),
                                    sym("hpp"),
                                    sym("cep"),
                                    sym("cmode"),
                                    [sym("+"), sym("op"), [sym("+"), sym("pn_off"), 4]],
                                    [sym("ptr->i64"), sym("mask")]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i8"),
                                sym("optr"),
                                0,
                                [
                                    sym("trunc"),
                                    sym("i8"),
                                    [
                                        sym("xor"),
                                        sym("b0"),
                                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("mask"), 0]], sym("b0_mask")]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("pn_len"), 4],
                                [
                                    sym("let"),
                                    [[sym("pptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("op"), sym("pn_off")]]]],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        sym("pptr"),
                                        0,
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [
                                                sym("xor"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("pptr"), 0]],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("mask"), 1]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("j"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("j"), sym("pn_len")],
                                        [
                                            sym("let*"),
                                            [
                                                [
                                                    sym("pptr"),
                                                    sym("ptr"),
                                                    [sym("i64->ptr"), [sym("+"), sym("op"), [sym("+"), sym("pn_off"), sym("j")]]]
                                                ],
                                                [sym("cur"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("pptr"), 0]]]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i8"),
                                                sym("pptr"),
                                                0,
                                                [
                                                    sym("trunc"),
                                                    sym("i8"),
                                                    [
                                                        sym("xor"),
                                                        sym("cur"),
                                                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("mask"), [sym("+"), 1, sym("j")]]]
                                                    ]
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
                        sym("impl"),
                        [sym("wasm32"), [sym("progn")]],
                        [
                            sym("portable"),
                            [
                                sym("set!"),
                                sym("mc"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("cep"), 0],
                            [sym("or"), [sym("!="), sym("cmode"), 2], [sym("!="), sym("mc"), 0]]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("cmode"), 1], [sym("!="), sym("ok"), 1]],
                            [sym("call-void"), "rt_w1d_sslot_gcm_abort", sym("cep")],
                            [sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("basep"), [sym("ptr->i64"), sym("rawbuf")]],
                        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rawbuf"), 96]
                    ],
                    [sym("store-rel"), sym("i64"), sym("nonce"), 0, 0],
                    [sym("store-rel"), sym("i64"), sym("nonce"), 8, 0],
                    [sym("store-rel"), sym("i64"), sym("mask"), 0, 0],
                    [sym("store-rel"), sym("i64"), sym("mask"), 8, 0],
                    [sym("ret"), sym("ok")]
                ]
            ]
        ]
    ]

# Zero-allocation QUIC v1 packet seal builtin entrypoints (`secret-slot-quic-1rtt-seal-into`).
# local
def xa_air_rt_w1d_sslot_quic_seal_into():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_quic_seal_into",
            [
                [sym("affine"), sym("i64")],
                [sym("pkt"), sym("val")],
                [sym("suitev"), sym("val")],
                [sym("hv"), sym("val")],
                [sym("pnv"), sym("val")],
                [sym("pnoffv"), sym("val")],
                [sym("pnlenv"), sym("val")],
                [sym("pt"), sym("val")],
                [sym("ptlenv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("dw"), sym("i64"), [sym("val->i64"), sym("pkt")]],
                    [sym("sw"), sym("i64"), [sym("val->i64"), sym("pt")]],
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("suitev")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("pnoffv")]],
                    [sym("wl"), sym("i64"), [sym("val->i64"), sym("pnlenv")]],
                    [sym("wpl"), sym("i64"), [sym("val->i64"), sym("ptlenv")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [
                            sym("and"),
                            [
                                sym("or"),
                                [sym("or"), sym("ws"), sym("wh")],
                                [sym("or"), [sym("or"), sym("wo"), sym("wl")], sym("wpl")]
                            ],
                            7
                        ],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("pn"), sym("i64"), [sym("call"), "rt_w1d_val_to_i64", sym("pnv")]],
                        [sym("suite"), sym("i64"), [sym("sar"), sym("ws"), 3]],
                        [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3]],
                        [sym("pn_off"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("pn_len"), sym("i64"), [sym("sar"), sym("wl"), 3]],
                        [sym("pt_len"), sym("i64"), [sym("sar"), sym("wpl"), 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                        [sym("srclen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]],
                        [sym("same"), sym("i64"), [sym("if"), [sym("=="), sym("dw"), sym("sw")], 1, 0]],
                        [sym("u32lim"), sym("i64"), [sym("shl"), 1, 32]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("suite"), 1],
                            [sym(">"), sym("suite"), 3],
                            [sym("<"), sym("pn"), 0],
                            [sym(">="), sym("pn"), [sym("shl"), 1, 62]]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("pn_off"), 1],
                            [sym("<"), sym("pn_len"), 1],
                            [sym(">"), sym("pn_len"), 4],
                            [sym("<"), sym("pt_len"), 0],
                            [sym("<"), [sym("+"), sym("pn_len"), sym("pt_len")], 4]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym(">="), sym("pt_len"), sym("u32lim")],
                            [sym(">"), sym("pn_off"), [sym("-"), sym("dlen"), sym("pn_len")]]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("pt_len"), sym("u32lim")],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
                                [sym("ret"), [None]]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("hdr_len"), sym("i64"), [sym("+"), sym("pn_off"), sym("pn_len")]]],
                        [
                            sym("if"),
                            [sym(">="), sym("hdr_len"), sym("u32lim")],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), [sym("-"), sym("dlen"), sym("hdr_len")], 16],
                                [sym(">"), sym("pt_len"), [sym("-"), [sym("-"), sym("dlen"), sym("hdr_len")], 16]]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("same"), 0],
                            [sym("if"), [sym(">"), sym("pt_len"), sym("srclen")], [sym("tailcall"), "rt_prim_oob_val"]],
                            [
                                sym("if"),
                                [sym(">"), sym("pt_len"), [sym("-"), sym("srclen"), sym("hdr_len")]],
                                [sym("tailcall"), "rt_prim_oob_val"]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                                [sym("reuse"), sym("i64"), 0],
                                [sym("obj"), sym("i64"), 0],
                                [sym("dobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("pkt")], 5]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("affine"), 0],
                                    [sym("!="), sym("sb"), 2],
                                    [
                                        sym("or"),
                                        [
                                            sym("and"),
                                            [sym("=="), [sym("tc-load"), sym("arena-base")], 0],
                                            [
                                                sym("and"),
                                                [sym("u>="), sym("dobj"), [sym("tc-load"), sym("nursery-start")]],
                                                [sym("u<"), sym("dobj"), [sym("tc-load"), sym("nursery-end")]]
                                            ]
                                        ],
                                        [sym("=="), [sym("call"), "rt_w1d_vec_writable", sym("dobj")], 1]
                                    ]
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
                                        [sym("+"), 2, [sym("shr"), [sym("+"), sym("hdr_len"), sym("pt_len")], 4]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("reuse"), 0],
                                            [sym("shr"), [sym("and"), [sym("+"), sym("dlen"), 23], -8], 6],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("reuse"), 1],
                                [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("pkt")], 5]],
                                [
                                    sym("let"),
                                    [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 23], -8]]],
                                    [sym("set!"), sym("obj"), [sym("call"), "rt_alloc", sym("total")]],
                                    [
                                        sym("let"),
                                        [[sym("dsrc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("pkt")], 5]]],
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
                                    [
                                        sym("ip"),
                                        sym("i64"),
                                        [
                                            sym("+"),
                                            [sym("+"), [sym("val->i64"), sym("pt")], 11],
                                            [sym("if"), [sym("=="), sym("same"), 1], sym("hdr_len"), 0]
                                        ]
                                    ],
                                    [sym("op"), sym("i64"), [sym("+"), [sym("val->i64"), sym("res")], 11]],
                                    [
                                        sym("rc"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_w1d_sslot_quic_seal_exec",
                                            sym("suite"),
                                            sym("h"),
                                            sym("pn"),
                                            sym("pn_off"),
                                            sym("pn_len"),
                                            sym("ip"),
                                            sym("pt_len"),
                                            sym("op")
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("rc"), 1],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("rc"), 0],
                                            [
                                                sym("call-void"),
                                                "rt_w1d_sslot_zero_bytes",
                                                [sym("i64->ptr"), sym("op")],
                                                [sym("+"), sym("hdr_len"), [sym("+"), sym("pt_len"), 16]]
                                            ]
                                        ],
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                        [sym("ret"), [None]]
                                    ]
                                ],
                                [sym("ret"), sym("res")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_quic_1rtt_seal_into",
            [
                [sym("pkt"), sym("val")],
                [sym("suite"), sym("val")],
                [sym("h"), sym("val")],
                [sym("pn"), sym("val")],
                [sym("pnoff"), sym("val")],
                [sym("pnlen"), sym("val")],
                [sym("pt"), sym("val")],
                [sym("ptlen"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_sslot_quic_seal_into",
                0,
                sym("pkt"),
                sym("suite"),
                sym("h"),
                sym("pn"),
                sym("pnoff"),
                sym("pnlen"),
                sym("pt"),
                sym("ptlen")
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_secret_slot_quic_1rtt_seal_into",
            [
                [sym("pkt"), sym("val")],
                [sym("suite"), sym("val")],
                [sym("h"), sym("val")],
                [sym("pn"), sym("val")],
                [sym("pnoff"), sym("val")],
                [sym("pnlen"), sym("val")],
                [sym("pt"), sym("val")],
                [sym("ptlen"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_sslot_quic_seal_into",
                1,
                sym("pkt"),
                sym("suite"),
                sym("h"),
                sym("pn"),
                sym("pnoff"),
                sym("pnlen"),
                sym("pt"),
                sym("ptlen")
            ]
        ]
    ]

# Raw-pointer QUIC v1 packet open executor (`rt_w1d_sslot_quic_open_exec`).
# local
def xa_air_rt_w1d_sslot_quic_open_exec():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_quic_open_exec",
            [
                [sym("suite"), sym("i64")],
                [sym("h"), sym("i64")],
                [sym("largest"), sym("i64")],
                [sym("pn_off"), sym("i64")],
                [sym("sp"), sym("i64")],
                [sym("op"), sym("i64")],
                [sym("pkt_len"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard"), sym("noinline")],
            [
                sym("let*"),
                [
                    [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]],
                    [sym("rawbuf"), sym("ptr"), [sym("alloca"), 96]],
                    [sym("info"), sym("ptr"), [sym("alloca"), 24]],
                    [
                        sym("acq"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_w1d_sslot_quic_acquire",
                            sym("h"),
                            sym("suite"),
                            sym("fl"),
                            sym("rawbuf"),
                            sym("info")
                        ]
                    ]
                ],
                [sym("if"), [sym("<"), sym("acq"), 0], [sym("ret"), -1]],
                [
                    sym("let*"),
                    [
                        [sym("cep"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 0]],
                        [sym("cmode"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 8]],
                        [sym("basep"), sym("i64"), [sym("load"), sym("i64"), sym("info"), 16]],
                        [sym("kl"), sym("i64"), [sym("if"), [sym("=="), sym("suite"), 1], 16, 32]],
                        [sym("kp"), sym("i64"), [sym("if"), [sym("=="), sym("cmode"), 2], 0, sym("basep")]],
                        [
                            sym("ivp"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("cmode"), 2],
                                [sym("+"), sym("cep"), 40],
                                [sym("+"), sym("basep"), sym("kl")]
                            ]
                        ],
                        [
                            sym("hpp"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("cmode"), 2],
                                [sym("+"), sym("cep"), 1600],
                                [sym("+"), sym("basep"), [sym("+"), sym("kl"), 12]]
                            ]
                        ],
                        [sym("nonce"), sym("ptr"), [sym("alloca"), 16]],
                        [sym("mask"), sym("ptr"), [sym("alloca"), 16]],
                        [sym("sptr"), sym("ptr"), [sym("i64->ptr"), sym("sp")]],
                        [sym("optr"), sym("ptr"), [sym("i64->ptr"), sym("op")]],
                        [sym("iv"), sym("ptr"), [sym("i64->ptr"), sym("ivp")]],
                        [sym("c5"), sym("i64"), 0]
                    ],
                    [
                        sym("impl"),
                        [sym("x86-64"), [sym("set!"), sym("c5"), 1]],
                        [sym("portable"), [sym("set!"), sym("c5"), 0]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("=="), sym("suite"), 1],
                            [
                                sym("and"),
                                [sym("!="), [sym("and"), sym("fl"), 2], 0],
                                [sym("and"), [sym("!="), sym("c5"), 0], [sym("!="), sym("cep"), 0]]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("ectx"), sym("ptr"), [sym("alloca"), 40]]],
                            [sym("store"), sym("i64"), sym("ectx"), 0, sym("hpp")],
                            [sym("store"), sym("i64"), sym("ectx"), 8, [sym("+"), sym("sp"), [sym("+"), sym("pn_off"), 4]]],
                            [sym("store"), sym("i64"), sym("ectx"), 16, [sym("ptr->i64"), sym("mask")]],
                            [sym("store"), sym("i64"), sym("ectx"), 24, [sym("+"), sym("cep"), 1536]],
                            [sym("store"), sym("i64"), sym("ectx"), 32, sym("cmode")],
                            [sym("call"), "rt_aead_aes128_ecb_hw", [sym("ptr->i64"), sym("ectx")]]
                        ],
                        [
                            sym("call-void"),
                            "rt_w1d_sslot_quic_hp",
                            sym("suite"),
                            sym("fl"),
                            sym("hpp"),
                            sym("cep"),
                            sym("cmode"),
                            [sym("+"), sym("sp"), [sym("+"), sym("pn_off"), 4]],
                            [sym("ptr->i64"), sym("mask")]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("prot_b0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sptr"), 0]]],
                            [sym("b0_mask"), sym("i64"), [sym("-"), 31, [sym("and"), [sym("shr"), sym("prot_b0"), 3], 16]]],
                            [
                                sym("b0"),
                                sym("i64"),
                                [
                                    sym("xor"),
                                    sym("prot_b0"),
                                    [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("mask"), 0]], sym("b0_mask")]
                                ]
                            ],
                            [sym("pn_len"), sym("i64"), [sym("+"), [sym("and"), sym("b0"), 3], 1]],
                            [sym("hdr_len"), sym("i64"), [sym("+"), sym("pn_off"), sym("pn_len")]],
                            [sym("pt_len"), sym("i64"), [sym("-"), [sym("-"), sym("pkt_len"), sym("hdr_len")], 16]],
                            [sym("trunc_pn"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("op"), sym("sp")], [sym(">"), sym("pn_off"), 1]],
                            [
                                sym("memcpy"),
                                [sym("i64->ptr"), [sym("+"), sym("op"), 1]],
                                [sym("i64->ptr"), [sym("+"), sym("sp"), 1]],
                                [sym("-"), sym("pn_off"), 1]
                            ]
                        ],
                        [sym("store"), sym("i8"), sym("optr"), 0, [sym("trunc"), sym("i8"), sym("b0")]],
                        [
                            sym("if"),
                            [sym("=="), sym("pn_len"), 4],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("pnb32"),
                                        sym("i32"),
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [
                                                sym("xor"),
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("sp"), sym("pn_off")]], 0]
                                                ],
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("mask"), 1]]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("store"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("op"), sym("pn_off")]], 0, sym("pnb32")],
                                [sym("set!"), sym("trunc_pn"), [sym("zext"), sym("i64"), [sym("bswap32"), sym("pnb32")]]]
                            ],
                            [
                                sym("let"),
                                [[sym("j"), sym("i64"), 0]],
                                [
                                    sym("while"),
                                    [sym("<"), sym("j"), sym("pn_len")],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("pnb"),
                                                sym("i64"),
                                                [
                                                    sym("xor"),
                                                    [
                                                        sym("zext"),
                                                        sym("i64"),
                                                        [
                                                            sym("load"),
                                                            sym("i8"),
                                                            [sym("i64->ptr"), [sym("+"), sym("sp"), [sym("+"), sym("pn_off"), sym("j")]]],
                                                            0
                                                        ]
                                                    ],
                                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("mask"), [sym("+"), 1, sym("j")]]]
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("trunc_pn"), [sym("or"), [sym("shl"), sym("trunc_pn"), 8], sym("pnb")]],
                                        [
                                            sym("store"),
                                            sym("i8"),
                                            [sym("i64->ptr"), [sym("+"), sym("op"), [sym("+"), sym("pn_off"), sym("j")]]],
                                            0,
                                            [sym("trunc"), sym("i8"), sym("pnb")]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("full_pn"),
                                    sym("i64"),
                                    [sym("call"), "rt_w1d_sslot_quic_decode_pn", sym("largest"), sym("trunc_pn"), sym("pn_len")]
                                ],
                                [sym("ok"), sym("i64"), 0],
                                [sym("aead_ran"), sym("i64"), 0],
                                [sym("mc"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym(">="), sym("full_pn"), 0], [sym("<"), sym("full_pn"), [sym("shl"), 1, 62]]],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i32"), sym("nonce"), 0, [sym("load"), sym("i32"), sym("iv"), 0]],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        sym("nonce"),
                                        4,
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [
                                                sym("xor"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("iv"), 4]],
                                                [
                                                    sym("zext"),
                                                    sym("i64"),
                                                    [sym("bswap32"), [sym("trunc"), sym("i32"), [sym("shr"), sym("full_pn"), 32]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        sym("nonce"),
                                        8,
                                        [
                                            sym("trunc"),
                                            sym("i32"),
                                            [
                                                sym("xor"),
                                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("iv"), 8]],
                                                [sym("zext"), sym("i64"), [sym("bswap32"), [sym("trunc"), sym("i32"), sym("full_pn")]]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("or"), [sym("=="), sym("suite"), 1], [sym("=="), sym("suite"), 2]],
                                            [sym("!="), [sym("and"), sym("fl"), 2], 0]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("ctx"), sym("ptr"), [sym("alloca"), 112]]],
                                            [sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                                            [sym("store"), sym("i64"), sym("ctx"), 8, [sym("ptr->i64"), sym("nonce")]],
                                            [sym("store"), sym("i64"), sym("ctx"), 16, sym("op")],
                                            [sym("store"), sym("i64"), sym("ctx"), 24, sym("hdr_len")],
                                            [sym("store"), sym("i64"), sym("ctx"), 32, [sym("+"), sym("sp"), sym("hdr_len")]],
                                            [sym("store"), sym("i64"), sym("ctx"), 40, sym("pt_len")],
                                            [sym("store"), sym("i64"), sym("ctx"), 48, [sym("+"), sym("op"), sym("hdr_len")]],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                sym("ctx"),
                                                56,
                                                [sym("+"), sym("sp"), [sym("+"), sym("hdr_len"), sym("pt_len")]]
                                            ],
                                            [sym("store"), sym("i64"), sym("ctx"), 64, 1],
                                            [sym("store"), sym("i64"), sym("ctx"), 72, sym("fl")],
                                            [sym("store"), sym("i64"), sym("ctx"), 80, 12],
                                            [sym("store"), sym("i64"), sym("ctx"), 88, sym("cep")],
                                            [sym("store"), sym("i64"), sym("ctx"), 96, sym("cmode")],
                                            [sym("store"), sym("i64"), sym("ctx"), 104, 0],
                                            [
                                                sym("set!"),
                                                sym("ok"),
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("suite"), 1],
                                                    [sym("call"), "rt_aead_aes128_gcm_hw", [sym("ptr->i64"), sym("ctx")]],
                                                    [sym("call"), "rt_aead_aes256_gcm_hw", [sym("ptr->i64"), sym("ctx")]]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("set!"),
                                            sym("ok"),
                                            [
                                                sym("call"),
                                                "rt_w1d_sslot_quic_aead",
                                                sym("suite"),
                                                sym("fl"),
                                                sym("kp"),
                                                sym("cep"),
                                                sym("cmode"),
                                                [sym("ptr->i64"), sym("nonce")],
                                                sym("op"),
                                                sym("hdr_len"),
                                                [sym("+"), sym("sp"), sym("hdr_len")],
                                                sym("pt_len"),
                                                [sym("+"), sym("op"), sym("hdr_len")],
                                                [sym("+"), sym("sp"), [sym("+"), sym("hdr_len"), sym("pt_len")]],
                                                1
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("aead_ran"), 1]
                                ]
                            ],
                            [
                                sym("impl"),
                                [sym("wasm32"), [sym("progn")]],
                                [
                                    sym("portable"),
                                    [
                                        sym("set!"),
                                        sym("mc"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("cep"), 0],
                                    [sym("or"), [sym("!="), sym("cmode"), 2], [sym("!="), sym("mc"), 0]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("cmode"), 1], [sym("=="), sym("aead_ran"), 0]],
                                    [sym("call-void"), "rt_w1d_sslot_gcm_abort", sym("cep")],
                                    [sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("basep"), [sym("ptr->i64"), sym("rawbuf")]],
                                [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rawbuf"), 96]
                            ],
                            [sym("store-rel"), sym("i64"), sym("nonce"), 0, 0],
                            [sym("store-rel"), sym("i64"), sym("nonce"), 8, 0],
                            [sym("store-rel"), sym("i64"), sym("mask"), 0, 0],
                            [sym("store-rel"), sym("i64"), sym("mask"), 8, 0],
                            [
                                sym("if"),
                                [sym("=="), sym("ok"), 1],
                                [
                                    sym("progn"),
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("op"), [sym("-"), sym("pkt_len"), 16]]],
                                        0,
                                        sym("full_pn")
                                    ],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        [sym("i64->ptr"), [sym("+"), sym("op"), [sym("-"), sym("pkt_len"), 8]]],
                                        0,
                                        [sym("trunc"), sym("i32"), sym("hdr_len")]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i32"),
                                        [sym("i64->ptr"), [sym("+"), sym("op"), [sym("-"), sym("pkt_len"), 4]]],
                                        0,
                                        [sym("trunc"), sym("i32"), sym("pt_len")]
                                    ],
                                    [sym("ret"), 1]
                                ]
                            ],
                            [sym("call-void"), "rt_w1d_sslot_zero_bytes", sym("optr"), sym("pkt_len")],
                            [sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Zero-allocation QUIC v1 packet open builtin entrypoints (`secret-slot-quic-1rtt-open-into`).
# local
def xa_air_rt_w1d_sslot_quic_open_into():
    return [
        [
            sym("routine"),
            "rt_w1d_sslot_quic_open_into",
            [
                [sym("affine"), sym("i64")],
                [sym("dst"), sym("val")],
                [sym("suitev"), sym("val")],
                [sym("hv"), sym("val")],
                [sym("largestv"), sym("val")],
                [sym("pnoffv"), sym("val")],
                [sym("pkt"), sym("val")],
                [sym("pktlenv"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
                    [sym("sw"), sym("i64"), [sym("val->i64"), sym("pkt")]],
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("suitev")]],
                    [sym("wh"), sym("i64"), [sym("val->i64"), sym("hv")]],
                    [sym("wo"), sym("i64"), [sym("val->i64"), sym("pnoffv")]],
                    [sym("wl"), sym("i64"), [sym("val->i64"), sym("pktlenv")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("dw"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5], 248], 248],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("sw"), 7], 5],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5], 248], 248],
                    [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("or"), [sym("or"), sym("ws"), sym("wh")], [sym("or"), sym("wo"), sym("wl")]], 7],
                        0
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("largest"), sym("i64"), [sym("call"), "rt_w1d_val_to_i64", sym("largestv")]],
                        [sym("suite"), sym("i64"), [sym("sar"), sym("ws"), 3]],
                        [sym("h"), sym("i64"), [sym("sar"), sym("wh"), 3]],
                        [sym("pn_off"), sym("i64"), [sym("sar"), sym("wo"), 3]],
                        [sym("pkt_len"), sym("i64"), [sym("sar"), sym("wl"), 3]],
                        [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3]],
                        [sym("srclen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3]],
                        [sym("u32lim"), sym("i64"), [sym("shl"), 1, 32]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("suite"), 1],
                            [sym(">"), sym("suite"), 3],
                            [sym("<"), sym("largest"), -1],
                            [sym(">="), sym("largest"), [sym("shl"), 1, 62]]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("<"), sym("pn_off"), 1],
                            [sym("<"), sym("pkt_len"), 0],
                            [sym(">"), sym("pkt_len"), sym("srclen")],
                            [sym(">"), sym("pkt_len"), sym("dlen")]
                        ],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym(">="), sym("pn_off"), [sym("-"), sym("u32lim"), 4]],
                            [sym(">="), sym("pkt_len"), sym("u32lim")]
                        ],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
                            [sym("ret"), [None]]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
                            [sym("reuse"), sym("i64"), 0],
                            [sym("obj"), sym("i64"), 0],
                            [sym("dobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("affine"), 0],
                                [sym("!="), sym("sb"), 2],
                                [
                                    sym("or"),
                                    [
                                        sym("and"),
                                        [sym("=="), [sym("tc-load"), sym("arena-base")], 0],
                                        [
                                            sym("and"),
                                            [sym("u>="), sym("dobj"), [sym("tc-load"), sym("nursery-start")]],
                                            [sym("u<"), sym("dobj"), [sym("tc-load"), sym("nursery-end")]]
                                        ]
                                    ],
                                    [sym("=="), [sym("call"), "rt_w1d_vec_writable", sym("dobj")], 1]
                                ]
                            ],
                            [sym("set!"), sym("reuse"), 1]
                        ],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("<"), sym("pkt_len"), 21],
                                [sym(">"), sym("pn_off"), [sym("-"), sym("pkt_len"), 20]]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("reuse"), 1], [sym(">"), sym("pkt_len"), 0]],
                                    [
                                        sym("call-void"),
                                        "rt_w1d_sslot_zero_bytes",
                                        [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("dst")], 11]],
                                        sym("pkt_len")
                                    ]
                                ],
                                [sym("ret"), [None]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("sb"), 2],
                            [
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                [
                                    sym("+"),
                                    [sym("+"), 2, [sym("shr"), sym("pkt_len"), 4]],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("reuse"), 0],
                                        [sym("shr"), [sym("and"), [sym("+"), sym("dlen"), 23], -8], 6],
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
                                [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("dlen"), 23], -8]]],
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
                                [sym("sp"), sym("i64"), [sym("+"), [sym("val->i64"), sym("pkt")], 11]],
                                [sym("op"), sym("i64"), [sym("+"), [sym("val->i64"), sym("res")], 11]],
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_w1d_sslot_quic_open_exec",
                                        sym("suite"),
                                        sym("h"),
                                        sym("largest"),
                                        sym("pn_off"),
                                        sym("sp"),
                                        sym("op"),
                                        sym("pkt_len")
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("rc"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_sslot_bad"]],
                                    [sym("ret"), [None]]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("rc"), 1], [sym("ret"), sym("res")]],
                            [sym("ret"), [None]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_secret_slot_quic_1rtt_open_into",
            [
                [sym("dst"), sym("val")],
                [sym("suite"), sym("val")],
                [sym("h"), sym("val")],
                [sym("largest"), sym("val")],
                [sym("pnoff"), sym("val")],
                [sym("pkt"), sym("val")],
                [sym("pktlen"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_sslot_quic_open_into",
                0,
                sym("dst"),
                sym("suite"),
                sym("h"),
                sym("largest"),
                sym("pnoff"),
                sym("pkt"),
                sym("pktlen")
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_secret_slot_quic_1rtt_open_into",
            [
                [sym("dst"), sym("val")],
                [sym("suite"), sym("val")],
                [sym("h"), sym("val")],
                [sym("largest"), sym("val")],
                [sym("pnoff"), sym("val")],
                [sym("pkt"), sym("val")],
                [sym("pktlen"), sym("val")]
            ],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("tailcall"),
                "rt_w1d_sslot_quic_open_into",
                1,
                sym("dst"),
                sym("suite"),
                sym("h"),
                sym("largest"),
                sym("pnoff"),
                sym("pkt"),
                sym("pktlen")
            ]
        ]
    ]

# Complete keyed HMAC-SHA256, SHA-256 midstate & QUIC 1-RTT routine list merged into `xa-air-rt-w1d-routines`.
def xa_air_rt_w1d_hmac_routines():
    return xa_air_rt_w1d_concat(
        [
            xa_air_rt_w1d_hmac_init_raw_routine(),
            xa_air_rt_w1d_hmac_init_builtin(),
            xa_air_rt_w1d_hmac_mac_raw_routine(),
            xa_air_rt_w1d_hmac_mac_builtin(),
            xa_air_rt_w1d_sha256_midstate_routines(),
            xa_air_rt_w1d_sha256_from_mid_raw_routine(),
            xa_air_rt_w1d_sha256_from_mid_builtin(),
            xa_air_rt_w1d_sha256_slice_builtin(),
            xa_air_rt_w1d_sslot_quic_cache(),
            xa_air_rt_w1d_sslot_quic_ops(),
            xa_air_rt_w1d_sslot_quic_seal_exec(),
            xa_air_rt_w1d_sslot_quic_seal_into(),
            xa_air_rt_w1d_sslot_quic_open_exec(),
            xa_air_rt_w1d_sslot_quic_open_into()
        ]
    )

