// [Alien pure view (rust) | 34 fns, 0 structs | 0 effectful]

/// Static data for AES-256-GCM-SIV and the lazily mapped non-moving SecretSlot table.
pub fn xa_air_rt_w1d_siv_data() -> Val {
    vec![
        vec![
            sym("data"),
            "rt_d_sslot_hdr",
            "raw",
            vec![
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0,
                0
            ]
        ],
        vec![
            sym("data"),
            "rt_d_sslot_bad",
            "string",
            "secret-slot: invalid handle, length, algorithm, or table full\n"
        ],
        vec![sym("data"), "rt_d_eb_wrong_thr", "string", "ext-bytes: wrong-thread\n"],
        vec![sym("data"), "rt_d_eb_revoked", "string", "ext-bytes: revoked\n"],
        vec![sym("data"), "rt_d_eb_len_max", "string", "ext-bytes: length-exceeds-max\n"],
        vec![
            sym("data"),
            "rt_d_eb_escape",
            "string",
            "ext-bytes: cannot escape thread-local host-mapped view\n"
        ],
        vec![
            sym("data"),
            "rt_d_eb_bad_thr",
            "string",
            "ext-bytes: host registration/wrap rejected on this thread\n"
        ]
    ]
}

// local
fn xa_air_rt_w1d_siv_core() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_siv_rev16",
            vec![vec![sym("src"), sym("i64")], vec![sym("dst"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("src")]], vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 16],
                    vec![
                        sym("store"),
                        sym("i8"),
                        sym("dst"),
                        sym("i"),
                        vec![sym("load"), sym("i8"), sym("sp"), vec![sym("-"), 15, sym("i")]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_siv_mulx_ghash",
            vec![vec![sym("h"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("lsb"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("h"), 15]], 1]
                    ],
                    vec![sym("mask"), sym("i64"), vec![sym("-"), 0, sym("lsb")]],
                    vec![sym("i"), sym("i64"), 15]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("i"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cur"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("h"), sym("i")]]
                            ],
                            vec![
                                sym("prev"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("h"), vec![sym("-"), sym("i"), 1]]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("h"),
                            sym("i"),
                            vec![
                                sym("trunc"),
                                sym("i8"),
                                vec![
                                    sym("or"),
                                    vec![sym("shr"), sym("cur"), 1],
                                    vec![sym("shl"), vec![sym("and"), sym("prev"), 1], 7]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("b0"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("h"), 0]], 1]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        sym("h"),
                        0,
                        vec![sym("trunc"), sym("i8"), vec![sym("xor"), sym("b0"), vec![sym("and"), 225, sym("mask")]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_siv_pv_buf",
            vec![
                vec![sym("acc"), sym("ptr")],
                vec![sym("h"), sym("ptr")],
                vec![sym("p"), sym("i64")],
                vec![sym("n"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("blk"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("rev"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("off"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), vec![sym("+"), sym("off"), 16], sym("n")],
                    vec![sym("call-void"), "rt_w1d_siv_rev16", vec![sym("+"), sym("p"), sym("off")], sym("rev")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("acc"),
                        0,
                        vec![
                            sym("xor"),
                            vec![sym("load"), sym("i64"), sym("acc"), 0],
                            vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("rev"), 0]]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("acc"),
                        8,
                        vec![
                            sym("xor"),
                            vec![sym("load"), sym("i64"), sym("acc"), 8],
                            vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("rev"), 8]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1d_ghash_mul_sw", sym("acc"), sym("h")],
                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("off"), sym("n")],
                    vec![
                        sym("let"),
                        vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("n"), sym("off")]]],
                        vec![sym("store"), sym("i64"), sym("blk"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("blk"), 8, 0],
                        vec![
                            sym("memcpy"),
                            sym("blk"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("off")]],
                            sym("rem")
                        ],
                        vec![sym("call-void"), "rt_w1d_siv_rev16", vec![sym("ptr->i64"), sym("blk")], sym("rev")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("acc"),
                            0,
                            vec![
                                sym("xor"),
                                vec![sym("load"), sym("i64"), sym("acc"), 0],
                                vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("rev"), 0]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("acc"),
                            8,
                            vec![
                                sym("xor"),
                                vec![sym("load"), sym("i64"), sym("acc"), 8],
                                vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("rev"), 8]]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_ghash_mul_sw", sym("acc"), sym("h")]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("blk"), 16],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rev"), 16]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_siv_ctr_sw",
            vec![
                vec![sym("rk"), sym("ptr")],
                vec![sym("ctr"), sym("ptr")],
                vec![sym("ip"), sym("i64")],
                vec![sym("ilen"), sym("i64")],
                vec![sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ks"), sym("ptr"), vec![sym("alloca"), 16]], vec![sym("off"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("ilen")],
                    vec![
                        sym("call-void"),
                        "rt_w1d_aes_enc_sw",
                        sym("rk"),
                        14,
                        vec![sym("ptr->i64"), sym("ctr")],
                        vec![sym("ptr->i64"), sym("ks")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c32"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("ctr"), 0]], 1]
                            ]
                        ],
                        vec![sym("store"), sym("i32"), sym("ctr"), 0, vec![sym("trunc"), sym("i32"), sym("c32")]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("rem"), sym("i64"), vec![sym("-"), sym("ilen"), sym("off")]],
                            vec![sym("k"), sym("i64"), 0]
                        ],
                        vec![sym("if"), vec![sym(">"), sym("rem"), 16], vec![sym("set!"), sym("rem"), 16]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("rem")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("b"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("load"),
                                                    sym("i8"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("ip"), vec![sym("+"), sym("off"), sym("k")]]],
                                                    0
                                                ]
                                            ],
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ks"), sym("k")]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("op"), vec![sym("+"), sym("off"), sym("k")]]],
                                    0,
                                    vec![sym("trunc"), sym("i8"), sym("b")]
                                ]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ]
                    ],
                    vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 16]]
                ],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 16]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_siv_tag_sw",
            vec![
                vec![sym("h"), sym("ptr")],
                vec![sym("rk"), sym("ptr")],
                vec![sym("np"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("alen"), sym("i64")],
                vec![sym("pp"), sym("i64")],
                vec![sym("plen"), sym("i64")],
                vec![sym("out_tag"), sym("ptr")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("acc"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("accb"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("lblk"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("s"), sym("ptr"), vec![sym("alloca"), 16]]
                ],
                vec![sym("store"), sym("i64"), sym("acc"), 0, 0],
                vec![sym("store"), sym("i64"), sym("acc"), 8, 0],
                vec![sym("call-void"), "rt_w1d_siv_pv_buf", sym("acc"), sym("h"), sym("ap"), sym("alen")],
                vec![sym("call-void"), "rt_w1d_siv_pv_buf", sym("acc"), sym("h"), sym("pp"), sym("plen")],
                vec![sym("store"), sym("i64"), sym("lblk"), 0, vec![sym("shl"), sym("alen"), 3]],
                vec![sym("store"), sym("i64"), sym("lblk"), 8, vec![sym("shl"), sym("plen"), 3]],
                vec![
                    sym("call-void"),
                    "rt_w1d_siv_pv_buf",
                    sym("acc"),
                    sym("h"),
                    vec![sym("ptr->i64"), sym("lblk")],
                    16
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("accb"),
                    0,
                    vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("acc"), 0]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("accb"),
                    8,
                    vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("acc"), 8]]
                ],
                vec![sym("call-void"), "rt_w1d_siv_rev16", vec![sym("ptr->i64"), sym("accb")], sym("s")],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("s"),
                    0,
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("s"), 0],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("np")], 0]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("s"),
                    8,
                    vec![
                        sym("trunc"),
                        sym("i32"),
                        vec![
                            sym("xor"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("s"), 8]],
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("np")], 8]]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i8"),
                    sym("s"),
                    15,
                    vec![
                        sym("trunc"),
                        sym("i8"),
                        vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("s"), 15]], 127]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_aes_enc_sw",
                    sym("rk"),
                    14,
                    vec![sym("ptr->i64"), sym("s")],
                    vec![sym("ptr->i64"), sym("out_tag")]
                ],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("acc"), 16],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("accb"), 16],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("lblk"), 16],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("s"), 16]
            ]
        ]
    ]
}

// local
fn xa_air_rt_w1d_siv_drivers() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_aes256_gcm_siv_sw_inner",
            vec![vec![sym("ctx"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("kp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 0]],
                    vec![sym("np"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 8]],
                    vec![sym("ap"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 16]],
                    vec![sym("alen"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 24]],
                    vec![sym("ip"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 32]],
                    vec![sym("ilen"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 40]],
                    vec![sym("op"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 48]],
                    vec![sym("tagp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 56]],
                    vec![sym("isdec"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 64]],
                    vec![sym("rk"), sym("ptr"), vec![sym("alloca"), 240]],
                    vec![sym("blk"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("akey"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("ekey"), sym("ptr"), vec![sym("alloca"), 32]],
                    vec![sym("h"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("ctr"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("etag"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("bi"), sym("i64"), 0],
                    vec![sym("ok"), sym("i64"), 1]
                ],
                vec![sym("call-void"), "rt_w1d_aes256_expand_sw", sym("kp"), sym("rk")],
                vec![sym("memcpy"), vec![sym("ptr+"), sym("blk"), 4], vec![sym("i64->ptr"), sym("np")], 12],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("bi"), 6],
                    vec![sym("store"), sym("i32"), sym("blk"), 0, vec![sym("trunc"), sym("i32"), sym("bi")]],
                    vec![
                        sym("call-void"),
                        "rt_w1d_aes_enc_sw",
                        sym("rk"),
                        14,
                        vec![sym("ptr->i64"), sym("blk")],
                        vec![sym("ptr->i64"), sym("tmp")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("bi"), 2],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("akey"),
                            vec![sym("shl"), sym("bi"), 3],
                            vec![sym("load"), sym("i64"), sym("tmp"), 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("ekey"),
                            vec![sym("shl"), vec![sym("-"), sym("bi"), 2], 3],
                            vec![sym("load"), sym("i64"), sym("tmp"), 0]
                        ]
                    ],
                    vec![sym("set!"), sym("bi"), vec![sym("+"), sym("bi"), 1]]
                ],
                vec![sym("call-void"), "rt_w1d_aes256_expand_sw", vec![sym("ptr->i64"), sym("ekey")], sym("rk")],
                vec![sym("call-void"), "rt_w1d_siv_rev16", vec![sym("ptr->i64"), sym("akey")], sym("h")],
                vec![sym("call-void"), "rt_w1d_siv_mulx_ghash", sym("h")],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("h"),
                    0,
                    vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("h"), 0]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("h"),
                    8,
                    vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("h"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("isdec"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_w1d_siv_tag_sw",
                            sym("h"),
                            sym("rk"),
                            sym("np"),
                            sym("ap"),
                            sym("alen"),
                            sym("ip"),
                            sym("ilen"),
                            sym("etag")
                        ],
                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("tagp")], sym("etag"), 16],
                        vec![sym("memcpy"), sym("ctr"), sym("etag"), 16],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("ctr"),
                            15,
                            vec![
                                sym("trunc"),
                                sym("i8"),
                                vec![sym("or"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ctr"), 15]], 128]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_siv_ctr_sw",
                            sym("rk"),
                            sym("ctr"),
                            sym("ip"),
                            sym("ilen"),
                            sym("op")
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("memcpy"), sym("ctr"), vec![sym("i64->ptr"), sym("tagp")], 16],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("ctr"),
                            15,
                            vec![
                                sym("trunc"),
                                sym("i8"),
                                vec![sym("or"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ctr"), 15]], 128]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_siv_ctr_sw",
                            sym("rk"),
                            sym("ctr"),
                            sym("ip"),
                            sym("ilen"),
                            sym("op")
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_siv_tag_sw",
                            sym("h"),
                            sym("rk"),
                            sym("np"),
                            sym("ap"),
                            sym("alen"),
                            sym("op"),
                            sym("ilen"),
                            sym("etag")
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("call"), "rt_w1d_aead_tag_eq", vec![sym("ptr->i64"), sym("etag")], sym("tagp")],
                                1
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("ilen"), 0],
                                    vec![sym("memset"), vec![sym("i64->ptr"), sym("op")], vec![sym("trunc"), sym("i8"), 0], sym("ilen")]
                                ],
                                vec![sym("set!"), sym("ok"), 0]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 240],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("blk"), 16],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 16],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("akey"), 16],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ekey"), 32],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("h"), 16],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ctr"), 16],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("etag"), 16],
                vec![sym("ret"), sym("ok")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_aes256_gcm_siv_sw",
            vec![vec![sym("ctx"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ok"), sym("i64"), vec![sym("call"), "rt_w1d_aes256_gcm_siv_sw_inner", sym("ctx")]]],
                vec![sym("call-void"), "rt_w1d_aes_scrub_stack"],
                vec![sym("ret"), sym("ok")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_aes256_gcm_siv_run",
            vec![
                vec![sym("kp"), sym("i64")],
                vec![sym("np"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("alen"), sym("i64")],
                vec![sym("ip"), sym("i64")],
                vec![sym("ilen"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("tagp"), sym("i64")],
                vec![sym("isdec"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("flags"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]],
                    vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 80]]
                ],
                vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("np")],
                vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
                vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("ip")],
                vec![sym("store"), sym("i64"), sym("ctx"), 40, sym("ilen")],
                vec![sym("store"), sym("i64"), sym("ctx"), 48, sym("op")],
                vec![sym("store"), sym("i64"), sym("ctx"), 56, sym("tagp")],
                vec![sym("store"), sym("i64"), sym("ctx"), 64, sym("isdec")],
                vec![sym("store"), sym("i64"), sym("ctx"), 72, sym("flags")],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("flags"), 2], 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("r"),
                                sym("i64"),
                                vec![sym("call"), "rt_aead_aes256_gcm_siv_hw", vec![sym("ptr->i64"), sym("ctx")]]
                            ]
                        ],
                        vec![sym("if"), vec![sym(">="), sym("r"), 0], vec![sym("ret"), sym("r")]]
                    ]
                ],
                vec![sym("ret"), vec![sym("call"), "rt_w1d_aes256_gcm_siv_sw", sym("ctx")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes256_gcm_siv_seal",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("pt"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nonce")]],
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("aad")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pt")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wn"), 7], 2],
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("wa"), 7], 2],
                                vec![sym("!="), vec![sym("and"), sym("wp"), 7], 2]
                            ]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wk"), 2]], 8],
                        32
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_key"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wn"), 2]], 8],
                        12
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_nonce"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("alen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8]
                        ],
                        vec![
                            sym("plen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym(">"), sym("plen"), 68719476736], vec![sym(">"), sym("alen"), 68719476736]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_too_long"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), sym("alen"), sym("plen")], 4]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", vec![sym("+"), sym("plen"), 16]]],
                            vec![
                                sym("op"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                            ]
                        ],
                        vec![
                            sym("call"),
                            "rt_w1d_aes256_gcm_siv_run",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2], 16],
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nonce")], 2], 16],
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("aad")], 2], 16],
                            sym("alen"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("pt")], 2], 16],
                            sym("plen"),
                            sym("op"),
                            vec![sym("+"), sym("op"), sym("plen")],
                            0
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes256_gcm_siv_open",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("ct"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nonce")]],
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("aad")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("ct")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wn"), 7], 2],
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("wa"), 7], 2],
                                vec![sym("!="), vec![sym("and"), sym("wc"), 7], 2]
                            ]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wk"), 2]], 8],
                        32
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_key"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wn"), 2]], 8],
                        12
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_nonce"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("alen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8]
                        ],
                        vec![
                            sym("clen0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wc"), 2]], 8]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("clen0"), 16], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let"),
                        vec![vec![sym("clen"), sym("i64"), vec![sym("-"), sym("clen0"), 16]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym(">"), sym("clen"), 68719476736], vec![sym(">"), sym("alen"), 68719476736]],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), sym("alen"), sym("clen")], 4]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("clen")]],
                                vec![sym("cp"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("ct")], 2], 16]],
                                vec![
                                    sym("op"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                                ],
                                vec![
                                    sym("ok"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_aes256_gcm_siv_run",
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2], 16],
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nonce")], 2], 16],
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("aad")], 2], 16],
                                        sym("alen"),
                                        sym("cp"),
                                        sym("clen"),
                                        sym("op"),
                                        vec![sym("+"), sym("cp"), sym("clen")],
                                        1
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ok"), 1],
                                vec![sym("ret"), sym("out")],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Core SecretSlot header, allocator spinlock, per-slot seqlock write helpers, and lazy table allocator.
// local
fn xa_air_rt_w1d_sslot_core() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_hdr",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline")],
            vec![sym("ret"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sslot_hdr"]]]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_lock",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]]]],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![sym("cas"), sym("i64"), sym("lp"), 0, 0, 1],
                                vec![sym("if"), sym("ok"), vec![sym("break")]]
                            ],
                            vec![sym("spin-hint")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_unlock",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]],
                        0,
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_slot_wlock",
            vec![vec![sym("sp"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let"),
                            vec![vec![sym("s"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("sp"), 112]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("s"), 1], 0],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                    vec![sym("cas"), sym("i64"), sym("sp"), 112, sym("s"), vec![sym("+"), sym("s"), 1]],
                                    vec![sym("if"), sym("ok"), vec![sym("ret"), sym("s")]]
                                ]
                            ]
                        ],
                        vec![sym("spin-hint")]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_slot_wunlock",
            vec![vec![sym("sp"), sym("ptr")], vec![sym("s"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![sym("store-rel"), sym("i64"), sym("sp"), 112, vec![sym("+"), sym("s"), 2]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_table",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hdr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]]],
                    vec![sym("tbl"), sym("i64"), vec![sym("load"), sym("i64"), sym("hdr"), 8]]
                ],
                vec![sym("if"), vec![sym("!="), sym("tbl"), 0], vec![sym("ret"), sym("tbl")]],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon", 524288]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                        vec![sym("ret"), 0]
                    ],
                    vec![sym("call"), "rt_pal_madvise", sym("m"), 524288, 16],
                    vec![sym("call"), "rt_pal_madvise", sym("m"), 524288, 18],
                    vec![sym("store"), sym("i64"), sym("hdr"), 16, 1],
                    vec![sym("store"), sym("i64"), sym("hdr"), 24, 0],
                    vec![sym("store-rel"), sym("i64"), sym("hdr"), 8, sym("m")],
                    vec![sym("ret"), sym("m")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_alloc_copy",
            vec![vec![sym("src"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_w1d_sslot_lock"],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hdr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]]],
                    vec![sym("tbl"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_table"]],
                    vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), sym("hdr"), 24]],
                    vec![sym("k"), sym("i64"), 0],
                    vec![sym("h"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tbl"), 0],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), 4096],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("idx"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("cur"), sym("k")], 4095]],
                                vec![
                                    sym("sp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("idx"), 7]]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("sp"), 0], 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("seq"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_slot_wlock", sym("sp")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 0], 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("g"), sym("i64"), vec![sym("load"), sym("i64"), sym("hdr"), 16]]],
                                            vec![sym("store"), sym("i64"), sym("hdr"), 16, vec![sym("+"), sym("g"), 1]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("hdr"),
                                                24,
                                                vec![sym("and"), vec![sym("+"), sym("idx"), 1], 4095]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("sp"), 8, sym("n")],
                                            vec![sym("memcpy"), vec![sym("ptr+"), sym("sp"), 16], vec![sym("i64->ptr"), sym("src")], sym("n")],
                                            vec![sym("store-rel"), sym("i64"), sym("sp"), 0, sym("g")],
                                            vec![sym("call-void"), "rt_w1d_sslot_slot_wunlock", sym("sp"), sym("seq")],
                                            vec![sym("set!"), sym("h"), vec![sym("or"), vec![sym("shl"), sym("g"), 12], sym("idx")]],
                                            vec![sym("set!"), sym("k"), 4096]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_w1d_sslot_slot_wunlock", sym("sp"), sym("seq")],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_sslot_unlock"],
                vec![sym("ret"), sym("h")]
            ]
        ]
    ]
}

/// Lock-free seqlock SecretSlot readers (`rt_w1d_sslot_meta_len`, `rt_w1d_sslot_read`) with zero atomic writes.
// local
fn xa_air_rt_w1d_sslot_read() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_meta_len",
            vec![vec![sym("h"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("h"), 0], vec![sym("ret"), -1]],
            vec![
                sym("let"),
                vec![
                    vec![sym("idx"), sym("i64"), vec![sym("and"), sym("h"), 4095]],
                    vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("h"), 12]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym(">="), sym("idx"), 4096], vec![sym("<="), sym("gen"), 0]],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tbl"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]], 8]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), -1]],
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
                            sym("impl"),
                            vec![
                                sym("wasm32"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym(">="), sym("n"), 1], vec![sym("<="), sym("n"), 96]],
                                            vec![sym("ret"), sym("n")]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), -1]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                            0
                                        ],
                                        0
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("ln"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("and"), vec![sym(">="), sym("ln"), 1], vec![sym("<="), sym("ln"), 96]],
                                                vec![sym("ret"), sym("ln")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("=="), 1, 1],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("s1"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("sp"), 112]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("s1"), 1], 0],
                                                vec![sym("progn"), vec![sym("spin-hint")], vec![sym("continue")]]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("n"), sym("i64"), -1]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("ln"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("and"), vec![sym(">="), sym("ln"), 1], vec![sym("<="), sym("ln"), 96]],
                                                            vec![sym("set!"), sym("n"), sym("ln")]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("impl"),
                                                    vec![sym("x86-64"), vec![sym("progn")]],
                                                    vec![sym("portable"), vec![sym("fence")]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("sp"), 112], sym("s1")],
                                                    vec![sym("ret"), sym("n")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), -1]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_read",
            vec![vec![sym("h"), sym("i64")], vec![sym("dst"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("h"), 0], vec![sym("ret"), -1]],
            vec![
                sym("let"),
                vec![
                    vec![sym("idx"), sym("i64"), vec![sym("and"), sym("h"), 4095]],
                    vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("h"), 12]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym(">="), sym("idx"), 4096], vec![sym("<="), sym("gen"), 0]],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tbl"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]], 8]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), -1]],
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
                            sym("impl"),
                            vec![
                                sym("wasm32"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym(">="), sym("n"), 1], vec![sym("<="), sym("n"), 96]],
                                            vec![
                                                sym("progn"),
                                                vec![sym("memcpy"), sym("dst"), vec![sym("ptr+"), sym("sp"), 16], sym("n")],
                                                vec![sym("ret"), sym("n")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), -1]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                            0
                                        ],
                                        0
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("ln"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("and"), vec![sym(">="), sym("ln"), 1], vec![sym("<="), sym("ln"), 96]],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("memcpy"), sym("dst"), vec![sym("ptr+"), sym("sp"), 16], sym("ln")],
                                                    vec![sym("ret"), sym("ln")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("=="), 1, 1],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("s1"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("sp"), 112]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("s1"), 1], 0],
                                                vec![sym("progn"), vec![sym("spin-hint")], vec![sym("continue")]]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("n"), sym("i64"), -1]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("ln"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("and"), vec![sym(">="), sym("ln"), 1], vec![sym("<="), sym("ln"), 96]],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("memcpy"), sym("dst"), vec![sym("ptr+"), sym("sp"), 16], sym("ln")],
                                                                vec![sym("set!"), sym("n"), sym("ln")]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("impl"),
                                                    vec![sym("x86-64"), vec![sym("progn")]],
                                                    vec![sym("portable"), vec![sym("fence")]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("sp"), 112], sym("s1")],
                                                    vec![sym("ret"), sym("n")]
                                                ],
                                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("dst"), 96]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), -1]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_borrow",
            vec![vec![sym("h"), sym("i64")], vec![sym("want"), sym("i64")], vec![sym("kbuf"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("h"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]], 8]
                    ],
                    vec![sym("mc"), sym("i64"), 0]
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
                    vec![sym("=="), sym("mc"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("tbl"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sp"),
                                        sym("ptr"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![sym("+"), sym("tbl"), vec![sym("shl"), vec![sym("and"), sym("h"), 4095], 7]]
                                        ]
                                    ],
                                    vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("h"), 12]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym(">"), sym("gen"), 0],
                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 8], sym("want")]
                                    ],
                                    vec![sym("ret"), vec![sym("+"), vec![sym("ptr->i64"), sym("sp")], 16]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")], sym("want")],
                vec![sym("ret"), vec![sym("ptr->i64"), sym("kbuf")]]
            ],
            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
            vec![sym("ret"), 0]
        ]
    ]
}

/// Raw-pointer HMAC helper for SecretSlot SHA-256/384/512 (isolated shard for Phase 0 function caps).
// local
fn xa_air_rt_w1d_sslot_hmac_core() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_hmac_raw",
            vec![
                vec![sym("alg"), sym("i64")],
                vec![sym("kp"), sym("i64")],
                vec![sym("klen"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("mlen"), sym("i64")],
                vec![sym("op"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("alg"), 1],
                vec![
                    sym("progn"),
                    vec![
                        sym("call-void"),
                        "rt_hmac_sha256_raw",
                        sym("kp"),
                        sym("klen"),
                        sym("mp"),
                        sym("mlen"),
                        sym("op")
                    ],
                    vec![sym("ret"), 32]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("olen"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("alg"), 2], 48, 64]],
                    vec![sym("kblk"), sym("ptr"), vec![sym("alloca"), 128]],
                    vec![sym("ipad"), sym("ptr"), vec![sym("alloca"), 128]],
                    vec![sym("opad"), sym("ptr"), vec![sym("alloca"), 128]],
                    vec![sym("inner"), sym("ptr"), vec![sym("alloca"), 64]],
                    vec![sym("obuf"), sym("ptr"), vec![sym("alloca"), 192]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![sym("memset"), sym("kblk"), vec![sym("trunc"), sym("i8"), 0], 128],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("klen"), 128],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sha512_raw",
                        sym("kp"),
                        sym("klen"),
                        vec![sym("ptr->i64"), sym("kblk")],
                        sym("olen")
                    ],
                    vec![sym("memcpy"), sym("kblk"), vec![sym("i64->ptr"), sym("kp")], sym("klen")]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 128],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("kblk"), sym("i")]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("ipad"),
                            sym("i"),
                            vec![sym("trunc"), sym("i8"), vec![sym("xor"), sym("b"), 54]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("opad"),
                            sym("i"),
                            vec![sym("trunc"), sym("i8"), vec![sym("xor"), sym("b"), 92]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ilen"), sym("i64"), vec![sym("+"), 128, sym("mlen")]],
                        vec![
                            sym("ibuf"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("ilen"), 512],
                                vec![sym("ptr->i64"), vec![sym("alloca"), 512]],
                                vec![sym("call"), "rt_pal_mmap_anon", vec![sym("and"), vec![sym("+"), sym("ilen"), 4095], -4096]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("ibuf"), 0], vec![sym("u>"), sym("ibuf"), -4096]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kblk"), 128],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ipad"), 128],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("opad"), 128],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![sym("memcpy"), vec![sym("i64->ptr"), sym("ibuf")], sym("ipad"), 128],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("mlen"), 0],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("ibuf"), 128]],
                            vec![sym("i64->ptr"), sym("mp")],
                            sym("mlen")
                        ]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sha512_raw",
                        sym("ibuf"),
                        sym("ilen"),
                        vec![sym("ptr->i64"), sym("inner")],
                        sym("olen")
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_aead_zero_buf",
                        vec![sym("i64->ptr"), sym("ibuf")],
                        vec![sym("and"), vec![sym("+"), sym("ilen"), 7], -8]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("ilen"), 512],
                        vec![
                            sym("call"),
                            "rt_pal_munmap",
                            sym("ibuf"),
                            vec![sym("and"), vec![sym("+"), sym("ilen"), 4095], -4096]
                        ]
                    ]
                ],
                vec![sym("memcpy"), sym("obuf"), sym("opad"), 128],
                vec![sym("memcpy"), vec![sym("ptr+"), sym("obuf"), 128], sym("inner"), sym("olen")],
                vec![
                    sym("call-void"),
                    "rt_w1d_sha512_raw",
                    vec![sym("ptr->i64"), sym("obuf")],
                    vec![sym("+"), 128, sym("olen")],
                    sym("op"),
                    sym("olen")
                ],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kblk"), 128],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ipad"), 128],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("opad"), 128],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("inner"), 64],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 192],
                vec![sym("ret"), sym("olen")]
            ]
        ]
    ]
}

// local
fn xa_air_rt_w1d_sslot_builtins() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_secret_slot_from_bytes",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("n"), 1], vec![sym(">"), sym("n"), 96]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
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
                                    "rt_w1d_sslot_alloc_copy",
                                    vec![sym("+"), vec![sym("-"), sym("ws"), 2], 16],
                                    sym("n")
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("h"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("h"), 3]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_from_ffi",
            vec![vec![sym("pv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_u64", sym("pv")]],
                    vec![sym("n"), sym("i64"), vec![sym("call"), "rt_ffi_val_to_i64", sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_null_ptr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("n"), 1], vec![sym(">"), sym("n"), 96]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("call"), "rt_ffi_ptr_add_raw", sym("p"), sym("n")],
                vec![
                    sym("let"),
                    vec![vec![sym("h"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_alloc_copy", sym("p"), sym("n")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("h"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("h"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_random",
            vec![vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 2],
            vec![
                sym("let"),
                vec![vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nv")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wn"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("n"), sym("i64"), vec![sym("sar"), sym("wn"), 3]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("n"), 1], vec![sym(">"), sym("n"), 96]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 96]], vec![sym("off"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("off"), sym("n")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("got"),
                                        sym("i64"),
                                        vec![
                                            sym("sys"),
                                            sym("getrandom"),
                                            vec![sym("+"), vec![sym("ptr->i64"), sym("buf")], sym("off")],
                                            vec![sym("-"), sym("n"), sym("off")],
                                            0
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("got"), -4], vec![sym("continue")]],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), sym("got"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 96],
                                        vec![sym("call-void"), "rt_w1s_io_err"],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("got")]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("h"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w1d_sslot_alloc_copy", vec![sym("ptr->i64"), sym("buf")], sym("n")]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 96],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("h"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("h"), 3]]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_len",
            vec![vec![sym("hv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wh"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1d_sslot_meta_len", vec![sym("sar"), sym("wh"), 3]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("n"), 1], vec![sym(">"), sym("n"), 96]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("n"), 3]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_live_p",
            vec![vec![sym("hv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wh"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), vec![sym("call"), "rt_w1d_sslot_meta_len", vec![sym("sar"), sym("wh"), 3]], 0],
                    vec![sym("ret"), vec![sym("true")]],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_slice",
            vec![vec![sym("hv"), sym("val")], vec![sym("offv"), sym("val")], vec![sym("nv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("offv")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wh"), 7], 0],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wo"), 7], 0],
                            vec![sym("!="), vec![sym("and"), sym("wn"), 7], 0]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("off"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![sym("n"), sym("i64"), vec![sym("sar"), sym("wn"), 3]],
                        vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 96]],
                        vec![
                            sym("sn"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1d_sslot_read", vec![sym("sar"), sym("wh"), 3], sym("tmp")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("sn"), 1],
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("n"), 1],
                                    vec![
                                        sym("or"),
                                        vec![sym(">"), sym("off"), sym("sn")],
                                        vec![sym(">"), sym("n"), vec![sym("-"), sym("sn"), sym("off")]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 96],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nh"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1d_sslot_alloc_copy",
                                    vec![sym("+"), vec![sym("ptr->i64"), sym("tmp")], sym("off")],
                                    sym("n")
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("tmp"), 96],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("nh"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("nh"), 3]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_concat",
            vec![vec![sym("h1v"), sym("val")], vec![sym("h2v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("w1"), sym("i64"), vec![sym("val->i64"), sym("h1v")]],
                    vec![sym("w2"), sym("i64"), vec![sym("val->i64"), sym("h2v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w1"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("w2"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("b1"), sym("ptr"), vec![sym("alloca"), 96]],
                        vec![sym("b2"), sym("ptr"), vec![sym("alloca"), 96]],
                        vec![
                            sym("n1"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1d_sslot_read", vec![sym("sar"), sym("w1"), 3], sym("b1")]
                        ],
                        vec![
                            sym("n2"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1d_sslot_read", vec![sym("sar"), sym("w2"), 3], sym("b2")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("n1"), 1],
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("n2"), 1],
                                vec![sym(">"), vec![sym("+"), sym("n1"), sym("n2")], 96]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![sym("memcpy"), vec![sym("ptr+"), sym("b1"), sym("n1")], sym("b2"), sym("n2")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nh"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1d_sslot_alloc_copy",
                                    vec![sym("ptr->i64"), sym("b1")],
                                    vec![sym("+"), sym("n1"), sym("n2")]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("nh"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("nh"), 3]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_wipe",
            vec![vec![sym("hv"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wh"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("h"), sym("i64"), vec![sym("sar"), sym("wh"), 3]],
                        vec![sym("idx"), sym("i64"), vec![sym("and"), sym("h"), 4095]],
                        vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("h"), 12]],
                        vec![sym("wiped"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym(">"), sym("h"), 0],
                            vec![sym("<"), sym("idx"), 4096],
                            vec![sym(">"), sym("gen"), 0]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("hdr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]]],
                                vec![sym("tbl"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("hdr"), 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("tbl"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("sp"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("idx"), 7]]]
                                        ],
                                        vec![sym("seq"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_slot_wlock", sym("sp")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 0], sym("gen")],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", vec![sym("ptr+"), sym("sp"), 16], 96],
                                            vec![sym("store-rel"), sym("i64"), sym("sp"), 8, 0],
                                            vec![sym("store-rel"), sym("i64"), sym("sp"), 0, 0],
                                            vec![sym("fence")],
                                            vec![sym("set!"), sym("wiped"), 1]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_w1d_sslot_slot_wunlock", sym("sp"), sym("seq")]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("ctbl"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("hdr"), 32]],
                                    vec![sym("smask"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("hdr"), 40]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("ctbl"), 0], vec![sym("!="), sym("smask"), 0]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("sh"), sym("i64"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("sh"), 16],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), vec![sym("and"), sym("smask"), vec![sym("shl"), 1, sym("sh")]], 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![sym("sbase"), sym("i64"), vec![sym("+"), sym("ctbl"), vec![sym("shl"), sym("sh"), 15]]],
                                                        vec![sym("k"), sym("i64"), 0]
                                                    ],
                                                    vec![
                                                        sym("while"),
                                                        vec![sym("<"), sym("k"), 16],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("ep"),
                                                                    sym("ptr"),
                                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("sbase"), vec![sym("shl"), sym("k"), 11]]]
                                                                ]
                                                            ],
                                                            vec![sym("call-void"), "rt_w1d_sslot_ent_lock", sym("ep")],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), vec![sym("load"), sym("i64"), sym("ep"), 0], sym("h")],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![sym("store-rel"), sym("i64"), sym("ep"), 0, 0],
                                                                    vec![sym("store-rel"), sym("i64"), sym("ep"), 16, 0],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("ep"), 32], 0],
                                                                        vec![sym("call-void"), "rt_w1d_sslot_ent_zero", sym("ep")]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("ep")]
                                                        ],
                                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("sh"), vec![sym("+"), sym("sh"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("wiped"), 1],
                        vec![sym("ret"), vec![sym("true")]],
                        vec![sym("ret"), vec![None]]
                    ]
                ]
            ]
        ]
    ]
}

/// Per-entry lock/zero/shard helpers for the 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM/TLS1.3 cache.
// local
fn xa_air_rt_w1d_sslot_gcm_sync() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_shard",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("b"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                        vec![
                            sym("ret"),
                            vec![sym("and"), vec![sym("+"), vec![sym("shr"), sym("b"), 14], vec![sym("shr"), sym("b"), 18]], 15]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_mark_shard",
            vec![vec![sym("sh"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hdr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]]],
                    vec![sym("bit"), sym("i64"), vec![sym("shl"), 1, sym("sh")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("load-acq"), sym("i64"), sym("hdr"), 40], sym("bit")], 0],
                    vec![sym("ret")]
                ],
                vec![
                    sym("impl"),
                    vec![
                        sym("wasm32"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("hdr"),
                            40,
                            vec![sym("or"), vec![sym("load"), sym("i64"), sym("hdr"), 40], sym("bit")]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let"),
                                vec![vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("hdr"), 40]]],
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("cur"), sym("bit")], 0], vec![sym("break")]],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                    vec![sym("cas"), sym("i64"), sym("hdr"), 40, sym("cur"), vec![sym("or"), sym("cur"), sym("bit")]],
                                    vec![sym("if"), sym("ok"), vec![sym("progn"), vec![sym("fence")], vec![sym("break")]]]
                                ]
                            ],
                            vec![sym("spin-hint")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_ent_lock",
            vec![vec![sym("e"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                0
                            ],
                            0
                        ],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![sym("cas"), sym("i64"), sym("e"), 56, 0, 1],
                            vec![sym("if"), sym("ok"), vec![sym("break")]]
                        ],
                        vec![sym("spin-hint")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_ent_unlock",
            vec![vec![sym("e"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                0
                            ],
                            0
                        ],
                        vec![sym("ret")]
                    ],
                    vec![sym("store-rel"), sym("i64"), sym("e"), 56, 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_ent_zero",
            vec![vec![sym("e"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("e"), 56],
            vec![sym("call-void"), "rt_w1d_aead_zero_buf", vec![sym("ptr+"), sym("e"), 64], 1984],
            vec![sym("fence")]
        ]
    ]
}

/// Pre-expanded 16-shard MADV_DONTDUMP | MADV_WIPEONFORK AES-GCM cache table + release + exact byte-length wipe.
// local
fn xa_air_rt_w1d_sslot_gcm_cache() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_gcm_has_cache",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("x86-64"), vec![sym("ret"), 1]],
                vec![sym("aarch64"), vec![sym("ret"), 1]],
                vec![sym("portable"), vec![sym("ret"), 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_zero_bytes",
            vec![vec![sym("p"), sym("ptr")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("n8"), sym("i64"), vec![sym("and"), sym("n"), -8]],
                    vec![sym("base"), sym("i64"), vec![sym("ptr->i64"), sym("p")]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n8"), 0],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("p"), sym("n8")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), sym("n8")]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("store-rel"),
                            sym("i8"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("i")]],
                            0,
                            vec![sym("trunc"), sym("i8"), 0]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("fence")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_gcm_table",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hdr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]]],
                    vec![sym("ctbl"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("hdr"), 32]]
                ],
                vec![sym("if"), vec![sym("!="), sym("ctbl"), 0], vec![sym("ret"), sym("ctbl")]],
                vec![sym("call-void"), "rt_w1d_sslot_lock"],
                vec![
                    sym("let"),
                    vec![vec![sym("c2"), sym("i64"), vec![sym("load"), sym("i64"), sym("hdr"), 32]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("c2"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w1d_sslot_unlock"], vec![sym("ret"), sym("c2")]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon", 524288]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                            vec![sym("progn"), vec![sym("call-void"), "rt_w1d_sslot_unlock"], vec![sym("ret"), 0]]
                        ],
                        vec![sym("call"), "rt_pal_madvise", sym("m"), 524288, 16],
                        vec![sym("call"), "rt_pal_madvise", sym("m"), 524288, 18],
                        vec![sym("store-rel"), sym("i64"), sym("hdr"), 32, sym("m")],
                        vec![sym("call-void"), "rt_w1d_sslot_unlock"],
                        vec![sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_gcm_release",
            vec![vec![sym("ep"), sym("i64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("ep"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![vec![sym("e"), sym("ptr"), vec![sym("i64->ptr"), sym("ep")]]],
                vec![sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                vec![
                    sym("let"),
                    vec![vec![sym("u"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("e"), 32], 1]]],
                    vec![sym("store"), sym("i64"), sym("e"), 32, sym("u")],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 0], 0],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("u"), 0],
                            vec![sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("mode"), 1],
                            vec![sym("store-rel"), sym("i64"), sym("e"), 16, 2]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")]
            ]
        ]
    ]
}

/// Sharded zero-global-lock AES-GCM cache acquisition (`rt_w1d_sslot_gcm_acquire`).
// local
fn xa_air_rt_w1d_sslot_gcm_acq() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_gcm_acquire",
            vec![
                vec![sym("h"), sym("i64")],
                vec![sym("alg"), sym("i64")],
                vec![sym("fl"), sym("i64")],
                vec![sym("kbuf"), sym("ptr")],
                vec![sym("info"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("store"), sym("i64"), sym("info"), 0, 0],
            vec![sym("store"), sym("i64"), sym("info"), 8, 0],
            vec![sym("if"), vec![sym("<="), sym("h"), 0], vec![sym("ret"), -1]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("wantk"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("alg"), 1], vec![sym("=="), sym("alg"), 5]],
                            16,
                            32
                        ]
                    ],
                    vec![sym("idx"), sym("i64"), vec![sym("and"), sym("h"), 4095]],
                    vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("h"), 12]],
                    vec![sym("hdr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]]],
                    vec![sym("tbl"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("hdr"), 8]],
                    vec![sym("hasc"), sym("i64"), 0]
                ],
                vec![
                    sym("impl"),
                    vec![sym("x86-64"), vec![sym("set!"), sym("hasc"), 1]],
                    vec![
                        sym("aarch64"),
                        vec![sym("if"), vec![sym("!="), sym("alg"), 5], vec![sym("set!"), sym("hasc"), 1]]
                    ],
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
                            vec![sym("!="), sym("hasc"), 0],
                            vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0]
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
                                                                vec![sym("and"), vec![sym("+"), vec![sym("+"), sym("h"), sym("alg")], sym("k")], 15],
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
                                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 8], sym("alg")],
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
                                                                vec![sym("ret"), sym("wantk")]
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
                                                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 8], sym("alg")],
                                                                        vec![
                                                                            sym("and"),
                                                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 24], sym("fl")],
                                                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 16], 2]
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
                                                                        vec![sym("ret"), sym("wantk")]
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
                                            vec![sym("!="), vec![sym("call"), "rt_w1d_sslot_meta_len", sym("h")], sym("wantk")],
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
                                                                vec![sym("and"), vec![sym("+"), vec![sym("+"), sym("h"), sym("alg")], sym("k")], 15],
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
                                                                vec![vec![sym("got"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")]]],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("=="), sym("got"), sym("wantk")],
                                                                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("sp"), 0], sym("gen")]
                                                                    ],
                                                                    vec![
                                                                        sym("progn"),
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("e"), 16], 0],
                                                                            vec![sym("call-void"), "rt_w1d_sslot_ent_zero", sym("e")]
                                                                        ],
                                                                        vec![sym("store"), sym("i64"), sym("e"), 8, sym("alg")],
                                                                        vec![sym("store"), sym("i64"), sym("e"), 24, sym("fl")],
                                                                        vec![sym("store"), sym("i64"), sym("e"), 32, 1],
                                                                        vec![sym("store-rel"), sym("i64"), sym("e"), 16, 1],
                                                                        vec![sym("store-rel"), sym("i64"), sym("e"), 0, sym("h")],
                                                                        vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        vec![sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                        vec![sym("store"), sym("i64"), sym("info"), 8, 1],
                                                                        vec![sym("ret"), sym("wantk")]
                                                                    ],
                                                                    vec![
                                                                        sym("progn"),
                                                                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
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
                        vec![vec![sym("got"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("got"), sym("wantk")],
                            vec![sym("ret"), sym("wantk")],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                vec![sym("ret"), -1]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Shared zero-GC AEAD executor for SecretSlot (algs 1..4) and both str-returning and FBIP u8-vec-into entrypoints.
// local
fn xa_air_rt_w1d_sslot_aead() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_aead_exec",
            vec![
                vec![sym("alg"), sym("i64")],
                vec![sym("h"), sym("i64")],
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
            vec![sym("attrs"), sym("noguard"), sym("noinline")],
            vec![
                sym("let"),
                vec![vec![sym("kbuf"), sym("ptr"), vec![sym("alloca"), 96]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("alg"), 1], vec![sym("=="), sym("alg"), 2]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]],
                            vec![sym("info"), sym("ptr"), vec![sym("alloca"), 16]],
                            vec![
                                sym("klen"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w1d_sslot_gcm_acquire",
                                    sym("h"),
                                    sym("alg"),
                                    sym("fl"),
                                    sym("kbuf"),
                                    sym("info")
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("klen"), 0], vec![sym("ret"), -1]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cep"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]],
                                vec![sym("cmode"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 8]],
                                vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 112]]
                            ],
                            vec![sym("store"), sym("i64"), sym("ctx"), 0, vec![sym("ptr->i64"), sym("kbuf")]],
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
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ok"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("alg"), 1],
                                                vec![sym("call"), "rt_aead_aes128_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]],
                                                vec![sym("call"), "rt_aead_aes256_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]]
                                            ],
                                            vec![
                                                sym("call"),
                                                "rt_w1d_aes_gcm_sw",
                                                sym("ctx"),
                                                vec![sym("if"), vec![sym("=="), sym("alg"), 1], 10, 14]
                                            ]
                                        ]
                                    ],
                                    vec![sym("mc"), sym("i64"), 0]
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
                                    vec![sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("cmode"), 2],
                                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 32]
                                ],
                                vec![sym("ret"), sym("ok")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("kp"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_borrow", sym("h"), 32, sym("kbuf")]],
                        vec![sym("ok"), sym("i64"), 0]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("kp"), 0], vec![sym("ret"), -1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("alg"), 3],
                        vec![
                            sym("let"),
                            vec![vec![sym("otk"), sym("ptr"), vec![sym("alloca"), 64]], vec![sym("tried"), sym("i64"), 0]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1d_aead_hw_flags"], 68], 0],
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
                                        sym("set!"),
                                        sym("ok"),
                                        vec![sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("ip"), sym("plen"), sym("op"), sym("isdec")]
                                    ],
                                    vec![sym("set!"), sym("tried"), 1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tried"), 0],
                                vec![sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tried"), 0],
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
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tried"), 0],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("ok"),
                            vec![
                                sym("call"),
                                "rt_w1d_aes256_gcm_siv_run",
                                sym("kp"),
                                sym("np"),
                                sym("ap"),
                                sym("alen"),
                                sym("ip"),
                                sym("plen"),
                                sym("op"),
                                sym("tagp"),
                                sym("isdec")
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("kp"), vec![sym("ptr->i64"), sym("kbuf")]],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 32]
                    ],
                    vec![sym("ret"), sym("ok")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_aead_seal",
            vec![
                vec![sym("algv"), sym("val")],
                vec![sym("hv"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("pt"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa0"), sym("i64"), vec![sym("val->i64"), sym("algv")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nonce")]],
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("aad")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pt")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wa0"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wh"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wn"), 7], 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wa"), 7], 2],
                            vec![sym("!="), vec![sym("and"), sym("wp"), 7], 2]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("alg"), sym("i64"), vec![sym("sar"), sym("wa0"), 3]],
                        vec![sym("h"), sym("i64"), vec![sym("sar"), sym("wh"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("alg"), 1], vec![sym(">"), sym("alg"), 4]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wn"), 2]], 8],
                            12
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_nonce"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("alen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8]
                            ],
                            vec![
                                sym("plen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 2]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym(">"), sym("plen"), 68719476704], vec![sym(">"), sym("alen"), 68719476736]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_too_long"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), sym("alen"), sym("plen")], 4]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", vec![sym("+"), sym("plen"), 16]]],
                                vec![
                                    sym("op"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                                ],
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_sslot_aead_exec",
                                        sym("alg"),
                                        sym("h"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nonce")], 2], 16],
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("aad")], 2], 16],
                                        sym("alen"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("pt")], 2], 16],
                                        sym("plen"),
                                        sym("op"),
                                        vec![sym("+"), sym("op"), sym("plen")],
                                        0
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
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_aead_open",
            vec![
                vec![sym("algv"), sym("val")],
                vec![sym("hv"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("ct"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa0"), sym("i64"), vec![sym("val->i64"), sym("algv")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nonce")]],
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("aad")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("ct")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wa0"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wh"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wn"), 7], 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wa"), 7], 2],
                            vec![sym("!="), vec![sym("and"), sym("wc"), 7], 2]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("alg"), sym("i64"), vec![sym("sar"), sym("wa0"), 3]],
                        vec![sym("h"), sym("i64"), vec![sym("sar"), sym("wh"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("alg"), 1], vec![sym(">"), sym("alg"), 4]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wn"), 2]], 8],
                            12
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_nonce"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("alen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8]
                            ],
                            vec![
                                sym("clen0"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wc"), 2]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("clen0"), 16],
                                vec![sym(">"), sym("alen"), 68719476736],
                                vec![sym(">"), vec![sym("-"), sym("clen0"), 16], 68719476704]
                            ],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                vec![
                                    sym("+"),
                                    1,
                                    vec![sym("shr"), vec![sym("+"), sym("alen"), vec![sym("-"), sym("clen0"), 16]], 4]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("clen"), sym("i64"), vec![sym("-"), sym("clen0"), 16]],
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("clen")]],
                                vec![sym("cp"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("ct")], 2], 16]],
                                vec![
                                    sym("op"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                                ],
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_sslot_aead_exec",
                                        sym("alg"),
                                        sym("h"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nonce")], 2], 16],
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("aad")], 2], 16],
                                        sym("alen"),
                                        sym("cp"),
                                        sym("clen"),
                                        sym("op"),
                                        vec![sym("+"), sym("cp"), sym("clen")],
                                        1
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
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("rc"), 1],
                                vec![sym("ret"), sym("out")],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Pure FBIP `!u8-vec` in-place AEAD builtins (`secret-slot-aead-seal-into` and `secret-slot-aead-open-into`).
// local
fn xa_air_rt_w1d_sslot_aead_into() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_aead_into",
            vec![
                vec![sym("affine"), sym("i64")],
                vec![sym("isdec"), sym("i64")],
                vec![sym("dst"), sym("val")],
                vec![sym("algv"), sym("val")],
                vec![sym("hv"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("src"), sym("val")],
                vec![sym("slenv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dst")]],
                    vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("src")]],
                    vec![sym("wa0"), sym("i64"), vec![sym("val->i64"), sym("algv")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wsl"), sym("i64"), vec![sym("val->i64"), sym("slenv")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nonce")]],
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("aad")]]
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
                        vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("wa0"), sym("wh")], sym("wsl")], 7],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wn"), 7], 2],
                        vec![sym("!="), vec![sym("and"), sym("wa"), 7], 2]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("alg"), sym("i64"), vec![sym("sar"), sym("wa0"), 3]],
                        vec![sym("h"), sym("i64"), vec![sym("sar"), sym("wh"), 3]],
                        vec![sym("slen"), sym("i64"), vec![sym("sar"), sym("wsl"), 3]],
                        vec![sym("dlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("dw")], 3]],
                        vec![sym("srclen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sw")], 3]],
                        vec![
                            sym("alen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("alg"), 1], vec![sym(">"), sym("alg"), 4]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wn"), 2]], 8],
                            12
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_nonce"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("slen"), 0], vec![sym(">"), sym("slen"), sym("srclen")]],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("isdec"), 1], vec![sym("<"), sym("slen"), 16]],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("plen"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("=="), sym("isdec"), 0], sym("slen"), vec![sym("-"), sym("slen"), 16]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym(">"), sym("plen"), 68719476704], vec![sym(">"), sym("alen"), 68719476736]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_too_long"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("isdec"), 0],
                            vec![
                                sym("if"),
                                vec![sym(">"), vec![sym("+"), sym("plen"), 16], sym("dlen")],
                                vec![sym("tailcall"), "rt_prim_oob_val"]
                            ],
                            vec![sym("if"), vec![sym(">"), sym("plen"), sym("dlen")], vec![sym("tailcall"), "rt_prim_oob_val"]]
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
                                vec![sym("=="), sym("sb"), 2],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), sym("alen"), sym("plen")], 4]],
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
                                    vec![sym("ip"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("src")], 11]],
                                    vec![sym("op"), sym("i64"), vec![sym("+"), vec![sym("val->i64"), sym("res")], 11]],
                                    vec![
                                        sym("tagp"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("isdec"), 0],
                                            vec![sym("+"), sym("op"), sym("plen")],
                                            vec![sym("+"), sym("ip"), sym("plen")]
                                        ]
                                    ],
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_w1d_sslot_aead_exec",
                                            sym("alg"),
                                            sym("h"),
                                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nonce")], 2], 16],
                                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("aad")], 2], 16],
                                            sym("alen"),
                                            sym("ip"),
                                            sym("plen"),
                                            sym("op"),
                                            sym("tagp"),
                                            sym("isdec")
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
                                vec![sym("if"), vec![sym("=="), sym("isdec"), 0], vec![sym("ret"), sym("res")]],
                                vec![sym("if"), vec![sym("=="), sym("rc"), 1], vec![sym("ret"), sym("res")]],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym(">"), sym("plen"), 0], vec![sym("!="), sym("alg"), 3]],
                                    vec![sym("call-void"), "rt_w1d_sslot_zero_bytes", vec![sym("i64->ptr"), sym("op")], sym("plen")]
                                ],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_aead_seal_into",
            vec![
                vec![sym("dst"), sym("val")],
                vec![sym("alg"), sym("val")],
                vec![sym("h"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("src"), sym("val")],
                vec![sym("slen"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1d_sslot_aead_into",
                0,
                0,
                sym("dst"),
                sym("alg"),
                sym("h"),
                sym("nonce"),
                sym("aad"),
                sym("src"),
                sym("slen")
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_secret_slot_aead_seal_into",
            vec![
                vec![sym("dst"), sym("val")],
                vec![sym("alg"), sym("val")],
                vec![sym("h"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("src"), sym("val")],
                vec![sym("slen"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1d_sslot_aead_into",
                1,
                0,
                sym("dst"),
                sym("alg"),
                sym("h"),
                sym("nonce"),
                sym("aad"),
                sym("src"),
                sym("slen")
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_aead_open_into",
            vec![
                vec![sym("dst"), sym("val")],
                vec![sym("alg"), sym("val")],
                vec![sym("h"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("src"), sym("val")],
                vec![sym("slen"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1d_sslot_aead_into",
                0,
                1,
                sym("dst"),
                sym("alg"),
                sym("h"),
                sym("nonce"),
                sym("aad"),
                sym("src"),
                sym("slen")
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_secret_slot_aead_open_into",
            vec![
                vec![sym("dst"), sym("val")],
                vec![sym("alg"), sym("val")],
                vec![sym("h"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("src"), sym("val")],
                vec![sym("slen"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w1d_sslot_aead_into",
                1,
                1,
                sym("dst"),
                sym("alg"),
                sym("h"),
                sym("nonce"),
                sym("aad"),
                sym("src"),
                sym("slen")
            ]
        ]
    ]
}

/// Cached RFC 8446 TLS 1.3 record key derivation and MADV_DONTDUMP cache acquisition helpers.
// local
fn xa_air_rt_w1d_sslot_tls13_core() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_tls13_kdf",
            vec![
                vec![sym("halg"), sym("i64")],
                vec![sym("sec"), sym("ptr")],
                vec![sym("hl"), sym("i64")],
                vec![sym("kl"), sym("i64")],
                vec![sym("kout"), sym("ptr")],
                vec![sym("ivout"), sym("ptr")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("mbuf"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("obuf"), sym("ptr"), vec![sym("alloca"), 64]]
                ],
                vec![sym("store"), sym("i8"), sym("mbuf"), 0, vec![sym("trunc"), sym("i8"), 0]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 1, vec![sym("trunc"), sym("i8"), sym("kl")]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 2, vec![sym("trunc"), sym("i8"), 9]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 3, vec![sym("trunc"), sym("i8"), 116]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 4, vec![sym("trunc"), sym("i8"), 108]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 5, vec![sym("trunc"), sym("i8"), 115]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 6, vec![sym("trunc"), sym("i8"), 49]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 7, vec![sym("trunc"), sym("i8"), 51]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 8, vec![sym("trunc"), sym("i8"), 32]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 9, vec![sym("trunc"), sym("i8"), 107]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 10, vec![sym("trunc"), sym("i8"), 101]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 11, vec![sym("trunc"), sym("i8"), 121]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 12, vec![sym("trunc"), sym("i8"), 0]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 13, vec![sym("trunc"), sym("i8"), 1]],
                vec![
                    sym("call"),
                    "rt_w1d_sslot_hmac_raw",
                    sym("halg"),
                    vec![sym("ptr->i64"), sym("sec")],
                    sym("hl"),
                    vec![sym("ptr->i64"), sym("mbuf")],
                    14,
                    vec![sym("ptr->i64"), sym("obuf")]
                ],
                vec![sym("memcpy"), sym("kout"), sym("obuf"), sym("kl")],
                vec![sym("store"), sym("i8"), sym("mbuf"), 1, vec![sym("trunc"), sym("i8"), 12]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 2, vec![sym("trunc"), sym("i8"), 8]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 9, vec![sym("trunc"), sym("i8"), 105]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 10, vec![sym("trunc"), sym("i8"), 118]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 11, vec![sym("trunc"), sym("i8"), 0]],
                vec![sym("store"), sym("i8"), sym("mbuf"), 12, vec![sym("trunc"), sym("i8"), 1]],
                vec![
                    sym("call"),
                    "rt_w1d_sslot_hmac_raw",
                    sym("halg"),
                    vec![sym("ptr->i64"), sym("sec")],
                    sym("hl"),
                    vec![sym("ptr->i64"), sym("mbuf")],
                    13,
                    vec![sym("ptr->i64"), sym("obuf")]
                ],
                vec![sym("memcpy"), sym("ivout"), sym("obuf"), 12],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("mbuf"), 16],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 64]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sslot_tls13_acquire",
            vec![
                vec![sym("h"), sym("i64")],
                vec![sym("suite"), sym("i64")],
                vec![sym("dir"), sym("i64")],
                vec![sym("fl"), sym("i64")],
                vec![sym("sbuf"), sym("ptr")],
                vec![sym("ivout"), sym("ptr")],
                vec![sym("kbuf"), sym("ptr")],
                vec![sym("info"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("store"), sym("i64"), sym("info"), 0, 0],
            vec![sym("store"), sym("i64"), sym("info"), 8, 0],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hl"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("suite"), 2], 48, 32]],
                    vec![sym("wantp"), sym("i64"), vec![sym("shl"), sym("hl"), 1]],
                    vec![sym("kl"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("suite"), 1], 16, 32]],
                    vec![
                        sym("calg"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("if"), vec![sym("=="), sym("dir"), 0], 10, 20], sym("suite")]
                    ],
                    vec![sym("soff"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("dir"), 0], 0, sym("hl")]],
                    vec![
                        sym("gcm_hw"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("=="), sym("suite"), 1], vec![sym("=="), sym("suite"), 2]],
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("call"), "rt_w1d_sslot_gcm_has_cache"], 0],
                                    vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0]
                                ]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("call"), "rt_w1d_sslot_meta_len", sym("h")], sym("wantp")],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("idx"), sym("i64"), vec![sym("and"), sym("h"), 4095]],
                        vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("h"), 12]],
                        vec![sym("hdr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("call"), "rt_w1d_sslot_hdr"]]],
                        vec![sym("tbl"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("hdr"), 8]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), -1]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("idx"), 7]]]
                            ],
                            vec![sym("ctbl"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_gcm_table"]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("ctbl"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("sh"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_shard"]],
                                    vec![sym("sbase"), sym("i64"), vec![sym("+"), sym("ctbl"), vec![sym("shl"), sym("sh"), 15]]],
                                    vec![sym("k"), sym("i64"), 0]
                                ],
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
                                                    vec![sym("shl"), vec![sym("and"), vec![sym("+"), sym("h"), sym("k")], 15], 11]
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
                                                                vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 16], 2]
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
                                                            vec![sym("memcpy"), sym("ivout"), vec![sym("ptr+"), sym("e"), 40], 12],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), sym("gcm_hw"), 0],
                                                                vec![sym("memcpy"), sym("kbuf"), vec![sym("ptr+"), sym("e"), 64], sym("kl")]
                                                            ],
                                                            vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                            vec![sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                            vec![sym("store"), sym("i64"), sym("info"), 8, 2],
                                                            vec![sym("ret"), sym("hl")]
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
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ],
                                vec![sym("call-void"), "rt_w1d_sslot_mark_shard", sym("sh")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("pass"), sym("i64"), 0], vec![sym("full"), sym("ptr"), vec![sym("alloca"), 96]]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("pass"), 2],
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
                                                            vec![sym("shl"), vec![sym("and"), vec![sym("+"), sym("h"), sym("k")], 15], 11]
                                                        ]
                                                    ],
                                                    vec![sym("e"), sym("ptr"), vec![sym("i64->ptr"), sym("ep")]],
                                                    vec![sym("eh0"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("e"), 0]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("e"), 32], 0],
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("!="), sym("pass"), 0],
                                                            vec![sym("or"), vec![sym("=="), sym("eh0"), 0], vec![sym("!="), sym("eh0"), sym("h")]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("call-void"), "rt_w1d_sslot_ent_lock", sym("e")],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("e"), 32], 0],
                                                            vec![
                                                                sym("let"),
                                                                vec![vec![sym("got"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_read", sym("h"), sym("full")]]],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("=="), sym("got"), sym("wantp")],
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
                                                                        vec![sym("store-rel"), sym("i64"), sym("e"), 16, 1],
                                                                        vec![sym("store-rel"), sym("i64"), sym("e"), 0, sym("h")],
                                                                        vec![sym("memcpy"), sym("sbuf"), vec![sym("ptr+"), sym("full"), sym("soff")], sym("hl")],
                                                                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96],
                                                                        vec![sym("call-void"), "rt_w1d_sslot_ent_unlock", sym("e")],
                                                                        vec![sym("store"), sym("i64"), sym("info"), 0, sym("ep")],
                                                                        vec![sym("store"), sym("i64"), sym("info"), 8, 1],
                                                                        vec![sym("ret"), sym("hl")]
                                                                    ],
                                                                    vec![
                                                                        sym("progn"),
                                                                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96],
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
                                        ],
                                        vec![sym("set!"), sym("pass"), vec![sym("+"), sym("pass"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("full"), sym("ptr"), vec![sym("alloca"), 96]],
                                vec![sym("got"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_read", sym("h"), sym("full")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("got"), sym("wantp")],
                                vec![
                                    sym("progn"),
                                    vec![sym("memcpy"), sym("sbuf"), vec![sym("ptr+"), sym("full"), sym("soff")], sym("hl")],
                                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96],
                                    vec![sym("ret"), sym("hl")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("full"), 96],
                                    vec![sym("ret"), -1]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Cached RFC 8446 TLS 1.3 record AEAD executor and `secret-slot-tls13-{seal,open}` builtin entrypoints.
// local
fn xa_air_rt_w1d_sslot_tls13_ops() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sslot_tls13_exec",
            vec![
                vec![sym("suite"), sym("i64")],
                vec![sym("h"), sym("i64")],
                vec![sym("dir"), sym("i64")],
                vec![sym("seq"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("alen"), sym("i64")],
                vec![sym("ip"), sym("i64")],
                vec![sym("plen"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("tagp"), sym("i64")],
                vec![sym("isdec"), sym("i64")],
                vec![sym("tail_ict"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("noinline")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hl"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("suite"), 2], 48, 32]],
                    vec![sym("halg"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("suite"), 2], 2, 1]],
                    vec![sym("kl"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("suite"), 1], 16, 32]],
                    vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]],
                    vec![
                        sym("gcm_hw"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("=="), sym("suite"), 1], vec![sym("=="), sym("suite"), 2]],
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("call"), "rt_w1d_sslot_gcm_has_cache"], 0],
                                    vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0]
                                ]
                            ],
                            1,
                            0
                        ]
                    ],
                    vec![sym("sbuf"), sym("ptr"), vec![sym("alloca"), 48]],
                    vec![sym("ivbuf"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("kbuf"), sym("ptr"), vec![sym("alloca"), 32]],
                    vec![sym("nonce"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("info"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![
                        sym("rc"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_w1d_sslot_tls13_acquire",
                            sym("h"),
                            sym("suite"),
                            sym("dir"),
                            sym("fl"),
                            sym("sbuf"),
                            sym("ivbuf"),
                            sym("kbuf"),
                            sym("info")
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), -1]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cep"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]],
                        vec![sym("cmode"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 8]],
                        vec![sym("ok"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("cmode"), 2],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_w1d_sslot_tls13_kdf",
                                sym("halg"),
                                sym("sbuf"),
                                sym("hl"),
                                sym("kl"),
                                sym("kbuf"),
                                sym("ivbuf")
                            ],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("sbuf"), 48],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("cmode"), 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ce"), sym("ptr"), vec![sym("i64->ptr"), sym("cep")]]],
                                    vec![sym("memcpy"), vec![sym("ptr+"), sym("ce"), 40], sym("ivbuf"), 12],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("gcm_hw"), 0],
                                        vec![sym("memcpy"), vec![sym("ptr+"), sym("ce"), 64], sym("kbuf"), sym("kl")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i32"), sym("nonce"), 0, vec![sym("load"), sym("i32"), sym("ivbuf"), 0]],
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
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("ivbuf"), 4]],
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), vec![sym("shr"), sym("seq"), 32]]]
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
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("ivbuf"), 8]],
                                vec![sym("zext"), sym("i64"), vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), sym("seq")]]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("e_ip"), sym("i64"), sym("ip")],
                            vec![sym("e_plen"), sym("i64"), sym("plen")],
                            vec![sym("e_tail"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("tail_ict"), 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("gcm_hw"), 1],
                                vec![sym("set!"), sym("e_tail"), sym("tail_ict")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("plen"), 0],
                                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("op")], vec![sym("i64->ptr"), sym("ip")], sym("plen")]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("op"), sym("plen")]],
                                        0,
                                        vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("tail_ict"), 255]]
                                    ],
                                    vec![sym("set!"), sym("e_ip"), sym("op")],
                                    vec![sym("set!"), sym("e_plen"), vec![sym("+"), sym("plen"), 1]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("suite"), 1], vec![sym("=="), sym("suite"), 2]],
                            vec![
                                sym("let"),
                                vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 112]]],
                                vec![sym("store"), sym("i64"), sym("ctx"), 0, vec![sym("ptr->i64"), sym("kbuf")]],
                                vec![sym("store"), sym("i64"), sym("ctx"), 8, vec![sym("ptr->i64"), sym("nonce")]],
                                vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("e_ip")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 40, sym("e_plen")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 48, sym("op")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 56, sym("tagp")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 64, sym("isdec")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 72, sym("fl")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 80, 12],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    88,
                                    vec![sym("if"), vec![sym("=="), sym("gcm_hw"), 1], sym("cep"), 0]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    96,
                                    vec![sym("if"), vec![sym("=="), sym("gcm_hw"), 1], sym("cmode"), 0]
                                ],
                                vec![sym("store"), sym("i64"), sym("ctx"), 104, sym("e_tail")],
                                vec![
                                    sym("set!"),
                                    sym("ok"),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_aes_gcm_dispatch",
                                        sym("ctx"),
                                        vec![sym("if"), vec![sym("=="), sym("suite"), 1], 10, 14]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("kp"), sym("i64"), vec![sym("ptr->i64"), sym("kbuf")]],
                                    vec![sym("np"), sym("i64"), vec![sym("ptr->i64"), sym("nonce")]],
                                    vec![sym("otk"), sym("ptr"), vec![sym("alloca"), 64]],
                                    vec![sym("tried"), sym("i64"), 0]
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
                                            sym("set!"),
                                            sym("ok"),
                                            vec![
                                                sym("call"),
                                                "rt_w1d_cc_aead_hw",
                                                sym("ctx"),
                                                sym("e_ip"),
                                                sym("e_plen"),
                                                sym("op"),
                                                sym("isdec")
                                            ]
                                        ],
                                        vec![sym("set!"), sym("tried"), 1]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tried"), 0],
                                    vec![sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tried"), 0],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("isdec"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("e_plen"), 0],
                                                vec![
                                                    sym("call-void"),
                                                    "rt_w1d_chacha20_xor_sw",
                                                    sym("kp"),
                                                    sym("np"),
                                                    1,
                                                    sym("e_ip"),
                                                    sym("e_plen"),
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
                                                sym("e_plen"),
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
                                                sym("e_ip"),
                                                sym("e_plen"),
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
                                                        vec![sym(">"), sym("e_plen"), 0],
                                                        vec![
                                                            sym("call-void"),
                                                            "rt_w1d_chacha20_xor_sw",
                                                            sym("kp"),
                                                            sym("np"),
                                                            1,
                                                            sym("e_ip"),
                                                            sym("e_plen"),
                                                            sym("op")
                                                        ]
                                                    ],
                                                    vec![sym("set!"), sym("ok"), 1]
                                                ]
                                            ],
                                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tried"), 0],
                                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("cep"), 0],
                        vec![sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("!="), sym("cmode"), 2], vec![sym("=="), sym("gcm_hw"), 0]],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 32]
                    ],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ivbuf"), 16],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("nonce"), 16],
                    vec![sym("ret"), sym("ok")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_tls13_seal",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("hv"), sym("val")],
                vec![sym("seqv"), sym("val")],
                vec![sym("ictv"), sym("val")],
                vec![sym("body"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sv")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wq"), sym("i64"), vec![sym("val->i64"), sym("seqv")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("ictv")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("body")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("or"), sym("ws"), sym("wh")], vec![sym("or"), sym("wq"), sym("wi")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wb"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("suite"), sym("i64"), vec![sym("sar"), sym("ws"), 3]],
                        vec![sym("h"), sym("i64"), vec![sym("sar"), sym("wh"), 3]],
                        vec![sym("seq"), sym("i64"), vec![sym("sar"), sym("wq"), 3]],
                        vec![sym("ict"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                        vec![
                            sym("plen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("suite"), 1],
                            vec![sym(">"), sym("suite"), 3],
                            vec![sym("<"), sym("seq"), 0],
                            vec![sym("<"), sym("ict"), 0],
                            vec![sym(">"), sym("ict"), 255],
                            vec![sym(">"), sym("plen"), 16384]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), sym("plen"), 6], 4]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", vec![sym("+"), sym("plen"), 22]]],
                            vec![
                                sym("bp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("body")], 2], 16]
                            ],
                            vec![
                                sym("op"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                            ],
                            vec![sym("wlen"), sym("i64"), vec![sym("+"), sym("plen"), 17]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("op")],
                            0,
                            vec![sym("trunc"), sym("i8"), 23]
                        ],
                        vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("op")], 1, vec![sym("trunc"), sym("i8"), 3]],
                        vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("op")], 2, vec![sym("trunc"), sym("i8"), 3]],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("op")],
                            3,
                            vec![sym("trunc"), sym("i8"), vec![sym("shr"), sym("wlen"), 8]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("op")],
                            4,
                            vec![sym("trunc"), sym("i8"), vec![sym("and"), sym("wlen"), 255]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_sslot_tls13_exec",
                                        sym("suite"),
                                        sym("h"),
                                        0,
                                        sym("seq"),
                                        sym("op"),
                                        5,
                                        sym("bp"),
                                        sym("plen"),
                                        vec![sym("+"), sym("op"), 5],
                                        vec![sym("+"), sym("op"), vec![sym("+"), 6, sym("plen")]],
                                        0,
                                        vec![sym("+"), 256, sym("ict")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("rc"), 1],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_sslot_zero_bytes",
                                        vec![sym("i64->ptr"), sym("op")],
                                        vec![sym("+"), sym("plen"), 22]
                                    ],
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_tls13_open",
            vec![
                vec![sym("sv"), sym("val")],
                vec![sym("hv"), sym("val")],
                vec![sym("seqv"), sym("val")],
                vec![sym("rec"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("sv")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wq"), sym("i64"), vec![sym("val->i64"), sym("seqv")]],
                    vec![sym("wr"), sym("i64"), vec![sym("val->i64"), sym("rec")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("or"), vec![sym("or"), sym("ws"), sym("wh")], sym("wq")], 7],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wr"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("suite"), sym("i64"), vec![sym("sar"), sym("ws"), 3]],
                        vec![sym("h"), sym("i64"), vec![sym("sar"), sym("wh"), 3]],
                        vec![sym("seq"), sym("i64"), vec![sym("sar"), sym("wq"), 3]],
                        vec![
                            sym("rlen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wr"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("suite"), 1],
                            vec![sym(">"), sym("suite"), 3],
                            vec![sym("<"), sym("seq"), 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("rlen"), 22], vec![sym(">"), sym("rlen"), 16645]],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("clen"), sym("i64"), vec![sym("-"), sym("rlen"), 21]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), 5, sym("clen")], 4]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("clen")]],
                                vec![
                                    sym("rp"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("rec")], 2], 16]
                                ],
                                vec![sym("rpp"), sym("ptr"), vec![sym("i64->ptr"), sym("rp")]],
                                vec![
                                    sym("op"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                                ],
                                vec![
                                    sym("b0"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("rpp"), 0]]
                                ],
                                vec![
                                    sym("b1"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("rpp"), 1]]
                                ],
                                vec![
                                    sym("b2"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("rpp"), 2]]
                                ],
                                vec![
                                    sym("wlen"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        vec![sym("shl"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("rpp"), 3]], 8],
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("rpp"), 4]]
                                    ]
                                ],
                                vec![
                                    sym("hbad"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        vec![sym("or"), vec![sym("xor"), sym("b0"), 23], vec![sym("xor"), sym("b1"), 3]],
                                        vec![
                                            sym("or"),
                                            vec![sym("xor"), sym("b2"), 3],
                                            vec![sym("xor"), sym("wlen"), vec![sym("-"), sym("rlen"), 5]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_sslot_tls13_exec",
                                        sym("suite"),
                                        sym("h"),
                                        1,
                                        sym("seq"),
                                        sym("rp"),
                                        5,
                                        vec![sym("+"), sym("rp"), 5],
                                        sym("clen"),
                                        sym("op"),
                                        vec![sym("+"), sym("rp"), vec![sym("+"), 5, sym("clen")]],
                                        1,
                                        0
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
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("=="), sym("rc"), 1], vec![sym("=="), sym("hbad"), 0]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("i"), sym("i64"), vec![sym("-"), sym("clen"), 1]]],
                                    vec![
                                        sym("while"),
                                        vec![
                                            sym("and"),
                                            vec![sym(">="), sym("i"), 0],
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("op"), sym("i")]], 0]
                                                ],
                                                0
                                            ]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("i"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_w1d_sslot_zero_bytes", vec![sym("i64->ptr"), sym("op")], sym("clen")],
                                            vec![sym("tailcall"), "rt_b_cons", vec![sym("fix-word"), 0], vec![sym("data"), "rt_d_empty"]]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("ict"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("op"), sym("i")]], 0]
                                                    ]
                                                ],
                                                vec![sym("j"), sym("i64"), sym("i")]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("j"), sym("clen")],
                                                vec![
                                                    sym("store"),
                                                    sym("i8"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("op"), sym("j")]],
                                                    0,
                                                    vec![sym("trunc"), sym("i8"), 0]
                                                ],
                                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("i"), 0],
                                                vec![
                                                    sym("tailcall"),
                                                    "rt_b_cons",
                                                    vec![sym("fix-word"), vec![sym("shl"), sym("ict"), 3]],
                                                    vec![sym("data"), "rt_d_empty"]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2]],
                                                        8,
                                                        sym("i")
                                                    ],
                                                    vec![
                                                        sym("tailcall"),
                                                        "rt_b_cons",
                                                        vec![sym("fix-word"), vec![sym("shl"), sym("ict"), 3]],
                                                        sym("out")
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("clen"), 0],
                                vec![sym("call-void"), "rt_w1d_sslot_zero_bytes", vec![sym("i64->ptr"), sym("op")], sym("clen")]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

// local
fn xa_air_rt_w1d_sslot_kdf() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_secret_slot_hmac_into",
            vec![vec![sym("algv"), sym("val")], vec![sym("hv"), sym("val")], vec![sym("msg"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa0"), sym("i64"), vec![sym("val->i64"), sym("algv")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("msg")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wa0"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wh"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wm"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("alg"), sym("i64"), vec![sym("sar"), sym("wa0"), 3]],
                        vec![
                            sym("mlen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wm"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("alg"), 1], vec![sym(">"), sym("alg"), 3]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), 1, vec![sym("shr"), sym("mlen"), 6]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("kbuf"), sym("ptr"), vec![sym("alloca"), 96]],
                            vec![sym("obuf"), sym("ptr"), vec![sym("alloca"), 64]],
                            vec![
                                sym("klen"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1d_sslot_read", vec![sym("sar"), sym("wh"), 3], sym("kbuf")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("klen"), 1],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("olen"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_sslot_hmac_raw",
                                        sym("alg"),
                                        vec![sym("ptr->i64"), sym("kbuf")],
                                        sym("klen"),
                                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("msg")], 2], 16],
                                        sym("mlen"),
                                        vec![sym("ptr->i64"), sym("obuf")]
                                    ]
                                ],
                                vec![
                                    sym("nh"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("olen"), 0],
                                        vec![sym("call"), "rt_w1d_sslot_alloc_copy", vec![sym("ptr->i64"), sym("obuf")], sym("olen")],
                                        0
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 64],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("nh"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("nh"), 3]]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_hkdf_expand",
            vec![
                vec![sym("algv"), sym("val")],
                vec![sym("hv"), sym("val")],
                vec![sym("info"), sym("val")],
                vec![sym("olenv"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa0"), sym("i64"), vec![sym("val->i64"), sym("algv")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("info")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("olenv")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wa0"), 7], 0],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wh"), 7], 0],
                            vec![sym("!="), vec![sym("and"), sym("wo"), 7], 0]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("alg"), sym("i64"), vec![sym("sar"), sym("wa0"), 3]],
                        vec![sym("olen"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![
                            sym("ilen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wi"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("alg"), 1],
                            vec![sym(">"), sym("alg"), 3],
                            vec![sym("<"), sym("olen"), 1],
                            vec![sym(">"), sym("olen"), 96],
                            vec![sym(">"), sym("ilen"), 400]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", 16]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("kbuf"), sym("ptr"), vec![sym("alloca"), 96]],
                            vec![
                                sym("klen"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1d_sslot_read", vec![sym("sar"), sym("wh"), 3], sym("kbuf")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("klen"), 1],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("hlen"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("alg"), 1],
                                        32,
                                        vec![sym("if"), vec![sym("=="), sym("alg"), 2], 48, 64]
                                    ]
                                ],
                                vec![sym("tprev"), sym("ptr"), vec![sym("alloca"), 64]],
                                vec![sym("mbuf"), sym("ptr"), vec![sym("alloca"), 512]],
                                vec![sym("okm"), sym("ptr"), vec![sym("alloca"), 128]],
                                vec![sym("pos"), sym("i64"), 0],
                                vec![sym("ctr"), sym("i64"), 1]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("pos"), sym("olen")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ml"), sym("i64"), 0]],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("ctr"), 1],
                                        vec![
                                            sym("progn"),
                                            vec![sym("memcpy"), sym("mbuf"), sym("tprev"), sym("hlen")],
                                            vec![sym("set!"), sym("ml"), sym("hlen")]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("ilen"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("memcpy"),
                                                vec![sym("ptr+"), sym("mbuf"), sym("ml")],
                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("info")], 2], 16]],
                                                sym("ilen")
                                            ],
                                            vec![sym("set!"), sym("ml"), vec![sym("+"), sym("ml"), sym("ilen")]]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i8"), sym("mbuf"), sym("ml"), vec![sym("trunc"), sym("i8"), sym("ctr")]],
                                    vec![sym("set!"), sym("ml"), vec![sym("+"), sym("ml"), 1]],
                                    vec![
                                        sym("call"),
                                        "rt_w1d_sslot_hmac_raw",
                                        sym("alg"),
                                        vec![sym("ptr->i64"), sym("kbuf")],
                                        sym("klen"),
                                        vec![sym("ptr->i64"), sym("mbuf")],
                                        sym("ml"),
                                        vec![sym("ptr->i64"), sym("tprev")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("take"), sym("i64"), vec![sym("-"), sym("olen"), sym("pos")]]],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("take"), sym("hlen")],
                                            vec![sym("set!"), sym("take"), sym("hlen")]
                                        ],
                                        vec![sym("memcpy"), vec![sym("ptr+"), sym("okm"), sym("pos")], sym("tprev"), sym("take")],
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), sym("take")]]
                                    ],
                                    vec![sym("set!"), sym("ctr"), vec![sym("+"), sym("ctr"), 1]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("nh"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_w1d_sslot_alloc_copy", vec![sym("ptr->i64"), sym("okm")], sym("olen")]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("tprev"), 64],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("mbuf"), 512],
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("okm"), 128],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("nh"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("nh"), 3]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_hkdf_iv12",
            vec![vec![sym("algv"), sym("val")], vec![sym("hv"), sym("val")], vec![sym("info"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa0"), sym("i64"), vec![sym("val->i64"), sym("algv")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("info")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wa0"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wh"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("alg"), sym("i64"), vec![sym("sar"), sym("wa0"), 3]],
                        vec![sym("h"), sym("i64"), vec![sym("sar"), sym("wh"), 3]],
                        vec![
                            sym("ilen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wi"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("alg"), 1],
                            vec![sym(">"), sym("alg"), 3],
                            vec![sym(">"), sym("ilen"), 400]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("call-void"), "rt_w1d_sb_charge", 8]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 12]],
                            vec![sym("kbuf"), sym("ptr"), vec![sym("alloca"), 96]],
                            vec![sym("mbuf"), sym("ptr"), vec![sym("alloca"), 448]],
                            vec![sym("obuf"), sym("ptr"), vec![sym("alloca"), 64]],
                            vec![sym("klen"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_read", sym("h"), sym("kbuf")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("klen"), 1],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("ilen"), 0],
                            vec![
                                sym("memcpy"),
                                sym("mbuf"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("info")], 2], 16]],
                                sym("ilen")
                            ]
                        ],
                        vec![sym("store"), sym("i8"), sym("mbuf"), sym("ilen"), vec![sym("trunc"), sym("i8"), 1]],
                        vec![
                            sym("call"),
                            "rt_w1d_sslot_hmac_raw",
                            sym("alg"),
                            vec![sym("ptr->i64"), sym("kbuf")],
                            sym("klen"),
                            vec![sym("ptr->i64"), sym("mbuf")],
                            vec![sym("+"), sym("ilen"), 1],
                            vec![sym("ptr->i64"), sym("obuf")]
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]],
                            sym("obuf"),
                            12
                        ],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("mbuf"), 448],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("obuf"), 64],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_aes128_ecb",
            vec![vec![sym("hv"), sym("val")], vec![sym("blk"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hv")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("blk")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wh"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wb"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 2]], 8],
                        16
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", 4]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("h"), sym("i64"), vec![sym("sar"), sym("wh"), 3]],
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 16]],
                        vec![
                            sym("op"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                        ],
                        vec![
                            sym("bp"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("blk")], 2], 16]
                        ],
                        vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]],
                        vec![sym("kbuf"), sym("ptr"), vec![sym("alloca"), 96]],
                        vec![sym("info"), sym("ptr"), vec![sym("alloca"), 16]],
                        vec![sym("c5"), sym("i64"), 0]
                    ],
                    vec![
                        sym("impl"),
                        vec![sym("x86-64"), vec![sym("set!"), sym("c5"), 1]],
                        vec![sym("portable"), vec![sym("set!"), sym("c5"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0], vec![sym("!="), sym("c5"), 0]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("klen"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w1d_sslot_gcm_acquire", sym("h"), 5, sym("fl"), sym("kbuf"), sym("info")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("klen"), 16],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 96],
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("cep"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 0]],
                                    vec![sym("cmode"), sym("i64"), vec![sym("load"), sym("i64"), sym("info"), 8]],
                                    vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 40]],
                                    vec![sym("mc"), sym("i64"), 0]
                                ],
                                vec![sym("store"), sym("i64"), sym("ctx"), 0, vec![sym("ptr->i64"), sym("kbuf")]],
                                vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("bp")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("op")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("cep")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("cmode")],
                                vec![sym("call"), "rt_aead_aes128_ecb_hw", vec![sym("ptr->i64"), sym("ctx")]],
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
                                    vec![sym("call-void"), "rt_w1d_sslot_gcm_release", sym("cep"), sym("cmode")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("cmode"), 2],
                                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 16]
                                ],
                                vec![sym("ret"), sym("out")]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("kp"), sym("i64"), vec![sym("call"), "rt_w1d_sslot_borrow", sym("h"), 16, sym("kbuf")]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("kp"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 40]]],
                                vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("bp")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("op")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 24, 0],
                                vec![sym("store"), sym("i64"), sym("ctx"), 32, 0],
                                vec![sym("call"), "rt_aead_aes128_ecb_hw", vec![sym("ptr->i64"), sym("ctx")]]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1d_aes_ecb_enc_sw_run", sym("kp"), 10, sym("bp"), sym("op")],
                                vec![sym("call-void"), "rt_w1d_aes_scrub_stack"]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("kp"), vec![sym("ptr->i64"), sym("kbuf")]],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("kbuf"), 16]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_secret_slot_ct_eq",
            vec![vec![sym("h1v"), sym("val")], vec![sym("h2v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("w1"), sym("i64"), vec![sym("val->i64"), sym("h1v")]],
                    vec![sym("w2"), sym("i64"), vec![sym("val->i64"), sym("h2v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w1"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("w2"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("b1"), sym("ptr"), vec![sym("alloca"), 96]],
                        vec![sym("b2"), sym("ptr"), vec![sym("alloca"), 96]],
                        vec![
                            sym("n1"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1d_sslot_read", vec![sym("sar"), sym("w1"), 3], sym("b1")]
                        ],
                        vec![
                            sym("n2"),
                            sym("i64"),
                            vec![sym("call"), "rt_w1d_sslot_read", vec![sym("sar"), sym("w2"), 3], sym("b2")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("n1"), 0], vec![sym("<"), sym("n2"), 0]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96],
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_sslot_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("diff"), sym("i64"), vec![sym("xor"), sym("n1"), sym("n2")]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("n1"), sym("n2")],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("n1")],
                                vec![
                                    sym("set!"),
                                    sym("diff"),
                                    vec![
                                        sym("or"),
                                        sym("diff"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("b1"), sym("i")]],
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("b2"), sym("i")]]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("b1"), 96],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("b2"), 96],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("diff"), 0],
                            vec![sym("ret"), vec![sym("true")]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// AVX-512VL Keccak-f[1600] dispatch helpers (kept here to preserve the file-size cap on `xa_air_rt_w1_data_aead.aln`).
// local
fn xa_air_rt_w1d_keccak_avx512() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_keccak_p_hw",
            vec![vec![sym("stp"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_pqc_hw_flags"]],
                    vec![sym("rcp"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_keccak_rc"]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("fl"), 8], 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_keccak1x_avx512", sym("stp"), sym("rcp")], 1],
                        vec![sym("ret"), 1]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0],
                    vec![sym("ret"), vec![sym("call"), "rt_keccak1x_hw", sym("stp"), sym("rcp")]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_keccak_absorb_hw",
            vec![
                vec![sym("stp"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("rate"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<"), sym("n"), sym("rate")],
                    vec![sym("=="), vec![sym("and"), vec![sym("call"), "rt_w1d_pqc_hw_flags"], 8], 0]
                ],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![vec![sym("nblk"), sym("i64"), vec![sym("udiv"), sym("n"), sym("rate")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("call"),
                            "rt_keccak1x_absorb_avx512",
                            sym("stp"),
                            sym("mp"),
                            sym("nblk"),
                            sym("rate"),
                            vec![sym("val->i64"), vec![sym("data"), "rt_d_keccak_rc"]]
                        ],
                        1
                    ],
                    vec![sym("ret"), vec![sym("*"), sym("nblk"), sym("rate")]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p256_comb",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("tp"), sym("i64")],
                vec![sym("kp"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("k"), sym("ptr"), vec![sym("i64->ptr"), sym("kp")]],
                    vec![sym("k0"), sym("i64"), vec![sym("load"), sym("i64"), sym("k"), 0]],
                    vec![sym("k1"), sym("i64"), vec![sym("load"), sym("i64"), sym("k"), 8]],
                    vec![sym("k2"), sym("i64"), vec![sym("load"), sym("i64"), sym("k"), 16]],
                    vec![sym("k3"), sym("i64"), vec![sym("load"), sym("i64"), sym("k"), 24]],
                    vec![sym("k4"), sym("i64"), vec![sym("load"), sym("i64"), sym("k"), 32]],
                    vec![sym("w0"), sym("i64"), vec![sym("or"), sym("k0"), vec![sym("shl"), sym("k1"), 52]]],
                    vec![
                        sym("w1"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("k1"), 12], vec![sym("shl"), sym("k2"), 40]]
                    ],
                    vec![
                        sym("w2"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("k2"), 24], vec![sym("shl"), sym("k3"), 28]]
                    ],
                    vec![
                        sym("w3"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("k3"), 36], vec![sym("shl"), sym("k4"), 16]]
                    ],
                    vec![sym("u"), sym("ptr"), vec![sym("alloca"), 32]],
                    vec![sym("z0"), sym("ptr"), vec![sym("alloca"), 32]],
                    vec![sym("ny"), sym("ptr"), vec![sym("alloca"), 32]],
                    vec![sym("z0i"), sym("i64"), vec![sym("ptr->i64"), sym("z0")]],
                    vec![sym("nyi"), sym("i64"), vec![sym("ptr->i64"), sym("ny")]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    0,
                    vec![sym("or"), vec![sym("shr"), sym("w0"), 1], vec![sym("shl"), sym("w1"), 63]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    8,
                    vec![sym("or"), vec![sym("shr"), sym("w1"), 1], vec![sym("shl"), sym("w2"), 63]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("u"),
                    16,
                    vec![sym("or"), vec![sym("shr"), sym("w2"), 1], vec![sym("shl"), sym("w3"), 63]]
                ],
                vec![sym("store"), sym("i64"), sym("u"), 24, vec![sym("shr"), sym("w3"), 1]],
                vec![sym("memset"), sym("z0"), 0, 32],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("v0"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("u"), 0], 15]],
                        vec![sym("neg0"), sym("i64"), vec![sym("xor"), vec![sym("shr"), sym("v0"), 3], 1]],
                        vec![
                            sym("idx0"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("xor"), sym("v0"), vec![sym("-"), 0, sym("neg0")]], 7]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hw"), 0],
                        vec![sym("call-void"), "rt_ecc_lookup_hw", sym("sb"), sym("tp"), 2, 8, sym("idx0")],
                        vec![sym("call-void"), "rt_w1d_ecc_lookup", sym("sb"), sym("tp"), 8, 8, sym("idx0")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hw"), 0],
                        vec![sym("call-void"), "rt_p256_sub_hw", sym("nyi"), sym("z0i"), vec![sym("+"), sym("sb"), 32]],
                        vec![sym("call-void"), "rt_w1d_ecc_sub", sym("nyi"), sym("z0i"), vec![sym("+"), sym("sb"), 32], 1]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_ecc_cmov",
                        vec![sym("+"), sym("sb"), 32],
                        sym("nyi"),
                        4,
                        vec![sym("-"), 0, sym("neg0")]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 64]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 672]],
                        32
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("j"), sym("i64"), 1]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), 63],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("wj"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), sym("u"), vec![sym("shl"), vec![sym("shr"), sym("j"), 4], 3]]
                                ],
                                vec![
                                    sym("vj"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("shr"), sym("wj"), vec![sym("shl"), vec![sym("and"), sym("j"), 15], 2]],
                                        15
                                    ]
                                ],
                                vec![sym("neg"), sym("i64"), vec![sym("xor"), vec![sym("shr"), sym("vj"), 3], 1]],
                                vec![
                                    sym("idx"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("xor"), sym("vj"), vec![sym("-"), 0, sym("neg")]], 7]
                                ],
                                vec![sym("tj"), sym("i64"), vec![sym("+"), sym("tp"), vec![sym("shl"), sym("j"), 9]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("hw"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_ecc_lookup_hw",
                                        vec![sym("+"), sym("sb"), 96],
                                        sym("tj"),
                                        2,
                                        8,
                                        sym("idx")
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_p256_madd_hw",
                                        sym("sb"),
                                        vec![sym("+"), sym("sb"), 96],
                                        sym("neg"),
                                        vec![sym("+"), sym("sb"), 320]
                                    ]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_ecc_lookup",
                                        vec![sym("+"), sym("sb"), 96],
                                        sym("tj"),
                                        8,
                                        8,
                                        sym("idx")
                                    ],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_ecc_p256_madd_sw",
                                        sym("sb"),
                                        vec![sym("+"), sym("sb"), 96],
                                        sym("neg"),
                                        vec![sym("+"), sym("sb"), 320]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("idx63"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("u"), 24], 60], 7]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hw"), 0],
                        vec![
                            sym("call-void"),
                            "rt_ecc_lookup_hw",
                            vec![sym("+"), sym("sb"), 192],
                            vec![sym("+"), sym("tp"), 32256],
                            2,
                            8,
                            sym("idx63")
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_ecc_lookup",
                            vec![sym("+"), sym("sb"), 192],
                            vec![sym("+"), sym("tp"), 32256],
                            8,
                            8,
                            sym("idx63")
                        ]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 256]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 672]],
                        32
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("u"), 32],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ny"), 32]
            ]
        ]
    ]
}

/// Portable fallback stubs for the seven x86-64 SIMD leaves (return -1 / 0 -> callers take AVX2/A64/SW paths).
pub fn xa_air_rt_w1d_simd_x64_stubs() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_aead_chacha20_avx512",
            vec![vec![sym("ctx"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), -1]
        ],
        vec![
            sym("routine"),
            "rt_sha512_blocks_avx512",
            vec![
                vec![sym("st"), sym("i64")],
                vec![sym("blk"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("kp"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_aead_aes256_gcm_siv_hw",
            vec![vec![sym("ctx"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), -1]
        ],
        vec![
            sym("routine"),
            "rt_keccak1x_avx512",
            vec![vec![sym("stp"), sym("i64")], vec![sym("rcp"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_keccak1x_absorb_avx512",
            vec![
                vec![sym("stp"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("nblk"), sym("i64")],
                vec![sym("rate"), sym("i64")],
                vec![sym("rcp"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_argon2_fill_block_avx512",
            vec![
                vec![sym("dstp"), sym("i64")],
                vec![sym("prevp"), sym("i64")],
                vec![sym("refp"), sym("i64")],
                vec![sym("xorp"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_argon2_fill_block_avx2",
            vec![
                vec![sym("dstp"), sym("i64")],
                vec![sym("prevp"), sym("i64")],
                vec![sym("refp"), sym("i64")],
                vec![sym("xorp"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), 0]
        ]
    ]
}

/// R2 ext-bytes core resolver, predicate, constructors, and scalar/word accessors.
// local
fn xa_air_rt_w1d_ext_bytes_core() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ext_bytes_resolve",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), 0, 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]],
                        vec![sym("sub"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("op"), 0], 248]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("sub"), 64],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), 0, 0]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("bk"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                            vec![sym("bo"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 16]],
                            vec![sym("blen"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 24]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("bk"), 7],
                            vec![
                                sym("ret"),
                                vec![sym("+"), vec![sym("+"), vec![sym("-"), sym("bk"), 2], 16], sym("bo")],
                                sym("blen")
                            ]
                        ],
                        vec![
                            sym("impl"),
                            vec![
                                sym("wasm32"),
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_revoked"]],
                                    vec![sym("ret"), 0, 0]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("oid"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 40]],
                                        vec![sym("tc_oid"), sym("i64"), vec![sym("tc-load"), sym("ext-bytes-owner-id")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("oid"), sym("tc_oid")],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_wrong_thr"]],
                                            vec![sym("ret"), 0, 0]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("sg"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 32]],
                                            vec![sym("sidx"), sym("i64"), vec![sym("and"), sym("sg"), 4095]],
                                            vec![sym("egen"), sym("i64"), vec![sym("shr"), sym("sg"), 12]],
                                            vec![sym("tptr"), sym("i64"), vec![sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                                            vec![sym("tcap"), sym("i64"), vec![sym("tc-load"), sym("ext-bytes-tab-cap")]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("=="), sym("tptr"), 0], vec![sym("u>="), sym("sidx"), sym("tcap")]],
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_revoked"]],
                                                vec![sym("ret"), 0, 0]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tptr"), vec![sym("shl"), sym("sidx"), 6]]],
                                                    0
                                                ],
                                                vec![sym("or"), vec![sym("shl"), sym("egen"), 8], 1]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_revoked"]],
                                                vec![sym("ret"), 0, 0]
                                            ]
                                        ],
                                        vec![sym("ret"), sym("bo"), sym("blen")]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_p",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), sym("w"), 7], 5],
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            64
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]], 0]
                    ],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_from_str",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("sw"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("sw"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("slen"), 1073741824],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_len_max"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 48]],
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, 12352],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, 7],
                        vec![sym("store"), sym("i64"), sym("pp"), 16, 0],
                        vec![sym("store"), sym("i64"), sym("pp"), 24, sym("slen")],
                        vec![sym("store"), sym("i64"), sym("pp"), 32, 0],
                        vec![sym("store"), sym("i64"), sym("pp"), 40, 0],
                        vec![sym("call-void"), "rt_rem_slot", vec![sym("+"), sym("p"), 8], vec![sym("val->i64"), sym("s")]],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_len",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                vec![sym("call"), "rt_ext_bytes_resolve", sym("v")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("blen"), 3]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_u8_at",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 1],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 1]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("i64->val"),
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]], 0]
                                    ],
                                    3
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_u16_at",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 2],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 2]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("i64->val"),
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]], 0]
                                    ],
                                    3
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_u32_at",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 4],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 4]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("i64->val"),
                                vec![
                                    sym("shl"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]], 0]
                                    ],
                                    3
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_i64_at",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 8],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 8]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("raw"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]], 0]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_w1d_i64_to_val", sym("raw")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_u64_at",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("blen"), 8],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), 8]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("raw"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("raw"), 1152921504606846976],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), sym("raw"), 3]]]
                            ],
                            vec![sym("tailcall"), "rt_w1d_u64_to_val", sym("raw")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// R2 ext-bytes slice, materialize, crc32c, comparison, and !ffi wrap leaves.
// local
fn xa_air_rt_w1d_ext_bytes_ops() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ext_bytes_slice",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")], vec![sym("n_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("nw"), sym("i64"), vec![sym("val->i64"), sym("n_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("nw"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![sym("n"), sym("i64"), vec![sym("sar"), sym("nw"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("n"), 0],
                                vec![sym("u>"), sym("n"), sym("blen")],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), sym("n")]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 48]],
                                vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                                vec![
                                    sym("vp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]]
                                ],
                                vec![sym("bk"), sym("i64"), vec![sym("load"), sym("i64"), sym("vp"), 8]],
                                vec![sym("bo"), sym("i64"), vec![sym("load"), sym("i64"), sym("vp"), 16]],
                                vec![sym("sg"), sym("i64"), vec![sym("load"), sym("i64"), sym("vp"), 32]],
                                vec![sym("oid"), sym("i64"), vec![sym("load"), sym("i64"), sym("vp"), 40]]
                            ],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, 12352],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, 7],
                            vec![sym("store"), sym("i64"), sym("pp"), 16, vec![sym("+"), sym("bo"), sym("off")]],
                            vec![sym("store"), sym("i64"), sym("pp"), 24, sym("n")],
                            vec![sym("store"), sym("i64"), sym("pp"), 32, sym("sg")],
                            vec![sym("store"), sym("i64"), sym("pp"), 40, sym("oid")],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("bk"), 7],
                                vec![sym("call-void"), "rt_rem_slot", vec![sym("+"), sym("p"), 8], sym("bk")]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_to_str",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")], vec![sym("n_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("nw"), sym("i64"), vec![sym("val->i64"), sym("n_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("nw"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![sym("n"), sym("i64"), vec![sym("sar"), sym("nw"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("n"), 0],
                                vec![sym("u>"), sym("n"), sym("blen")],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), sym("n")]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), vec![sym("shr"), sym("n"), 12], 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("n"), 0],
                            vec![
                                sym("ret"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_empty_str"]], 0]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("n")]],
                                vec![
                                    sym("vp"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]]
                                ],
                                vec![sym("bk"), sym("i64"), vec![sym("load"), sym("i64"), sym("vp"), 8]],
                                vec![sym("bo"), sym("i64"), vec![sym("load"), sym("i64"), sym("vp"), 16]],
                                vec![
                                    sym("src"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("bk"), 7],
                                        vec![sym("+"), sym("bo"), sym("off")],
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), vec![sym("-"), sym("bk"), 2], 16],
                                            vec![sym("+"), sym("bo"), sym("off")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]],
                                vec![sym("i64->ptr"), sym("src")],
                                sym("n")
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_crc32c",
            vec![
                vec![sym("seed_v"), sym("val")],
                vec![sym("v"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("n_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("seed_v")]],
                    vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("nw"), sym("i64"), vec![sym("val->i64"), sym("n_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("sw"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("nw"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![sym("n"), sym("i64"), vec![sym("sar"), sym("nw"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("n"), 0],
                                vec![sym("u>"), sym("n"), sym("blen")],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), sym("n")]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), vec![sym("shr"), sym("n"), 12], 1]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("c"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_crc32c_raw",
                                        vec![sym("and"), vec![sym("sar"), sym("sw"), 3], 4294967295],
                                        vec![sym("+"), sym("base"), sym("off")],
                                        sym("n")
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("shl"), vec![sym("and"), sym("c"), 4294967295], 3]]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// R2 ext-bytes comparison and !ffi wrap leaves.
// local
fn xa_air_rt_w1d_ext_bytes_ops_b() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ext_bytes_eq",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("aw"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("bw"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("aw"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("aw"), 5]], 0],
                                248
                            ],
                            64
                        ],
                        vec![sym("!="), vec![sym("and"), sym("bw"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("bw"), 5]], 0],
                                248
                            ],
                            64
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("ba"), sym("i64")], vec![sym("la"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("a")],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("bb"), sym("i64")], vec![sym("lb"), sym("i64")]],
                        vec![sym("call"), "rt_ext_bytes_resolve", sym("b")],
                        vec![sym("if"), vec![sym("!="), sym("la"), sym("lb")], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("la"), 0],
                            vec![
                                sym("ret"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), vec![sym("shr"), sym("la"), 12], 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("call"), "rt_w1d_eq_bytes_raw", sym("ba"), sym("la"), sym("bb"), sym("lb")],
                                0
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]], 0]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_eq_str_at",
            vec![vec![sym("v"), sym("val")], vec![sym("off_v"), sym("val")], vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("s")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("sw"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![
                                sym("slen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("sw"), 2]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("off"), 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("off"), sym("blen")],
                                vec![sym("u>"), sym("slen"), vec![sym("-"), sym("blen"), sym("off")]]
                            ],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("slen"), 0],
                            vec![
                                sym("ret"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), vec![sym("shr"), sym("slen"), 12], 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("call"),
                                    "rt_w1d_eq_bytes_raw",
                                    vec![sym("+"), sym("base"), sym("off")],
                                    sym("slen"),
                                    vec![sym("+"), vec![sym("-"), sym("sw"), 2], 16],
                                    sym("slen")
                                ],
                                0
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]], 0]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_cmp_str_range",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("n_v"), sym("val")],
                vec![sym("key"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("nw"), sym("i64"), vec![sym("val->i64"), sym("n_v")]],
                    vec![sym("kw"), sym("i64"), vec![sym("val->i64"), sym("key")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("nw"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("kw"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("v")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![sym("n"), sym("i64"), vec![sym("sar"), sym("nw"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("n"), 0],
                                vec![sym("u>"), sym("n"), sym("blen")],
                                vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), sym("n")]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("klen"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("kw"), 2]], 8]
                                ],
                                vec![
                                    sym("mlen"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("<"), sym("n"), sym("klen")], sym("n"), sym("klen")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), vec![sym("shr"), sym("mlen"), 12], 1]]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("p1"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("off")]]],
                                    vec![
                                        sym("p2"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2], 16]]
                                    ],
                                    vec![sym("i"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("mlen")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("b1"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("p1"), sym("i"), 1, 0]]
                                            ],
                                            vec![
                                                sym("b2"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i8"), sym("p2"), sym("i"), 1, 0]]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("<"), sym("b1"), sym("b2")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                                        vec![sym("if"), vec![sym(">"), sym("b1"), sym("b2")], vec![sym("ret"), vec![sym("i64->val"), 8]]]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![sym("if"), vec![sym("<"), sym("n"), sym("klen")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                                vec![sym("if"), vec![sym(">"), sym("n"), sym("klen")], vec![sym("ret"), vec![sym("i64->val"), 8]]],
                                vec![sym("ret"), vec![sym("i64->val"), 0]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_ext_bytes_wrap",
            vec![vec![sym("tok_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("impl"),
                vec![
                    sym("wasm32"),
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_bad_thr"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                            vec![sym("tw"), sym("i64"), vec![sym("val->i64"), sym("tok_v")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 2],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70072]], 0],
                                    0
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_bad_thr"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("tw"), 7], 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tok"), sym("i64"), vec![sym("sar"), sym("tw"), 3]],
                                vec![sym("sidx"), sym("i64"), vec![sym("and"), sym("tok"), 4095]],
                                vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("tok"), 12]],
                                vec![sym("oid"), sym("i64"), vec![sym("tc-load"), sym("ext-bytes-owner-id")]],
                                vec![sym("tptr"), sym("i64"), vec![sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                                vec![sym("tcap"), sym("i64"), vec![sym("tc-load"), sym("ext-bytes-tab-cap")]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<="), sym("tok"), 0],
                                    vec![sym("=="), sym("gen"), 0],
                                    vec![sym("u>="), sym("gen"), 281474976710656],
                                    vec![sym("=="), sym("oid"), 0],
                                    vec![sym("=="), sym("tptr"), 0],
                                    vec![sym("u>="), sym("sidx"), sym("tcap")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_revoked"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tptr"), vec![sym("shl"), sym("sidx"), 6]]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), sym("sp"), 0],
                                        vec![sym("or"), vec![sym("shl"), sym("gen"), 8], 1]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_revoked"]],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("bptr"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]],
                                        vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 48]],
                                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("pp"), 0, 12352],
                                    vec![sym("store"), sym("i64"), sym("pp"), 8, 7],
                                    vec![sym("store"), sym("i64"), sym("pp"), 16, sym("bptr")],
                                    vec![sym("store"), sym("i64"), sym("pp"), 24, sym("mlen")],
                                    vec![sym("store"), sym("i64"), sym("pp"), 32, sym("tok")],
                                    vec![sym("store"), sym("i64"), sym("pp"), 40, sym("oid")],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// R2 sticky-gated deep transitive pre-scan (off-heap worklist + off-heap visited hash set, zero header writes).
// local
fn xa_air_rt_w1d_ext_bytes_prescan() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_eb_vis_add",
            vec![
                vec![sym("obj"), sym("i64")],
                vec![sym("vp_slot"), sym("i64")],
                vec![sym("vc_slot"), sym("i64")],
                vec![sym("vn_slot"), sym("i64")],
                vec![sym("vm_slot"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("vptr"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vp_slot")], 0]
                            ],
                            vec![
                                sym("vcap"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vc_slot")], 0]
                            ],
                            vec![
                                sym("vcnt"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vn_slot")], 0]
                            ],
                            vec![sym("mask"), sym("i64"), vec![sym("-"), sym("vcap"), 1]],
                            vec![
                                sym("j"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("shr"), vec![sym("*"), vec![sym("shr"), sym("obj"), 3], -7046029254386353131], 32],
                                    sym("mask")
                                ]
                            ],
                            vec![
                                sym("k"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("vptr")], sym("j"), 8, 0]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("and"), vec![sym("!="), sym("k"), 0], vec![sym("!="), sym("k"), sym("obj")]],
                            vec![sym("set!"), sym("j"), vec![sym("and"), vec![sym("+"), sym("j"), 1], sym("mask")]],
                            vec![
                                sym("set!"),
                                sym("k"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("vptr")], sym("j"), 8, 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("k"), sym("obj")], vec![sym("ret"), 1]],
                        vec![
                            sym("if"),
                            vec![sym("u>="), vec![sym("shl"), vec![sym("+"), sym("vcnt"), 1], 1], sym("vcap")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("ncap"), sym("i64"), vec![sym("shl"), sym("vcap"), 1]],
                                    vec![
                                        sym("nbuf"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_pal_mmap_anon", vec![sym("shl"), sym("ncap"), 3]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<="), sym("nbuf"), 0], vec![sym("u>"), sym("nbuf"), -4096]],
                                    vec![sym("ret"), -1]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("nmask"), sym("i64"), vec![sym("-"), sym("ncap"), 1]], vec![sym("i"), sym("i64"), 0]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("i"), sym("vcap")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("ok"),
                                                    sym("i64"),
                                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("vptr")], sym("i"), 8, 0]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("ok"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("nj"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("shr"), vec![sym("*"), vec![sym("shr"), sym("ok"), 3], -7046029254386353131], 32],
                                                                sym("nmask")
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("while"),
                                                        vec![
                                                            sym("!="),
                                                            vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("nbuf")], sym("nj"), 8, 0],
                                                            0
                                                        ],
                                                        vec![sym("set!"), sym("nj"), vec![sym("and"), vec![sym("+"), sym("nj"), 1], sym("nmask")]]
                                                    ],
                                                    vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("nbuf")], sym("nj"), 8, 0, sym("ok")]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vm_slot")], 0], 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("_u"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_pal_munmap", sym("vptr"), vec![sym("shl"), sym("vcap"), 3]]
                                            ]
                                        ],
                                        vec![sym("progn")]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("vp_slot")], 0, sym("nbuf")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("vc_slot")], 0, sym("ncap")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("vm_slot")], 0, 1],
                                vec![sym("set!"), sym("vptr"), sym("nbuf")],
                                vec![sym("set!"), sym("mask"), vec![sym("-"), sym("ncap"), 1]],
                                vec![
                                    sym("set!"),
                                    sym("j"),
                                    vec![
                                        sym("and"),
                                        vec![sym("shr"), vec![sym("*"), vec![sym("shr"), sym("obj"), 3], -7046029254386353131], 32],
                                        sym("mask")
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("!="),
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("vptr")], sym("j"), 8, 0],
                                        0
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("and"), vec![sym("+"), sym("j"), 1], sym("mask")]]
                                ]
                            ]
                        ],
                        vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("vptr")], sym("j"), 8, 0, sym("obj")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("vn_slot")],
                            0,
                            vec![sym("+"), sym("vcnt"), 1]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_prescan_no_host_chk",
            vec![vec![sym("root_i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_state"]],
                                    0
                                ],
                                2
                            ],
                            0
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("rtg"), sym("i64"), vec![sym("and"), sym("root_i"), 7]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("rtg"), 0],
                                vec![sym("=="), sym("root_i"), 7],
                                vec![sym("=="), sym("rtg"), 3]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("wl_stk"), sym("ptr"), vec![sym("alloca"), 512]],
                            vec![sym("vis_stk"), sym("ptr"), vec![sym("alloca"), 1024]],
                            vec![sym("vp_slot"), sym("ptr"), vec![sym("alloca"), 8]],
                            vec![sym("vc_slot"), sym("ptr"), vec![sym("alloca"), 8]],
                            vec![sym("vn_slot"), sym("ptr"), vec![sym("alloca"), 8]],
                            vec![sym("vm_slot"), sym("ptr"), vec![sym("alloca"), 8]],
                            vec![sym("wl_ptr"), sym("i64"), vec![sym("ptr->i64"), sym("wl_stk")]],
                            vec![sym("wl_cap"), sym("i64"), 64],
                            vec![sym("wl_len"), sym("i64"), 1],
                            vec![sym("wl_mmap"), sym("i64"), 0],
                            vec![sym("found"), sym("i64"), 0]
                        ],
                        vec![sym("memset"), sym("vis_stk"), vec![sym("trunc"), sym("i8"), 0], 1024],
                        vec![sym("store"), sym("i64"), sym("vp_slot"), 0, vec![sym("ptr->i64"), sym("vis_stk")]],
                        vec![sym("store"), sym("i64"), sym("vc_slot"), 0, 128],
                        vec![sym("store"), sym("i64"), sym("vn_slot"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("vm_slot"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("wl_stk"), 0, sym("root_i")],
                        vec![
                            sym("while"),
                            vec![sym("and"), vec![sym("=="), sym("found"), 0], vec![sym(">"), sym("wl_len"), 0]],
                            vec![sym("set!"), sym("wl_len"), vec![sym("-"), sym("wl_len"), 1]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("w"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("wl_ptr")], sym("wl_len"), 8, 0]
                                    ],
                                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("tg"), 0],
                                        vec![sym("=="), sym("w"), 7],
                                        vec![sym("=="), sym("tg"), 3]
                                    ],
                                    vec![sym("continue")]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), sym("tg")]],
                                        vec![
                                            sym("seen"),
                                            sym("i64"),
                                            vec![
                                                sym("call"),
                                                "rt_w1d_eb_vis_add",
                                                sym("obj"),
                                                vec![sym("ptr->i64"), sym("vp_slot")],
                                                vec![sym("ptr->i64"), sym("vc_slot")],
                                                vec![sym("ptr->i64"), sym("vn_slot")],
                                                vec![sym("ptr->i64"), sym("vm_slot")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("seen"), 0],
                                        vec![sym("progn"), vec![sym("set!"), sym("found"), 1], vec![sym("break")]]
                                    ],
                                    vec![sym("if"), vec![sym("!="), sym("seen"), 0], vec![sym("continue")]],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]],
                                            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                                            vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                                            vec![sym("sb"), sym("i64"), 0],
                                            vec![sym("se"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("=="), sym("sub"), 96],
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), sym("sub"), 64],
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8], 7]
                                                ]
                                            ],
                                            vec![sym("progn"), vec![sym("set!"), sym("found"), 1], vec![sym("break")]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sub"), 8],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("sb"), vec![sym("+"), sym("obj"), 8]],
                                                vec![sym("set!"), sym("se"), vec![sym("+"), sym("obj"), 24]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("=="), sym("sub"), 24],
                                                    vec![sym("=="), sym("sub"), 40],
                                                    vec![sym("=="), sym("sub"), 64],
                                                    vec![sym("=="), sym("sub"), 120],
                                                    vec![sym("=="), sym("sub"), 152],
                                                    vec![sym("=="), sym("sub"), 176],
                                                    vec![sym("=="), sym("sub"), 200]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("set!"), sym("sb"), vec![sym("+"), sym("obj"), 8]],
                                                    vec![sym("set!"), sym("se"), vec![sym("+"), sym("obj"), 16]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("sub"), 168],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("set!"), sym("sb"), vec![sym("+"), sym("obj"), 16]],
                                                        vec![sym("set!"), sym("se"), vec![sym("+"), sym("obj"), 24]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("sub"), 32],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("set!"), sym("sb"), vec![sym("+"), sym("obj"), 32]],
                                                            vec![sym("set!"), sym("se"), vec![sym("+"), sym("obj"), sym("totb")]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("sub"), 104],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("set!"), sym("sb"), vec![sym("+"), sym("obj"), 16]],
                                                                vec![
                                                                    sym("set!"),
                                                                    sym("se"),
                                                                    vec![
                                                                        sym("+"),
                                                                        vec![sym("+"), sym("obj"), 16],
                                                                        vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8], 3]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), sym("sub"), 232],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![sym("set!"), sym("sb"), vec![sym("+"), sym("obj"), 16]],
                                                                    vec![sym("set!"), sym("se"), vec![sym("+"), sym("obj"), sym("totb")]]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("u<"), sym("sb"), sym("se")],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("cw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0]],
                                                    vec![sym("ctg"), sym("i64"), vec![sym("and"), sym("cw"), 7]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("!="), sym("ctg"), 0],
                                                        vec![sym("!="), sym("cw"), 7],
                                                        vec![sym("!="), sym("ctg"), 3]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym(">="), sym("wl_len"), sym("wl_cap")],
                                                            vec![
                                                                sym("let*"),
                                                                vec![
                                                                    vec![sym("ncap"), sym("i64"), vec![sym("shl"), sym("wl_cap"), 1]],
                                                                    vec![
                                                                        sym("nbuf"),
                                                                        sym("i64"),
                                                                        vec![sym("call"), "rt_pal_mmap_anon", vec![sym("shl"), sym("ncap"), 3]]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("or"), vec![sym("<="), sym("nbuf"), 0], vec![sym("u>"), sym("nbuf"), -4096]],
                                                                    vec![sym("progn"), vec![sym("set!"), sym("found"), 1], vec![sym("break")]]
                                                                ],
                                                                vec![
                                                                    sym("memcpy"),
                                                                    vec![sym("i64->ptr"), sym("nbuf")],
                                                                    vec![sym("i64->ptr"), sym("wl_ptr")],
                                                                    vec![sym("shl"), sym("wl_len"), 3]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("!="), sym("wl_mmap"), 0],
                                                                    vec![
                                                                        sym("let"),
                                                                        vec![
                                                                            vec![
                                                                                sym("_u1"),
                                                                                sym("i64"),
                                                                                vec![sym("call"), "rt_pal_munmap", sym("wl_ptr"), vec![sym("shl"), sym("wl_cap"), 3]]
                                                                            ]
                                                                        ],
                                                                        vec![sym("progn")]
                                                                    ]
                                                                ],
                                                                vec![sym("set!"), sym("wl_ptr"), sym("nbuf")],
                                                                vec![sym("set!"), sym("wl_cap"), sym("ncap")],
                                                                vec![sym("set!"), sym("wl_mmap"), 1]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("storex"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("wl_ptr")],
                                                            sym("wl_len"),
                                                            8,
                                                            0,
                                                            sym("cw")
                                                        ],
                                                        vec![sym("set!"), sym("wl_len"), vec![sym("+"), sym("wl_len"), 1]]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("sb"), vec![sym("+"), sym("sb"), 8]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("wl_mmap"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("_u2"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_pal_munmap", sym("wl_ptr"), vec![sym("shl"), sym("wl_cap"), 3]]
                                    ]
                                ],
                                vec![sym("progn")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("vm_slot"), 0], 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("_u3"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_pal_munmap",
                                            vec![sym("load"), sym("i64"), sym("vp_slot"), 0],
                                            vec![sym("shl"), vec![sym("load"), sym("i64"), sym("vc_slot"), 0], 3]
                                        ]
                                    ]
                                ],
                                vec![sym("progn")]
                            ]
                        ],
                        vec![sym("ret"), sym("found")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_prescan_no_host",
            vec![vec![sym("root_i"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("wasm32"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_state"]],
                                    0
                                ],
                                2
                            ],
                            0
                        ],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_ext_bytes_prescan_no_host_chk", sym("root_i")], 0],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_escape"]]
                    ],
                    vec![sym("ret")]
                ]
            ]
        ]
    ]
}

/// Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_dot_ext_simd` (stays within Win64's 6 volatile xmm0..xmm5).
// local
fn xa_air_rt_w1d_ext_bytes_f32_dot_win() -> Val {
    vec![
        sym("windows"),
        vec![
            sym("let"),
            vec![
                vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), sym("pa_i")]],
                vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), sym("pb_i")]],
                vec![sym("k"), sym("i64"), 0],
                vec![sym("acc"), sym("f64"), vec![sym("f"), 0.0]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                        0
                    ],
                    vec![sym(">="), sym("dim"), 8]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("y0"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![
                            sym("y1"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("dim"), -16]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("lim16")],
                        vec![
                            sym("set!"),
                            sym("y0"),
                            vec![
                                sym("vfma"),
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                sym("y0")
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("y1"),
                            vec![
                                sym("vfma"),
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                sym("y1")
                            ]
                        ],
                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                        vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 64]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("dim")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("set!"),
                                sym("y0"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                    sym("y0")
                                ]
                            ],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 32]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 32]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sv"), vec![sym("vec"), sym("f32"), 8], vec![sym("vadd"), sym("y0"), sym("y1")]],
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
                                sym("hv"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![
                                    sym("vadd"),
                                    vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 0],
                                    vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 1]
                                ]
                            ]
                        ],
                        vec![sym("vzeroupper")],
                        vec![
                            sym("set!"),
                            sym("acc"),
                            vec![
                                sym("fadd"),
                                vec![sym("vget"), sym("f64"), sym("hv"), 0],
                                vec![sym("vget"), sym("f64"), sym("hv"), 1]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("k"), sym("dim")],
                vec![
                    sym("set!"),
                    sym("acc"),
                    vec![
                        sym("fadd"),
                        sym("acc"),
                        vec![
                            sym("fmul"),
                            vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]],
                            vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 0]]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 4]],
                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
            ],
            vec![sym("ret"), sym("acc")]
        ]
    ]
}

/// Wave P2-1b SIMD f32 dot kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`).
// local
fn xa_air_rt_w1d_ext_bytes_f32_dot_simd() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1x_f32_dot_ext_simd",
            vec![vec![sym("pa_i"), sym("i64")], vec![sym("pb_i"), sym("i64")], vec![sym("dim"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                xa_air_rt_w1d_ext_bytes_f32_dot_win(),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), sym("pa_i")]],
                            vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), sym("pb_i")]],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("acc"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                    0
                                ],
                                vec![sym(">="), sym("dim"), 8]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("y0"),
                                        vec![sym("vec"), sym("f32"), 8],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                                    ],
                                    vec![
                                        sym("y1"),
                                        vec![sym("vec"), sym("f32"), 8],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                                    ],
                                    vec![
                                        sym("y2"),
                                        vec![sym("vec"), sym("f32"), 8],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                                    ],
                                    vec![
                                        sym("y3"),
                                        vec![sym("vec"), sym("f32"), 8],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("lim64"), sym("i64"), vec![sym("and"), sym("dim"), -64]]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("k"), sym("lim64")],
                                        vec![
                                            sym("set!"),
                                            sym("y0"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                sym("y0")
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("y1"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                                sym("y1")
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("y2"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 64],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 64],
                                                sym("y2")
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("y3"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 96],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 96],
                                                sym("y3")
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("y0"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 128],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 128],
                                                sym("y0")
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("y1"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 160],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 160],
                                                sym("y1")
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("y2"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 192],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 192],
                                                sym("y2")
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("y3"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 224],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 224],
                                                sym("y3")
                                            ]
                                        ],
                                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 256]],
                                        vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 256]],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 64]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 32], sym("dim")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("y0"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                sym("y0")
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("y1"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                                sym("y1")
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("y2"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 64],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 64],
                                                sym("y2")
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("y3"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 96],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 96],
                                                sym("y3")
                                            ]
                                        ],
                                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 128]],
                                        vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 128]],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 32]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 16], sym("dim")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("y0"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                sym("y0")
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("y1"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                                sym("y1")
                                            ]
                                        ],
                                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                                        vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 64]],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("dim")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("y0"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                sym("y0")
                                            ]
                                        ],
                                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 32]],
                                        vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 32]],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("sv"),
                                            vec![sym("vec"), sym("f32"), 8],
                                            vec![sym("vadd"), vec![sym("vadd"), sym("y0"), sym("y2")], vec![sym("vadd"), sym("y1"), sym("y3")]]
                                        ],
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
                                            sym("hv"),
                                            vec![sym("vec"), sym("f64"), 2],
                                            vec![
                                                sym("vadd"),
                                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 0],
                                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![sym("vzeroupper")],
                                    vec![
                                        sym("set!"),
                                        sym("acc"),
                                        vec![
                                            sym("fadd"),
                                            vec![sym("vget"), sym("f64"), sym("hv"), 0],
                                            vec![sym("vget"), sym("f64"), sym("hv"), 1]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("dim")],
                            vec![
                                sym("set!"),
                                sym("acc"),
                                vec![
                                    sym("fadd"),
                                    sym("acc"),
                                    vec![
                                        sym("fmul"),
                                        vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]],
                                        vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 0]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 4]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("acc")]
                    ]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), sym("pa_i")]],
                            vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), sym("pb_i")]],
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
                            vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("dim"), -16]],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("acc"), sym("f64"), vec![sym("f"), 0.0]]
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
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                    sym("n0")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("n1"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 16],
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 16],
                                    sym("n1")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("n2"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 32],
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 32],
                                    sym("n2")
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("n3"),
                                vec![
                                    sym("vfma"),
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 48],
                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 48],
                                    sym("n3")
                                ]
                            ],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 64]],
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
                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                        sym("n0")
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("n1"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 16],
                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 16],
                                        sym("n1")
                                    ]
                                ],
                                vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 32]],
                                vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 32]],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("+"), sym("k"), 4], sym("dim")],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("n0"),
                                    vec![
                                        sym("vfma"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 0],
                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                        sym("n0")
                                    ]
                                ],
                                vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 16]],
                                vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 16]],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 4]]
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
                                sym("acc"),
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
                                sym("acc"),
                                vec![
                                    sym("fadd"),
                                    sym("acc"),
                                    vec![
                                        sym("fmul"),
                                        vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]],
                                        vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 0]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 4]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("acc")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), sym("pa_i")]],
                            vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), sym("pb_i")]],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("acc"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("dim")],
                            vec![
                                sym("set!"),
                                sym("acc"),
                                vec![
                                    sym("fadd"),
                                    sym("acc"),
                                    vec![
                                        sym("fmul"),
                                        vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]],
                                        vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 0]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 4]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("acc")]
                    ]
                ]
            ]
        ]
    ]
}

/// Windows x64 2-accumulator AVX2+FMA arm of `rt_w1x_f32_l2_ext_simd` (peak 5 YMMs, fits Win64 xmm0..xmm5).
// local
fn xa_air_rt_w1d_ext_bytes_f32_l2_win() -> Val {
    vec![
        sym("windows"),
        vec![
            sym("let"),
            vec![
                vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), sym("pa_i")]],
                vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), sym("pb_i")]],
                vec![sym("k"), sym("i64"), 0],
                vec![sym("acc"), sym("f64"), vec![sym("f"), 0.0]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                        0
                    ],
                    vec![sym(">="), sym("dim"), 8]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("y0"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![
                            sym("y1"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                        ],
                        vec![
                            sym("neg1"),
                            vec![sym("vec"), sym("f32"), 8],
                            vec![sym("vbcast"), vec![sym("vec"), sym("f32"), 8], vec![sym("f64->f32"), vec![sym("f"), -1.0]]]
                        ],
                        vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("dim"), -16]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("lim16")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("d0"),
                                    vec![sym("vec"), sym("f32"), 8],
                                    vec![
                                        sym("vfma"),
                                        sym("neg1"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("y0"), vec![sym("vfma"), sym("d0"), sym("d0"), sym("y0")]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("d1"),
                                    vec![sym("vec"), sym("f32"), 8],
                                    vec![
                                        sym("vfma"),
                                        sym("neg1"),
                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 32]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("y1"), vec![sym("vfma"), sym("d1"), sym("d1"), sym("y1")]]
                        ],
                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                        vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 64]],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("dim")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d0"),
                                        vec![sym("vec"), sym("f32"), 8],
                                        vec![
                                            sym("vfma"),
                                            sym("neg1"),
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("y0"), vec![sym("vfma"), sym("d0"), sym("d0"), sym("y0")]]
                            ],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 32]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 32]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sv"), vec![sym("vec"), sym("f32"), 8], vec![sym("vadd"), sym("y0"), sym("y1")]],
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
                                sym("hv"),
                                vec![sym("vec"), sym("f64"), 2],
                                vec![
                                    sym("vadd"),
                                    vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 0],
                                    vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 1]
                                ]
                            ]
                        ],
                        vec![sym("vzeroupper")],
                        vec![
                            sym("set!"),
                            sym("acc"),
                            vec![
                                sym("fadd"),
                                vec![sym("vget"), sym("f64"), sym("hv"), 0],
                                vec![sym("vget"), sym("f64"), sym("hv"), 1]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("k"), sym("dim")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("df"),
                            sym("f64"),
                            vec![
                                sym("fsub"),
                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]],
                                vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 0]]
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("acc"),
                        vec![sym("fadd"), sym("acc"), vec![sym("fmul"), sym("df"), sym("df")]]
                    ]
                ],
                vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 4]],
                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
            ],
            vec![sym("ret"), sym("acc")]
        ]
    ]
}

/// Wave P2-1b SIMD f32 squared L2 kernel over unaligned raw byte pointer `pa` (`ext-bytes`) and `pb` (`f32-vec`).
// local
fn xa_air_rt_w1d_ext_bytes_f32_l2_simd() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1x_f32_l2_ext_simd",
            vec![vec![sym("pa_i"), sym("i64")], vec![sym("pb_i"), sym("i64")], vec![sym("dim"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                xa_air_rt_w1d_ext_bytes_f32_l2_win(),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), sym("pa_i")]],
                            vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), sym("pb_i")]],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("acc"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0],
                                    0
                                ],
                                vec![sym(">="), sym("dim"), 8]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("y0"),
                                        vec![sym("vec"), sym("f32"), 8],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                                    ],
                                    vec![
                                        sym("y1"),
                                        vec![sym("vec"), sym("f32"), 8],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                                    ],
                                    vec![
                                        sym("y2"),
                                        vec![sym("vec"), sym("f32"), 8],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                                    ],
                                    vec![
                                        sym("y3"),
                                        vec![sym("vec"), sym("f32"), 8],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f32"), 8]]
                                    ],
                                    vec![
                                        sym("neg1"),
                                        vec![sym("vec"), sym("f32"), 8],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("f32"), 8], vec![sym("f64->f32"), vec![sym("f"), -1.0]]]
                                    ],
                                    vec![sym("lim32"), sym("i64"), vec![sym("and"), sym("dim"), -32]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("lim32")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("d0"),
                                                vec![sym("vec"), sym("f32"), 8],
                                                vec![
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0]
                                                ]
                                            ],
                                            vec![
                                                sym("d1"),
                                                vec![sym("vec"), sym("f32"), 8],
                                                vec![
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 32]
                                                ]
                                            ],
                                            vec![
                                                sym("d2"),
                                                vec![sym("vec"), sym("f32"), 8],
                                                vec![
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 64],
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 64]
                                                ]
                                            ],
                                            vec![
                                                sym("d3"),
                                                vec![sym("vec"), sym("f32"), 8],
                                                vec![
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 96],
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 96]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("y0"), vec![sym("vfma"), sym("d0"), sym("d0"), sym("y0")]],
                                        vec![sym("set!"), sym("y1"), vec![sym("vfma"), sym("d1"), sym("d1"), sym("y1")]],
                                        vec![sym("set!"), sym("y2"), vec![sym("vfma"), sym("d2"), sym("d2"), sym("y2")]],
                                        vec![sym("set!"), sym("y3"), vec![sym("vfma"), sym("d3"), sym("d3"), sym("y3")]]
                                    ],
                                    vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 128]],
                                    vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 128]],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 32]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 16], sym("dim")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("d0"),
                                                vec![sym("vec"), sym("f32"), 8],
                                                vec![
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0]
                                                ]
                                            ],
                                            vec![
                                                sym("d1"),
                                                vec![sym("vec"), sym("f32"), 8],
                                                vec![
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 32],
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 32]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("y0"), vec![sym("vfma"), sym("d0"), sym("d0"), sym("y0")]],
                                        vec![sym("set!"), sym("y1"), vec![sym("vfma"), sym("d1"), sym("d1"), sym("y1")]],
                                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                                        vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 64]],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("dim")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("d0"),
                                                vec![sym("vec"), sym("f32"), 8],
                                                vec![
                                                    sym("vfma"),
                                                    sym("neg1"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pb"), 0],
                                                    vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("y0"), vec![sym("vfma"), sym("d0"), sym("d0"), sym("y0")]],
                                        vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 32]],
                                        vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 32]],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("sv"),
                                            vec![sym("vec"), sym("f32"), 8],
                                            vec![sym("vadd"), vec![sym("vadd"), sym("y0"), sym("y2")], vec![sym("vadd"), sym("y1"), sym("y3")]]
                                        ],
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
                                            sym("hv"),
                                            vec![sym("vec"), sym("f64"), 2],
                                            vec![
                                                sym("vadd"),
                                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 0],
                                                vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![sym("vzeroupper")],
                                    vec![
                                        sym("set!"),
                                        sym("acc"),
                                        vec![
                                            sym("fadd"),
                                            vec![sym("vget"), sym("f64"), sym("hv"), 0],
                                            vec![sym("vget"), sym("f64"), sym("hv"), 1]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("dim")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("df"),
                                        sym("f64"),
                                        vec![
                                            sym("fsub"),
                                            vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]],
                                            vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 0]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("acc"),
                                    vec![sym("fadd"), sym("acc"), vec![sym("fmul"), sym("df"), sym("df")]]
                                ]
                            ],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 4]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("acc")]
                    ]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), sym("pa_i")]],
                            vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), sym("pb_i")]],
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
                            vec![
                                sym("neg1"),
                                vec![sym("vec"), sym("f32"), 4],
                                vec![sym("vbcast"), vec![sym("vec"), sym("f32"), 4], vec![sym("f64->f32"), vec![sym("f"), -1.0]]]
                            ],
                            vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("dim"), -16]],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("acc"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("lim16")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d0"),
                                        vec![sym("vec"), sym("f32"), 4],
                                        vec![
                                            sym("vfma"),
                                            sym("neg1"),
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 0]
                                        ]
                                    ],
                                    vec![
                                        sym("d1"),
                                        vec![sym("vec"), sym("f32"), 4],
                                        vec![
                                            sym("vfma"),
                                            sym("neg1"),
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 16]
                                        ]
                                    ],
                                    vec![
                                        sym("d2"),
                                        vec![sym("vec"), sym("f32"), 4],
                                        vec![
                                            sym("vfma"),
                                            sym("neg1"),
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 32],
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 32]
                                        ]
                                    ],
                                    vec![
                                        sym("d3"),
                                        vec![sym("vec"), sym("f32"), 4],
                                        vec![
                                            sym("vfma"),
                                            sym("neg1"),
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 48],
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 48]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("n0"), vec![sym("vfma"), sym("d0"), sym("d0"), sym("n0")]],
                                vec![sym("set!"), sym("n1"), vec![sym("vfma"), sym("d1"), sym("d1"), sym("n1")]],
                                vec![sym("set!"), sym("n2"), vec![sym("vfma"), sym("d2"), sym("d2"), sym("n2")]],
                                vec![sym("set!"), sym("n3"), vec![sym("vfma"), sym("d3"), sym("d3"), sym("n3")]]
                            ],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 64]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("dim")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d0"),
                                        vec![sym("vec"), sym("f32"), 4],
                                        vec![
                                            sym("vfma"),
                                            sym("neg1"),
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 0]
                                        ]
                                    ],
                                    vec![
                                        sym("d1"),
                                        vec![sym("vec"), sym("f32"), 4],
                                        vec![
                                            sym("vfma"),
                                            sym("neg1"),
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 16],
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 16]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("n0"), vec![sym("vfma"), sym("d0"), sym("d0"), sym("n0")]],
                                vec![sym("set!"), sym("n1"), vec![sym("vfma"), sym("d1"), sym("d1"), sym("n1")]],
                                vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 32]],
                                vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 32]],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), vec![sym("+"), sym("k"), 4], sym("dim")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("d0"),
                                        vec![sym("vec"), sym("f32"), 4],
                                        vec![
                                            sym("vfma"),
                                            sym("neg1"),
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pb"), 0],
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("pa"), 0]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("n0"), vec![sym("vfma"), sym("d0"), sym("d0"), sym("n0")]],
                                vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 16]],
                                vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 16]],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 4]]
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
                                sym("acc"),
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
                                sym("let"),
                                vec![
                                    vec![
                                        sym("df"),
                                        sym("f64"),
                                        vec![
                                            sym("fsub"),
                                            vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]],
                                            vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 0]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("acc"),
                                    vec![sym("fadd"), sym("acc"), vec![sym("fmul"), sym("df"), sym("df")]]
                                ]
                            ],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 4]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("acc")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), sym("pa_i")]],
                            vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), sym("pb_i")]],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("acc"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("dim")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("df"),
                                        sym("f64"),
                                        vec![
                                            sym("fsub"),
                                            vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pa"), 0]],
                                            vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pb"), 0]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("acc"),
                                    vec![sym("fadd"), sym("acc"), vec![sym("fmul"), sym("df"), sym("df")]]
                                ]
                            ],
                            vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 4]],
                            vec![sym("set!"), sym("pb"), vec![sym("ptr+"), sym("pb"), 4]],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("acc")]
                    ]
                ]
            ]
        ]
    ]
}

/// Wave P2-1b `ext-bytes-f32-{dot,l2}-at` boxed and unboxed (`nogc`) entry points.
// local
fn xa_air_rt_w1d_ext_bytes_f32_api() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ext_bytes_f32_dot_at_u",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("q"), sym("val")],
                vec![sym("dim_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("vw"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("qw"), sym("i64"), vec![sym("val->i64"), sym("q")]],
                    vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dim_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("vw"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("vw"), 5]], 0],
                                248
                            ],
                            64
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("qw"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("qw"), 5]], 0],
                                248
                            ],
                            88
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("vw"), 5]]],
                        vec![sym("bk"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                        vec![sym("bo"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 16]],
                        vec![sym("blen"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 24]],
                        vec![
                            sym("base"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), vec![sym("-"), sym("bk"), 2], 16], sym("bo")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("bk"), 7],
                        vec![
                            sym("impl"),
                            vec![
                                sym("wasm32"),
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_revoked"]],
                                    vec![sym("ret"), vec![sym("f"), 0.0]]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("oid"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 40]],
                                        vec![sym("sg"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 32]],
                                        vec![sym("sidx"), sym("i64"), vec![sym("and"), sym("sg"), 4095]],
                                        vec![sym("egen"), sym("i64"), vec![sym("shr"), sym("sg"), 12]],
                                        vec![sym("tptr"), sym("i64"), vec![sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                                        vec![sym("tcap"), sym("i64"), vec![sym("tc-load"), sym("ext-bytes-tab-cap")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("oid"), vec![sym("tc-load"), sym("ext-bytes-owner-id")]],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_wrong_thr"]],
                                            vec![sym("ret"), vec![sym("f"), 0.0]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("tptr"), 0],
                                            vec![sym("u>="), sym("sidx"), sym("tcap")],
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tptr"), vec![sym("shl"), sym("sidx"), 6]]],
                                                    0
                                                ],
                                                vec![sym("or"), vec![sym("shl"), sym("egen"), 8], 1]
                                            ]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_revoked"]],
                                            vec![sym("ret"), vec![sym("f"), 0.0]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("base"), sym("bo")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![sym("dim"), sym("i64"), vec![sym("sar"), sym("dw"), 3]],
                            vec![
                                sym("qlen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("qw"), 5]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("dim"), 0],
                                vec![sym(">"), sym("dim"), sym("qlen")],
                                vec![sym(">"), sym("dim"), 268435456]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("dim"), 2]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u>"), sym("nbytes"), sym("blen")],
                                    vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), sym("nbytes")]]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), vec![sym("shr"), sym("dim"), 8], 1]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("dim"), 0], vec![sym("ret"), vec![sym("f"), 0.0]]],
                        vec![
                            sym("tailcall"),
                            "rt_w1x_f32_dot_ext_simd",
                            vec![sym("+"), sym("base"), sym("off")],
                            vec![sym("+"), sym("qw"), 11],
                            sym("dim")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_f32_l2_at_u",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("q"), sym("val")],
                vec![sym("dim_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("vw"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("ow"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("qw"), sym("i64"), vec![sym("val->i64"), sym("q")]],
                    vec![sym("dw"), sym("i64"), vec![sym("val->i64"), sym("dim_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("vw"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("vw"), 5]], 0],
                                248
                            ],
                            64
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ow"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("qw"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("qw"), 5]], 0],
                                248
                            ],
                            88
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("dw"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("vw"), 5]]],
                        vec![sym("bk"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                        vec![sym("bo"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 16]],
                        vec![sym("blen"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 24]],
                        vec![
                            sym("base"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("+"), vec![sym("-"), sym("bk"), 2], 16], sym("bo")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("bk"), 7],
                        vec![
                            sym("impl"),
                            vec![
                                sym("wasm32"),
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_revoked"]],
                                    vec![sym("ret"), vec![sym("f"), 0.0]]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("oid"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 40]],
                                        vec![sym("sg"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 32]],
                                        vec![sym("sidx"), sym("i64"), vec![sym("and"), sym("sg"), 4095]],
                                        vec![sym("egen"), sym("i64"), vec![sym("shr"), sym("sg"), 12]],
                                        vec![sym("tptr"), sym("i64"), vec![sym("tc-load"), sym("ext-bytes-tab-ptr")]],
                                        vec![sym("tcap"), sym("i64"), vec![sym("tc-load"), sym("ext-bytes-tab-cap")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("oid"), vec![sym("tc-load"), sym("ext-bytes-owner-id")]],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_wrong_thr"]],
                                            vec![sym("ret"), vec![sym("f"), 0.0]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("tptr"), 0],
                                            vec![sym("u>="), sym("sidx"), sym("tcap")],
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tptr"), vec![sym("shl"), sym("sidx"), 6]]],
                                                    0
                                                ],
                                                vec![sym("or"), vec![sym("shl"), sym("egen"), 8], 1]
                                            ]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_eb_revoked"]],
                                            vec![sym("ret"), vec![sym("f"), 0.0]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("base"), sym("bo")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("ow"), 3]],
                            vec![sym("dim"), sym("i64"), vec![sym("sar"), sym("dw"), 3]],
                            vec![
                                sym("qlen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("qw"), 5]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("off"), 0],
                                vec![sym("<"), sym("dim"), 0],
                                vec![sym(">"), sym("dim"), sym("qlen")],
                                vec![sym(">"), sym("dim"), 268435456]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("dim"), 2]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u>"), sym("nbytes"), sym("blen")],
                                    vec![sym("u>"), sym("off"), vec![sym("-"), sym("blen"), sym("nbytes")]]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![sym("f"), 0.0]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), vec![sym("shr"), sym("dim"), 8], 1]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("dim"), 0], vec![sym("ret"), vec![sym("f"), 0.0]]],
                        vec![
                            sym("tailcall"),
                            "rt_w1x_f32_l2_ext_simd",
                            vec![sym("+"), sym("base"), sym("off")],
                            vec![sym("+"), sym("qw"), 11],
                            sym("dim")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_f32_dot_at",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("q"), sym("val")],
                vec![sym("dim_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("s"),
                        sym("f64"),
                        vec![sym("call"), "rt_ext_bytes_f32_dot_at_u", sym("v"), sym("off_v"), sym("q"), sym("dim_v")]
                    ]
                ],
                vec![sym("tailcall"), "rt_f64_box", sym("s")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ext_bytes_f32_l2_at",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("q"), sym("val")],
                vec![sym("dim_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("s"),
                        sym("f64"),
                        vec![sym("call"), "rt_ext_bytes_f32_l2_at_u", sym("v"), sym("off_v"), sym("q"), sym("dim_v")]
                    ]
                ],
                vec![sym("tailcall"), "rt_f64_box", sym("s")]
            ]
        ]
    ]
}

/// Wave P2-1b batched gather-dot API (`ext-bytes-f32-dot-batch`) reusing 4-row AVX2+FMA / NEON `rt_w1d_f32_dots`.
// local
fn xa_air_rt_w1d_ext_bytes_f32_batch_api() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_eb_f32_dots_chk",
            vec![
                vec![sym("q"), sym("val")],
                vec![sym("eb"), sym("val")],
                vec![sym("bo_v"), sym("val")],
                vec![sym("dim_v"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("ids"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("out"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wq"), sym("i64"), vec![sym("val->i64"), sym("q")]],
                    vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("eb")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("bo_v")]],
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("dim_v")]],
                    vec![sym("wr"), sym("i64"), vec![sym("val->i64"), sym("rs_v")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("ids")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("off_v")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("cnt_v")]],
                    vec![sym("wt"), sym("i64"), vec![sym("val->i64"), sym("out")]]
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
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wt"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wt")], -5], 248],
                            56
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f64v", sym("wt")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                sym("wb"),
                                vec![sym("or"), sym("wd"), vec![sym("or"), sym("wr"), vec![sym("or"), sym("wo"), sym("wc")]]]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("_base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("bo"), sym("i64"), vec![sym("sar"), sym("wb"), 3]],
                            vec![sym("dim"), sym("i64"), vec![sym("sar"), sym("wd"), 3]],
                            vec![sym("rs"), sym("i64"), vec![sym("sar"), sym("wr"), 3]],
                            vec![sym("off"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                            vec![sym("cnt"), sym("i64"), vec![sym("sar"), sym("wc"), 3]],
                            vec![sym("qlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wq")], 3]],
                            vec![sym("ilen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wi")], 3]],
                            vec![sym("olen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wt")], 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("bo"), 0],
                                vec![sym(">"), sym("bo"), sym("blen")],
                                vec![sym("<"), sym("dim"), 0],
                                vec![sym(">"), sym("dim"), sym("qlen")],
                                vec![sym(">"), sym("dim"), 268435456],
                                vec![sym("<"), sym("rs"), 0],
                                vec![sym(">"), sym("rs"), 268435456],
                                vec![sym("<"), sym("cnt"), 0],
                                vec![sym(">"), sym("cnt"), sym("olen")],
                                vec![sym("<"), sym("off"), 0],
                                vec![sym(">"), sym("off"), sym("ilen")],
                                vec![sym(">"), sym("cnt"), vec![sym("-"), sym("ilen"), sym("off")]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("cnt"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("avail"), sym("i64"), vec![sym("-"), sym("blen"), sym("bo")]],
                                    vec![sym("dbytes"), sym("i64"), vec![sym("shl"), sym("dim"), 2]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("dbytes"), sym("avail")],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("max_off"), sym("i64"), vec![sym("-"), sym("avail"), sym("dbytes")]],
                                        vec![sym("sbytes"), sym("i64"), vec![sym("shl"), sym("rs"), 2]],
                                        vec![
                                            sym("max_id"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("sbytes"), 0],
                                                2147483647,
                                                vec![sym("udiv"), sym("max_off"), sym("sbytes")]
                                            ]
                                        ],
                                        vec![sym("ip"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("wi"), 11]]],
                                        vec![sym("i"), sym("i64"), 0]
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
                                                vec![sym("or"), vec![sym("<"), sym("id"), 0], vec![sym(">"), sym("id"), sym("max_id")]],
                                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                vec![sym("+"), 1, vec![sym("*"), sym("cnt"), vec![sym("+"), vec![sym("shr"), sym("dim"), 4], 1]]]
                            ]
                        ],
                        vec![sym("ret"), 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_ext_bytes_f32_dot_batch",
            vec![
                vec![sym("q"), sym("val")],
                vec![sym("eb"), sym("val")],
                vec![sym("bo_v"), sym("val")],
                vec![sym("dim_v"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("ids"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("out"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("call"),
                        "rt_w1d_eb_f32_dots_chk",
                        sym("q"),
                        sym("eb"),
                        sym("bo_v"),
                        sym("dim_v"),
                        sym("rs_v"),
                        sym("ids"),
                        sym("off_v"),
                        sym("cnt_v"),
                        sym("out")
                    ],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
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
                    vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0], -5]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("_blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    vec![
                        sym("call-void"),
                        "rt_w1d_f32_dots",
                        vec![sym("+"), vec![sym("val->i64"), sym("q")], 11],
                        vec![sym("+"), sym("base"), vec![sym("sar"), vec![sym("val->i64"), sym("bo_v")], 3]],
                        vec![sym("sar"), vec![sym("val->i64"), sym("dim_v")], 3],
                        vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3],
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("val->i64"), sym("ids")], 11],
                            vec![sym("shl"), vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3], 2]
                        ],
                        0,
                        vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                        vec![sym("+"), sym("p"), 16]
                    ]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_ext_bytes_f32_dot_batch",
            vec![
                vec![sym("q"), sym("val")],
                vec![sym("eb"), sym("val")],
                vec![sym("bo_v"), sym("val")],
                vec![sym("dim_v"), sym("val")],
                vec![sym("rs_v"), sym("val")],
                vec![sym("ids"), sym("val")],
                vec![sym("off_v"), sym("val")],
                vec![sym("cnt_v"), sym("val")],
                vec![sym("out"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0],
                vec![
                    sym("tailcall"),
                    "rt_b_ext_bytes_f32_dot_batch",
                    sym("q"),
                    sym("eb"),
                    sym("bo_v"),
                    sym("dim_v"),
                    sym("rs_v"),
                    sym("ids"),
                    sym("off_v"),
                    sym("cnt_v"),
                    sym("out")
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![
                        sym("call"),
                        "rt_w1d_eb_f32_dots_chk",
                        sym("q"),
                        sym("eb"),
                        sym("bo_v"),
                        sym("dim_v"),
                        sym("rs_v"),
                        sym("ids"),
                        sym("off_v"),
                        sym("cnt_v"),
                        sym("out")
                    ],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("let-mv"),
                vec![vec![sym("base"), sym("i64")], vec![sym("_blen"), sym("i64")]],
                vec![sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                vec![
                    sym("call-void"),
                    "rt_w1d_f32_dots",
                    vec![sym("+"), vec![sym("val->i64"), sym("q")], 11],
                    vec![sym("+"), sym("base"), vec![sym("sar"), vec![sym("val->i64"), sym("bo_v")], 3]],
                    vec![sym("sar"), vec![sym("val->i64"), sym("dim_v")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("rs_v")], 3],
                    vec![
                        sym("+"),
                        vec![sym("+"), vec![sym("val->i64"), sym("ids")], 11],
                        vec![sym("shl"), vec![sym("sar"), vec![sym("val->i64"), sym("off_v")], 3], 2]
                    ],
                    0,
                    vec![sym("sar"), vec![sym("val->i64"), sym("cnt_v")], 3],
                    vec![sym("+"), vec![sym("val->i64"), sym("out")], 11]
                ]
            ],
            vec![sym("ret"), sym("out")]
        ]
    ]
}

/// Contiguous 1-row sequential AVX2+FMA driver for `rt_w1d_f32_dots` (`idp == 0`): processes rows strictly one-by-one
/// to saturate L3/DRAM hardware stream prefetchers while batching 4 sequential rows per `vzeroupper` (zero AVX-SSE
/// transitions, 4x fewer `vzeroupper`s, incremental pointer stride, and 100% canonical 16-lane reduction order).
// local
fn xa_air_rt_w1d_f32_dots_seq_x64() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_f32_dots_seq_x64",
            vec![
                vec![sym("qp"), sym("i64")],
                vec![sym("fp"), sym("i64")],
                vec![sym("dim"), sym("i64")],
                vec![sym("rb4"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("op"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("windows"), vec![sym("ret")]],
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("lim16"), sym("i64"), vec![sym("and"), sym("dim"), -16]],
                            vec![sym("lim8"), sym("i64"), vec![sym("and"), sym("dim"), -8]],
                            vec![sym("rem"), sym("i64"), vec![sym("-"), sym("dim"), vec![sym("and"), sym("dim"), -8]]],
                            vec![sym("i"), sym("i64"), 0],
                            vec![sym("rowp"), sym("i64"), sym("fp")]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<="), vec![sym("+"), sym("i"), 4], sym("cnt")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("pa0"), sym("ptr"), vec![sym("i64->ptr"), sym("rowp")]],
                                    vec![sym("pa1"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("rowp"), sym("rb4")]]],
                                    vec![
                                        sym("pa2"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("rowp"), vec![sym("shl"), sym("rb4"), 1]]]
                                    ],
                                    vec![
                                        sym("pa3"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("rowp"), vec![sym("*"), 3, sym("rb4")]]]
                                    ],
                                    vec![
                                        sym("l0"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                                    ],
                                    vec![
                                        sym("h0"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                                    ],
                                    vec![
                                        sym("l1"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                                    ],
                                    vec![
                                        sym("h1"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                                    ],
                                    vec![
                                        sym("l2"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                                    ],
                                    vec![
                                        sym("h2"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                                    ],
                                    vec![
                                        sym("l3"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                                    ],
                                    vec![
                                        sym("h3"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("r"), sym("i64"), 0]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("r"), 4],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("pa"),
                                                    sym("ptr"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("rowp"), vec![sym("*"), sym("r"), sym("rb4")]]]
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
                                                vec![sym("k"), sym("i64"), 0]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("k"), sym("lim16")],
                                                vec![
                                                    sym("set!"),
                                                    sym("a0"),
                                                    vec![
                                                        sym("vfma"),
                                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                                        sym("a0")
                                                    ]
                                                ],
                                                vec![
                                                    sym("set!"),
                                                    sym("a1"),
                                                    vec![
                                                        sym("vfma"),
                                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 32],
                                                        sym("a1")
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 64]],
                                                vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), sym("k"), sym("lim8")],
                                                vec![
                                                    sym("set!"),
                                                    sym("a0"),
                                                    vec![
                                                        sym("vfma"),
                                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                        vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                                        sym("a0")
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("sv"), vec![sym("vec"), sym("f32"), 8], vec![sym("vadd"), sym("a0"), sym("a1")]],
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
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("r"), 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("set!"), sym("l0"), vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 0]],
                                                        vec![sym("set!"), sym("h0"), vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 1]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("r"), 1],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("set!"), sym("l1"), vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 0]],
                                                            vec![sym("set!"), sym("h1"), vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 1]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("r"), 2],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("set!"), sym("l2"), vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 0]],
                                                                vec![sym("set!"), sym("h2"), vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 1]]
                                                            ],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("set!"), sym("l3"), vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 0]],
                                                                vec![sym("set!"), sym("h3"), vec![sym("vget"), vec![sym("vec"), sym("f64"), 2], sym("wv"), 1]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                                    ]
                                ],
                                vec![sym("vzeroupper")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("s0"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("l0"), sym("h0")]],
                                        vec![
                                            sym("d0"),
                                            sym("f64"),
                                            vec![
                                                sym("fadd"),
                                                vec![sym("vget"), sym("f64"), sym("s0"), 0],
                                                vec![sym("vget"), sym("f64"), sym("s0"), 1]
                                            ]
                                        ],
                                        vec![sym("s1"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("l1"), sym("h1")]],
                                        vec![
                                            sym("d1"),
                                            sym("f64"),
                                            vec![
                                                sym("fadd"),
                                                vec![sym("vget"), sym("f64"), sym("s1"), 0],
                                                vec![sym("vget"), sym("f64"), sym("s1"), 1]
                                            ]
                                        ],
                                        vec![sym("s2"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("l2"), sym("h2")]],
                                        vec![
                                            sym("d2"),
                                            sym("f64"),
                                            vec![
                                                sym("fadd"),
                                                vec![sym("vget"), sym("f64"), sym("s2"), 0],
                                                vec![sym("vget"), sym("f64"), sym("s2"), 1]
                                            ]
                                        ],
                                        vec![sym("s3"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("l3"), sym("h3")]],
                                        vec![
                                            sym("d3"),
                                            sym("f64"),
                                            vec![
                                                sym("fadd"),
                                                vec![sym("vget"), sym("f64"), sym("s3"), 0],
                                                vec![sym("vget"), sym("f64"), sym("s3"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("rem"), 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("k"), sym("i64"), sym("lim8")],
                                                vec![
                                                    sym("pq"),
                                                    sym("ptr"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("qp"), vec![sym("shl"), sym("lim8"), 2]]]
                                                ],
                                                vec![sym("t0"), sym("ptr"), vec![sym("ptr+"), sym("pa0"), vec![sym("shl"), sym("lim8"), 2]]],
                                                vec![sym("t1"), sym("ptr"), vec![sym("ptr+"), sym("pa1"), vec![sym("shl"), sym("lim8"), 2]]],
                                                vec![sym("t2"), sym("ptr"), vec![sym("ptr+"), sym("pa2"), vec![sym("shl"), sym("lim8"), 2]]],
                                                vec![sym("t3"), sym("ptr"), vec![sym("ptr+"), sym("pa3"), vec![sym("shl"), sym("lim8"), 2]]]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("k"), sym("dim")],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("qv"), sym("f64"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("pq"), 0]]]],
                                                    vec![
                                                        sym("set!"),
                                                        sym("d0"),
                                                        vec![
                                                            sym("fadd"),
                                                            sym("d0"),
                                                            vec![sym("fmul"), sym("qv"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("t0"), 0]]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("set!"),
                                                        sym("d1"),
                                                        vec![
                                                            sym("fadd"),
                                                            sym("d1"),
                                                            vec![sym("fmul"), sym("qv"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("t1"), 0]]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("set!"),
                                                        sym("d2"),
                                                        vec![
                                                            sym("fadd"),
                                                            sym("d2"),
                                                            vec![sym("fmul"), sym("qv"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("t2"), 0]]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("set!"),
                                                        sym("d3"),
                                                        vec![
                                                            sym("fadd"),
                                                            sym("d3"),
                                                            vec![sym("fmul"), sym("qv"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("t3"), 0]]]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 4]],
                                                vec![sym("set!"), sym("t0"), vec![sym("ptr+"), sym("t0"), 4]],
                                                vec![sym("set!"), sym("t1"), vec![sym("ptr+"), sym("t1"), 4]],
                                                vec![sym("set!"), sym("t2"), vec![sym("ptr+"), sym("t2"), 4]],
                                                vec![sym("set!"), sym("t3"), vec![sym("ptr+"), sym("t3"), 4]],
                                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("storex"), sym("f64"), vec![sym("i64->ptr"), sym("op")], sym("i"), 8, 0, sym("d0")],
                                    vec![
                                        sym("storex"),
                                        sym("f64"),
                                        vec![sym("i64->ptr"), sym("op")],
                                        vec![sym("+"), sym("i"), 1],
                                        8,
                                        0,
                                        sym("d1")
                                    ],
                                    vec![
                                        sym("storex"),
                                        sym("f64"),
                                        vec![sym("i64->ptr"), sym("op")],
                                        vec![sym("+"), sym("i"), 2],
                                        8,
                                        0,
                                        sym("d2")
                                    ],
                                    vec![
                                        sym("storex"),
                                        sym("f64"),
                                        vec![sym("i64->ptr"), sym("op")],
                                        vec![sym("+"), sym("i"), 3],
                                        8,
                                        0,
                                        sym("d3")
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("rowp"), vec![sym("+"), sym("rowp"), vec![sym("shl"), sym("rb4"), 2]]],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 4]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("cnt")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), sym("rowp")]],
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
                                    vec![sym("k"), sym("i64"), 0],
                                    vec![sym("da"), sym("f64"), vec![sym("f"), 0.0]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("lim16")],
                                    vec![
                                        sym("set!"),
                                        sym("a0"),
                                        vec![
                                            sym("vfma"),
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                            sym("a0")
                                        ]
                                    ],
                                    vec![
                                        sym("set!"),
                                        sym("a1"),
                                        vec![
                                            sym("vfma"),
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 32],
                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 32],
                                            sym("a1")
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pq"), vec![sym("ptr+"), sym("pq"), 64]],
                                    vec![sym("set!"), sym("pa"), vec![sym("ptr+"), sym("pa"), 64]],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("k"), sym("lim8")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("a0"),
                                            vec![
                                                sym("vfma"),
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pa"), 0],
                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 8], sym("pq"), 0],
                                                sym("a0")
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
                                        vec![sym("sv"), vec![sym("vec"), sym("f32"), 8], vec![sym("vadd"), sym("a0"), sym("a1")]],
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
                                            sym("da"),
                                            vec![
                                                sym("fadd"),
                                                vec![sym("vget"), sym("f64"), sym("hv"), 0],
                                                vec![sym("vget"), sym("f64"), sym("hv"), 1]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("dim")],
                                    vec![
                                        sym("set!"),
                                        sym("da"),
                                        vec![
                                            sym("fadd"),
                                            sym("da"),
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
                                vec![sym("storex"), sym("f64"), vec![sym("i64->ptr"), sym("op")], sym("i"), 8, 0, sym("da")]
                            ],
                            vec![sym("set!"), sym("rowp"), vec![sym("+"), sym("rowp"), sym("rb4")]],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ]
    ]
}

/// Portable scalar + exact norm2 helpers for `ext-bytes-f32-certify-slab`.
// local
fn xa_air_rt_w1d_ext_bytes_f32_certify_sc() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_f32_row_norm2_exact",
            vec![vec![sym("pr"), sym("i64")], vec![sym("dim"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("pr")]],
                    vec![sym("k"), sym("i64"), 0],
                    vec![sym("acc"), sym("f64"), vec![sym("f"), 0.0]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("k"), sym("dim")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("x"),
                                sym("f64"),
                                vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("p"), sym("k"), 4, 0]]
                            ]
                        ],
                        vec![sym("set!"), sym("acc"), vec![sym("fadd"), sym("acc"), vec![sym("fmul"), sym("x"), sym("x")]]]
                    ],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_f32_certify_slab_sc",
            vec![
                vec![sym("fp"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("dim"), sym("i64")],
                vec![sym("chk_cos"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("rbytes"), sym("i64"), vec![sym("shl"), sym("dim"), 2]],
                    vec![sym("u"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("u"), sym("n")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("p"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("fp"), vec![sym("*"), sym("u"), sym("rbytes")]]]
                            ],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("n2"), sym("f64"), vec![sym("f"), 0.0]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("dim")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("b"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("p"), sym("k"), 4, 0]]
                                    ],
                                    vec![sym("ab"), sym("i64"), vec![sym("and"), sym("b"), 2147483647]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym(">"), sym("ab"), 1317011456], vec![sym("=="), sym("b"), 2147483648]],
                                    vec![sym("ret"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("chk_cos"), 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("x"),
                                                sym("f64"),
                                                vec![sym("f32->f64"), vec![sym("loadx"), sym("f32"), sym("p"), sym("k"), 4, 0]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("n2"), vec![sym("fadd"), sym("n2"), vec![sym("fmul"), sym("x"), sym("x")]]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("chk_cos"), 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("dim"), 1],
                                vec![sym("if"), vec![sym("f!="), sym("n2"), vec![sym("f"), 1.0]], vec![sym("ret"), 0]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("f!="), sym("n2"), sym("n2")],
                                        vec![sym("f<"), sym("n2"), vec![sym("f"), 0.999999]],
                                        vec![sym("f>"), sym("n2"), vec![sym("f"), 1.000001]]
                                    ],
                                    vec![sym("ret"), 0]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("u"), vec![sym("+"), sym("u"), 1]]
                ],
                vec![sym("ret"), 1]
            ]
        ]
    ]
}

/// Target-dispatched SIMD f32 vector-slab certifier (`rt_w1d_f32_certify_slab`, AVX2+FMA / NEON / scalar).
// local
fn xa_air_rt_w1d_ext_bytes_f32_certify_simd() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_f32_certify_slab",
            vec![
                vec![sym("fp"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("dim"), sym("i64")],
                vec![sym("chk_cos"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("windows"),
                    vec![sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
                ],
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("has"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("has"), 0], vec![sym("<"), sym("dim"), 8]],
                            vec![sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("rbytes"), sym("i64"), vec![sym("shl"), sym("dim"), 2]],
                                vec![sym("lim8"), sym("i64"), vec![sym("and"), sym("dim"), -8]],
                                vec![sym("u"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("u"), sym("n")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("row_addr"),
                                            sym("i64"),
                                            vec![sym("+"), sym("fp"), vec![sym("*"), sym("u"), sym("rbytes")]]
                                        ],
                                        vec![
                                            sym("p"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("fp"), vec![sym("*"), sym("u"), sym("rbytes")]]]
                                        ],
                                        vec![
                                            sym("pos_lim"),
                                            vec![sym("vec"), sym("i32"), 8],
                                            vec![sym("vbcast"), vec![sym("vec"), sym("i32"), 8], 1317011456]
                                        ],
                                        vec![
                                            sym("sign_bit"),
                                            vec![sym("vec"), sym("i32"), 8],
                                            vec![sym("vbcast"), vec![sym("vec"), sym("i32"), 8], -2147483648]
                                        ],
                                        vec![
                                            sym("min_p1"),
                                            vec![sym("vec"), sym("i32"), 8],
                                            vec![sym("vbcast"), vec![sym("vec"), sym("i32"), 8], -2147483647]
                                        ],
                                        vec![
                                            sym("bad"),
                                            vec![sym("vec"), sym("i32"), 8],
                                            vec![sym("vzero"), vec![sym("vec"), sym("i32"), 8]]
                                        ],
                                        vec![
                                            sym("a0"),
                                            vec![sym("vec"), sym("f64"), 4],
                                            vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                                        ],
                                        vec![
                                            sym("a1"),
                                            vec![sym("vec"), sym("f64"), 4],
                                            vec![sym("vzero"), vec![sym("vec"), sym("f64"), 4]]
                                        ],
                                        vec![sym("k"), sym("i64"), 0],
                                        vec![sym("n2"), sym("f64"), vec![sym("f"), 0.0]]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("k"), sym("lim8")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("vi"),
                                                    vec![sym("vec"), sym("i32"), 8],
                                                    vec![sym("vload"), vec![sym("vec"), sym("i32"), 8], sym("p"), 0]
                                                ]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("bad"),
                                                vec![
                                                    sym("vor"),
                                                    sym("bad"),
                                                    vec![
                                                        sym("vor"),
                                                        vec![
                                                            sym("vor"),
                                                            vec![sym("vgt"), sym("vi"), sym("pos_lim")],
                                                            vec![sym("vgt"), vec![sym("vxor"), sym("vi"), sym("sign_bit")], sym("pos_lim")]
                                                        ],
                                                        vec![sym("vgt"), sym("min_p1"), sym("vi")]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("chk_cos"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("vf0"),
                                                            vec![sym("vec"), sym("f64"), 4],
                                                            vec![
                                                                sym("vwiden"),
                                                                vec![sym("vec"), sym("f64"), 4],
                                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("p"), 0]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("vf1"),
                                                            vec![sym("vec"), sym("f64"), 4],
                                                            vec![
                                                                sym("vwiden"),
                                                                vec![sym("vec"), sym("f64"), 4],
                                                                vec![sym("vload"), vec![sym("vec"), sym("f32"), 4], sym("p"), 16]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![sym("set!"), sym("a0"), vec![sym("vfma"), sym("vf0"), sym("vf0"), sym("a0")]],
                                                    vec![sym("set!"), sym("a1"), vec![sym("vfma"), sym("vf1"), sym("vf1"), sym("a1")]]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("ptr+"), sym("p"), 32]],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("vmask"), sym("bad")], 0],
                                        vec![sym("progn"), vec![sym("vzeroupper")], vec![sym("ret"), 0]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("chk_cos"), 0],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("wv"), vec![sym("vec"), sym("f64"), 4], vec![sym("vadd"), sym("a0"), sym("a1")]],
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
                                                    sym("n2"),
                                                    vec![
                                                        sym("fadd"),
                                                        vec![sym("vget"), sym("f64"), sym("hv"), 0],
                                                        vec![sym("vget"), sym("f64"), sym("hv"), 1]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("vzeroupper")]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("k"), sym("dim")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("b"),
                                                    sym("i64"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 0]]
                                                ],
                                                vec![sym("ab"), sym("i64"), vec![sym("and"), sym("b"), 2147483647]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym(">"), sym("ab"), 1317011456], vec![sym("=="), sym("b"), 2147483648]],
                                                vec![sym("ret"), 0]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("chk_cos"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("x"), sym("f64"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("p"), 0]]]],
                                                    vec![sym("set!"), sym("n2"), vec![sym("fadd"), sym("n2"), vec![sym("fmul"), sym("x"), sym("x")]]]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("ptr+"), sym("p"), 4]],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("chk_cos"), 0],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("eps"),
                                                    sym("f64"),
                                                    vec![
                                                        sym("fadd"),
                                                        vec![sym("f"), 1.0e-9],
                                                        vec![sym("fmul"), vec![sym("i64->f64"), sym("dim")], vec![sym("f"), 1.0e-13]]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("f!="), sym("n2"), sym("n2")],
                                                    vec![sym("f<"), sym("n2"), vec![sym("fsub"), vec![sym("f"), 0.999999], sym("eps")]],
                                                    vec![sym("f>"), sym("n2"), vec![sym("fadd"), vec![sym("f"), 1.000001], sym("eps")]]
                                                ],
                                                vec![sym("ret"), 0]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("f<"), sym("n2"), vec![sym("fadd"), vec![sym("f"), 0.999999], sym("eps")]],
                                                    vec![sym("f>"), sym("n2"), vec![sym("fsub"), vec![sym("f"), 1.000001], sym("eps")]]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("en2"),
                                                            sym("f64"),
                                                            vec![sym("call"), "rt_w1d_f32_row_norm2_exact", sym("row_addr"), sym("dim")]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("f!="), sym("en2"), sym("en2")],
                                                            vec![sym("f<"), sym("en2"), vec![sym("f"), 0.999999]],
                                                            vec![sym("f>"), sym("en2"), vec![sym("f"), 1.000001]]
                                                        ],
                                                        vec![sym("ret"), 0]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("u"), vec![sym("+"), sym("u"), 1]]
                            ],
                            vec![sym("ret"), 1]
                        ]
                    ]
                ],
                vec![
                    sym("aarch64"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("dim"), 4],
                        vec![sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("rbytes"), sym("i64"), vec![sym("shl"), sym("dim"), 2]],
                            vec![sym("lim4"), sym("i64"), vec![sym("and"), sym("dim"), -4]],
                            vec![sym("u"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("u"), sym("n")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("row_addr"),
                                        sym("i64"),
                                        vec![sym("+"), sym("fp"), vec![sym("*"), sym("u"), sym("rbytes")]]
                                    ],
                                    vec![
                                        sym("p"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("fp"), vec![sym("*"), sym("u"), sym("rbytes")]]]
                                    ],
                                    vec![
                                        sym("pos_lim"),
                                        vec![sym("vec"), sym("i32"), 4],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i32"), 4], 1317011456]
                                    ],
                                    vec![
                                        sym("sign_bit"),
                                        vec![sym("vec"), sym("i32"), 4],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i32"), 4], -2147483648]
                                    ],
                                    vec![
                                        sym("min_p1"),
                                        vec![sym("vec"), sym("i32"), 4],
                                        vec![sym("vbcast"), vec![sym("vec"), sym("i32"), 4], -2147483647]
                                    ],
                                    vec![
                                        sym("bad"),
                                        vec![sym("vec"), sym("i32"), 4],
                                        vec![sym("vzero"), vec![sym("vec"), sym("i32"), 4]]
                                    ],
                                    vec![
                                        sym("a0"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                                    ],
                                    vec![
                                        sym("a1"),
                                        vec![sym("vec"), sym("f64"), 2],
                                        vec![sym("vzero"), vec![sym("vec"), sym("f64"), 2]]
                                    ],
                                    vec![sym("k"), sym("i64"), 0],
                                    vec![sym("n2"), sym("f64"), vec![sym("f"), 0.0]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("lim4")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("vi"),
                                                vec![sym("vec"), sym("i32"), 4],
                                                vec![sym("vload"), vec![sym("vec"), sym("i32"), 4], sym("p"), 0]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("bad"),
                                            vec![
                                                sym("vor"),
                                                sym("bad"),
                                                vec![
                                                    sym("vor"),
                                                    vec![
                                                        sym("vor"),
                                                        vec![sym("vgt"), sym("vi"), sym("pos_lim")],
                                                        vec![sym("vgt"), vec![sym("vxor"), sym("vi"), sym("sign_bit")], sym("pos_lim")]
                                                    ],
                                                    vec![sym("vgt"), sym("min_p1"), sym("vi")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("chk_cos"), 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("vf0"),
                                                        vec![sym("vec"), sym("f64"), 2],
                                                        vec![
                                                            sym("vwiden"),
                                                            vec![sym("vec"), sym("f64"), 2],
                                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 2], sym("p"), 0]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("vf1"),
                                                        vec![sym("vec"), sym("f64"), 2],
                                                        vec![
                                                            sym("vwiden"),
                                                            vec![sym("vec"), sym("f64"), 2],
                                                            vec![sym("vload"), vec![sym("vec"), sym("f32"), 2], sym("p"), 8]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("a0"), vec![sym("vfma"), sym("vf0"), sym("vf0"), sym("a0")]],
                                                vec![sym("set!"), sym("a1"), vec![sym("vfma"), sym("vf1"), sym("vf1"), sym("a1")]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("p"), vec![sym("ptr+"), sym("p"), 16]],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 4]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("zext"), sym("i64"), vec![sym("vred"), sym("or"), sym("bad")]], 0],
                                    vec![sym("ret"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("chk_cos"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("hv"), vec![sym("vec"), sym("f64"), 2], vec![sym("vadd"), sym("a0"), sym("a1")]]],
                                        vec![
                                            sym("set!"),
                                            sym("n2"),
                                            vec![
                                                sym("fadd"),
                                                vec![sym("vget"), sym("f64"), sym("hv"), 0],
                                                vec![sym("vget"), sym("f64"), sym("hv"), 1]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("dim")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("b"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 0]]
                                            ],
                                            vec![sym("ab"), sym("i64"), vec![sym("and"), sym("b"), 2147483647]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym(">"), sym("ab"), 1317011456], vec![sym("=="), sym("b"), 2147483648]],
                                            vec![sym("ret"), 0]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("chk_cos"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("x"), sym("f64"), vec![sym("f32->f64"), vec![sym("load"), sym("f32"), sym("p"), 0]]]],
                                                vec![sym("set!"), sym("n2"), vec![sym("fadd"), sym("n2"), vec![sym("fmul"), sym("x"), sym("x")]]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("p"), vec![sym("ptr+"), sym("p"), 4]],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("chk_cos"), 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("eps"),
                                                sym("f64"),
                                                vec![
                                                    sym("fadd"),
                                                    vec![sym("f"), 1.0e-9],
                                                    vec![sym("fmul"), vec![sym("i64->f64"), sym("dim")], vec![sym("f"), 1.0e-13]]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("f!="), sym("n2"), sym("n2")],
                                                vec![sym("f<"), sym("n2"), vec![sym("fsub"), vec![sym("f"), 0.999999], sym("eps")]],
                                                vec![sym("f>"), sym("n2"), vec![sym("fadd"), vec![sym("f"), 1.000001], sym("eps")]]
                                            ],
                                            vec![sym("ret"), 0]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("f<"), sym("n2"), vec![sym("fadd"), vec![sym("f"), 0.999999], sym("eps")]],
                                                vec![sym("f>"), sym("n2"), vec![sym("fsub"), vec![sym("f"), 1.000001], sym("eps")]]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("en2"),
                                                        sym("f64"),
                                                        vec![sym("call"), "rt_w1d_f32_row_norm2_exact", sym("row_addr"), sym("dim")]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("f!="), sym("en2"), sym("en2")],
                                                        vec![sym("f<"), sym("en2"), vec![sym("f"), 0.999999]],
                                                        vec![sym("f>"), sym("en2"), vec![sym("f"), 1.000001]]
                                                    ],
                                                    vec![sym("ret"), 0]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("u"), vec![sym("+"), sym("u"), 1]]
                        ],
                        vec![sym("ret"), 1]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("tailcall"), "rt_w1d_f32_certify_slab_sc", sym("fp"), sym("n"), sym("dim"), sym("chk_cos")]
                ]
            ]
        ]
    ]
}

/// Pure 5-arg builtin entrypoint `(ext-bytes-f32-certify-slab eb byte-off n-nodes dim check-cosine) -> bool`.
// local
fn xa_air_rt_w1d_ext_bytes_f32_certify_api() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_ext_bytes_f32_certify_slab",
            vec![
                vec![sym("eb"), sym("val")],
                vec![sym("bo_v"), sym("val")],
                vec![sym("n_v"), sym("val")],
                vec![sym("dim_v"), sym("val")],
                vec![sym("cos_v"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("we"), sym("i64"), vec![sym("val->i64"), sym("eb")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("bo_v")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("n_v")]],
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("dim_v")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("cos_v")]]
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
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), sym("wb"), vec![sym("or"), sym("wn"), vec![sym("or"), sym("wd"), sym("wc")]]],
                            7
                        ],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("base"), sym("i64")], vec![sym("blen"), sym("i64")]],
                    vec![sym("call"), "rt_ext_bytes_resolve", sym("eb")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("bo"), sym("i64"), vec![sym("sar"), sym("wb"), 3]],
                            vec![sym("n"), sym("i64"), vec![sym("sar"), sym("wn"), 3]],
                            vec![sym("dim"), sym("i64"), vec![sym("sar"), sym("wd"), 3]],
                            vec![sym("chk_cos"), sym("i64"), vec![sym("sar"), sym("wc"), 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("bo"), 0],
                                vec![sym(">"), sym("bo"), sym("blen")],
                                vec![sym("<"), sym("n"), 0],
                                vec![sym("<"), sym("dim"), 0],
                                vec![sym(">"), sym("dim"), 268435456]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym(">"), sym("n"), 0], vec![sym(">"), sym("dim"), 0]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("avail"), sym("i64"), vec![sym("-"), sym("blen"), sym("bo")]],
                                    vec![sym("rbytes"), sym("i64"), vec![sym("shl"), sym("dim"), 2]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("n"), vec![sym("udiv"), sym("avail"), sym("rbytes")]],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                vec![sym("+"), 1, vec![sym("*"), sym("n"), vec![sym("+"), vec![sym("shr"), sym("dim"), 3], 1]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("n"), 0],
                            vec![
                                sym("ret"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("dim"), 0],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("chk_cos"), 0],
                                    vec![None],
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]], 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("call"),
                                    "rt_w1d_f32_certify_slab",
                                    vec![sym("+"), sym("base"), sym("bo")],
                                    sym("n"),
                                    sym("dim"),
                                    sym("chk_cos")
                                ],
                                0
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]], 0]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Heap sift helpers for native zero-alloc `ext-bytes-f32-beam-search` (deterministic `(dist ASC, pk ASC)` order).
// local
fn xa_air_rt_w1d_ext_bytes_f32_beam_heaps() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_eb_res_up",
            vec![
                vec![sym("rp"), sym("i64")],
                vec![sym("pkb"), sym("i64")],
                vec![sym("j0"), sym("i64")],
                vec![sym("d"), sym("f64")],
                vec![sym("u"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("rp")]],
                    vec![sym("pkp"), sym("ptr"), vec![sym("i64->ptr"), sym("pkb")]],
                    vec![
                        sym("upk"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), sym("pkp"), vec![sym("*"), sym("u"), 24]]
                    ],
                    vec![sym("j"), sym("i64"), sym("j0")],
                    vec![sym("go"), sym("i64"), 1]
                ],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("!="), sym("go"), 0], vec![sym(">"), sym("j"), 0]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("par"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("j"), 1], 1]],
                            vec![sym("pd"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("par"), 16, 0]],
                            vec![
                                sym("pu"),
                                sym("i64"),
                                vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("par"), 16, 8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("f>"), sym("d"), sym("pd")],
                                vec![
                                    sym("and"),
                                    vec![sym("f=="), sym("d"), sym("pd")],
                                    vec![sym(">"), sym("upk"), vec![sym("load"), sym("i64"), sym("pkp"), vec![sym("*"), sym("pu"), 24]]]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("pd")],
                                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, vec![sym("i64->f64"), sym("pu")]],
                                vec![sym("set!"), sym("j"), sym("par")]
                            ],
                            vec![sym("set!"), sym("go"), 0]
                        ]
                    ]
                ],
                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("d")],
                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, vec![sym("i64->f64"), sym("u")]],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_eb_res_down",
            vec![
                vec![sym("rp"), sym("i64")],
                vec![sym("pkb"), sym("i64")],
                vec![sym("rn"), sym("i64")],
                vec![sym("j0"), sym("i64")],
                vec![sym("d"), sym("f64")],
                vec![sym("u"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("rp")]],
                    vec![sym("pkp"), sym("ptr"), vec![sym("i64->ptr"), sym("pkb")]],
                    vec![
                        sym("upk"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), sym("pkp"), vec![sym("*"), sym("u"), 24]]
                    ],
                    vec![sym("j"), sym("i64"), sym("j0")],
                    vec![sym("go"), sym("i64"), 1]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("go"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("l"), sym("i64"), vec![sym("+"), vec![sym("shl"), sym("j"), 1], 1]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("l"), sym("rn")],
                            vec![sym("set!"), sym("go"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("r"), sym("i64"), vec![sym("+"), sym("l"), 1]],
                                    vec![sym("bd"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("l"), 16, 0]],
                                    vec![
                                        sym("bu"),
                                        sym("i64"),
                                        vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("l"), 16, 8]]
                                    ],
                                    vec![
                                        sym("bpk"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), sym("pkp"), vec![sym("*"), sym("bu"), 24]]
                                    ],
                                    vec![sym("bi"), sym("i64"), sym("l")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("r"), sym("rn")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("rd"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("r"), 16, 0]],
                                            vec![
                                                sym("ru"),
                                                sym("i64"),
                                                vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("r"), 16, 8]]
                                            ],
                                            vec![
                                                sym("rpk"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), sym("pkp"), vec![sym("*"), sym("ru"), 24]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("f>"), sym("rd"), sym("bd")],
                                                vec![sym("and"), vec![sym("f=="), sym("rd"), sym("bd")], vec![sym(">"), sym("rpk"), sym("bpk")]]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("bd"), sym("rd")],
                                                vec![sym("set!"), sym("bu"), sym("ru")],
                                                vec![sym("set!"), sym("bpk"), sym("rpk")],
                                                vec![sym("set!"), sym("bi"), sym("r")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("f>"), sym("bd"), sym("d")],
                                        vec![sym("and"), vec![sym("f=="), sym("bd"), sym("d")], vec![sym(">"), sym("bpk"), sym("upk")]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("bd")],
                                        vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, vec![sym("i64->f64"), sym("bu")]],
                                        vec![sym("set!"), sym("j"), sym("bi")]
                                    ],
                                    vec![sym("set!"), sym("go"), 0]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("d")],
                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, vec![sym("i64->f64"), sym("u")]],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_eb_cand_up",
            vec![
                vec![sym("cp"), sym("i64")],
                vec![sym("pkb"), sym("i64")],
                vec![sym("j0"), sym("i64")],
                vec![sym("d"), sym("f64")],
                vec![sym("u"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("cp")]],
                    vec![sym("pkp"), sym("ptr"), vec![sym("i64->ptr"), sym("pkb")]],
                    vec![
                        sym("upk"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), sym("pkp"), vec![sym("*"), sym("u"), 24]]
                    ],
                    vec![sym("j"), sym("i64"), sym("j0")],
                    vec![sym("go"), sym("i64"), 1]
                ],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("!="), sym("go"), 0], vec![sym(">"), sym("j"), 0]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("par"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("j"), 1], 1]],
                            vec![sym("pd"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("par"), 16, 0]],
                            vec![
                                sym("pu"),
                                sym("i64"),
                                vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("par"), 16, 8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("f<"), sym("d"), sym("pd")],
                                vec![
                                    sym("and"),
                                    vec![sym("f=="), sym("d"), sym("pd")],
                                    vec![sym("<"), sym("upk"), vec![sym("load"), sym("i64"), sym("pkp"), vec![sym("*"), sym("pu"), 24]]]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("pd")],
                                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, vec![sym("i64->f64"), sym("pu")]],
                                vec![sym("set!"), sym("j"), sym("par")]
                            ],
                            vec![sym("set!"), sym("go"), 0]
                        ]
                    ]
                ],
                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("d")],
                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, vec![sym("i64->f64"), sym("u")]],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_eb_cand_down",
            vec![
                vec![sym("cp"), sym("i64")],
                vec![sym("pkb"), sym("i64")],
                vec![sym("cn"), sym("i64")],
                vec![sym("j0"), sym("i64")],
                vec![sym("d"), sym("f64")],
                vec![sym("u"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("cp")]],
                    vec![sym("pkp"), sym("ptr"), vec![sym("i64->ptr"), sym("pkb")]],
                    vec![
                        sym("upk"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), sym("pkp"), vec![sym("*"), sym("u"), 24]]
                    ],
                    vec![sym("j"), sym("i64"), sym("j0")],
                    vec![sym("go"), sym("i64"), 1]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("go"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("l"), sym("i64"), vec![sym("+"), vec![sym("shl"), sym("j"), 1], 1]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("l"), sym("cn")],
                            vec![sym("set!"), sym("go"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("r"), sym("i64"), vec![sym("+"), sym("l"), 1]],
                                    vec![sym("bd"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("l"), 16, 0]],
                                    vec![
                                        sym("bu"),
                                        sym("i64"),
                                        vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("l"), 16, 8]]
                                    ],
                                    vec![
                                        sym("bpk"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), sym("pkp"), vec![sym("*"), sym("bu"), 24]]
                                    ],
                                    vec![sym("bi"), sym("i64"), sym("l")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("r"), sym("cn")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("rd"), sym("f64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("r"), 16, 0]],
                                            vec![
                                                sym("ru"),
                                                sym("i64"),
                                                vec![sym("f64->i64"), vec![sym("loadx"), sym("f64"), sym("p"), sym("r"), 16, 8]]
                                            ],
                                            vec![
                                                sym("rpk"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), sym("pkp"), vec![sym("*"), sym("ru"), 24]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("f<"), sym("rd"), sym("bd")],
                                                vec![sym("and"), vec![sym("f=="), sym("rd"), sym("bd")], vec![sym("<"), sym("rpk"), sym("bpk")]]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("bd"), sym("rd")],
                                                vec![sym("set!"), sym("bu"), sym("ru")],
                                                vec![sym("set!"), sym("bpk"), sym("rpk")],
                                                vec![sym("set!"), sym("bi"), sym("r")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("f<"), sym("bd"), sym("d")],
                                        vec![sym("and"), vec![sym("f=="), sym("bd"), sym("d")], vec![sym("<"), sym("bpk"), sym("upk")]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("bd")],
                                        vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, vec![sym("i64->f64"), sym("bu")]],
                                        vec![sym("set!"), sym("j"), sym("bi")]
                                    ],
                                    vec![sym("set!"), sym("go"), 0]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 0, sym("d")],
                vec![sym("storex"), sym("f64"), sym("p"), sym("j"), 16, 8, vec![sym("i64->f64"), sym("u")]],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Native zero-alloc layer-0 CSR beam driver for `ext-bytes-f32-beam-search` (reusing `rt_w1d_f32_dots`).
// local
fn xa_air_rt_w1d_ext_bytes_f32_beam_run() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_eb_beam_stamp",
            vec![
                vec![sym("nbrp"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("visp"), sym("i64")],
                vec![sym("idp"), sym("i64")],
                vec![sym("n"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("nbrp")]],
                    vec![sym("vp"), sym("ptr"), vec![sym("i64->ptr"), sym("visp")]],
                    vec![sym("ip"), sym("ptr"), vec![sym("i64->ptr"), sym("idp")]],
                    vec![sym("w"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("cnt")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("v"),
                                sym("i64"),
                                vec![sym("sext"), sym("i64"), vec![sym("loadx"), sym("i32"), sym("np"), sym("i"), 4, 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("v"), 0], vec![sym(">="), sym("v"), sym("n")]],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("wi"), sym("i64"), vec![sym("shr"), sym("v"), 6]],
                                vec![sym("bit"), sym("i64"), vec![sym("shl"), 1, vec![sym("and"), sym("v"), 63]]],
                                vec![sym("old"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("vp"), sym("wi"), 8, 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("old"), sym("bit")], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("storex"), sym("i64"), sym("vp"), sym("wi"), 8, 0, vec![sym("or"), sym("old"), sym("bit")]],
                                    vec![sym("storex"), sym("i32"), sym("ip"), sym("w"), 4, 0, vec![sym("trunc"), sym("i32"), sym("v")]],
                                    vec![sym("set!"), sym("w"), vec![sym("+"), sym("w"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("w")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_eb_beam_merge",
            vec![
                vec![sym("rp"), sym("i64")],
                vec![sym("cp"), sym("i64")],
                vec![sym("pkb"), sym("i64")],
                vec![sym("ef"), sym("i64")],
                vec![sym("ccap"), sym("i64")],
                vec![sym("rn0"), sym("i64")],
                vec![sym("cn0"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("idp"), sym("i64")],
                vec![sym("w"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("rn"), sym("i64"), sym("rn0")],
                    vec![sym("cn"), sym("i64"), sym("cn0")],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("w")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("dv"),
                                sym("f64"),
                                vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("bp")], sym("i"), 8, 0]
                            ],
                            vec![
                                sym("v"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("idp")], sym("i"), 4, 0]
                                ]
                            ],
                            vec![
                                sym("wd"),
                                sym("f64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("rn"), 0],
                                    vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("rp")], 0],
                                    vec![sym("f"), 1.0e+300]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("f=="), sym("dv"), sym("dv")],
                                vec![sym("or"), vec![sym("<"), sym("rn"), sym("ef")], vec![sym("f<="), sym("dv"), sym("wd")]]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("cn"), sym("ccap")],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_w1d_eb_cand_up", sym("cp"), sym("pkb"), sym("cn"), sym("dv"), sym("v")],
                                        vec![sym("set!"), sym("cn"), vec![sym("+"), sym("cn"), 1]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("rn"), sym("ef")],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_w1d_eb_res_up", sym("rp"), sym("pkb"), sym("rn"), sym("dv"), sym("v")],
                                        vec![sym("set!"), sym("rn"), vec![sym("+"), sym("rn"), 1]]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("wu"),
                                                sym("i64"),
                                                vec![sym("f64->i64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("rp")], 8]]
                                            ],
                                            vec![
                                                sym("wpk"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkb")], vec![sym("*"), sym("wu"), 24]]
                                            ],
                                            vec![
                                                sym("vpk"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pkb")], vec![sym("*"), sym("v"), 24]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("f<"), sym("dv"), sym("wd")],
                                                vec![sym("and"), vec![sym("f=="), sym("dv"), sym("wd")], vec![sym("<"), sym("vpk"), sym("wpk")]]
                                            ],
                                            vec![
                                                sym("call-void"),
                                                "rt_w1d_eb_res_down",
                                                sym("rp"),
                                                sym("pkb"),
                                                sym("rn"),
                                                0,
                                                sym("dv"),
                                                sym("v")
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), vec![sym("or"), vec![sym("shl"), sym("rn"), 32], sym("cn")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_eb_beam_run",
            vec![
                vec![sym("wq"), sym("i64")],
                vec![sym("base"), sym("i64")],
                vec![sym("wm"), sym("i64")],
                vec![sym("ws"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]],
                    vec![sym("ids"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 2048]]],
                    vec![sym("ma"), sym("i64"), vec![sym("+"), sym("wm"), 11]],
                    vec![sym("sa"), sym("i64"), vec![sym("+"), sym("ws"), 11]],
                    vec![
                        sym("vecb"),
                        sym("i64"),
                        vec![sym("+"), sym("base"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ma")], 0]]
                    ],
                    vec![sym("dim"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ma")], 8]],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ma")], 16]],
                    vec![
                        sym("opos"),
                        sym("i64"),
                        vec![sym("+"), sym("base"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ma")], 24]]
                    ],
                    vec![
                        sym("npos"),
                        sym("i64"),
                        vec![sym("+"), sym("base"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ma")], 32]]
                    ],
                    vec![sym("e0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ma")], 40]],
                    vec![
                        sym("pkb"),
                        sym("i64"),
                        vec![sym("+"), sym("base"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ma")], 48]]
                    ],
                    vec![sym("su"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ma")], 56]],
                    vec![sym("ef"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ma")], 64]],
                    vec![
                        sym("ccap"),
                        sym("i64"),
                        vec![sym("f64->i64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("sa")], 16]]
                    ],
                    vec![sym("rp"), sym("i64"), vec![sym("+"), sym("sa"), 32]],
                    vec![sym("cp"), sym("i64"), vec![sym("+"), sym("rp"), vec![sym("shl"), sym("ef"), 4]]],
                    vec![sym("vp"), sym("i64"), vec![sym("+"), sym("cp"), vec![sym("shl"), sym("ccap"), 4]]],
                    vec![sym("vw"), sym("i64"), vec![sym("shr"), vec![sym("+"), sym("n"), 63], 6]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                    vec![sym("z"), sym("i64"), 0],
                    vec![sym("rn"), sym("i64"), 1],
                    vec![sym("cn"), sym("i64"), 1],
                    vec![sym("go"), sym("i64"), 1]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        vec![sym("+"), 1, vec![sym("+"), sym("vw"), vec![sym("+"), vec![sym("shr"), sym("dim"), 4], 1]]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("z"), sym("vw")],
                    vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("vp")], sym("z"), 8, 0, 0],
                    vec![sym("set!"), sym("z"), vec![sym("+"), sym("z"), 1]]
                ],
                vec![
                    sym("storex"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("vp")],
                    vec![sym("shr"), sym("su"), 6],
                    8,
                    0,
                    vec![sym("shl"), 1, vec![sym("and"), sym("su"), 63]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("ids")],
                    0,
                    vec![sym("trunc"), sym("i32"), sym("su")]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_f32_dots",
                    vec![sym("+"), sym("wq"), 11],
                    sym("vecb"),
                    sym("dim"),
                    sym("dim"),
                    sym("ids"),
                    0,
                    1,
                    sym("buf")
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("sd"), sym("f64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("buf")], 0]]],
                    vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("rp")], 0, sym("sd")],
                    vec![
                        sym("store"),
                        sym("f64"),
                        vec![sym("i64->ptr"), sym("rp")],
                        8,
                        vec![sym("i64->f64"), sym("su")]
                    ],
                    vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("cp")], 0, sym("sd")],
                    vec![
                        sym("store"),
                        sym("f64"),
                        vec![sym("i64->ptr"), sym("cp")],
                        8,
                        vec![sym("i64->f64"), sym("su")]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("!="), sym("go"), 0], vec![sym(">"), sym("cn"), 0]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cd"), sym("f64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("cp")], 0]],
                            vec![
                                sym("cu"),
                                sym("i64"),
                                vec![sym("f64->i64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("cp")], 8]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">="), sym("rn"), sym("ef")],
                                vec![sym("f>"), sym("cd"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("rp")], 0]]
                            ],
                            vec![sym("set!"), sym("go"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("cn"), vec![sym("-"), sym("cn"), 1]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("cn"), 0],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_eb_cand_down",
                                        sym("cp"),
                                        sym("pkb"),
                                        sym("cn"),
                                        0,
                                        vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("cp")], sym("cn"), 16, 0],
                                        vec![
                                            sym("f64->i64"),
                                            vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("cp")], sym("cn"), 16, 8]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("o0"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("opos")], sym("cu"), 4, 0]
                                            ]
                                        ],
                                        vec![
                                            sym("o1"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![
                                                    sym("loadx"),
                                                    sym("i32"),
                                                    vec![sym("i64->ptr"), sym("opos")],
                                                    vec![sym("+"), sym("cu"), 1],
                                                    4,
                                                    0
                                                ]
                                            ]
                                        ],
                                        vec![sym("pos"), sym("i64"), sym("o0")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym(">"), sym("o0"), sym("o1")], vec![sym(">"), sym("o1"), sym("e0")]],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("pos"), sym("o1")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("rem"), sym("i64"), vec![sym("-"), sym("o1"), sym("pos")]],
                                                vec![sym("ck"), sym("i64"), vec![sym("select"), vec![sym(">"), sym("rem"), 512], 512, sym("rem")]],
                                                vec![
                                                    sym("w"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_w1d_eb_beam_stamp",
                                                        vec![sym("+"), sym("npos"), vec![sym("shl"), sym("pos"), 2]],
                                                        sym("ck"),
                                                        sym("vp"),
                                                        sym("ids"),
                                                        sym("n")
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), sym("w"), 0],
                                                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("sb"), 2],
                                                vec![
                                                    sym("call-void"),
                                                    "rt_w1d_sb_charge",
                                                    vec![sym("+"), 1, vec![sym("*"), sym("ck"), vec![sym("+"), vec![sym("shr"), sym("dim"), 4], 1]]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("w"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("rc"), sym("i64"), 0]],
                                                    vec![
                                                        sym("call-void"),
                                                        "rt_w1d_f32_dots",
                                                        vec![sym("+"), sym("wq"), 11],
                                                        sym("vecb"),
                                                        sym("dim"),
                                                        sym("dim"),
                                                        sym("ids"),
                                                        0,
                                                        sym("w"),
                                                        sym("buf")
                                                    ],
                                                    vec![
                                                        sym("set!"),
                                                        sym("rc"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_w1d_eb_beam_merge",
                                                            sym("rp"),
                                                            sym("cp"),
                                                            sym("pkb"),
                                                            sym("ef"),
                                                            sym("ccap"),
                                                            sym("rn"),
                                                            sym("cn"),
                                                            sym("buf"),
                                                            sym("ids"),
                                                            sym("w")
                                                        ]
                                                    ],
                                                    vec![sym("set!"), sym("rn"), vec![sym("shr"), sym("rc"), 32]],
                                                    vec![sym("set!"), sym("cn"), vec![sym("and"), sym("rc"), 4294967295]]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 512]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("-"), sym("rn"), 1]]],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("m"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("td"), sym("f64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("rp")], 0]],
                                vec![sym("tu"), sym("f64"), vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), sym("rp")], 8]],
                                vec![
                                    sym("md"),
                                    sym("f64"),
                                    vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("rp")], sym("m"), 16, 0]
                                ],
                                vec![
                                    sym("mu"),
                                    sym("i64"),
                                    vec![
                                        sym("f64->i64"),
                                        vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), sym("rp")], sym("m"), 16, 8]
                                    ]
                                ]
                            ],
                            vec![sym("storex"), sym("f64"), vec![sym("i64->ptr"), sym("rp")], sym("m"), 16, 0, sym("td")],
                            vec![sym("storex"), sym("f64"), vec![sym("i64->ptr"), sym("rp")], sym("m"), 16, 8, sym("tu")],
                            vec![
                                sym("call-void"),
                                "rt_w1d_eb_res_down",
                                sym("rp"),
                                sym("pkb"),
                                sym("m"),
                                0,
                                sym("md"),
                                sym("mu")
                            ]
                        ],
                        vec![sym("set!"), sym("m"), vec![sym("-"), sym("m"), 1]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("f64"),
                    vec![sym("i64->ptr"), sym("sa")],
                    0,
                    vec![sym("i64->f64"), sym("rn")]
                ],
                vec![sym("store"), sym("f64"), vec![sym("i64->ptr"), sym("sa")], 8, vec![sym("f"), 0.0]],
                vec![sym("ret"), 1]
            ]
        ]
    ]
}

/// Complete routine list merged into `xa-air-rt-w1d-routines`.
pub fn xa_air_rt_w1d_siv_routines() -> Val {
    xa_air_rt_flatten_data(
        vec![
            xa_air_rt_w1d_siv_core(),
            xa_air_rt_w1d_siv_drivers(),
            xa_air_rt_w1d_sslot_core(),
            xa_air_rt_w1d_sslot_read(),
            xa_air_rt_w1d_sslot_hmac_core(),
            xa_air_rt_w1d_sslot_builtins(),
            xa_air_rt_w1d_sslot_gcm_sync(),
            xa_air_rt_w1d_sslot_gcm_cache(),
            xa_air_rt_w1d_sslot_gcm_acq(),
            xa_air_rt_w1d_sslot_aead(),
            xa_air_rt_w1d_sslot_aead_into(),
            xa_air_rt_w1d_sslot_tls13_core(),
            xa_air_rt_w1d_sslot_tls13_ops(),
            xa_air_rt_w1d_sslot_kdf(),
            xa_air_rt_w1d_keccak_avx512(),
            xa_air_rt_w1d_ext_bytes_core(),
            xa_air_rt_w1d_ext_bytes_ops(),
            xa_air_rt_w1d_ext_bytes_ops_b(),
            xa_air_rt_w1d_ext_bytes_f32_dot_simd(),
            xa_air_rt_w1d_ext_bytes_f32_l2_simd(),
            xa_air_rt_w1d_ext_bytes_f32_api(),
            xa_air_rt_w1d_ext_bytes_f32_batch_api(),
            xa_air_rt_w1d_f32_dots_seq_x64(),
            xa_air_rt_w1d_ext_bytes_f32_certify_sc(),
            xa_air_rt_w1d_ext_bytes_f32_certify_simd(),
            xa_air_rt_w1d_ext_bytes_f32_certify_api(),
            xa_air_rt_w1d_ext_bytes_f32_beam_heaps(),
            xa_air_rt_w1d_ext_bytes_f32_beam_run(),
            xa_air_rt_w1d_ext_bytes_f32_beam_api(),
            xa_air_rt_w1d_ext_bytes_prescan()
        ],
        None
    )
}

