// [Alien pure view (rust) | 16 fns, 0 structs | 0 effectful]

/// Static error strings for invalid midstate/block arguments passed to HMAC-SHA256 and SHA-256 midstate builtins.
pub fn xa_air_rt_w1d_hmac_data() -> Val {
    vec![
        vec![
            sym("data"),
            "rt_d_hmac_sha256_bad_st",
            "string",
            "bytes-hmac-sha256-mac: state must be 64 bytes\n"
        ],
        vec![
            sym("data"),
            "rt_d_sha256_mid_bad_blk",
            "string",
            "bytes-sha256-midstate: input length must be a positive multiple of 64\n"
        ],
        vec![
            sym("data"),
            "rt_d_sha256_mid_bad_arg",
            "string",
            "bytes-sha256-from-midstate: invalid state, prefix, or output length\n"
        ],
        vec![
            sym("data"),
            "rt_d_sha256_slice_bad_arg",
            "string",
            "bytes-sha256-slice: invalid offset, length, or total size\n"
        ]
    ]
}

/// Precompute 64-byte opaque HMAC-SHA256 midstate `ipad_st[32] || opad_st[32]` into `out_obj + 16`, wiping scratch.
// local
fn xa_air_rt_w1d_hmac_init_raw_routine() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hmac_sha256_init_raw",
            vec![vec![sym("kp"), sym("i64")], vec![sym("klen"), sym("i64")], vec![sym("out_obj"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("scratch"), sym("ptr"), vec![sym("alloca"), 128]],
                    vec![sym("opad"), sym("ptr"), vec![sym("ptr+"), sym("scratch"), 64]],
                    vec![
                        sym("shani"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("klen"), 32],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("kptr"), sym("ptr"), vec![sym("i64->ptr"), sym("kp")]],
                            vec![sym("k0"), sym("i64"), vec![sym("load"), sym("i64"), sym("kptr"), 0]],
                            vec![sym("k1"), sym("i64"), vec![sym("load"), sym("i64"), sym("kptr"), 8]],
                            vec![sym("k2"), sym("i64"), vec![sym("load"), sym("i64"), sym("kptr"), 16]],
                            vec![sym("k3"), sym("i64"), vec![sym("load"), sym("i64"), sym("kptr"), 24]],
                            vec![
                                sym("hcp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_hmac_consts"]]]
                            ],
                            vec![
                                sym("ip16"),
                                vec![sym("vec"), sym("i8"), 16],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 0]
                            ],
                            vec![
                                sym("op16"),
                                vec![sym("vec"), sym("i8"), 16],
                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 16]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("scratch"), 0, vec![sym("xor"), sym("k0"), 3906369333256140342]],
                        vec![sym("store"), sym("i64"), sym("scratch"), 8, vec![sym("xor"), sym("k1"), 3906369333256140342]],
                        vec![sym("store"), sym("i64"), sym("scratch"), 16, vec![sym("xor"), sym("k2"), 3906369333256140342]],
                        vec![sym("store"), sym("i64"), sym("scratch"), 24, vec![sym("xor"), sym("k3"), 3906369333256140342]],
                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 32, sym("ip16")],
                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 48, sym("ip16")],
                        vec![sym("store"), sym("i64"), sym("scratch"), 64, vec![sym("xor"), sym("k0"), 6655295901103053916]],
                        vec![sym("store"), sym("i64"), sym("scratch"), 72, vec![sym("xor"), sym("k1"), 6655295901103053916]],
                        vec![sym("store"), sym("i64"), sym("scratch"), 80, vec![sym("xor"), sym("k2"), 6655295901103053916]],
                        vec![sym("store"), sym("i64"), sym("scratch"), 88, vec![sym("xor"), sym("k3"), 6655295901103053916]],
                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 96, sym("op16")],
                        vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 112, sym("op16")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("klen"), 64],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_sha256_raw",
                                sym("kp"),
                                sym("klen"),
                                vec![sym("ptr->i64"), sym("scratch")]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("k0"), sym("i64"), vec![sym("load"), sym("i64"), sym("scratch"), 0]],
                                    vec![sym("k1"), sym("i64"), vec![sym("load"), sym("i64"), sym("scratch"), 8]],
                                    vec![sym("k2"), sym("i64"), vec![sym("load"), sym("i64"), sym("scratch"), 16]],
                                    vec![sym("k3"), sym("i64"), vec![sym("load"), sym("i64"), sym("scratch"), 24]],
                                    vec![
                                        sym("hcp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_hmac_consts"]]]
                                    ],
                                    vec![
                                        sym("ip16"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 0]
                                    ],
                                    vec![
                                        sym("op16"),
                                        vec![sym("vec"), sym("i8"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 16]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("scratch"), 0, vec![sym("xor"), sym("k0"), 3906369333256140342]],
                                vec![sym("store"), sym("i64"), sym("scratch"), 8, vec![sym("xor"), sym("k1"), 3906369333256140342]],
                                vec![sym("store"), sym("i64"), sym("scratch"), 16, vec![sym("xor"), sym("k2"), 3906369333256140342]],
                                vec![sym("store"), sym("i64"), sym("scratch"), 24, vec![sym("xor"), sym("k3"), 3906369333256140342]],
                                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 32, sym("ip16")],
                                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 48, sym("ip16")],
                                vec![sym("store"), sym("i64"), sym("scratch"), 64, vec![sym("xor"), sym("k0"), 6655295901103053916]],
                                vec![sym("store"), sym("i64"), sym("scratch"), 72, vec![sym("xor"), sym("k1"), 6655295901103053916]],
                                vec![sym("store"), sym("i64"), sym("scratch"), 80, vec![sym("xor"), sym("k2"), 6655295901103053916]],
                                vec![sym("store"), sym("i64"), sym("scratch"), 88, vec![sym("xor"), sym("k3"), 6655295901103053916]],
                                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 96, sym("op16")],
                                vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("scratch"), 112, sym("op16")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("kptr"), sym("ptr"), vec![sym("i64->ptr"), sym("kp")]], vec![sym("i"), sym("i64"), 0]],
                            vec![sym("store"), sym("i64"), sym("scratch"), 0, 0],
                            vec![sym("store"), sym("i64"), sym("scratch"), 8, 0],
                            vec![sym("store"), sym("i64"), sym("scratch"), 16, 0],
                            vec![sym("store"), sym("i64"), sym("scratch"), 24, 0],
                            vec![sym("store"), sym("i64"), sym("scratch"), 32, 0],
                            vec![sym("store"), sym("i64"), sym("scratch"), 40, 0],
                            vec![sym("store"), sym("i64"), sym("scratch"), 48, 0],
                            vec![sym("store"), sym("i64"), sym("scratch"), 56, 0],
                            vec![
                                sym("while"),
                                vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("klen")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("scratch"),
                                    sym("i"),
                                    vec![sym("load"), sym("i64"), sym("kptr"), sym("i")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("klen")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("scratch"),
                                    sym("i"),
                                    vec![sym("load"), sym("i8"), sym("kptr"), sym("i")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("j"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), 8],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("kw"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("scratch"), sym("j"), 8, 0]]],
                                        vec![
                                            sym("storex"),
                                            sym("i64"),
                                            sym("scratch"),
                                            sym("j"),
                                            8,
                                            0,
                                            vec![sym("xor"), sym("kw"), 3906369333256140342]
                                        ],
                                        vec![
                                            sym("storex"),
                                            sym("i64"),
                                            sym("opad"),
                                            sym("j"),
                                            8,
                                            0,
                                            vec![sym("xor"), sym("kw"), 6655295901103053916]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("h0p"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha_h0"]]]
                        ],
                        vec![
                            sym("h0a"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("h0p"), 0]
                        ],
                        vec![
                            sym("h0b"),
                            vec![sym("vec"), sym("i8"), 16],
                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("h0p"), 16]
                        ],
                        vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("out_obj"), 16]]]
                    ],
                    vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("op"), 0, sym("h0a")],
                    vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("op"), 16, sym("h0b")],
                    vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("op"), 32, sym("h0a")],
                    vec![sym("vstore"), vec![sym("vec"), sym("i8"), 16], sym("op"), 48, sym("h0b")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("shani"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_sha256_blocks_shani",
                                sym("op"),
                                vec![sym("ptr->i64"), sym("scratch")],
                                1
                            ],
                            vec![
                                sym("call-void"),
                                "rt_sha256_blocks_shani",
                                vec![sym("ptr+"), sym("op"), 32],
                                vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 64],
                                1
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_w1d_sha256_blocks_scalar",
                                sym("op"),
                                vec![sym("ptr->i64"), sym("scratch")],
                                1
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sha256_blocks_scalar",
                                vec![sym("ptr+"), sym("op"), 32],
                                vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 64],
                                1
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("base"), sym("i64"), vec![sym("ptr->i64"), sym("scratch")]],
                        vec![sym("wi"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("wi"), 128],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("wi")]],
                            0,
                            0
                        ],
                        vec![sym("set!"), sym("wi"), vec![sym("+"), sym("wi"), 8]]
                    ]
                ],
                vec![sym("fence")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("out_obj"), 2]]]
            ]
        ]
    ]
}

/// Frameless tailcall entrypoint `bytes-hmac-sha256-init(key) -> str(64)` plus GC-safe slow/sandbox helper.
// local
fn xa_air_rt_w1d_hmac_init_builtin() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hmac_sha256_init_slow",
            vec![vec![sym("key"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("klen0"),
                            sym("i64"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2]],
                                8
                            ]
                        ],
                        vec![
                            sym("kcost"),
                            sym("i64"),
                            vec![sym("select"), vec![sym(">"), sym("klen0"), 64], sym("klen0"), 0]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 2, vec![sym("shr"), sym("kcost"), 6]]]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 64]],
                    vec![sym("ok"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2]],
                    vec![sym("klen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ok")], 8]],
                    vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1d_hmac_sha256_init_raw",
                    vec![sym("+"), sym("ok"), 16],
                    sym("klen"),
                    sym("oo")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_hmac_sha256_init",
            vec![vec![sym("key"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                        vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), 88]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                            vec![sym("u<"), sym("nxt"), sym("hp0")],
                            vec![sym("u>"), sym("nxt"), sym("lim")]
                        ],
                        vec![sym("tailcall"), "rt_w1d_hmac_sha256_init_slow", sym("key")]
                    ],
                    vec![sym("hp-set"), sym("nxt")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]],
                            vec![sym("ok"), sym("i64"), vec![sym("-"), sym("wk"), 2]],
                            vec![sym("klen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ok")], 8]]
                        ],
                        vec![sym("store"), sym("i64"), sym("op"), 0, 22544],
                        vec![sym("store"), sym("i64"), sym("op"), 8, 64],
                        vec![sym("store"), sym("i64"), sym("op"), 80, 0],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_hmac_sha256_init_raw",
                            vec![sym("+"), sym("ok"), 16],
                            sym("klen"),
                            sym("hp0")
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Compute 32-byte HMAC-SHA256 tag from precomputed 64-byte midstate `stp` into `out_obj + 16`, wiping scratch.
// local
fn xa_air_rt_w1d_hmac_mac_raw_routine() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hmac_sha256_mac_raw",
            vec![
                vec![sym("stp"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("mlen"), sym("i64")],
                vec![sym("out_obj"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("scratch"), sym("ptr"), vec![sym("alloca"), 160]],
                    vec![sym("mblk"), sym("ptr"), vec![sym("ptr+"), sym("scratch"), 32]],
                    vec![sym("sptr"), sym("ptr"), vec![sym("i64->ptr"), sym("stp")]],
                    vec![
                        sym("shani"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ],
                    vec![sym("pos"), sym("i64"), 0]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("scratch"),
                    0,
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sptr"), 0]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("scratch"),
                    16,
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sptr"), 16]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("mlen"), 64],
                    vec![
                        sym("let"),
                        vec![vec![sym("nblks"), sym("i64"), vec![sym("shr"), sym("mlen"), 6]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("shani"), 0],
                            vec![sym("call-void"), "rt_sha256_blocks_shani", sym("scratch"), sym("mp"), sym("nblks")],
                            vec![sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("scratch"), sym("mp"), sym("nblks")]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("shl"), sym("nblks"), 6]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("rem"), sym("i64"), vec![sym("-"), sym("mlen"), sym("pos")]],
                        vec![sym("mptr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("mp"), sym("pos")]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("rem"), 56],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("mblk"), 0, vec![sym("load"), sym("i64"), sym("mptr"), 0]],
                            vec![sym("store"), sym("i64"), sym("mblk"), 8, vec![sym("load"), sym("i64"), sym("mptr"), 8]],
                            vec![sym("store"), sym("i64"), sym("mblk"), 16, vec![sym("load"), sym("i64"), sym("mptr"), 16]],
                            vec![sym("store"), sym("i64"), sym("mblk"), 24, vec![sym("load"), sym("i64"), sym("mptr"), 24]],
                            vec![sym("store"), sym("i64"), sym("mblk"), 32, vec![sym("load"), sym("i64"), sym("mptr"), 32]],
                            vec![sym("store"), sym("i64"), sym("mblk"), 40, vec![sym("load"), sym("i64"), sym("mptr"), 40]],
                            vec![sym("store"), sym("i64"), sym("mblk"), 48, vec![sym("load"), sym("i64"), sym("mptr"), 48]],
                            vec![sym("store"), sym("i64"), sym("mblk"), 56, 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("i"), sym("i64"), 56]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("rem")],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        sym("mblk"),
                                        sym("i"),
                                        vec![sym("load"), sym("i8"), sym("mptr"), sym("i")]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ],
                            vec![sym("store"), sym("i8"), sym("mblk"), sym("rem"), vec![sym("trunc"), sym("i8"), 128]],
                            vec![sym("store"), sym("i64"), sym("mblk"), 64, 0],
                            vec![sym("store"), sym("i64"), sym("mblk"), 72, 0],
                            vec![sym("store"), sym("i64"), sym("mblk"), 80, 0],
                            vec![sym("store"), sym("i64"), sym("mblk"), 88, 0],
                            vec![sym("store"), sym("i64"), sym("mblk"), 96, 0],
                            vec![sym("store"), sym("i64"), sym("mblk"), 104, 0],
                            vec![sym("store"), sym("i64"), sym("mblk"), 112, 0],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("mblk"),
                                120,
                                vec![sym("bswap64"), vec![sym("shl"), vec![sym("+"), 64, sym("mlen")], 3]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("shani"), 0],
                                vec![
                                    sym("call-void"),
                                    "rt_sha256_blocks_shani",
                                    sym("scratch"),
                                    vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                    2
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_sha256_blocks_scalar",
                                    sym("scratch"),
                                    vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                    2
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("i"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("rem")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("mblk"),
                                    sym("i"),
                                    vec![sym("load"), sym("i64"), sym("mptr"), sym("i")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("z"), sym("i64"), sym("i")]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("z"), 56],
                                    vec![sym("store"), sym("i64"), sym("mblk"), sym("z"), 0],
                                    vec![sym("set!"), sym("z"), vec![sym("+"), sym("z"), 8]]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("rem")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("mblk"),
                                    sym("i"),
                                    vec![sym("load"), sym("i8"), sym("mptr"), sym("i")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![sym("store"), sym("i8"), sym("mblk"), sym("rem"), vec![sym("trunc"), sym("i8"), 128]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("mblk"),
                                56,
                                vec![sym("bswap64"), vec![sym("shl"), vec![sym("+"), 64, sym("mlen")], 3]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("shani"), 0],
                                vec![
                                    sym("call-void"),
                                    "rt_sha256_blocks_shani",
                                    sym("scratch"),
                                    vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                    1
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_sha256_blocks_scalar",
                                    sym("scratch"),
                                    vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                    1
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    32,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 0]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    36,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 4]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    40,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 8]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    44,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 12]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    48,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 16]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    52,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 20]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    56,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 24]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("scratch"),
                    60,
                    vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 28]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("hcp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_hmac_consts"]]]
                        ]
                    ],
                    vec![
                        sym("vstore"),
                        vec![sym("vec"), sym("i8"), 16],
                        sym("scratch"),
                        64,
                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 32]
                    ],
                    vec![
                        sym("vstore"),
                        vec![sym("vec"), sym("i8"), 16],
                        sym("scratch"),
                        80,
                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hcp"), 48]
                    ]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("scratch"),
                    0,
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sptr"), 32]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("scratch"),
                    16,
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sptr"), 48]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("shani"), 0],
                    vec![
                        sym("call-void"),
                        "rt_sha256_blocks_shani",
                        sym("scratch"),
                        vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                        1
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sha256_blocks_scalar",
                        sym("scratch"),
                        vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                        1
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("out_obj"), 16]]]],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        0,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 0]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        4,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 4]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        8,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 8]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        12,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 12]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        16,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 16]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        20,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 20]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        24,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 24]]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("op"),
                        28,
                        vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), 28]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("base"), sym("i64"), vec![sym("ptr->i64"), sym("scratch")]],
                        vec![sym("wi"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("wi"), 160],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("wi")]],
                            0,
                            0
                        ],
                        vec![sym("set!"), sym("wi"), vec![sym("+"), sym("wi"), 8]]
                    ]
                ],
                vec![sym("fence")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("out_obj"), 2]]]
            ]
        ]
    ]
}

/// Frameless tailcall entrypoint `bytes-hmac-sha256-mac(state64, msg) -> str(32)` plus error and GC-safe slow helpers.
// local
fn xa_air_rt_w1d_hmac_mac_builtin() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_hmac_sha256_bad_st",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_hmac_sha256_bad_st"]],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_w1d_hmac_sha256_mac_slow",
            vec![vec![sym("state64"), sym("val")], vec![sym("msg"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    vec![
                        sym("+"),
                        2,
                        vec![
                            sym("shr"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("msg")], 2]],
                                8
                            ],
                            6
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 32]],
                    vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("state64")], 2]],
                    vec![sym("om"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("msg")], 2]],
                    vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("om")], 8]],
                    vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1d_hmac_sha256_mac_raw",
                    vec![sym("+"), sym("os"), 16],
                    vec![sym("+"), sym("om"), 16],
                    sym("mlen"),
                    sym("oo")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_hmac_sha256_mac",
            vec![vec![sym("state64"), sym("val")], vec![sym("msg"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("state64")]],
                    vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("msg")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                        vec![sym("!="), vec![sym("and"), sym("wm"), 7], 2]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("os0"), sym("i64"), vec![sym("-"), sym("ws"), 2]],
                        vec![sym("om0"), sym("i64"), vec![sym("-"), sym("wm"), 2]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os0")], 8], 64],
                        vec![sym("tailcall"), "rt_w1d_hmac_sha256_bad_st"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), 56]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                vec![sym("u<"), sym("nxt"), sym("hp0")],
                                vec![sym("u>"), sym("nxt"), sym("lim")]
                            ],
                            vec![sym("tailcall"), "rt_w1d_hmac_sha256_mac_slow", sym("state64"), sym("msg")]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]],
                                vec![sym("mlen0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("om0")], 8]]
                            ],
                            vec![sym("store"), sym("i64"), sym("op"), 0, 14352],
                            vec![sym("store"), sym("i64"), sym("op"), 8, 32],
                            vec![sym("store"), sym("i64"), sym("op"), 48, 0],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_hmac_sha256_mac_raw",
                                vec![sym("+"), sym("os0"), 16],
                                vec![sym("+"), sym("om0"), 16],
                                sym("mlen0"),
                                sym("hp0")
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Compress `nblks` 64-byte blocks starting from SHA-256 IV into raw 32-byte midstate `out_obj + 16`.
// local
fn xa_air_rt_w1d_sha256_midstate_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sha256_mid_bad_blk",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sha256_mid_bad_blk"]],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha256_midstate_raw",
            vec![vec![sym("bp"), sym("i64")], vec![sym("nblks"), sym("i64")], vec![sym("out_obj"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("h0p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha_h0"]]]
                    ],
                    vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("out_obj"), 16]]],
                    vec![
                        sym("shani"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("op"),
                    0,
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("h0p"), 0]
                ],
                vec![
                    sym("vstore"),
                    vec![sym("vec"), sym("i8"), 16],
                    sym("op"),
                    16,
                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("h0p"), 16]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("shani"), 0],
                    vec![sym("call-void"), "rt_sha256_blocks_shani", sym("op"), sym("bp"), sym("nblks")],
                    vec![sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("op"), sym("bp"), sym("nblks")]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("out_obj"), 2]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha256_midstate_slow",
            vec![vec![sym("blk"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    vec![
                        sym("shr"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("blk")], 2]],
                            8
                        ],
                        6
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 32]],
                    vec![sym("ob"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("blk")], 2]],
                    vec![
                        sym("nblks"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob")], 8], 6]
                    ],
                    vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1d_sha256_midstate_raw",
                    vec![sym("+"), sym("ob"), 16],
                    sym("nblks"),
                    sym("oo")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_sha256_midstate",
            vec![vec![sym("blk"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("blk")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wb"), 7], 2],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ob"), sym("i64"), vec![sym("-"), sym("wb"), 2]],
                        vec![sym("blen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob")], 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<="), sym("blen"), 0],
                            vec![sym("!="), vec![sym("and"), sym("blen"), 63], 0]
                        ],
                        vec![sym("tailcall"), "rt_w1d_sha256_mid_bad_blk"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), 56]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                vec![sym("u<"), sym("nxt"), sym("hp0")],
                                vec![sym("u>"), sym("nxt"), sym("lim")]
                            ],
                            vec![sym("tailcall"), "rt_w1d_sha256_midstate_slow", sym("blk")]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let"),
                            vec![vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]]],
                            vec![sym("store"), sym("i64"), sym("op"), 0, 14352],
                            vec![sym("store"), sym("i64"), sym("op"), 8, 32],
                            vec![sym("store"), sym("i64"), sym("op"), 48, 0],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_sha256_midstate_raw",
                                vec![sym("+"), sym("ob"), 16],
                                vec![sym("shr"), sym("blen"), 6],
                                sym("hp0")
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Finalize SHA-256 from precomputed 32-byte midstate over `hdr || span[mp_i64..mp_i64+mlen)` with total byte length
/// `pfx + len(hdr) + mlen`, writing `out_len` (`1..32`) bytes into `out_obj + 16` and scrubbing stack scratch.
// local
fn xa_air_rt_w1d_sha256_from_mid_raw_routine() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sha256_from_mid_raw",
            vec![
                vec![sym("st_p"), sym("i64")],
                vec![sym("hdr_obj"), sym("i64")],
                vec![sym("mp_i64"), sym("i64")],
                vec![sym("mlen"), sym("i64")],
                vec![sym("pfx"), sym("i64")],
                vec![sym("out_obj"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("scratch"), sym("ptr"), vec![sym("alloca"), 160]],
                    vec![sym("mblk"), sym("ptr"), vec![sym("ptr+"), sym("scratch"), 32]],
                    vec![sym("sptr"), sym("ptr"), vec![sym("i64->ptr"), sym("st_p")]],
                    vec![sym("hp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("hdr_obj"), 16]]],
                    vec![
                        sym("hlen"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hdr_obj")], 8]
                    ],
                    vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("mp_i64")]],
                    vec![
                        sym("olen"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("out_obj")], 8]
                    ],
                    vec![sym("tot_tail"), sym("i64"), vec![sym("+"), sym("hlen"), sym("mlen")]],
                    vec![
                        sym("tot_bits_be"),
                        sym("i64"),
                        vec![sym("bswap64"), vec![sym("shl"), vec![sym("+"), sym("pfx"), sym("tot_tail")], 3]]
                    ],
                    vec![
                        sym("shani"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_sha_ni"]], 0]
                    ],
                    vec![sym("wipe_n"), sym("i64"), 96]
                ],
                vec![sym("store"), sym("i64"), sym("scratch"), 0, vec![sym("load"), sym("i64"), sym("sptr"), 0]],
                vec![sym("store"), sym("i64"), sym("scratch"), 8, vec![sym("load"), sym("i64"), sym("sptr"), 8]],
                vec![sym("store"), sym("i64"), sym("scratch"), 16, vec![sym("load"), sym("i64"), sym("sptr"), 16]],
                vec![sym("store"), sym("i64"), sym("scratch"), 24, vec![sym("load"), sym("i64"), sym("sptr"), 24]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("tot_tail"), 56],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), sym("mblk"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("mblk"), 8, 0],
                        vec![sym("store"), sym("i64"), sym("mblk"), 16, 0],
                        vec![sym("store"), sym("i64"), sym("mblk"), 24, 0],
                        vec![sym("store"), sym("i64"), sym("mblk"), 32, 0],
                        vec![sym("store"), sym("i64"), sym("mblk"), 40, 0],
                        vec![sym("store"), sym("i64"), sym("mblk"), 48, 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("i"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("hlen")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("mblk"),
                                    sym("i"),
                                    vec![sym("load"), sym("i64"), sym("hp"), sym("i")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("hlen")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("mblk"),
                                    sym("i"),
                                    vec![sym("load"), sym("i8"), sym("hp"), sym("i")]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("j"), sym("i64"), 0],
                                vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("mblk"), sym("hlen")]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<="), vec![sym("+"), sym("j"), 8], sym("mlen")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dst"),
                                    sym("j"),
                                    vec![sym("load"), sym("i64"), sym("mp"), sym("j")]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("j"), sym("mlen")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("dst"),
                                    sym("j"),
                                    vec![sym("load"), sym("i8"), sym("mp"), sym("j")]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ]
                        ],
                        vec![sym("store"), sym("i8"), sym("mblk"), sym("tot_tail"), vec![sym("trunc"), sym("i8"), 128]],
                        vec![sym("store"), sym("i64"), sym("mblk"), 56, sym("tot_bits_be")],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("shani"), 0],
                            vec![
                                sym("call-void"),
                                "rt_sha256_blocks_shani",
                                sym("scratch"),
                                vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                1
                            ],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sha256_blocks_scalar",
                                sym("scratch"),
                                vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                1
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("fill"), sym("i64"), 0],
                            vec![sym("hpos"), sym("i64"), 0],
                            vec![sym("mpos"), sym("i64"), 0]
                        ],
                        vec![sym("set!"), sym("wipe_n"), 160],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("hlen"), 64],
                            vec![
                                sym("let"),
                                vec![vec![sym("nb"), sym("i64"), vec![sym("shr"), sym("hlen"), 6]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("shani"), 0],
                                    vec![
                                        sym("call-void"),
                                        "rt_sha256_blocks_shani",
                                        sym("scratch"),
                                        vec![sym("+"), sym("hdr_obj"), 16],
                                        sym("nb")
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_sha256_blocks_scalar",
                                        sym("scratch"),
                                        vec![sym("+"), sym("hdr_obj"), 16],
                                        sym("nb")
                                    ]
                                ],
                                vec![sym("set!"), sym("hpos"), vec![sym("shl"), sym("nb"), 6]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("hrem"), sym("i64"), vec![sym("-"), sym("hlen"), sym("hpos")]],
                                vec![sym("hsrc"), sym("ptr"), vec![sym("ptr+"), sym("hp"), sym("hpos")]],
                                vec![sym("hi"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("hi"), sym("hrem")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("mblk"),
                                    sym("hi"),
                                    vec![sym("load"), sym("i8"), sym("hsrc"), sym("hi")]
                                ],
                                vec![sym("set!"), sym("hi"), vec![sym("+"), sym("hi"), 1]]
                            ],
                            vec![sym("set!"), sym("fill"), sym("hrem")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("fill"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("need"), sym("i64"), vec![sym("-"), 64, sym("fill")]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("mlen"), sym("need")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("k"), sym("i64"), 0],
                                            vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("mblk"), sym("fill")]]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), sym("need")],
                                            vec![
                                                sym("store"),
                                                sym("i8"),
                                                sym("dst"),
                                                sym("k"),
                                                vec![sym("load"), sym("i8"), sym("mp"), sym("k")]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("shani"), 0],
                                            vec![
                                                sym("call-void"),
                                                "rt_sha256_blocks_shani",
                                                sym("scratch"),
                                                vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                                1
                                            ],
                                            vec![
                                                sym("call-void"),
                                                "rt_w1d_sha256_blocks_scalar",
                                                sym("scratch"),
                                                vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                                1
                                            ]
                                        ],
                                        vec![sym("set!"), sym("fill"), 0],
                                        vec![sym("set!"), sym("mpos"), sym("need")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("k"), sym("i64"), 0],
                                            vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("mblk"), sym("fill")]]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), sym("mlen")],
                                            vec![
                                                sym("store"),
                                                sym("i8"),
                                                sym("dst"),
                                                sym("k"),
                                                vec![sym("load"), sym("i8"), sym("mp"), sym("k")]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ],
                                        vec![sym("set!"), sym("fill"), vec![sym("+"), sym("fill"), sym("mlen")]],
                                        vec![sym("set!"), sym("mpos"), sym("mlen")]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), vec![sym("-"), sym("mlen"), sym("mpos")], 64],
                            vec![
                                sym("let"),
                                vec![vec![sym("nb"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("mlen"), sym("mpos")], 6]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("shani"), 0],
                                    vec![
                                        sym("call-void"),
                                        "rt_sha256_blocks_shani",
                                        sym("scratch"),
                                        vec![sym("+"), sym("mp_i64"), sym("mpos")],
                                        sym("nb")
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_sha256_blocks_scalar",
                                        sym("scratch"),
                                        vec![sym("+"), sym("mp_i64"), sym("mpos")],
                                        sym("nb")
                                    ]
                                ],
                                vec![sym("set!"), sym("mpos"), vec![sym("+"), sym("mpos"), vec![sym("shl"), sym("nb"), 6]]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("mrem"), sym("i64"), vec![sym("-"), sym("mlen"), sym("mpos")]],
                                vec![sym("msrc"), sym("ptr"), vec![sym("ptr+"), sym("mp"), sym("mpos")]],
                                vec![sym("mi"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("mi"), sym("mrem")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("mblk"),
                                    vec![sym("+"), sym("fill"), sym("mi")],
                                    vec![sym("load"), sym("i8"), sym("msrc"), sym("mi")]
                                ],
                                vec![sym("set!"), sym("mi"), vec![sym("+"), sym("mi"), 1]]
                            ],
                            vec![sym("set!"), sym("fill"), vec![sym("+"), sym("fill"), sym("mrem")]]
                        ],
                        vec![sym("store"), sym("i8"), sym("mblk"), sym("fill"), vec![sym("trunc"), sym("i8"), 128]],
                        vec![
                            sym("let"),
                            vec![vec![sym("zi"), sym("i64"), vec![sym("+"), sym("fill"), 1]]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("fill"), 56],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("zi"), 120],
                                        vec![sym("store"), sym("i8"), sym("mblk"), sym("zi"), vec![sym("trunc"), sym("i8"), 0]],
                                        vec![sym("set!"), sym("zi"), vec![sym("+"), sym("zi"), 1]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("mblk"), 120, sym("tot_bits_be")],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("shani"), 0],
                                        vec![
                                            sym("call-void"),
                                            "rt_sha256_blocks_shani",
                                            sym("scratch"),
                                            vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                            2
                                        ],
                                        vec![
                                            sym("call-void"),
                                            "rt_w1d_sha256_blocks_scalar",
                                            sym("scratch"),
                                            vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                            2
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("zi"), 56],
                                        vec![sym("store"), sym("i8"), sym("mblk"), sym("zi"), vec![sym("trunc"), sym("i8"), 0]],
                                        vec![sym("set!"), sym("zi"), vec![sym("+"), sym("zi"), 1]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("mblk"), 56, sym("tot_bits_be")],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("shani"), 0],
                                        vec![
                                            sym("call-void"),
                                            "rt_sha256_blocks_shani",
                                            sym("scratch"),
                                            vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                            1
                                        ],
                                        vec![
                                            sym("call-void"),
                                            "rt_w1d_sha256_blocks_scalar",
                                            sym("scratch"),
                                            vec![sym("+"), vec![sym("ptr->i64"), sym("scratch")], 32],
                                            1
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
                        vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("out_obj"), 16]]],
                        vec![sym("wi"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<="), vec![sym("+"), sym("wi"), 4], sym("olen")],
                        vec![
                            sym("store"),
                            sym("i32"),
                            sym("op"),
                            sym("wi"),
                            vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), sym("wi")]]
                        ],
                        vec![sym("set!"), sym("wi"), vec![sym("+"), sym("wi"), 4]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("wi"), sym("olen")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("mblk"),
                                0,
                                vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("scratch"), sym("wi")]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("bi"), sym("i64"), 0],
                                    vec![sym("rem"), sym("i64"), vec![sym("-"), sym("olen"), sym("wi")]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("bi"), sym("rem")],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        sym("op"),
                                        vec![sym("+"), sym("wi"), sym("bi")],
                                        vec![sym("load"), sym("i8"), sym("mblk"), sym("bi")]
                                    ],
                                    vec![sym("set!"), sym("bi"), vec![sym("+"), sym("bi"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("base"), sym("i64"), vec![sym("ptr->i64"), sym("scratch")]],
                        vec![sym("zi"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("zi"), sym("wipe_n")],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("zi")]],
                            0,
                            0
                        ],
                        vec![sym("set!"), sym("zi"), vec![sym("+"), sym("zi"), 8]]
                    ]
                ],
                vec![sym("fence")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("out_obj"), 2]]]
            ]
        ]
    ]
}

/// Frameless tailcall entrypoint `bytes-sha256-from-midstate(st32, hdr, msg, prefix_bytes, out_len)` plus slow/error helpers.
// local
fn xa_air_rt_w1d_sha256_from_mid_builtin() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sha256_mid_bad_arg",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sha256_mid_bad_arg"]],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha256_from_mid_slow",
            vec![
                vec![sym("st32"), sym("val")],
                vec![sym("hdr"), sym("val")],
                vec![sym("msg"), sym("val")],
                vec![sym("pfx_v"), sym("val")],
                vec![sym("olen_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("pfx"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("pfx_v")], 3]],
                    vec![sym("olen"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("olen_v")], 3]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("hl"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hdr")], 2]],
                                    8
                                ]
                            ],
                            vec![
                                sym("ml"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("msg")], 2]],
                                    8
                                ]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), vec![sym("+"), sym("hl"), sym("ml")], 8], 6]]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("olen")]],
                        vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("st32")], 2]],
                        vec![sym("oh"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hdr")], 2]],
                        vec![sym("om"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("msg")], 2]],
                        vec![sym("ml"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("om")], 8]],
                        vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_sha256_from_mid_raw",
                        vec![sym("+"), sym("os"), 16],
                        sym("oh"),
                        vec![sym("+"), sym("om"), 16],
                        sym("ml"),
                        sym("pfx"),
                        sym("oo")
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_sha256_from_midstate",
            vec![
                vec![sym("st32"), sym("val")],
                vec![sym("hdr"), sym("val")],
                vec![sym("msg"), sym("val")],
                vec![sym("pfx_v"), sym("val")],
                vec![sym("olen_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("st32")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hdr")]],
                    vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("msg")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pfx_v")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("olen_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                        vec![sym("!="), vec![sym("and"), sym("wh"), 7], 2],
                        vec![sym("!="), vec![sym("and"), sym("wm"), 7], 2]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wp"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wo"), 7], 0]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("os0"), sym("i64"), vec![sym("-"), sym("ws"), 2]],
                        vec![sym("oh0"), sym("i64"), vec![sym("-"), sym("wh"), 2]],
                        vec![sym("om0"), sym("i64"), vec![sym("-"), sym("wm"), 2]],
                        vec![sym("pfx"), sym("i64"), vec![sym("sar"), sym("wp"), 3]],
                        vec![sym("olen"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oh0")], 8]],
                        vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("om0")], 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os0")], 8], 32],
                            vec![sym("<"), sym("pfx"), 0],
                            vec![sym("!="), vec![sym("and"), sym("pfx"), 63], 0],
                            vec![sym(">"), sym("pfx"), 72057594037927936],
                            vec![sym("<"), sym("olen"), 1],
                            vec![sym(">"), sym("olen"), 32],
                            vec![sym(">"), vec![sym("+"), sym("hlen"), sym("mlen")], 536870912]
                        ],
                        vec![sym("tailcall"), "rt_w1d_sha256_mid_bad_arg"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("olen"), 24], -8]],
                            vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), sym("totb")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                vec![sym("u<"), sym("nxt"), sym("hp0")],
                                vec![sym("u>"), sym("nxt"), sym("lim")]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_sha256_from_mid_slow",
                                sym("st32"),
                                sym("hdr"),
                                sym("msg"),
                                sym("pfx_v"),
                                sym("olen_v")
                            ]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let"),
                            vec![vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]]],
                            vec![sym("store"), sym("i64"), sym("op"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                            vec![sym("store"), sym("i64"), sym("op"), 8, sym("olen")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nxt")], -8, 0],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_sha256_from_mid_raw",
                                vec![sym("+"), sym("os0"), 16],
                                sym("oh0"),
                                vec![sym("+"), sym("om0"), 16],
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
}

/// Frameless tailcall entrypoint `bytes-sha256-slice(hdr, data, off, slen) -> str(32)` computing zero-copy
/// SHA-256(hdr || data[off..off+slen)) via the shared SHA-NI / scalar streaming core.
// local
fn xa_air_rt_w1d_sha256_slice_builtin() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sha256_slice_bad_arg",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sha256_slice_bad_arg"]],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha256_slice_slow",
            vec![
                vec![sym("hdr"), sym("val")],
                vec![sym("data"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("slen_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("off"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3]],
                    vec![sym("slen"), sym("i64"), vec![sym("sar"), vec![sym("val->i64"), sym("slen_v")], 3]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("hl"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hdr")], 2]],
                                    8
                                ]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), vec![sym("+"), sym("hl"), sym("slen")], 8], 6]]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 32]],
                        vec![sym("oh"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("hdr")], 2]],
                        vec![sym("od"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("data")], 2]],
                        vec![sym("oo"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_sha256_from_mid_raw",
                        vec![sym("val->i64"), vec![sym("data"), "rt_d_sha_h0"]],
                        sym("oh"),
                        vec![sym("+"), vec![sym("+"), sym("od"), 16], sym("off")],
                        sym("slen"),
                        0,
                        sym("oo")
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_sha256_slice",
            vec![
                vec![sym("hdr"), sym("val")],
                vec![sym("data"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("slen_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hdr")]],
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("data")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("wl"), sym("i64"), vec![sym("val->i64"), sym("slen_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wh"), 7], 2],
                        vec![sym("!="), vec![sym("and"), sym("wd"), 7], 2]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_str_val"]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wo"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wl"), 7], 0]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("oh0"), sym("i64"), vec![sym("-"), sym("wh"), 2]],
                        vec![sym("od0"), sym("i64"), vec![sym("-"), sym("wd"), 2]],
                        vec![sym("off"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![sym("slen"), sym("i64"), vec![sym("sar"), sym("wl"), 3]],
                        vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oh0")], 8]],
                        vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("od0")], 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("off"), 0],
                            vec![sym("<"), sym("slen"), 0],
                            vec![sym(">"), sym("off"), sym("dlen")],
                            vec![sym(">"), sym("slen"), vec![sym("-"), sym("dlen"), sym("off")]],
                            vec![sym(">"), vec![sym("+"), sym("hlen"), sym("slen")], 536870912]
                        ],
                        vec![sym("tailcall"), "rt_w1d_sha256_slice_bad_arg"]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("lim"), sym("i64"), vec![sym("hl-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), 56]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                vec![sym("u<"), sym("nxt"), sym("hp0")],
                                vec![sym("u>"), sym("nxt"), sym("lim")]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_sha256_slice_slow",
                                sym("hdr"),
                                sym("data"),
                                sym("off_v"),
                                sym("slen_v")
                            ]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("let"),
                            vec![vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]]],
                            vec![sym("store"), sym("i64"), sym("op"), 0, 14352],
                            vec![sym("store"), sym("i64"), sym("op"), 8, 32],
                            vec![sym("store"), sym("i64"), sym("op"), 48, 0],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_sha256_from_mid_raw",
                                vec![sym("val->i64"), vec![sym("data"), "rt_d_sha_h0"]],
                                sym("oh0"),
                                vec![sym("+"), vec![sym("+"), sym("od0"), 16], sym("off")],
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
}

/// Sharded MADV_DONTDUMP cache acquisition and rollback helpers for QUIC v1 packet protection SecretSlots.
/// Bundle layout in SecretSlot `h`: `aead_key(16/32) || iv(12) || hp_key(16/32)` (44 B suite 1, 76 B suites 2..3).
// local
fn xa_air_rt_w1d_sslot_quic_cache() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_gcm_abort",
            vec![vec![sym("ep"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("ep"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![vec![sym("e"), sym("ptr"), vec![sym("i64->ptr"), sym("ep")]]],
                vec![sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                vec![sym("store-rel"), sym("i64"), sym("e"), 0, 0],
                vec![sym("store-rel"), sym("i64"), sym("e"), 16, 0],
                vec![
                    sym("let"),
                    vec![vec![sym("u"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("e"), 32], 1]]],
                    vec![sym("store"), sym("i64"), sym("e"), 32, sym("u")],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("u"), 0],
                        vec![sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_quic_acquire",
            vec![
                vec![sym("h"), sym("i64")],
                vec![sym("suite"), sym("i64")],
                vec![sym("fl"), sym("i64")],
                vec![sym("rawbuf"), sym("ptr")],
                vec![sym("info"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("store"), sym("i64"), sym("info"), 0, 0],
            vec![sym("store"), sym("i64"), sym("info"), 8, 0],
            vec![sym("store"), sym("i64"), sym("info"), 16, 0],
            vec![sym("if"), vec![sym("<="), sym("h"), 0], vec![sym("ret"), -1]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("kl"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("suite"), 1], 16, 32]],
                    vec![sym("want"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("kl"), 12], sym("kl")]],
                    vec![sym("calg"), sym("i64"), vec![sym("+"), 30, sym("suite")]],
                    vec![sym("idx"), sym("i64"), vec![sym("and"), sym("h"), 4095]],
                    vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("h"), 12]],
                    vec![sym("hdr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]]],
                    vec![sym("tbl"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("hdr"), 8]],
                    vec![sym("hasc"), sym("i64"), 0],
                    vec![sym("x64p"), sym("i64"), 0]
                ],
                vec![
                    sym("impl"),
                    vec![
                        sym("x86-64"),
                        vec![sym("progn"), vec![sym("set!"), sym("hasc"), 1], vec![sym("set!"), sym("x64p"), 1]]
                    ],
                    vec![sym("aarch64"), vec![sym("set!"), sym("hasc"), 1]],
                    vec![sym("portable"), vec![sym("set!"), sym("hasc"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("gen"), 0], vec![sym("=="), sym("tbl"), 0]],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("sp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("idx"), 7]]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("=="), sym("suite"), 1], vec![sym("=="), sym("suite"), 2]],
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("hasc"), 0],
                                vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("c0"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("hdr"), 32]],
                                vec![
                                    sym("ctbl"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("c0"), 0],
                                        sym("c0"),
                                        vec![sym("call"), "rt_w1d_sslot_gcm_table"]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("ctbl"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("sh"), sym("i64"), 0],
                                        vec![sym("st_p"), sym("i64"), 1],
                                        vec![sym("k"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("impl"),
                                        vec![sym("wasm32"), vec![sym("progn")]],
                                        vec![
                                            sym("portable"),
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("b"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                                                vec![
                                                    sym("set!"),
                                                    sym("sh"),
                                                    vec![sym("and"), vec![sym("+"), vec![sym("shr"), sym("b"), 14], vec![sym("shr"), sym("b"), 18]], 15]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![
                                                        sym("load"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                                        0
                                                    ],
                                                    0
                                                ],
                                                vec![sym("set!"), sym("st_p"), 0]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("sbase"), sym("i64"), vec![sym("+"), sym("ctbl"), vec![sym("shl"), sym("sh"), 15]]]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), 4],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("ep"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("+"),
                                                            sym("sbase"),
                                                            vec![
                                                                sym("shl"),
                                                                vec![sym("and"), vec![sym("+"), vec![sym("+"), sym("h"), sym("calg")], sym("k")], 15],
                                                                11
                                                            ]
                                                        ]
                                                    ],
                                                    vec![sym("e"), sym("ptr"), vec![sym("i64->ptr"), sym("ep")]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("e"), 0], sym("h")],
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 8], sym("calg")],
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 24], sym("fl")],
                                                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("e"), 16], 2]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("st_p"), 0],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                vec![sym("store"), sym("i64"), sym("info"), 8, 2],
                                                                vec![sym("ret"), 1]
                                                            ],
                                                            vec![sym("ret"), -1]
                                                        ],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                                                            vec![
                                                                sym("if"),
                                                                vec![
                                                                    sym("and"),
                                                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 0], sym("h")],
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 8], sym("calg")],
                                                                        vec![
                                                                            sym("and"),
                                                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 24], sym("fl")],
                                                                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("e"), 16], 2]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("sp"), 0], sym("gen")],
                                                                    vec![
                                                                        sym("progn"),
                                                                        vec![
                                                                            sym("store"),
                                                                            sym("i64"),
                                                                            sym("e"),
                                                                            32,
                                                                            vec![sym("+"), vec![sym("load"), sym("i64"), sym("e"), 32], 1]
                                                                        ],
                                                                        vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        vec![sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                        vec![sym("store"), sym("i64"), sym("info"), 8, 2],
                                                                        vec![sym("ret"), 1]
                                                                    ],
                                                                    vec![
                                                                        sym("progn"),
                                                                        vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        vec![sym("ret"), -1]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("call"), "rt_w1d_sslot_meta_len", sym("h")], sym("want")],
                                            vec![sym("ret"), -1]
                                        ],
                                        vec![sym("call-void"), "rt_w1d_sslot_mark_shard", sym("sh")],
                                        vec![sym("set!"), sym("k"), 0],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), 4],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("ep"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("+"),
                                                            sym("sbase"),
                                                            vec![
                                                                sym("shl"),
                                                                vec![sym("and"), vec![sym("+"), vec![sym("+"), sym("h"), sym("calg")], sym("k")], 15],
                                                                11
                                                            ]
                                                        ]
                                                    ],
                                                    vec![sym("e"), sym("ptr"), vec![sym("i64->ptr"), sym("ep")]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("e"), 32], 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 32], 0],
                                                            vec![
                                                                sym("let"),
                                                                vec![vec![sym("got"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_read", sym("h"), sym("rawbuf")]]],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("=="), sym("got"), sym("want")],
                                                                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("sp"), 0], sym("gen")]
                                                                    ],
                                                                    vec![
                                                                        sym("progn"),
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("e"), 16], 0],
                                                                            vec![sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]
                                                                        ],
                                                                        vec![sym("store"), sym("i64"), sym("e"), 8, sym("calg")],
                                                                        vec![sym("store"), sym("i64"), sym("e"), 24, sym("fl")],
                                                                        vec![sym("store"), sym("i64"), sym("e"), 32, 1],
                                                                        vec![
                                                                            sym("memcpy"),
                                                                            vec![sym("ptr+"), sym("e"), 40],
                                                                            vec![sym("ptr+"), sym("rawbuf"), sym("kl")],
                                                                            12
                                                                        ],
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("or"), vec![sym("=="), sym("suite"), 2], vec![sym("=="), sym("x64p"), 0]],
                                                                            vec![
                                                                                sym("memcpy"),
                                                                                vec![sym("ptr+"), sym("e"), 1600],
                                                                                vec![sym("ptr+"), sym("rawbuf"), vec![sym("+"), sym("kl"), 12]],
                                                                                sym("kl")
                                                                            ]
                                                                        ],
                                                                        vec![sym("store-rel"), sym("i64"), sym("e"), 16, 1],
                                                                        vec![sym("store-rel"), sym("i64"), sym("e"), 0, sym("h")],
                                                                        vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        vec![sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                        vec![sym("store"), sym("i64"), sym("info"), 8, 1],
                                                                        vec![sym("store"), sym("i64"), sym("info"), 16, vec![sym("ptr->i64"), sym("rawbuf")]],
                                                                        vec![sym("ret"), 1]
                                                                    ],
                                                                    vec![
                                                                        sym("progn"),
                                                                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rawbuf"), 96],
                                                                        vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        vec![sym("ret"), -1]
                                                                    ]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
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
                                sym("bp"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1d_sslot_borrow", sym("h"), sym("want"), sym("rawbuf")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("bp"), 0], vec![sym("ret"), -1]],
                        vec![sym("store"), sym("i64"), sym("info"), 16, sym("bp")],
                        vec![sym("ret"), 1]
                    ]
                ]
            ]
        ]
    ]
}

/// RFC 9001 Section 5 header protection (AES-128/256-ECB & ChaCha20), AEAD slow dispatch, and RFC 9000 App A.3 PN.
// local
fn xa_air_rt_w1d_sslot_quic_ops() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_quic_decode_pn",
            vec![
                vec![sym("largest"), sym("i64")],
                vec![sym("trunc_pn"), sym("i64")],
                vec![sym("pn_len"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("exp_pn"), sym("i64"), vec![sym("+"), sym("largest"), 1]],
                    vec![sym("pn_win"), sym("i64"), vec![sym("shl"), 1, vec![sym("shl"), sym("pn_len"), 3]]],
                    vec![sym("pn_hwin"), sym("i64"), vec![sym("shr"), sym("pn_win"), 1]],
                    vec![sym("pn_mask"), sym("i64"), vec![sym("-"), sym("pn_win"), 1]],
                    vec![sym("lim"), sym("i64"), vec![sym("shl"), 1, 62]],
                    vec![
                        sym("cand"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            vec![sym("and"), sym("exp_pn"), vec![sym("xor"), sym("pn_mask"), -1]],
                            vec![sym("and"), sym("trunc_pn"), sym("pn_mask")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("<="), sym("cand"), vec![sym("-"), sym("exp_pn"), sym("pn_hwin")]],
                        vec![sym("<"), sym("cand"), vec![sym("-"), sym("lim"), sym("pn_win")]]
                    ],
                    vec![sym("ret"), vec![sym("+"), sym("cand"), sym("pn_win")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym(">"), sym("cand"), vec![sym("+"), sym("exp_pn"), sym("pn_hwin")]],
                        vec![sym(">="), sym("cand"), sym("pn_win")]
                    ],
                    vec![sym("ret"), vec![sym("-"), sym("cand"), sym("pn_win")]]
                ],
                vec![sym("ret"), sym("cand")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_quic_hp",
            vec![
                vec![sym("suite"), sym("i64")],
                vec![sym("fl"), sym("i64")],
                vec![sym("hpp"), sym("i64")],
                vec![sym("cep"), sym("i64")],
                vec![sym("cmode"), sym("i64")],
                vec![sym("samplep"), sym("i64")],
                vec![sym("maskp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("suite"), 1],
                vec![
                    sym("let"),
                    vec![vec![sym("c5"), sym("i64"), 0]],
                    vec![
                        sym("impl"),
                        vec![sym("x86-64"), vec![sym("set!"), sym("c5"), 1]],
                        vec![sym("portable"), vec![sym("set!"), sym("c5"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                            vec![sym("!="), sym("c5"), 0],
                            vec![sym("!="), sym("cep"), 0]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 40]]],
                            vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("hpp")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("samplep")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("maskp")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 24, vec![sym("+"), sym("cep"), 1536]],
                            vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("cmode")],
                            vec![sym("call"), "rt_aead_aes128_ecb_hw", vec![sym("ptr->i64"), sym("ctx")]],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("kp_use"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("cep"), 0], vec![sym("=="), sym("cmode"), 2]],
                                    vec![sym("+"), sym("cep"), 1600],
                                    sym("hpp")
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 40]]],
                                vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp_use")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("samplep")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("maskp")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 24, 0],
                                vec![sym("store"), sym("i64"), sym("ctx"), 32, 0],
                                vec![sym("call"), "rt_aead_aes128_ecb_hw", vec![sym("ptr->i64"), sym("ctx")]]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1d_aes_ecb_enc_sw_run", sym("kp_use"), 10, sym("samplep"), sym("maskp")],
                                vec![sym("call-void"), "rt_w1d_aes_scrub_stack"]
                            ]
                        ]
                    ],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("suite"), 2],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("kp_use"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("cep"), 0], vec![sym("=="), sym("cmode"), 2]],
                                vec![sym("+"), sym("cep"), 1600],
                                sym("hpp")
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 40]]],
                            vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp_use")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("samplep")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("maskp")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 24, 14],
                            vec![sym("store"), sym("i64"), sym("ctx"), 32, 0],
                            vec![sym("call"), "rt_aead_aes_ecb_hw", vec![sym("ptr->i64"), sym("ctx")]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_aes_ecb_enc_sw_run", sym("kp_use"), 14, sym("samplep"), sym("maskp")],
                            vec![sym("call-void"), "rt_w1d_aes_scrub_stack"]
                        ]
                    ],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ctr"),
                        sym("i64"),
                        vec![
                            sym("zext"),
                            sym("i64"),
                            vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("samplep")], 0]
                        ]
                    ],
                    vec![sym("blk"), sym("ptr"), vec![sym("alloca"), 64]]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_chacha20_block_sw",
                    sym("hpp"),
                    vec![sym("+"), sym("samplep"), 4],
                    sym("ctr"),
                    sym("blk")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("maskp")],
                    0,
                    vec![sym("load"), sym("i64"), sym("blk"), 0]
                ],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("blk"), 64]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_quic_aead",
            vec![
                vec![sym("suite"), sym("i64")],
                vec![sym("fl"), sym("i64")],
                vec![sym("kp"), sym("i64")],
                vec![sym("cep"), sym("i64")],
                vec![sym("cmode"), sym("i64")],
                vec![sym("np"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("alen"), sym("i64")],
                vec![sym("ip"), sym("i64")],
                vec![sym("plen"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("tagp"), sym("i64")],
                vec![sym("isdec"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("suite"), 1], vec![sym("=="), sym("suite"), 2]],
                vec![
                    sym("let"),
                    vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 112]]],
                    vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("np")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("ip")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 40, sym("plen")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 48, sym("op")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 56, sym("tagp")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 64, sym("isdec")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 72, sym("fl")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 80, 12],
                    vec![sym("store"), sym("i64"), sym("ctx"), 88, sym("cep")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 96, sym("cmode")],
                    vec![sym("store"), sym("i64"), sym("ctx"), 104, 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("suite"), 1],
                            vec![sym("ret"), vec![sym("call"), "rt_aead_aes128_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]]],
                            vec![sym("ret"), vec![sym("call"), "rt_aead_aes256_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]]]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("call"),
                                "rt_w1d_aes_gcm_sw",
                                sym("ctx"),
                                vec![sym("if"), vec![sym("=="), sym("suite"), 1], 10, 14]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("fl"), 68], 0],
                vec![
                    sym("let"),
                    vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 88]]],
                    vec![
                        sym("call-void"),
                        "rt_w1d_cc_ctx_init",
                        sym("ctx"),
                        sym("kp"),
                        sym("np"),
                        sym("ap"),
                        sym("alen")
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("ip"), sym("plen"), sym("op"), sym("isdec")]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("otk"), sym("ptr"), vec![sym("alloca"), 64]], vec![sym("ok"), sym("i64"), 0]],
                vec![sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("isdec"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("plen"), 0],
                            vec![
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
                        vec![
                            sym("call-void"),
                            "rt_w1d_poly1305_aead",
                            sym("otk"),
                            sym("ap"),
                            sym("alen"),
                            sym("op"),
                            sym("plen"),
                            sym("tagp")
                        ],
                        vec![sym("set!"), sym("ok"), 1]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("tag"), sym("ptr"), vec![sym("alloca"), 16]]],
                        vec![
                            sym("call-void"),
                            "rt_w1d_poly1305_aead",
                            sym("otk"),
                            sym("ap"),
                            sym("alen"),
                            sym("ip"),
                            sym("plen"),
                            vec![sym("ptr->i64"), sym("tag")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("call"), "rt_w1d_aead_tag_eq", vec![sym("ptr->i64"), sym("tag")], sym("tagp")],
                                1
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("plen"), 0],
                                    vec![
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
                                vec![sym("set!"), sym("ok"), 1]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64],
                vec![sym("ret"), sym("ok")]
            ]
        ]
    ]
}

/// Raw-pointer QUIC v1 packet seal executor (`rt_w1d_sslot_quic_seal_exec`).
// local
fn xa_air_rt_w1d_sslot_quic_seal_exec() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_quic_seal_exec",
            vec![
                vec![sym("suite"), sym("i64")],
                vec![sym("h"), sym("i64")],
                vec![sym("pn"), sym("i64")],
                vec![sym("pn_off"), sym("i64")],
                vec![sym("pn_len"), sym("i64")],
                vec![sym("ip"), sym("i64")],
                vec![sym("pt_len"), sym("i64")],
                vec![sym("op"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]],
                    vec![sym("rawbuf"), sym("ptr"), vec![sym("alloca"), 96]],
                    vec![sym("info"), sym("ptr"), vec![sym("alloca"), 24]],
                    vec![
                        sym("acq"),
                        sym("i64"),
                        vec![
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
                vec![sym("if"), vec![sym("<"), sym("acq"), 0], vec![sym("ret"), -1]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cep"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]],
                        vec![sym("cmode"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 8]],
                        vec![sym("basep"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 16]],
                        vec![sym("kl"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("suite"), 1], 16, 32]],
                        vec![sym("kp"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("cmode"), 2], 0, sym("basep")]],
                        vec![
                            sym("ivp"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("cmode"), 2],
                                vec![sym("+"), sym("cep"), 40],
                                vec![sym("+"), sym("basep"), sym("kl")]
                            ]
                        ],
                        vec![
                            sym("hpp"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("cmode"), 2],
                                vec![sym("+"), sym("cep"), 1600],
                                vec![sym("+"), sym("basep"), vec![sym("+"), sym("kl"), 12]]
                            ]
                        ],
                        vec![sym("hdr_len"), sym("i64"), vec![sym("+"), sym("pn_off"), sym("pn_len")]],
                        vec![sym("optr"), sym("ptr"), vec![sym("i64->ptr"), sym("op")]],
                        vec![sym("iv"), sym("ptr"), vec![sym("i64->ptr"), sym("ivp")]],
                        vec![
                            sym("b0"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("optr"), 0]], 252],
                                vec![sym("-"), sym("pn_len"), 1]
                            ]
                        ],
                        vec![sym("nonce"), sym("ptr"), vec![sym("alloca"), 16]],
                        vec![sym("mask"), sym("ptr"), vec![sym("alloca"), 16]],
                        vec![sym("ok"), sym("i64"), 0],
                        vec![sym("mc"), sym("i64"), 0]
                    ],
                    vec![sym("store"), sym("i8"), sym("optr"), 0, vec![sym("trunc"), sym("i8"), sym("b0")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("pn_len"), 4],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("op"), sym("pn_off")]],
                            0,
                            vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), sym("pn")]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("j"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("j"), sym("pn_len")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("op"), vec![sym("+"), sym("pn_off"), sym("j")]]],
                                    0,
                                    vec![
                                        sym("trunc"),
                                        sym("i8"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("shr"),
                                                sym("pn"),
                                                vec![sym("shl"), vec![sym("-"), vec![sym("-"), sym("pn_len"), 1], sym("j")], 3]
                                            ],
                                            255
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i32"), sym("nonce"), 0, vec![sym("load"), sym("i32"), sym("iv"), 0]],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("nonce"),
                        4,
                        vec![
                            sym("trunc"),
                            sym("i32"),
                            vec![
                                sym("xor"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("iv"), 4]],
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), vec![sym("shr"), sym("pn"), 32]]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i32"),
                        sym("nonce"),
                        8,
                        vec![
                            sym("trunc"),
                            sym("i32"),
                            vec![
                                sym("xor"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("iv"), 8]],
                                vec![sym("zext"), sym("i64"), vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), sym("pn")]]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("=="), sym("suite"), 1], vec![sym("=="), sym("suite"), 2]],
                            vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 112]]],
                            vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 8, vec![sym("ptr->i64"), sym("nonce")]],
                            vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("op")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("hdr_len")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("ip")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 40, sym("pt_len")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 48, vec![sym("+"), sym("op"), sym("hdr_len")]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ctx"),
                                56,
                                vec![sym("+"), sym("op"), vec![sym("+"), sym("hdr_len"), sym("pt_len")]]
                            ],
                            vec![sym("store"), sym("i64"), sym("ctx"), 64, 0],
                            vec![sym("store"), sym("i64"), sym("ctx"), 72, sym("fl")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 80, 12],
                            vec![sym("store"), sym("i64"), sym("ctx"), 88, sym("cep")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 96, sym("cmode")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 104, 0],
                            vec![
                                sym("set!"),
                                sym("ok"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("suite"), 1],
                                    vec![sym("call"), "rt_aead_aes128_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]],
                                    vec![sym("call"), "rt_aead_aes256_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("ok"),
                            vec![
                                sym("call"),
                                "rt_w1d_sslot_quic_aead",
                                sym("suite"),
                                sym("fl"),
                                sym("kp"),
                                sym("cep"),
                                sym("cmode"),
                                vec![sym("ptr->i64"), sym("nonce")],
                                sym("op"),
                                sym("hdr_len"),
                                sym("ip"),
                                sym("pt_len"),
                                vec![sym("+"), sym("op"), sym("hdr_len")],
                                vec![sym("+"), sym("op"), vec![sym("+"), sym("hdr_len"), sym("pt_len")]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ok"), 1],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("b0_mask"),
                                    sym("i64"),
                                    vec![sym("-"), 31, vec![sym("and"), vec![sym("shr"), sym("b0"), 3], 16]]
                                ],
                                vec![sym("c5"), sym("i64"), 0]
                            ],
                            vec![
                                sym("impl"),
                                vec![sym("x86-64"), vec![sym("set!"), sym("c5"), 1]],
                                vec![sym("portable"), vec![sym("set!"), sym("c5"), 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("suite"), 1],
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                                        vec![sym("and"), vec![sym("!="), sym("c5"), 0], vec![sym("!="), sym("cep"), 0]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ectx"), sym("ptr"), vec![sym("alloca"), 40]]],
                                    vec![sym("store"), sym("i64"), sym("ectx"), 0, sym("hpp")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("ectx"),
                                        8,
                                        vec![sym("+"), sym("op"), vec![sym("+"), sym("pn_off"), 4]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("ectx"), 16, vec![sym("ptr->i64"), sym("mask")]],
                                    vec![sym("store"), sym("i64"), sym("ectx"), 24, vec![sym("+"), sym("cep"), 1536]],
                                    vec![sym("store"), sym("i64"), sym("ectx"), 32, sym("cmode")],
                                    vec![sym("call"), "rt_aead_aes128_ecb_hw", vec![sym("ptr->i64"), sym("ectx")]]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_sslot_quic_hp",
                                    sym("suite"),
                                    sym("fl"),
                                    sym("hpp"),
                                    sym("cep"),
                                    sym("cmode"),
                                    vec![sym("+"), sym("op"), vec![sym("+"), sym("pn_off"), 4]],
                                    vec![sym("ptr->i64"), sym("mask")]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i8"),
                                sym("optr"),
                                0,
                                vec![
                                    sym("trunc"),
                                    sym("i8"),
                                    vec![
                                        sym("xor"),
                                        sym("b0"),
                                        vec![
                                            sym("and"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("mask"), 0]],
                                            sym("b0_mask")
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("pn_len"), 4],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("pptr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("op"), sym("pn_off")]]]],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("pptr"),
                                        0,
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("xor"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("pptr"), 0]],
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("mask"), 1]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("j"), sym("i64"), 0]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("j"), sym("pn_len")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("pptr"),
                                                    sym("ptr"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("op"), vec![sym("+"), sym("pn_off"), sym("j")]]]
                                                ],
                                                vec![
                                                    sym("cur"),
                                                    sym("i64"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("pptr"), 0]]
                                                ]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i8"),
                                                sym("pptr"),
                                                0,
                                                vec![
                                                    sym("trunc"),
                                                    sym("i8"),
                                                    vec![
                                                        sym("xor"),
                                                        sym("cur"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), sym("mask"), vec![sym("+"), 1, sym("j")]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("impl"),
                        vec![sym("wasm32"), vec![sym("progn")]],
                        vec![
                            sym("portable"),
                            vec![
                                sym("set!"),
                                sym("mc"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                    0
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("cep"), 0],
                            vec![sym("or"), vec![sym("!="), sym("cmode"), 2], vec![sym("!="), sym("mc"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("cmode"), 1], vec![sym("!="), sym("ok"), 1]],
                            vec![sym("call-void"), "rt_w1d_sslot_gcm_abort", sym("cep")],
                            vec![sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("basep"), vec![sym("ptr->i64"), sym("rawbuf")]],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rawbuf"), 96]
                    ],
                    vec![sym("store-rel"), sym("i64"), sym("nonce"), 0, 0],
                    vec![sym("store-rel"), sym("i64"), sym("nonce"), 8, 0],
                    vec![sym("store-rel"), sym("i64"), sym("mask"), 0, 0],
                    vec![sym("store-rel"), sym("i64"), sym("mask"), 8, 0],
                    vec![sym("ret"), sym("ok")]
                ]
            ]
        ]
    ]
}

/// Zero-allocation QUIC v1 packet seal builtin entrypoints (`secret-slot-quic-1rtt-seal-into`).
// local
fn xa_air_rt_w1d_sslot_quic_seal_into() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_quic_seal_into",
            vec![
                vec![sym("affine"), sym("i64")],
                vec![sym("pkt"), sym("val")],
                vec![sym("suitev"), sym("val")],
                vec![sym("hv"), sym("val")],
                vec![sym("pnv"), sym("val")],
                vec![sym("pnoffv"), sym("val")],
                vec![sym("pnlenv"), sym("val")],
                vec![sym("pt"), sym("val")],
                vec![sym("ptlenv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("pkt")]],
                    vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("pt")]],
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("suitev")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("pnoffv")]],
                    vec![sym("wl"), sym("i64"), vec![sym("val->i64"), sym("pnlenv")]],
                    vec![sym("wpl"), sym("i64"), vec![sym("val->i64"), sym("ptlenv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("sw"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sw")], -5], 248],
                        248
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("or"), sym("ws"), sym("wh")],
                                vec![sym("or"), vec![sym("or"), sym("wo"), sym("wl")], sym("wpl")]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("pn"), sym("i64"), vec![sym("call"), "rt_w1d_val_to_i64", sym("pnv")]],
                        vec![sym("suite"), sym("i64"), vec![sym("sar"), sym("ws"), 3]],
                        vec![sym("h"), sym("i64"), vec![sym("sar"), sym("wh"), 3]],
                        vec![sym("pn_off"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![sym("pn_len"), sym("i64"), vec![sym("sar"), sym("wl"), 3]],
                        vec![sym("pt_len"), sym("i64"), vec![sym("sar"), sym("wpl"), 3]],
                        vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                        vec![sym("srclen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sw")], 3]],
                        vec![sym("same"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("dw"), sym("sw")], 1, 0]],
                        vec![sym("u32lim"), sym("i64"), vec![sym("shl"), 1, 32]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("suite"), 1],
                            vec![sym(">"), sym("suite"), 3],
                            vec![sym("<"), sym("pn"), 0],
                            vec![sym(">="), sym("pn"), vec![sym("shl"), 1, 62]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("pn_off"), 1],
                            vec![sym("<"), sym("pn_len"), 1],
                            vec![sym(">"), sym("pn_len"), 4],
                            vec![sym("<"), sym("pt_len"), 0],
                            vec![sym("<"), vec![sym("+"), sym("pn_len"), sym("pt_len")], 4]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym(">="), sym("pt_len"), sym("u32lim")],
                            vec![sym(">"), sym("pn_off"), vec![sym("-"), sym("dlen"), sym("pn_len")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("pt_len"), sym("u32lim")],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_too_long"]],
                                vec![sym("ret"), vec![None]]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("hdr_len"), sym("i64"), vec![sym("+"), sym("pn_off"), sym("pn_len")]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("hdr_len"), sym("u32lim")],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_too_long"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), vec![sym("-"), sym("dlen"), sym("hdr_len")], 16],
                                vec![sym(">"), sym("pt_len"), vec![sym("-"), vec![sym("-"), sym("dlen"), sym("hdr_len")], 16]]
                            ],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("same"), 0],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("pt_len"), sym("srclen")],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("pt_len"), vec![sym("-"), sym("srclen"), sym("hdr_len")]],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                                vec![sym("reuse"), sym("i64"), 0],
                                vec![sym("obj"), sym("i64"), 0],
                                vec![sym("dobj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("pkt")], 5]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("affine"), 0],
                                    vec![sym("!="), sym("sb"), 2],
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), vec![sym("tc-load"), sym("arena-base")], 0],
                                            vec![
                                                sym("and"),
                                                vec![sym("u>="), sym("dobj"), vec![sym("tc-load"), sym("nursery-start")]],
                                                vec![sym("u<"), sym("dobj"), vec![sym("tc-load"), sym("nursery-end")]]
                                            ]
                                        ],
                                        vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", sym("dobj")], 1]
                                    ]
                                ],
                                vec![sym("set!"), sym("reuse"), 1]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sb"), 2],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), 2, vec![sym("shr"), vec![sym("+"), sym("hdr_len"), sym("pt_len")], 4]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("reuse"), 0],
                                            vec![sym("shr"), vec![sym("and"), vec![sym("+"), sym("dlen"), 23], -8], 6],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("reuse"), 1],
                                vec![sym("set!"), sym("obj"), vec![sym("-"), vec![sym("val->i64"), sym("pkt")], 5]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("total"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("dlen"), 23], -8]]],
                                    vec![sym("set!"), sym("obj"), vec![sym("call"), "rt_alloc", sym("total")]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("dsrc"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("pkt")], 5]]],
                                        vec![
                                            sym("memcpy"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 8]],
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("dsrc"), 8]],
                                            vec![sym("-"), sym("total"), 8]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("obj")],
                                            0,
                                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dsrc")], 0], -5]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("res"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("obj"), 5]]],
                                    vec![
                                        sym("ip"),
                                        sym("i64"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), vec![sym("val->i64"), sym("pt")], 11],
                                            vec![sym("if"), vec![sym("=="), sym("same"), 1], sym("hdr_len"), 0]
                                        ]
                                    ],
                                    vec![sym("op"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("res")], 11]],
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![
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
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("rc"), 1],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("rc"), 0],
                                            vec![
                                                sym("call-void"),
                                                "rt_w1d_sslot_zero_bytes",
                                                vec![sym("i64->ptr"), sym("op")],
                                                vec![sym("+"), sym("hdr_len"), vec![sym("+"), sym("pt_len"), 16]]
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![sym("ret"), sym("res")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_quic_1rtt_seal_into",
            vec![
                vec![sym("pkt"), sym("val")],
                vec![sym("suite"), sym("val")],
                vec![sym("h"), sym("val")],
                vec![sym("pn"), sym("val")],
                vec![sym("pnoff"), sym("val")],
                vec![sym("pnlen"), sym("val")],
                vec![sym("pt"), sym("val")],
                vec![sym("ptlen"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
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
        vec![
            sym("routine"),
            "rt_fbip_secret_slot_quic_1rtt_seal_into",
            vec![
                vec![sym("pkt"), sym("val")],
                vec![sym("suite"), sym("val")],
                vec![sym("h"), sym("val")],
                vec![sym("pn"), sym("val")],
                vec![sym("pnoff"), sym("val")],
                vec![sym("pnlen"), sym("val")],
                vec![sym("pt"), sym("val")],
                vec![sym("ptlen"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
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
}

/// Raw-pointer QUIC v1 packet open executor (`rt_w1d_sslot_quic_open_exec`).
// local
fn xa_air_rt_w1d_sslot_quic_open_exec() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_quic_open_exec",
            vec![
                vec![sym("suite"), sym("i64")],
                vec![sym("h"), sym("i64")],
                vec![sym("largest"), sym("i64")],
                vec![sym("pn_off"), sym("i64")],
                vec![sym("sp"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("pkt_len"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]],
                    vec![sym("rawbuf"), sym("ptr"), vec![sym("alloca"), 96]],
                    vec![sym("info"), sym("ptr"), vec![sym("alloca"), 24]],
                    vec![
                        sym("acq"),
                        sym("i64"),
                        vec![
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
                vec![sym("if"), vec![sym("<"), sym("acq"), 0], vec![sym("ret"), -1]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cep"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]],
                        vec![sym("cmode"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 8]],
                        vec![sym("basep"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 16]],
                        vec![sym("kl"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("suite"), 1], 16, 32]],
                        vec![sym("kp"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("cmode"), 2], 0, sym("basep")]],
                        vec![
                            sym("ivp"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("cmode"), 2],
                                vec![sym("+"), sym("cep"), 40],
                                vec![sym("+"), sym("basep"), sym("kl")]
                            ]
                        ],
                        vec![
                            sym("hpp"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("cmode"), 2],
                                vec![sym("+"), sym("cep"), 1600],
                                vec![sym("+"), sym("basep"), vec![sym("+"), sym("kl"), 12]]
                            ]
                        ],
                        vec![sym("nonce"), sym("ptr"), vec![sym("alloca"), 16]],
                        vec![sym("mask"), sym("ptr"), vec![sym("alloca"), 16]],
                        vec![sym("sptr"), sym("ptr"), vec![sym("i64->ptr"), sym("sp")]],
                        vec![sym("optr"), sym("ptr"), vec![sym("i64->ptr"), sym("op")]],
                        vec![sym("iv"), sym("ptr"), vec![sym("i64->ptr"), sym("ivp")]],
                        vec![sym("c5"), sym("i64"), 0]
                    ],
                    vec![
                        sym("impl"),
                        vec![sym("x86-64"), vec![sym("set!"), sym("c5"), 1]],
                        vec![sym("portable"), vec![sym("set!"), sym("c5"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("suite"), 1],
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                                vec![sym("and"), vec![sym("!="), sym("c5"), 0], vec![sym("!="), sym("cep"), 0]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("ectx"), sym("ptr"), vec![sym("alloca"), 40]]],
                            vec![sym("store"), sym("i64"), sym("ectx"), 0, sym("hpp")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ectx"),
                                8,
                                vec![sym("+"), sym("sp"), vec![sym("+"), sym("pn_off"), 4]]
                            ],
                            vec![sym("store"), sym("i64"), sym("ectx"), 16, vec![sym("ptr->i64"), sym("mask")]],
                            vec![sym("store"), sym("i64"), sym("ectx"), 24, vec![sym("+"), sym("cep"), 1536]],
                            vec![sym("store"), sym("i64"), sym("ectx"), 32, sym("cmode")],
                            vec![sym("call"), "rt_aead_aes128_ecb_hw", vec![sym("ptr->i64"), sym("ectx")]]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sslot_quic_hp",
                            sym("suite"),
                            sym("fl"),
                            sym("hpp"),
                            sym("cep"),
                            sym("cmode"),
                            vec![sym("+"), sym("sp"), vec![sym("+"), sym("pn_off"), 4]],
                            vec![sym("ptr->i64"), sym("mask")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("prot_b0"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sptr"), 0]]
                            ],
                            vec![
                                sym("b0_mask"),
                                sym("i64"),
                                vec![sym("-"), 31, vec![sym("and"), vec![sym("shr"), sym("prot_b0"), 3], 16]]
                            ],
                            vec![
                                sym("b0"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    sym("prot_b0"),
                                    vec![
                                        sym("and"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("mask"), 0]],
                                        sym("b0_mask")
                                    ]
                                ]
                            ],
                            vec![sym("pn_len"), sym("i64"), vec![sym("+"), vec![sym("and"), sym("b0"), 3], 1]],
                            vec![sym("hdr_len"), sym("i64"), vec![sym("+"), sym("pn_off"), sym("pn_len")]],
                            vec![sym("pt_len"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("pkt_len"), sym("hdr_len")], 16]],
                            vec![sym("trunc_pn"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("op"), sym("sp")], vec![sym(">"), sym("pn_off"), 1]],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("op"), 1]],
                                vec![sym("i64->ptr"), vec![sym("+"), sym("sp"), 1]],
                                vec![sym("-"), sym("pn_off"), 1]
                            ]
                        ],
                        vec![sym("store"), sym("i8"), sym("optr"), 0, vec![sym("trunc"), sym("i8"), sym("b0")]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("pn_len"), 4],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("pnb32"),
                                        sym("i32"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("xor"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("sp"), sym("pn_off")]], 0]
                                                ],
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("mask"), 1]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("op"), sym("pn_off")]],
                                    0,
                                    sym("pnb32")
                                ],
                                vec![
                                    sym("set!"),
                                    sym("trunc_pn"),
                                    vec![sym("zext"), sym("i64"), vec![sym("bswap32"), sym("pnb32")]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("j"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), sym("pn_len")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("pnb"),
                                                sym("i64"),
                                                vec![
                                                    sym("xor"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("load"),
                                                            sym("i8"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("sp"), vec![sym("+"), sym("pn_off"), sym("j")]]],
                                                            0
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), sym("mask"), vec![sym("+"), 1, sym("j")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("trunc_pn"),
                                            vec![sym("or"), vec![sym("shl"), sym("trunc_pn"), 8], sym("pnb")]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("op"), vec![sym("+"), sym("pn_off"), sym("j")]]],
                                            0,
                                            vec![sym("trunc"), sym("i8"), sym("pnb")]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("full_pn"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w1d_sslot_quic_decode_pn", sym("largest"), sym("trunc_pn"), sym("pn_len")]
                                ],
                                vec![sym("ok"), sym("i64"), 0],
                                vec![sym("aead_ran"), sym("i64"), 0],
                                vec![sym("mc"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">="), sym("full_pn"), 0],
                                    vec![sym("<"), sym("full_pn"), vec![sym("shl"), 1, 62]]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i32"), sym("nonce"), 0, vec![sym("load"), sym("i32"), sym("iv"), 0]],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("nonce"),
                                        4,
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("xor"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("iv"), 4]],
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), vec![sym("shr"), sym("full_pn"), 32]]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("nonce"),
                                        8,
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("xor"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("iv"), 8]],
                                                vec![sym("zext"), sym("i64"), vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), sym("full_pn")]]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("or"), vec![sym("=="), sym("suite"), 1], vec![sym("=="), sym("suite"), 2]],
                                            vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 112]]],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 8, vec![sym("ptr->i64"), sym("nonce")]],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("op")],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("hdr_len")],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 32, vec![sym("+"), sym("sp"), sym("hdr_len")]],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 40, sym("pt_len")],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 48, vec![sym("+"), sym("op"), sym("hdr_len")]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("ctx"),
                                                56,
                                                vec![sym("+"), sym("sp"), vec![sym("+"), sym("hdr_len"), sym("pt_len")]]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 64, 1],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 72, sym("fl")],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 80, 12],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 88, sym("cep")],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 96, sym("cmode")],
                                            vec![sym("store"), sym("i64"), sym("ctx"), 104, 0],
                                            vec![
                                                sym("set!"),
                                                sym("ok"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("suite"), 1],
                                                    vec![sym("call"), "rt_aead_aes128_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]],
                                                    vec![sym("call"), "rt_aead_aes256_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("ok"),
                                            vec![
                                                sym("call"),
                                                "rt_w1d_sslot_quic_aead",
                                                sym("suite"),
                                                sym("fl"),
                                                sym("kp"),
                                                sym("cep"),
                                                sym("cmode"),
                                                vec![sym("ptr->i64"), sym("nonce")],
                                                sym("op"),
                                                sym("hdr_len"),
                                                vec![sym("+"), sym("sp"), sym("hdr_len")],
                                                sym("pt_len"),
                                                vec![sym("+"), sym("op"), sym("hdr_len")],
                                                vec![sym("+"), sym("sp"), vec![sym("+"), sym("hdr_len"), sym("pt_len")]],
                                                1
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("aead_ran"), 1]
                                ]
                            ],
                            vec![
                                sym("impl"),
                                vec![sym("wasm32"), vec![sym("progn")]],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("set!"),
                                        sym("mc"),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                            0
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("cep"), 0],
                                    vec![sym("or"), vec![sym("!="), sym("cmode"), 2], vec![sym("!="), sym("mc"), 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("=="), sym("cmode"), 1], vec![sym("=="), sym("aead_ran"), 0]],
                                    vec![sym("call-void"), "rt_w1d_sslot_gcm_abort", sym("cep")],
                                    vec![sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("basep"), vec![sym("ptr->i64"), sym("rawbuf")]],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rawbuf"), 96]
                            ],
                            vec![sym("store-rel"), sym("i64"), sym("nonce"), 0, 0],
                            vec![sym("store-rel"), sym("i64"), sym("nonce"), 8, 0],
                            vec![sym("store-rel"), sym("i64"), sym("mask"), 0, 0],
                            vec![sym("store-rel"), sym("i64"), sym("mask"), 8, 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ok"), 1],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("op"), vec![sym("-"), sym("pkt_len"), 16]]],
                                        0,
                                        sym("full_pn")
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("op"), vec![sym("-"), sym("pkt_len"), 8]]],
                                        0,
                                        vec![sym("trunc"), sym("i32"), sym("hdr_len")]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("op"), vec![sym("-"), sym("pkt_len"), 4]]],
                                        0,
                                        vec![sym("trunc"), sym("i32"), sym("pt_len")]
                                    ],
                                    vec![sym("ret"), 1]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w1d_sslot_zero_bytes", sym("optr"), sym("pkt_len")],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Zero-allocation QUIC v1 packet open builtin entrypoints (`secret-slot-quic-1rtt-open-into`).
// local
fn xa_air_rt_w1d_sslot_quic_open_into() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_quic_open_into",
            vec![
                vec![sym("affine"), sym("i64")],
                vec![sym("dst"), sym("val")],
                vec![sym("suitev"), sym("val")],
                vec![sym("hv"), sym("val")],
                vec![sym("largestv"), sym("val")],
                vec![sym("pnoffv"), sym("val")],
                vec![sym("pkt"), sym("val")],
                vec![sym("pktlenv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                    vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("pkt")]],
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("suitev")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("pnoffv")]],
                    vec![sym("wl"), sym("i64"), vec![sym("val->i64"), sym("pktlenv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], -5], 248],
                        248
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("sw"), 7], 5],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sw")], -5], 248],
                        248
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("or"), sym("ws"), sym("wh")], vec![sym("or"), sym("wo"), sym("wl")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("largest"), sym("i64"), vec![sym("call"), "rt_w1d_val_to_i64", sym("largestv")]],
                        vec![sym("suite"), sym("i64"), vec![sym("sar"), sym("ws"), 3]],
                        vec![sym("h"), sym("i64"), vec![sym("sar"), sym("wh"), 3]],
                        vec![sym("pn_off"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![sym("pkt_len"), sym("i64"), vec![sym("sar"), sym("wl"), 3]],
                        vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                        vec![sym("srclen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sw")], 3]],
                        vec![sym("u32lim"), sym("i64"), vec![sym("shl"), 1, 32]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("suite"), 1],
                            vec![sym(">"), sym("suite"), 3],
                            vec![sym("<"), sym("largest"), -1],
                            vec![sym(">="), sym("largest"), vec![sym("shl"), 1, 62]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("pn_off"), 1],
                            vec![sym("<"), sym("pkt_len"), 0],
                            vec![sym(">"), sym("pkt_len"), sym("srclen")],
                            vec![sym(">"), sym("pkt_len"), sym("dlen")]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym(">="), sym("pn_off"), vec![sym("-"), sym("u32lim"), 4]],
                            vec![sym(">="), sym("pkt_len"), sym("u32lim")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_too_long"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                            vec![sym("reuse"), sym("i64"), 0],
                            vec![sym("obj"), sym("i64"), 0],
                            vec![sym("dobj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("dst")], 5]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("affine"), 0],
                                vec![sym("!="), sym("sb"), 2],
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), vec![sym("tc-load"), sym("arena-base")], 0],
                                        vec![
                                            sym("and"),
                                            vec![sym("u>="), sym("dobj"), vec![sym("tc-load"), sym("nursery-start")]],
                                            vec![sym("u<"), sym("dobj"), vec![sym("tc-load"), sym("nursery-end")]]
                                        ]
                                    ],
                                    vec![sym("=="), vec![sym("call"), "rt_w1d_vec_writable", sym("dobj")], 1]
                                ]
                            ],
                            vec![sym("set!"), sym("reuse"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("pkt_len"), 21],
                                vec![sym(">"), sym("pn_off"), vec![sym("-"), sym("pkt_len"), 20]]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("=="), sym("reuse"), 1], vec![sym(">"), sym("pkt_len"), 0]],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_sslot_zero_bytes",
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("dst")], 11]],
                                        sym("pkt_len")
                                    ]
                                ],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sb"), 2],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                vec![
                                    sym("+"),
                                    vec![sym("+"), 2, vec![sym("shr"), sym("pkt_len"), 4]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("reuse"), 0],
                                        vec![sym("shr"), vec![sym("and"), vec![sym("+"), sym("dlen"), 23], -8], 6],
                                        0
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("reuse"), 1],
                            vec![sym("set!"), sym("obj"), vec![sym("-"), vec![sym("val->i64"), sym("dst")], 5]],
                            vec![
                                sym("let"),
                                vec![vec![sym("total"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("dlen"), 23], -8]]],
                                vec![sym("set!"), sym("obj"), vec![sym("call"), "rt_alloc", sym("total")]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("dsrc"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("dst")], 5]]],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 8]],
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("dsrc"), 8]],
                                        vec![sym("-"), sym("total"), 8]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("obj")],
                                        0,
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dsrc")], 0], -5]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("res"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("obj"), 5]]],
                                vec![sym("sp"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("pkt")], 11]],
                                vec![sym("op"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("res")], 11]],
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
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
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("rc"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("rc"), 1], vec![sym("ret"), sym("res")]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_quic_1rtt_open_into",
            vec![
                vec![sym("dst"), sym("val")],
                vec![sym("suite"), sym("val")],
                vec![sym("h"), sym("val")],
                vec![sym("largest"), sym("val")],
                vec![sym("pnoff"), sym("val")],
                vec![sym("pkt"), sym("val")],
                vec![sym("pktlen"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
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
        vec![
            sym("routine"),
            "rt_fbip_secret_slot_quic_1rtt_open_into",
            vec![
                vec![sym("dst"), sym("val")],
                vec![sym("suite"), sym("val")],
                vec![sym("h"), sym("val")],
                vec![sym("largest"), sym("val")],
                vec![sym("pnoff"), sym("val")],
                vec![sym("pkt"), sym("val")],
                vec![sym("pktlen"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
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
}

/// Complete keyed HMAC-SHA256, SHA-256 midstate & QUIC 1-RTT routine list merged into `xa-air-rt-w1d-routines`.
pub fn xa_air_rt_w1d_hmac_routines() -> Val {
    xa_air_rt_w1d_concat(
        vec![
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
}

