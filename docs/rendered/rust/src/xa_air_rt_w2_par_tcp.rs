// [Alien pure view (rust) | 28 fns, 0 structs | 0 effectful]

/// Part 1 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_zero_qwords .. rt_w2p_xf_blk_release (5 routines).
// local
fn xa_air_rt_w2p_xfer_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_zero_qwords",
            vec![vec![sym("base"), sym("i64")], vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("i64"), sym("base")],
                    vec![sym("e"), sym("i64"), vec![sym("+"), sym("base"), sym("nbytes")]]
                ],
                vec![
                    sym("impl"),
                    vec![
                        sym("x86-64"),
                        vec![
                            sym("let"),
                            vec![vec![sym("z"), vec![sym("vec"), sym("i64"), 2], vec![sym("vzero"), vec![sym("vec"), sym("i64"), 2]]]],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("p"), sym("e")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]],
                                    vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("pp"), 0, sym("z")],
                                    vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("pp"), 16, sym("z")],
                                    vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("pp"), 32, sym("z")],
                                    vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("pp"), 48, sym("z")]
                                ],
                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 64]]
                            ]
                        ]
                    ],
                    vec![
                        sym("aarch64"),
                        vec![
                            sym("let"),
                            vec![vec![sym("z"), vec![sym("vec"), sym("i64"), 2], vec![sym("vzero"), vec![sym("vec"), sym("i64"), 2]]]],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("p"), sym("e")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]],
                                    vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("pp"), 0, sym("z")],
                                    vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("pp"), 16, sym("z")],
                                    vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("pp"), 32, sym("z")],
                                    vec![sym("vstore"), vec![sym("vec"), sym("i64"), 2], sym("pp"), 48, sym("z")]
                                ],
                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 64]]
                            ]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("p"), sym("e")],
                            vec![
                                sym("let"),
                                vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]],
                                vec![sym("store"), sym("i64"), sym("pp"), 0, 0],
                                vec![sym("store"), sym("i64"), sym("pp"), 8, 0],
                                vec![sym("store"), sym("i64"), sym("pp"), 16, 0],
                                vec![sym("store"), sym("i64"), sym("pp"), 24, 0],
                                vec![sym("store"), sym("i64"), sym("pp"), 32, 0],
                                vec![sym("store"), sym("i64"), sym("pp"), 40, 0],
                                vec![sym("store"), sym("i64"), sym("pp"), 48, 0],
                                vec![sym("store"), sym("i64"), sym("pp"), 56, 0]
                            ],
                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 64]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_fields",
            vec![vec![sym("obj"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]],
                    vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                    vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                    vec![sym("fs"), sym("i64"), 0],
                    vec![sym("fe"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sub"), 8],
                    vec![sym("progn"), vec![sym("set!"), sym("fs"), 8], vec![sym("set!"), sym("fe"), 24]],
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
                        vec![sym("progn"), vec![sym("set!"), sym("fs"), 8], vec![sym("set!"), sym("fe"), 16]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 32],
                            vec![sym("progn"), vec![sym("set!"), sym("fs"), 32], vec![sym("set!"), sym("fe"), sym("totb")]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 104],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("fs"), 16],
                                    vec![
                                        sym("set!"),
                                        sym("fe"),
                                        vec![
                                            sym("+"),
                                            16,
                                            vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8], 3]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 168],
                                    vec![sym("progn"), vec![sym("set!"), sym("fs"), 16], vec![sym("set!"), sym("fe"), 24]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sub"), 232],
                                        vec![sym("progn"), vec![sym("set!"), sym("fs"), 16], vec![sym("set!"), sym("fe"), sym("totb")]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("u>"), sym("fe"), sym("totb")], vec![sym("set!"), sym("fe"), sym("totb")]],
                vec![sym("ret"), sym("fs"), sym("fe")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_blk_cls",
            vec![vec![sym("bytes"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), sym("bytes"), 65536], vec![sym("ret"), 0]],
            vec![sym("if"), vec![sym("=="), sym("bytes"), 262144], vec![sym("ret"), 1]],
            vec![sym("if"), vec![sym("=="), sym("bytes"), 1048576], vec![sym("ret"), 2]],
            vec![sym("if"), vec![sym("=="), sym("bytes"), 4194304], vec![sym("ret"), 3]],
            vec![sym("if"), vec![sym("=="), sym("bytes"), 16777216], vec![sym("ret"), 4]],
            vec![sym("ret"), -1]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_blk_get",
            vec![vec![sym("bytes"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cls"), sym("i64"), vec![sym("call"), "rt_w2p_xf_blk_cls", sym("bytes")]]],
                vec![sym("if"), vec![sym("<"), sym("cls"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "rt_xf_blk_lock"]],
                        vec![sym("lkp"), sym("ptr"), vec![sym("i64->ptr"), sym("lk")]],
                        vec![sym("off"), sym("i64"), vec![sym("shl"), sym("cls"), 3]],
                        vec![
                            sym("hd_a"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_xf_blk_head"], sym("off")]]
                        ],
                        vec![
                            sym("cnt_a"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_xf_blk_cnt"], sym("off")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("lkp"), 0, 1], 0],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), sym("hd_a"), 0]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("b"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("hd_a"),
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 0]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("cnt_a"),
                                    0,
                                    vec![sym("-"), vec![sym("load"), sym("i64"), sym("cnt_a"), 0], 1]
                                ]
                            ]
                        ],
                        vec![sym("store-rel"), sym("i64"), sym("lkp"), 0, 0],
                        vec![sym("ret"), sym("b")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_blk_cap4m",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 24]],
                vec![sym("portable"), vec![sym("ret"), 8]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_blk_release",
            vec![vec![sym("m"), sym("i64")], vec![sym("bytes"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("cls"), sym("i64"), vec![sym("call"), "rt_w2p_xf_blk_cls", sym("bytes")]]],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("cls"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cap"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("cls"), 0],
                                    32,
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("cls"), 3],
                                        vec![sym("call"), "rt_w2p_xf_blk_cap4m"],
                                        vec![sym("if"), vec![sym("=="), sym("cls"), 4], 4, 16]
                                    ]
                                ]
                            ],
                            vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "rt_xf_blk_lock"]],
                            vec![sym("lkp"), sym("ptr"), vec![sym("i64->ptr"), sym("lk")]],
                            vec![sym("off"), sym("i64"), vec![sym("shl"), sym("cls"), 3]],
                            vec![
                                sym("hd_a"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_xf_blk_head"], sym("off")]]
                            ],
                            vec![
                                sym("cnt_a"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("sym-addr"), "rt_xf_blk_cnt"], sym("off")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("lkp"), 0, 1], 0],
                            vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), sym("cnt_a"), 0]]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("cnt"), sym("cap")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("m")],
                                        0,
                                        vec![sym("load"), sym("i64"), sym("hd_a"), 0]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("hd_a"), 0, sym("m")],
                                    vec![sym("store"), sym("i64"), sym("cnt_a"), 0, vec![sym("+"), sym("cnt"), 1]],
                                    vec![sym("store-rel"), sym("i64"), sym("lkp"), 0, 0],
                                    vec![sym("ret")]
                                ]
                            ]
                        ],
                        vec![sym("store-rel"), sym("i64"), sym("lkp"), 0, 0]
                    ]
                ]
            ],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("m"), sym("bytes")]],
                vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]]
            ]
        ]
    ]
}

/// Part 2 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_xf_reserve .. rt_w2p_xf_addref (3 routines).
// local
fn xa_air_rt_w2p_xfer_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_xf_reserve",
            vec![vec![sym("st"), sym("i64")], vec![sym("need"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("used"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 16]],
                    vec![sym("total"), sym("i64"), vec![sym("+"), sym("used"), sym("need")]],
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("total"), sym("used")],
                        vec![
                            sym("u>"),
                            vec![sym("+"), sym("total"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 112]],
                            536870912
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48, 3],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("if"), vec![sym("u<="), vec![sym("+"), sym("total"), 48], sym("cap")], vec![sym("ret"), 1]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ncap0"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("total"), 4143], -4096]],
                        vec![
                            sym("grown"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("cap"), 16777216],
                                vec![sym("shl"), sym("cap"), 2],
                                vec![sym("shl"), sym("cap"), 1]
                            ]
                        ],
                        vec![
                            sym("ncap1"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u>"), sym("grown"), 65536], sym("grown"), 65536]
                        ],
                        vec![
                            sym("ncap2"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u>"), sym("ncap1"), 536875008], 536875008, sym("ncap1")]
                        ],
                        vec![
                            sym("ncap"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("u>"), sym("ncap2"), sym("ncap0")], sym("ncap2"), sym("ncap0")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("ncap"), 16777216],
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("ncap"), 65536],
                            vec![sym("set!"), sym("ncap"), 65536],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("ncap"), 262144],
                                vec![sym("set!"), sym("ncap"), 262144],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("ncap"), 1048576],
                                    vec![sym("set!"), sym("ncap"), 1048576],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<="), sym("ncap"), 4194304],
                                        vec![sym("set!"), sym("ncap"), 4194304],
                                        vec![sym("set!"), sym("ncap"), 16777216]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nb0"), sym("i64"), vec![sym("call"), "rt_w2p_xf_blk_get", sym("ncap")]],
                            vec![
                                sym("nb"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("nb0"), 0],
                                    sym("nb0"),
                                    vec![sym("sys"), sym("mmap"), 0, sym("ncap"), 3, 34, -1, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("nb"), 0], vec![sym("u>"), sym("nb"), -4096]],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48, 2],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), sym("nb")],
                            vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0]],
                            vec![sym("+"), sym("used"), 48]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 56], 0],
                            vec![
                                sym("call-void"),
                                "rt_w2p_xf_blk_release",
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0],
                                sym("cap")
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0, sym("nb")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 8, sym("ncap")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 56, 1],
                        vec![sym("ret"), 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_htgrow",
            vec![vec![sym("st"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("stp"), sym("ptr"), vec![sym("i64->ptr"), sym("st")]],
                    vec![sym("ht"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp"), 24]],
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp"), 32]],
                    vec![
                        sym("old_vals"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("ht"), vec![sym("shl"), sym("cap"), 3]]]
                    ],
                    vec![sym("old_keys"), sym("ptr"), vec![sym("i64->ptr"), sym("ht")]],
                    vec![sym("ncap"), sym("i64"), 0],
                    vec![sym("nt"), sym("i64"), 0],
                    vec![sym("nt_mmap"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cap"), 32],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("ncap"), 512],
                        vec![sym("set!"), sym("nt"), vec![sym("load"), sym("i64"), sym("stp"), 104]],
                        vec![sym("call-void"), "rt_w2p_zero_qwords", sym("nt"), 4096]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ncap0"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), vec![sym("shl"), sym("cap"), 2], 4096],
                                    vec![sym("shl"), sym("cap"), 2],
                                    4096
                                ]
                            ],
                            vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("ncap0"), 4]],
                            vec![sym("kbytes"), sym("i64"), vec![sym("shl"), sym("ncap0"), 3]],
                            vec![sym("nt0"), sym("i64"), vec![sym("call"), "rt_w2p_xf_blk_get", sym("nbytes")]],
                            vec![
                                sym("nt1"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("nt0"), 0],
                                    sym("nt0"),
                                    vec![sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, 34, -1, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("nt1"), 0], vec![sym("u>"), sym("nt1"), -4096]],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48, 2],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("nt0"), 0],
                            vec![sym("call-void"), "rt_w2p_zero_qwords", sym("nt1"), sym("kbytes")],
                            vec![
                                sym("let"),
                                vec![vec![sym("poff"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("u<"), sym("poff"), sym("kbytes")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("nt1"), sym("poff")]], 0, 0],
                                    vec![sym("set!"), sym("poff"), vec![sym("+"), sym("poff"), 4096]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("ncap"), sym("ncap0")],
                        vec![sym("set!"), sym("nt"), sym("nt1")],
                        vec![sym("set!"), sym("nt_mmap"), 1]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("mask"), sym("i64"), vec![sym("-"), sym("ncap"), 1]],
                        vec![sym("new_keys"), sym("ptr"), vec![sym("i64->ptr"), sym("nt")]],
                        vec![
                            sym("new_vals"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("nt"), vec![sym("shl"), sym("ncap"), 3]]]
                        ],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("cap")],
                        vec![
                            sym("let"),
                            vec![vec![sym("k"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("old_keys"), sym("i"), 8, 0]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("k"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("j"),
                                            sym("i64"),
                                            vec![
                                                sym("and"),
                                                vec![sym("shr"), vec![sym("*"), vec![sym("shr"), sym("k"), 3], -7046029254386353131], 32],
                                                sym("mask")
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("!="), vec![sym("loadx"), sym("i64"), sym("new_keys"), sym("j"), 8, 0], 0],
                                        vec![sym("set!"), sym("j"), vec![sym("and"), vec![sym("+"), sym("j"), 1], sym("mask")]]
                                    ],
                                    vec![sym("storex"), sym("i64"), sym("new_keys"), sym("j"), 8, 0, sym("k")],
                                    vec![
                                        sym("storex"),
                                        sym("i64"),
                                        sym("new_vals"),
                                        sym("j"),
                                        8,
                                        0,
                                        vec![sym("loadx"), sym("i64"), sym("old_vals"), sym("i"), 8, 0]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 64], 0],
                    vec![sym("call-void"), "rt_w2p_xf_blk_release", sym("ht"), vec![sym("shl"), sym("cap"), 4]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("stp2"), sym("ptr"), vec![sym("i64->ptr"), sym("st")]]],
                    vec![sym("store"), sym("i64"), sym("stp2"), 24, sym("nt")],
                    vec![sym("store"), sym("i64"), sym("stp2"), 32, sym("ncap")],
                    vec![sym("store"), sym("i64"), sym("stp2"), 64, sym("nt_mmap")],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_addref",
            vec![vec![sym("st"), sym("i64")], vec![sym("r"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 88]],
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 80]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("n"), sym("cap")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ncap"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), vec![sym("shl"), sym("cap"), 1], 512],
                                    vec![sym("shl"), sym("cap"), 1],
                                    512
                                ]
                            ],
                            vec![
                                sym("nr"),
                                sym("i64"),
                                vec![sym("sys"), sym("mmap"), 0, vec![sym("shl"), sym("ncap"), 3], 3, 34, -1, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("nr"), 0], vec![sym("u>"), sym("nr"), -4096]],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48, 2],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), sym("nr")],
                            vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 72]],
                            vec![sym("shl"), sym("n"), 3]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 96], 0],
                            vec![
                                sym("sys-void"),
                                sym("munmap"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 72],
                                vec![sym("shl"), sym("cap"), 3]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 72, sym("nr")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 80, sym("ncap")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 96, 1]
                    ]
                ],
                vec![
                    sym("storex"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 72]],
                    sym("n"),
                    8,
                    0,
                    sym("r")
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 88, vec![sym("+"), sym("n"), 1]],
                vec![sym("ret"), 1]
            ]
        ]
    ]
}

/// Shared references, leaf snapshots and the packing slow path.
// local
fn xa_air_rt_w2p_xfer_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_xf_release_refs",
            vec![vec![sym("refs"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("e"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("refs")], sym("i"), 8, 0]
                            ],
                            vec![sym("k"), sym("i64"), vec![sym("and"), sym("e"), 7]],
                            vec![sym("p"), sym("i64"), vec![sym("-"), sym("e"), sym("k")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("k"), 1], vec![sym("=="), sym("k"), 3]],
                            vec![sym("call-void"), "rt_w2p_sbin_drop", sym("p")],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("k"), 2],
                                vec![sym("call-void"), "rt_w2p_fut_release_blk", sym("p")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_map_bytes",
            vec![vec![sym("need"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("bytes"), sym("i64"), 65536]],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("u<"), sym("bytes"), sym("need")],
                        vec![sym("u<"), sym("bytes"), 16777216]
                    ],
                    vec![sym("set!"), sym("bytes"), vec![sym("shl"), sym("bytes"), 2]]
                ],
                vec![sym("if"), vec![sym("u>="), sym("bytes"), sym("need")], vec![sym("ret"), sym("bytes")]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("mask"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16383, 4095]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("and"), vec![sym("+"), sym("need"), sym("mask")], vec![sym("xor"), sym("mask"), -1]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_leaf_snapshot",
            vec![vec![sym("st"), sym("i64")], vec![sym("obj"), sym("i64")], vec![sym("hdr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                    vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("totb"), 1048576],
                        vec![sym("u>"), sym("totb"), 536870912],
                        vec![sym("=="), sym("sb"), 1],
                        vec![sym("=="), sym("sb"), 2],
                        vec![
                            sym("not"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("sub"), 16],
                                vec![sym("=="), sym("sub"), 56],
                                vec![sym("=="), sym("sub"), 88],
                                vec![sym("=="), sym("sub"), 136],
                                vec![sym("=="), sym("sub"), 184],
                                vec![sym("=="), sym("sub"), 248]
                            ]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("st")]],
                        vec![
                            sym("total"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("load"), sym("i64"), sym("sp"), 112], sym("totb")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("u>"),
                            vec![sym("+"), sym("total"), vec![sym("load"), sym("i64"), sym("sp"), 16]],
                            536870912
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("bytes"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1s_slab_leaf_bytes", vec![sym("+"), sym("totb"), 24]]
                            ],
                            vec![sym("cached"), sym("i64"), vec![sym("call"), "rt_w1s_slab_pool_get", sym("bytes")]],
                            vec![
                                sym("m"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("cached"), 0],
                                    sym("cached"),
                                    vec![sym("sys"), sym("mmap"), 0, sym("bytes"), 3, 34, -1, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w1s_slab_pool_drain"],
                                vec![sym("set!"), sym("m"), vec![sym("sys"), sym("mmap"), 0, sym("bytes"), 3, 34, -1, 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("m")]]],
                            vec![sym("store"), sym("i64"), sym("mp"), 0, sym("bytes")],
                            vec![sym("store"), sym("i64"), sym("mp"), 8, 1],
                            vec![sym("store"), sym("i64"), sym("mp"), 16, vec![sym("or"), sym("hdr"), 4]],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 24]],
                                vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 8]],
                                vec![sym("-"), sym("totb"), 8]
                            ],
                            vec![sym("store"), sym("i64"), sym("mp"), vec![sym("+"), sym("totb"), 16], 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 112, sym("total")],
                            vec![sym("ret"), sym("m")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_leaf_valid",
            vec![vec![sym("obj"), sym("i64")], vec![sym("hdr"), sym("i64")]],
            sym("->"),
            vec![sym("b1")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("and"), sym("obj"), 4095], 16],
                    vec![
                        sym("u<"),
                        vec![sym("-"), sym("obj"), vec![sym("tc-load"), sym("nursery-start")]],
                        vec![sym("-"), vec![sym("hp-get")], vec![sym("tc-load"), sym("nursery-start")]]
                    ],
                    vec![
                        sym("u<"),
                        vec![sym("-"), sym("obj"), vec![sym("tc-load"), sym("old-start")]],
                        vec![sym("-"), vec![sym("tc-load"), sym("old-bump")], vec![sym("tc-load"), sym("old-start")]]
                    ]
                ],
                vec![sym("ret"), vec![sym("=="), 0, 1]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("got"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], -16]],
                    vec![sym("need"), sym("i64"), vec![sym("+"), vec![sym("shr"), sym("hdr"), 8], 24]],
                    vec![
                        sym("mask"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16383, 4095]
                    ],
                    vec![
                        sym("pg_bytes"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("+"), sym("need"), sym("mask")], vec![sym("xor"), sym("mask"), -1]]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("got"), sym("pg_bytes")],
                        vec![sym("=="), sym("got"), vec![sym("call"), "rt_w1s_slab_leaf_bytes", sym("need")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_val_slow",
            vec![vec![sym("st"), sym("i64")], vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("tg"), 0],
                        vec![sym("=="), sym("tg"), 7],
                        vec![sym("=="), sym("tg"), 3]
                    ],
                    vec![sym("ret"), sym("w")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), sym("tg")]],
                        vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]],
                        vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                        vec![sym("is_leaf"), sym("b1"), vec![sym("!="), vec![sym("and"), sym("hdr"), 4], 0]],
                        vec![
                            sym("is_sbin"),
                            sym("b1"),
                            vec![
                                sym("or"),
                                sym("is_leaf"),
                                vec![sym("and"), vec![sym("=="), sym("tg"), 2], vec![sym("=="), sym("sub"), 144]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            sym("is_leaf"),
                            vec![sym("not"), vec![sym("call"), "rt_w2p_xf_leaf_valid", sym("obj"), sym("hdr")]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48, 4],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sub"), 40],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48, 1],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("sub"), 64],
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8], 7]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48, 1],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("not"), sym("is_sbin")],
                            vec![sym("!="), vec![sym("and"), sym("hdr"), 1799], 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48, 4],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("stp"), sym("ptr"), vec![sym("i64->ptr"), sym("st")]],
                                vec![sym("ht"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp"), 24]],
                                vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp"), 32]],
                                vec![sym("keys"), sym("ptr"), vec![sym("i64->ptr"), sym("ht")]],
                                vec![
                                    sym("vals"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("ht"), vec![sym("shl"), sym("cap"), 3]]]
                                ],
                                vec![sym("mask"), sym("i64"), vec![sym("-"), sym("cap"), 1]],
                                vec![
                                    sym("j"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("shr"), vec![sym("*"), vec![sym("shr"), sym("obj"), 3], -7046029254386353131], 32],
                                        sym("mask")
                                    ]
                                ],
                                vec![sym("k"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("and"), vec![sym("!="), sym("k"), 0], vec![sym("!="), sym("k"), sym("obj")]],
                                vec![sym("set!"), sym("j"), vec![sym("and"), vec![sym("+"), sym("j"), 1], sym("mask")]],
                                vec![sym("set!"), sym("k"), vec![sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("k"), sym("obj")],
                                vec![sym("ret"), vec![sym("loadx"), sym("i64"), sym("vals"), sym("j"), 8, 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("u<="),
                                    vec![sym("shl"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("stp"), 40], 1], 1],
                                    sym("cap")
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                                        vec![
                                            sym("snap"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("and"), vec![sym("not"), sym("is_sbin")], vec![sym("u>="), sym("totb"), 1048576]],
                                                vec![sym("call"), "rt_w2p_xf_leaf_snapshot", sym("st"), sym("obj"), sym("hdr")],
                                                0
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), sym("is_sbin"), vec![sym("!="), sym("snap"), 0]],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("m"),
                                                    sym("i64"),
                                                    vec![sym("if"), sym("is_sbin"), vec![sym("-"), sym("obj"), 16], sym("snap")]
                                                ],
                                                vec![sym("xw"), sym("i64"), vec![sym("or"), vec![sym("+"), sym("m"), 16], sym("tg")]],
                                                vec![
                                                    sym("rk"),
                                                    sym("i64"),
                                                    vec![sym("if"), vec![sym("and"), sym("is_sbin"), vec![sym("not"), sym("is_leaf")]], 1, 3]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                sym("is_leaf"),
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("st")],
                                                    112,
                                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 112], sym("totb")]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("=="),
                                                    vec![sym("call"), "rt_w2p_xf_addref", sym("st"), vec![sym("or"), sym("m"), sym("rk")]],
                                                    0
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("snap"), 0],
                                                        vec![sym("call-void"), "rt_w2p_sbin_drop", sym("snap")]
                                                    ],
                                                    vec![sym("ret"), 0]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                sym("is_sbin"),
                                                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, 1]
                                            ],
                                            vec![sym("storex"), sym("i64"), sym("keys"), sym("j"), 8, 0, sym("obj")],
                                            vec![sym("storex"), sym("i64"), sym("vals"), sym("j"), 8, 0, sym("xw")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("st")],
                                                40,
                                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 40], 1]
                                            ],
                                            vec![sym("ret"), sym("xw")]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), sym("totb"), 16],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48, 4],
                                            vec![sym("ret"), 0]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("call"), "rt_w2p_xf_reserve", sym("st"), sym("totb")], 0],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("stp2"), sym("ptr"), vec![sym("i64->ptr"), sym("st")]],
                                            vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp2"), 16]],
                                            vec![
                                                sym("ref"),
                                                sym("i64"),
                                                vec![sym("or"), vec![sym("or"), sym("off"), sym("tg")], -9223372036854775808]
                                            ]
                                        ],
                                        vec![
                                            sym("memcpy"),
                                            vec![
                                                sym("i64->ptr"),
                                                vec![sym("+"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("stp2"), 0], 48], sym("off")]
                                            ],
                                            vec![sym("i64->ptr"), sym("obj")],
                                            sym("totb")
                                        ],
                                        vec![sym("store"), sym("i64"), sym("stp2"), 16, vec![sym("+"), sym("off"), sym("totb")]],
                                        vec![sym("storex"), sym("i64"), sym("keys"), sym("j"), 8, 0, sym("obj")],
                                        vec![sym("storex"), sym("i64"), sym("vals"), sym("j"), 8, 0, sym("ref")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("stp2"),
                                            40,
                                            vec![sym("+"), vec![sym("load"), sym("i64"), sym("stp2"), 40], 1]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sub"), 176],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("pend"),
                                                        sym("i64"),
                                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 16]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("!="), sym("pend"), 0],
                                                        vec![sym("!="), sym("pend"), 1],
                                                        vec![sym("!="), sym("pend"), 2]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("=="),
                                                                vec![sym("call"), "rt_w2p_xf_addref", sym("st"), vec![sym("or"), sym("pend"), 2]],
                                                                0
                                                            ],
                                                            vec![sym("ret"), 0]
                                                        ],
                                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pend"), 64]], 0, 1],
                                                        vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pend"), 56]], 0, 1]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("ret"), sym("ref")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("call"), "rt_w2p_xf_htgrow", sym("st")], 0],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ]
    ]
}

/// Return the small-object packing fast path separately to keep the routine bundles bounded.
// local
fn xa_air_rt_w2p_xfer_fast_value() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_xf_val",
            vec![vec![sym("st"), sym("i64")], vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), vec![sym("and"), sym("w"), 7], 0],
                    vec![sym("=="), vec![sym("and"), sym("w"), 3], 3]
                ],
                vec![sym("ret"), sym("w")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("and"), sym("w"), -8]],
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]],
                    vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("sub"), 40],
                        vec![sym("=="), sym("sub"), 64],
                        vec![sym("=="), sym("sub"), 144],
                        vec![sym("=="), sym("sub"), 176],
                        vec![sym("!="), vec![sym("and"), sym("hdr"), 1799], 0]
                    ],
                    vec![sym("tailcall"), "rt_w2p_xf_val_slow", sym("st"), sym("w")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("stp"), sym("ptr"), vec![sym("i64->ptr"), sym("st")]],
                        vec![sym("keys"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), sym("stp"), 24]]],
                        vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp"), 32]],
                        vec![sym("mask"), sym("i64"), vec![sym("-"), sym("cap"), 1]],
                        vec![
                            sym("j"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("shr"), vec![sym("*"), vec![sym("shr"), sym("obj"), 3], -7046029254386353131], 32],
                                sym("mask")
                            ]
                        ],
                        vec![sym("k"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("and"), vec![sym("!="), sym("k"), 0], vec![sym("!="), sym("k"), sym("obj")]],
                        vec![sym("set!"), sym("j"), vec![sym("and"), vec![sym("+"), sym("j"), 1], sym("mask")]],
                        vec![sym("set!"), sym("k"), vec![sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("k"), sym("obj")],
                        vec![
                            sym("ret"),
                            vec![sym("loadx"), sym("i64"), sym("keys"), vec![sym("+"), sym("j"), sym("cap")], 8, 0]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp"), 40]],
                            vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                            vec![sym("used"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp"), 16]],
                            vec![sym("bcap"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>="), sym("cnt"), vec![sym("shr"), sym("cap"), 1]],
                                vec![sym("u<"), sym("totb"), 16],
                                vec![sym("u>"), sym("totb"), 64],
                                vec![sym("u>"), vec![sym("+"), vec![sym("+"), sym("used"), sym("totb")], 48], sym("bcap")]
                            ],
                            vec![sym("tailcall"), "rt_w2p_xf_val_slow", sym("st"), sym("w")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("dst"),
                                    sym("ptr"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("stp"), 0], 48], sym("used")]
                                    ]
                                ],
                                vec![sym("src"), sym("ptr"), vec![sym("i64->ptr"), sym("obj")]],
                                vec![
                                    sym("ref"),
                                    sym("i64"),
                                    vec![sym("or"), vec![sym("or"), sym("used"), vec![sym("and"), sym("w"), 7]], -9223372036854775808]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("totb"), 24],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("src"), 0]],
                                    vec![sym("store"), sym("i64"), sym("dst"), 8, vec![sym("load"), sym("i64"), sym("src"), 8]],
                                    vec![sym("store"), sym("i64"), sym("dst"), 16, vec![sym("load"), sym("i64"), sym("src"), 16]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("off"), sym("i64"), 0]],
                                    vec![
                                        sym("while"),
                                        vec![sym("u<"), sym("off"), sym("totb")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("dst"),
                                            sym("off"),
                                            vec![sym("load"), sym("i64"), sym("src"), sym("off")]
                                        ],
                                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                                    ]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), sym("stp"), 16, vec![sym("+"), sym("used"), sym("totb")]],
                            vec![sym("storex"), sym("i64"), sym("keys"), sym("j"), 8, 0, sym("obj")],
                            vec![sym("storex"), sym("i64"), sym("keys"), vec![sym("+"), sym("j"), sym("cap")], 8, 0, sym("ref")],
                            vec![sym("store"), sym("i64"), sym("stp"), 40, vec![sym("+"), sym("cnt"), 1]],
                            vec![sym("ret"), sym("ref")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 4 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_xf_pack_loop (1 routine).
// local
fn xa_air_rt_w2p_xfer_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_xf_pack_loop",
            vec![vec![sym("st"), sym("i64")], vec![sym("scan_in"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("stp"), sym("ptr"), vec![sym("i64->ptr"), sym("st")]],
                    vec![sym("buf_base"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("stp"), 0], 48]],
                    vec![sym("used"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp"), 16]],
                    vec![sym("keys"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), sym("stp"), 24]]],
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp"), 32]],
                    vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), sym("stp"), 40]],
                    vec![sym("mask"), sym("i64"), vec![sym("-"), sym("cap"), 1]],
                    vec![sym("scan"), sym("i64"), sym("scan_in")]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("scan"), sym("used")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("obj_p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("buf_base"), sym("scan")]]],
                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("obj_p"), 0]],
                            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                            vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                            vec![sym("fs"), sym("i64"), 0],
                            vec![sym("fe"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 8],
                            vec![sym("progn"), vec![sym("set!"), sym("fs"), 8], vec![sym("set!"), sym("fe"), 24]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("sub"), 16],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), sym("totb")]],
                                    vec![sym("continue")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 104],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("fs"), 16],
                                        vec![
                                            sym("set!"),
                                            sym("fe"),
                                            vec![sym("+"), 16, vec![sym("shl"), vec![sym("load"), sym("i64"), sym("obj_p"), 8], 3]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sub"), 232],
                                        vec![sym("progn"), vec![sym("set!"), sym("fs"), 16], vec![sym("set!"), sym("fe"), sym("totb")]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sub"), 168],
                                            vec![sym("progn"), vec![sym("set!"), sym("fs"), 16], vec![sym("set!"), sym("fe"), 24]],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("sub"), 32],
                                                vec![sym("progn"), vec![sym("set!"), sym("fs"), 32], vec![sym("set!"), sym("fe"), sym("totb")]],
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
                                                    vec![sym("progn"), vec![sym("set!"), sym("fs"), 8], vec![sym("set!"), sym("fe"), 16]],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), sym("totb")]],
                                                        vec![sym("continue")]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("u>"), sym("fe"), sym("totb")], vec![sym("set!"), sym("fe"), sym("totb")]],
                        vec![
                            sym("let"),
                            vec![vec![sym("f"), sym("i64"), sym("fs")]],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("f"), sym("fe")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("fw"), sym("i64"), vec![sym("load"), sym("i64"), sym("obj_p"), sym("f")]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym(">"), sym("fw"), 0],
                                            vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
                                            vec![sym("!="), vec![sym("and"), sym("fw"), 3], 3]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("cobj"), sym("i64"), vec![sym("and"), sym("fw"), -8]],
                                                vec![sym("chdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cobj")], 0]],
                                                vec![sym("csub"), sym("i64"), vec![sym("and"), sym("chdr"), 248]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("=="), sym("csub"), 40],
                                                    vec![sym("=="), sym("csub"), 64],
                                                    vec![sym("=="), sym("csub"), 144],
                                                    vec![sym("=="), sym("csub"), 176],
                                                    vec![sym("!="), vec![sym("and"), sym("chdr"), 1799], 0]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), sym("stp"), 16, sym("used")],
                                                    vec![sym("store"), sym("i64"), sym("stp"), 40, sym("cnt")],
                                                    vec![sym("ret"), sym("scan"), sym("f")]
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("j"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("shr"), vec![sym("*"), vec![sym("shr"), sym("cobj"), 3], -7046029254386353131], 32],
                                                            sym("mask")
                                                        ]
                                                    ],
                                                    vec![sym("k"), sym("i64"), 0]
                                                ],
                                                vec![sym("set!"), sym("k"), vec![sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]],
                                                vec![
                                                    sym("while"),
                                                    vec![sym("and"), vec![sym("!="), sym("k"), 0], vec![sym("!="), sym("k"), sym("cobj")]],
                                                    vec![sym("set!"), sym("j"), vec![sym("and"), vec![sym("+"), sym("j"), 1], sym("mask")]],
                                                    vec![sym("set!"), sym("k"), vec![sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8, 0]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("k"), sym("cobj")],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("obj_p"),
                                                        sym("f"),
                                                        vec![sym("loadx"), sym("i64"), sym("keys"), vec![sym("+"), sym("j"), sym("cap")], 8, 0]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("ctotb"), sym("i64"), vec![sym("shr"), sym("chdr"), 8]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("or"),
                                                                vec![sym("u>="), sym("cnt"), vec![sym("shr"), sym("cap"), 1]],
                                                                vec![sym("u<"), sym("ctotb"), 16],
                                                                vec![sym("u>"), sym("ctotb"), 64],
                                                                vec![
                                                                    sym("u>"),
                                                                    vec![sym("+"), vec![sym("+"), sym("used"), sym("ctotb")], 48],
                                                                    vec![sym("load"), sym("i64"), sym("stp"), 8]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("store"), sym("i64"), sym("stp"), 16, sym("used")],
                                                                vec![sym("store"), sym("i64"), sym("stp"), 40, sym("cnt")],
                                                                vec![sym("ret"), sym("scan"), sym("f")]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("let*"),
                                                            vec![
                                                                vec![sym("dst"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("buf_base"), sym("used")]]],
                                                                vec![sym("src"), sym("ptr"), vec![sym("i64->ptr"), sym("cobj")]],
                                                                vec![
                                                                    sym("ref"),
                                                                    sym("i64"),
                                                                    vec![sym("or"), vec![sym("or"), sym("used"), vec![sym("and"), sym("fw"), 7]], -9223372036854775808]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), sym("ctotb"), 24],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("load"), sym("i64"), sym("src"), 0]],
                                                                    vec![sym("store"), sym("i64"), sym("dst"), 8, vec![sym("load"), sym("i64"), sym("src"), 8]],
                                                                    vec![sym("store"), sym("i64"), sym("dst"), 16, vec![sym("load"), sym("i64"), sym("src"), 16]]
                                                                ],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![vec![sym("off"), sym("i64"), 0]],
                                                                    vec![
                                                                        sym("while"),
                                                                        vec![sym("u<"), sym("off"), sym("ctotb")],
                                                                        vec![
                                                                            sym("store"),
                                                                            sym("i64"),
                                                                            sym("dst"),
                                                                            sym("off"),
                                                                            vec![sym("load"), sym("i64"), sym("src"), sym("off")]
                                                                        ],
                                                                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![sym("storex"), sym("i64"), sym("keys"), sym("j"), 8, 0, sym("cobj")],
                                                            vec![sym("storex"), sym("i64"), sym("keys"), vec![sym("+"), sym("j"), sym("cap")], 8, 0, sym("ref")],
                                                            vec![sym("store"), sym("i64"), sym("obj_p"), sym("f"), sym("ref")],
                                                            vec![sym("set!"), sym("used"), vec![sym("+"), sym("used"), sym("ctotb")]],
                                                            vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("f"), vec![sym("+"), sym("f"), 8]]
                            ]
                        ],
                        vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), sym("totb")]]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("stp"), 16, sym("used")],
                vec![sym("store"), sym("i64"), sym("stp"), 40, sym("cnt")],
                vec![sym("ret"), sym("scan"), 0]
            ]
        ]
    ]
}

/// Per-context pool output arenas: task result images bump-allocated from refcounted chunks of the block cache.
// local
fn xa_air_rt_w2p_xfer_poa_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_poa_state",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("!="), vec![sym("tc-load"), sym("non-main")], 2], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("sb"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69632]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("sb"), 0], vec![sym("ret"), vec![sym("+"), sym("tc"), 69952]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 2376], 0],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("ret"),
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 200], 2672]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_poa_unref",
            vec![vec![sym("ch"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("ch")], 0, -1], 1],
                vec![
                    sym("tailcall"),
                    "rt_w2p_xf_blk_release",
                    sym("ch"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ch")], 8]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_poa_drop",
            vec![vec![sym("st"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("ch"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0]]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 8, 0],
                vec![sym("if"), vec![sym("!="), sym("ch"), 0], vec![sym("tailcall"), "rt_w2p_poa_unref", sym("ch")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_poa_alloc",
            vec![vec![sym("st"), sym("i64")], vec![sym("need"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("sz"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("need"), 63], -64]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("st"), 0], vec![sym("u>"), sym("sz"), 1398080]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ch"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0]],
                        vec![sym("top"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("ch"), 0],
                            vec![
                                sym("u>"),
                                vec![sym("+"), sym("top"), sym("sz")],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ch")], 8]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cb"), sym("i64"), vec![sym("if"), vec![sym("u<="), sym("sz"), 349504], 1048576, 4194304]],
                                vec![sym("c0"), sym("i64"), vec![sym("call"), "rt_w2p_xf_blk_get", sym("cb")]],
                                vec![
                                    sym("c"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("c0"), 0],
                                        sym("c0"),
                                        vec![sym("sys"), sym("mmap"), 0, sym("cb"), 3, 34, -1, 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("c"), 0], vec![sym("u>"), sym("c"), -4096]],
                                vec![sym("ret"), 0]
                            ],
                            vec![sym("call-void"), "rt_w2p_poa_drop", sym("st")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 0, 1],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 8, sym("cb")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0, sym("c")],
                            vec![sym("set!"), sym("ch"), sym("c")],
                            vec![sym("set!"), sym("top"), 64]
                        ]
                    ],
                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("ch")], 0, 1],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("st")],
                        8,
                        vec![sym("+"), sym("top"), sym("sz")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("+"), sym("ch"), sym("top")]]],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 0, sym("ch")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, 1],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 16, 0],
                        vec![sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_small_msg",
            vec![
                vec![sym("poa"), sym("i64")],
                vec![sym("allow_small"), sym("i64")],
                vec![sym("plen"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("am"),
                        sym("i64"),
                        vec![sym("call"), "rt_w2p_poa_alloc", sym("poa"), vec![sym("+"), 24, sym("plen")]]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("am"), 0], vec![sym("ret"), sym("am")]]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("!="), sym("allow_small"), 0], vec![sym("u<="), sym("plen"), 232]],
                vec![sym("tailcall"), "rt_w2p_smsg_alloc"]
            ],
            vec![sym("tailcall"), "rt_w2p_msg_alloc", sym("plen")]
        ]
    ]
}

/// Part 5 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_smsg_alloc (1 routine).
// local
fn xa_air_rt_w2p_xfer_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_smsg_alloc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sc"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_l0_scratch"]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("sc"), 0], vec![sym("tailcall"), "rt_w2p_msg_alloc", 232]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("slk"), sym("i64"), vec![sym("+"), sym("sc"), 2128]],
                        vec![sym("slkp"), sym("ptr"), vec![sym("i64->ptr"), sym("slk")]],
                        vec![sym("shd_a"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("sc"), 2136]]],
                        vec![sym("stot_a"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("sc"), 2144]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("slkp"), 0, 1], 0],
                        vec![sym("call-void"), "rt_spin_lock", sym("slk")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("shd_a"), 0]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("n"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("shd_a"),
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 0]
                                ],
                                vec![sym("store-rel"), sym("i64"), sym("slkp"), 0, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 0, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 8, 256],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 16, 0],
                                vec![sym("ret"), sym("n")]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("tot"), sym("i64"), vec![sym("load"), sym("i64"), sym("stot_a"), 0]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("tot"), 4096],
                            vec![
                                sym("progn"),
                                vec![sym("store-rel"), sym("i64"), sym("slkp"), 0, 0],
                                vec![sym("tailcall"), "rt_w2p_msg_alloc", 232]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("stot_a"), 0, vec![sym("+"), sym("tot"), 64]],
                        vec![sym("store-rel"), sym("i64"), sym("slkp"), 0, 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("bm"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 16384, 3, 34, -1, 0]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("bm"), 0], vec![sym("u>"), sym("bm"), -4096]],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("slkp"), 0, 1], 0],
                                    vec![sym("call-void"), "rt_spin_lock", sym("slk")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("stot_a"),
                                    0,
                                    vec![sym("-"), vec![sym("load"), sym("i64"), sym("stot_a"), 0], 64]
                                ],
                                vec![sym("store-rel"), sym("i64"), sym("slkp"), 0, 0],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("k"), sym("i64"), 1]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("k"), 63],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("bm"), vec![sym("shl"), sym("k"), 8]]],
                                    0,
                                    vec![sym("+"), sym("bm"), vec![sym("shl"), vec![sym("+"), sym("k"), 1], 8]]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("slkp"), 0, 1], 0],
                            vec![sym("call-void"), "rt_spin_lock", sym("slk")]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ci"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sc"), 2152]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("ci"), 64],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![sym("+"), vec![sym("+"), sym("sc"), 2160], vec![sym("shl"), sym("ci"), 3]]
                                        ],
                                        0,
                                        sym("bm")
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("sc"), 2152]],
                                        0,
                                        vec![sym("+"), sym("ci"), 1]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("bm"), 16128]],
                            0,
                            vec![sym("load"), sym("i64"), sym("shd_a"), 0]
                        ],
                        vec![sym("store"), sym("i64"), sym("shd_a"), 0, vec![sym("+"), sym("bm"), 256]],
                        vec![sym("store-rel"), sym("i64"), sym("slkp"), 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bm")], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bm")], 8, 256],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bm")], 16, 0],
                        vec![sym("ret"), sym("bm")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_pack_medium",
            vec![
                vec![sym("obj"), sym("i64")],
                vec![sym("tg"), sym("i64")],
                vec![sym("totb"), sym("i64")],
                vec![sym("poa"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("am"),
                        sym("i64"),
                        vec![sym("call"), "rt_w2p_poa_alloc", sym("poa"), vec![sym("+"), 48, sym("totb")]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("am"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), sym("am")]]],
                        vec![sym("store"), sym("i64"), sym("ap"), 16, vec![sym("+"), 24, sym("totb")]],
                        vec![sym("store"), sym("i64"), sym("ap"), 24, vec![sym("or"), sym("tg"), -9223372036854775808]],
                        vec![sym("store"), sym("i64"), sym("ap"), 32, sym("totb")],
                        vec![sym("store"), sym("i64"), sym("ap"), 40, 0],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("am"), 48]],
                            vec![sym("i64->ptr"), sym("obj")],
                            sym("totb")
                        ],
                        vec![sym("ret"), sym("am"), 0]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("bytes"),
                        sym("i64"),
                        vec![sym("call"), "rt_w2p_xf_map_bytes", vec![sym("+"), 48, sym("totb")]]
                    ],
                    vec![sym("cached"), sym("i64"), vec![sym("call"), "rt_w2p_xf_blk_get", sym("bytes")]],
                    vec![
                        sym("msg"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("cached"), 0],
                            sym("cached"),
                            vec![sym("sys"), sym("mmap"), 0, sym("bytes"), 3, 34, -1, 0]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("msg"), 0], vec![sym("u>"), sym("msg"), -4096]],
                    vec![sym("ret"), 0, 2]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("msg")]]],
                    vec![sym("store"), sym("i64"), sym("mp"), 0, 0],
                    vec![sym("store"), sym("i64"), sym("mp"), 8, sym("bytes")],
                    vec![sym("store"), sym("i64"), sym("mp"), 16, vec![sym("+"), 24, sym("totb")]],
                    vec![sym("store"), sym("i64"), sym("mp"), 24, vec![sym("or"), sym("tg"), -9223372036854775808]],
                    vec![sym("store"), sym("i64"), sym("mp"), 32, sym("totb")],
                    vec![sym("store"), sym("i64"), sym("mp"), 40, 0],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("msg"), 48]],
                        vec![sym("i64->ptr"), sym("obj")],
                        sym("totb")
                    ],
                    vec![sym("ret"), sym("msg"), 0]
                ]
            ]
        ]
    ]
}

/// Piece 1 of rt_w2p_xfer_pack_opt: header, attrs, and fast-path transfer check.
// local
fn xa_air_rt_w2p_xfer_pack_opt_piece_1() -> Val {
    vec![
        sym("routine"),
        "rt_w2p_xfer_pack_opt",
        vec![vec![sym("v"), sym("val")], vec![sym("allow_small"), sym("i64")]],
        sym("->"),
        vec![sym("i64"), sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![
                sym("!="),
                vec![sym("call"), "rt_ext_bytes_prescan_no_host_chk", vec![sym("val->i64"), sym("v")]],
                0
            ],
            vec![sym("ret"), 0, 4]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("vw"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                vec![sym("vtg"), sym("i64"), vec![sym("and"), sym("vw"), 7]],
                vec![
                    sym("poa"),
                    sym("i64"),
                    vec![sym("if"), vec![sym("!="), sym("allow_small"), 0], vec![sym("call"), "rt_w2p_poa_state"], 0]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("vtg"), 0], vec![sym("=="), vec![sym("and"), sym("vtg"), 3], 3]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("msg0"),
                            sym("i64"),
                            vec![sym("call"), "rt_w2p_xf_small_msg", sym("poa"), sym("allow_small"), 24]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("msg0"), 0], vec![sym("ret"), 0, 2]],
                    vec![
                        sym("let"),
                        vec![vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("msg0")]]],
                        vec![sym("store"), sym("i64"), sym("mp"), 16, 24],
                        vec![sym("store"), sym("i64"), sym("mp"), 24, sym("vw")],
                        vec![sym("store"), sym("i64"), sym("mp"), 32, 0],
                        vec![sym("store"), sym("i64"), sym("mp"), 40, 0],
                        vec![sym("ret"), sym("msg0"), 0]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("vobj"), sym("i64"), vec![sym("-"), sym("vw"), sym("vtg")]],
                    vec![sym("vhdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vobj")], 0]],
                    vec![sym("vsub"), sym("i64"), vec![sym("and"), sym("vhdr"), 248]],
                    vec![sym("vtotb"), sym("i64"), vec![sym("shr"), sym("vhdr"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), sym("vhdr"), 1799], 0],
                        vec![sym("u>="), sym("vtotb"), 16],
                        vec![sym("u<="), sym("vtotb"), 4048],
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("vsub"), 16],
                            vec![sym("=="), sym("vsub"), 72],
                            vec![sym("=="), sym("vsub"), 216],
                            vec![sym("=="), sym("vsub"), 48],
                            vec![sym("=="), sym("vsub"), 56],
                            vec![sym("=="), sym("vsub"), 88],
                            vec![sym("=="), sym("vsub"), 136],
                            vec![sym("=="), sym("vsub"), 184],
                            vec![sym("=="), sym("vsub"), 248]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("msg1"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_w2p_xf_small_msg",
                                    sym("poa"),
                                    sym("allow_small"),
                                    vec![sym("+"), 24, sym("vtotb")]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("msg1"), 0], vec![sym("ret"), 0, 2]],
                        vec![
                            sym("let"),
                            vec![vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("msg1")]]],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("msg1"), 48]],
                                vec![sym("i64->ptr"), sym("vobj")],
                                sym("vtotb")
                            ],
                            vec![sym("store"), sym("i64"), sym("mp"), 16, vec![sym("+"), 24, sym("vtotb")]],
                            vec![sym("store"), sym("i64"), sym("mp"), 24, vec![sym("or"), sym("vtg"), -9223372036854775808]],
                            vec![sym("store"), sym("i64"), sym("mp"), 32, sym("vtotb")],
                            vec![sym("store"), sym("i64"), sym("mp"), 40, 0],
                            vec![sym("ret"), sym("msg1"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), sym("vhdr"), 1799], 0],
                        vec![sym("u>"), sym("vtotb"), 4048],
                        vec![sym("u<"), sym("vtotb"), 1048576],
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("vsub"), 16],
                            vec![sym("=="), sym("vsub"), 56],
                            vec![sym("=="), sym("vsub"), 88],
                            vec![sym("=="), sym("vsub"), 136],
                            vec![sym("=="), sym("vsub"), 184],
                            vec![sym("=="), sym("vsub"), 248]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w2p_xf_pack_medium", sym("vobj"), sym("vtg"), sym("vtotb"), sym("poa")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("vtg"), 5],
                        vec![sym("=="), sym("vsub"), 104],
                        vec![sym("=="), vec![sym("and"), sym("vhdr"), 1799], 0],
                        vec![sym("u>="), sym("vtotb"), 16],
                        vec![sym("u<="), sym("vtotb"), 4048]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("vlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vobj")], 8]],
                            vec![sym("fe"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("vlen"), 3]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("fe"), sym("vtotb")],
                            vec![
                                sym("let"),
                                vec![vec![sym("f"), sym("i64"), 16], vec![sym("all_imm"), sym("i64"), 1]],
                                vec![
                                    sym("while"),
                                    vec![sym("u<"), sym("f"), sym("fe")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("el"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vobj")], sym("f")]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("not"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("=="), vec![sym("and"), sym("el"), 7], 0],
                                                    vec![sym("and"), vec![sym(">="), sym("el"), 0], vec![sym("=="), vec![sym("and"), sym("el"), 3], 3]]
                                                ]
                                            ],
                                            vec![sym("progn"), vec![sym("set!"), sym("all_imm"), 0], vec![sym("break")]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("f"), vec![sym("+"), sym("f"), 8]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("all_imm"), 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("msg2"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_w2p_xf_small_msg",
                                                    sym("poa"),
                                                    sym("allow_small"),
                                                    vec![sym("+"), 24, sym("vtotb")]
                                                ]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("msg2"), 0], vec![sym("ret"), 0, 2]],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("msg2")]]],
                                            vec![
                                                sym("memcpy"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("msg2"), 48]],
                                                vec![sym("i64->ptr"), sym("vobj")],
                                                sym("vtotb")
                                            ],
                                            vec![sym("store"), sym("i64"), sym("mp"), 16, vec![sym("+"), 24, sym("vtotb")]],
                                            vec![sym("store"), sym("i64"), sym("mp"), 24, vec![sym("or"), sym("vtg"), -9223372036854775808]],
                                            vec![sym("store"), sym("i64"), sym("mp"), 32, sym("vtotb")],
                                            vec![sym("store"), sym("i64"), sym("mp"), 40, 0],
                                            vec![sym("ret"), sym("msg2"), 0]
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

/// Piece 2 of rt_w2p_xfer_pack_opt: full deep-copy transfer buffer pack loop.
// local
fn xa_air_rt_w2p_xfer_pack_opt_piece_2() -> Val {
    vec![
        vec![
            sym("let*"),
            vec![
                vec![sym("st"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 120]]],
                vec![sym("sbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4096]]],
                vec![sym("sht0"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]],
                vec![sym("sht1"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8192]]],
                vec![sym("sref"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 256]]],
                vec![sym("stp"), sym("ptr"), vec![sym("i64->ptr"), sym("st")]],
                vec![sym("root"), sym("i64"), 0],
                vec![sym("scan"), sym("i64"), 0]
            ],
            vec![sym("store"), sym("i64"), sym("stp"), 0, sym("sbuf")],
            vec![sym("store"), sym("i64"), sym("stp"), 8, 4096],
            vec![sym("store"), sym("i64"), sym("stp"), 16, 0],
            vec![sym("store"), sym("i64"), sym("stp"), 24, sym("sht0")],
            vec![sym("store"), sym("i64"), sym("stp"), 32, 32],
            vec![sym("store"), sym("i64"), sym("stp"), 40, 0],
            vec![sym("store"), sym("i64"), sym("stp"), 48, 0],
            vec![sym("store"), sym("i64"), sym("stp"), 56, 0],
            vec![sym("store"), sym("i64"), sym("stp"), 64, 0],
            vec![sym("store"), sym("i64"), sym("stp"), 72, sym("sref")],
            vec![sym("store"), sym("i64"), sym("stp"), 80, 32],
            vec![sym("store"), sym("i64"), sym("stp"), 88, 0],
            vec![sym("store"), sym("i64"), sym("stp"), 96, 0],
            vec![sym("store"), sym("i64"), sym("stp"), 104, sym("sht1")],
            vec![sym("store"), sym("i64"), sym("stp"), 112, 0],
            vec![sym("call-void"), "rt_w2p_zero_qwords", sym("sht0"), 256],
            vec![
                sym("set!"),
                sym("root"),
                vec![sym("call"), "rt_w2p_xf_val", sym("st"), vec![sym("val->i64"), sym("v")]]
            ],
            vec![
                sym("while"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48], 0],
                    vec![sym("u<"), sym("scan"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 16]]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("next_scan"), sym("i64")], vec![sym("field"), sym("i64")]],
                    vec![sym("call"), "rt_w2p_xf_pack_loop", sym("st"), sym("scan")],
                    vec![sym("set!"), sym("scan"), sym("next_scan")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("field"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("obj_p"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0], 48],
                                        sym("scan")
                                    ]
                                ],
                                vec![
                                    sym("totb"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj_p")], 0], 8]
                                ]
                            ],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("fs"), sym("i64")], vec![sym("fe"), sym("i64")]],
                                vec![sym("call"), "rt_w2p_xf_fields", sym("obj_p")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("f"), sym("i64"), sym("field")]],
                                    vec![
                                        sym("while"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48], 0],
                                            vec![sym("u<"), sym("f"), sym("fe")]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("fa"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("+"),
                                                        vec![
                                                            sym("+"),
                                                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0], 48],
                                                            sym("scan")
                                                        ],
                                                        sym("f")
                                                    ]
                                                ],
                                                vec![sym("fw"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fa")], 0]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym(">"), sym("fw"), 0],
                                                    vec![sym("!="), vec![sym("and"), sym("fw"), 7], 0],
                                                    vec![sym("!="), vec![sym("and"), sym("fw"), 3], 3]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("nw"), sym("i64"), vec![sym("call"), "rt_w2p_xf_val", sym("st"), sym("fw")]]],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("i64->ptr"),
                                                            vec![
                                                                sym("+"),
                                                                vec![
                                                                    sym("+"),
                                                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0], 48],
                                                                    sym("scan")
                                                                ],
                                                                sym("f")
                                                            ]
                                                        ],
                                                        0,
                                                        sym("nw")
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("f"), vec![sym("+"), sym("f"), 8]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), sym("totb")]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48], 0],
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 56], 0],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 112], 0]
                    ]
                ],
                vec![
                    sym("call"),
                    "rt_w2p_xf_reserve",
                    sym("st"),
                    vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 88], 3]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("status"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 48]],
                    vec![sym("used"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 16]],
                    vec![sym("nref"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 88]],
                    vec![
                        sym("plen"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("+"), 24, sym("used")], vec![sym("shl"), sym("nref"), 3]]
                    ],
                    vec![sym("need"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("plen"), 4119], -4096]],
                    vec![
                        sym("msg"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("status"), 0],
                                vec![sym("=="), sym("nref"), 0],
                                vec![sym("!="), sym("allow_small"), 0],
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 56], 0],
                                    vec![sym("u<="), sym("plen"), 262144]
                                ]
                            ],
                            vec![
                                sym("call"),
                                "rt_w2p_poa_alloc",
                                vec![sym("call"), "rt_w2p_poa_state"],
                                vec![sym("+"), 24, sym("plen")]
                            ],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("msg"), 0],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("msg"), 48]],
                        vec![
                            sym("i64->ptr"),
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0], 48]
                        ],
                        sym("used")
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("status"), 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 56], 0]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 8]]],
                            vec![sym("set!"), sym("msg"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 56, 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("keep"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("arch-id")], 1],
                                            vec![sym("and"), vec![sym("+"), sym("need"), 16383], -16384],
                                            sym("need")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("<"), vec![sym("call"), "rt_w2p_xf_blk_cls", sym("cap")], 0],
                                        vec![sym(">="), vec![sym("-"), sym("cap"), sym("keep")], 65536]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("sys-void"),
                                            sym("munmap"),
                                            vec![sym("+"), sym("msg"), sym("keep")],
                                            vec![sym("-"), sym("cap"), sym("keep")]
                                        ],
                                        vec![sym("set!"), sym("cap"), sym("keep")]
                                    ]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("msg")], 0, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("msg")], 8, sym("cap")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("status"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("msg"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("allow_small"), 0], vec![sym("u<="), sym("plen"), 232]],
                                        vec![sym("call"), "rt_w2p_smsg_alloc"],
                                        vec![sym("call"), "rt_w2p_msg_alloc", sym("plen")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("msg"), 0],
                                    vec![sym("set!"), sym("status"), 2],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("need"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("msg")], 0, 0],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("msg")], 8, sym("need")]
                                            ]
                                        ],
                                        vec![
                                            sym("memcpy"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("msg"), 48]],
                                            vec![
                                                sym("i64->ptr"),
                                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0], 48]
                                            ],
                                            sym("used")
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("status"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("msg")],
                            16,
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("nref"), 0],
                                vec![sym("or"), sym("plen"), 288230376151711744],
                                sym("plen")
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("msg")], 24, sym("root")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("msg")], 32, sym("used")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("msg")], 40, sym("nref")],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("nref"), 0],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("msg"), 48], sym("used")]],
                                vec![sym("i64->ptr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 72]],
                                vec![sym("shl"), sym("nref"), 3]
                            ]
                        ]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w2p_xf_release_refs",
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 72],
                        sym("nref")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 56], 0],
                    vec![
                        sym("call-void"),
                        "rt_w2p_xf_blk_release",
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 8]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 64], 0],
                    vec![
                        sym("call-void"),
                        "rt_w2p_xf_blk_release",
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 24],
                        vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 32], 4]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 96], 0],
                    vec![
                        sym("sys-void"),
                        sym("munmap"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 72],
                        vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 80], 3]
                    ]
                ],
                vec![sym("ret"), sym("msg"), sym("status")]
            ]
        ]
    ]
}

/// Rebuilds rt_w2p_xfer_pack_opt from two quoted pieces under the function size cap.
// local
fn xa_air_rt_w2p_xfer_pack_opt_form() -> Val {
    xa_air_rt_w2p_concat(vec![xa_air_rt_w2p_xfer_pack_opt_piece_1(), xa_air_rt_w2p_xfer_pack_opt_piece_2()])
}

/// Transfer wrapper, errors and the regular in-heap relocation scan.
// local
fn xa_air_rt_w2p_xfer_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_xfer_pack",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w2p_xfer_pack_opt", sym("v"), 0]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xfer_fail_msg",
            vec![vec![sym("status"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("status"), 4],
                vec![sym("ret"), vec![sym("data"), "rt_d_w2p_eb_escape"]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("status"), 3],
                vec![sym("ret"), vec![sym("data"), "rt_d_w2p_msg_xfer_big"]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("status"), 1],
                vec![sym("ret"), vec![sym("data"), "rt_d_w2p_msg_xfer_cell"]]
            ],
            vec![sym("ret"), vec![sym("data"), "rt_d_w2p_msg_xfer_bad"]]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xfer_raise",
            vec![vec![sym("status"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("if"), vec![sym("=="), sym("status"), 2], vec![sym("call-void"), "rt_gc_oom"]],
            vec![
                sym("let"),
                vec![vec![sym("m"), sym("val"), vec![sym("call"), "rt_w2p_xfer_fail_msg", sym("status")]]],
                vec![sym("tailcall"), "rt_fatal_str", sym("m")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_reloc_range",
            vec![vec![sym("dst"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("i64"), sym("dst")],
                    vec![sym("end"), sym("i64"), vec![sym("+"), sym("dst"), sym("n")]],
                    vec![sym("bias"), sym("i64"), vec![sym("xor"), sym("dst"), -9223372036854775808]],
                    vec![sym("has_fut"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("p"), sym("end")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 0]],
                            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                            vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 8],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("w0"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 8]],
                                    vec![sym("w1"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 16]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("<"), sym("w0"), 0], vec![sym("!="), vec![sym("and"), sym("w0"), 7], 0]],
                                    vec![sym("store"), sym("i64"), sym("pp"), 8, vec![sym("+"), sym("w0"), sym("bias")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("<"), sym("w1"), 0], vec![sym("!="), vec![sym("and"), sym("w1"), 7], 0]],
                                    vec![sym("store"), sym("i64"), sym("pp"), 16, vec![sym("+"), sym("w1"), sym("bias")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("sub"), 16],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 104],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("fe0"),
                                                sym("i64"),
                                                vec![sym("+"), 16, vec![sym("shl"), vec![sym("load"), sym("i64"), sym("pp"), 8], 3]]
                                            ],
                                            vec![
                                                sym("fe"),
                                                sym("i64"),
                                                vec![sym("if"), vec![sym("u>"), sym("fe0"), sym("totb")], sym("totb"), sym("fe0")]
                                            ],
                                            vec![sym("f"), sym("i64"), 16]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("u<"), sym("f"), sym("fe")],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), sym("f")]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym("<"), sym("w"), 0], vec![sym("!="), vec![sym("and"), sym("w"), 7], 0]],
                                                    vec![sym("store"), sym("i64"), sym("pp"), sym("f"), vec![sym("+"), sym("w"), sym("bias")]]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("f"), vec![sym("+"), sym("f"), 8]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("sub"), 232],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("f"), sym("i64"), 16]],
                                            vec![
                                                sym("while"),
                                                vec![sym("u<"), sym("f"), sym("totb")],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), sym("f")]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("and"), vec![sym("<"), sym("w"), 0], vec![sym("!="), vec![sym("and"), sym("w"), 7], 0]],
                                                        vec![sym("store"), sym("i64"), sym("pp"), sym("f"), vec![sym("+"), sym("w"), sym("bias")]]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("f"), vec![sym("+"), sym("f"), 8]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sub"), 168],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 16]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym("<"), sym("w"), 0], vec![sym("!="), vec![sym("and"), sym("w"), 7], 0]],
                                                    vec![sym("store"), sym("i64"), sym("pp"), 16, vec![sym("+"), sym("w"), sym("bias")]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("sub"), 32],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("f"), sym("i64"), 32]],
                                                    vec![
                                                        sym("while"),
                                                        vec![sym("u<"), sym("f"), sym("totb")],
                                                        vec![
                                                            sym("let"),
                                                            vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), sym("f")]]],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("and"), vec![sym("<"), sym("w"), 0], vec![sym("!="), vec![sym("and"), sym("w"), 7], 0]],
                                                                vec![sym("store"), sym("i64"), sym("pp"), sym("f"), vec![sym("+"), sym("w"), sym("bias")]]
                                                            ]
                                                        ],
                                                        vec![sym("set!"), sym("f"), vec![sym("+"), sym("f"), 8]]
                                                    ]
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
                                                        vec![
                                                            sym("let"),
                                                            vec![vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 8]]],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("and"), vec![sym("<"), sym("w"), 0], vec![sym("!="), vec![sym("and"), sym("w"), 7], 0]],
                                                                vec![sym("store"), sym("i64"), sym("pp"), 8, vec![sym("+"), sym("w"), sym("bias")]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("sub"), 176],
                                                            vec![
                                                                sym("let"),
                                                                vec![vec![sym("pend"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp"), 16]]],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("!="), sym("pend"), 0],
                                                                        vec![sym("!="), sym("pend"), 1],
                                                                        vec![sym("!="), sym("pend"), 2]
                                                                    ],
                                                                    vec![sym("set!"), sym("has_fut"), 1]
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
                        ],
                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), sym("totb")]]
                    ]
                ],
                vec![sym("ret"), sym("has_fut")]
            ]
        ]
    ]
}

/// Unpack moving objects and retain shared leaves (or copy them into a capped heap).
// local
fn xa_air_rt_w2p_xfer_unpack_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_xf_leaf_sum",
            vec![vec![sym("refs"), sym("i64")], vec![sym("nref"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("sum"), sym("i64"), 0], vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("nref")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("r"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("refs")], sym("i"), 8, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("r"), 7], 3],
                            vec![
                                sym("set!"),
                                sym("sum"),
                                vec![
                                    sym("+"),
                                    sym("sum"),
                                    vec![
                                        sym("shr"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("and"), sym("r"), -8]], 16],
                                        8
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("sum")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_leaf_rebase",
            vec![
                vec![sym("w"), sym("i64")],
                vec![sym("refs"), sym("i64")],
                vec![sym("nref"), sym("i64")],
                vec![sym("start"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<="), sym("w"), 0],
                        vec![sym("not"), vec![sym("or"), vec![sym("=="), sym("tg"), 2], vec![sym("=="), sym("tg"), 5]]]
                    ],
                    vec![sym("ret"), sym("w")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), sym("tg")]]],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0], 4],
                            0
                        ],
                        vec![sym("ret"), sym("w")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0], vec![sym("p"), sym("i64"), sym("start")]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("nref")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("r"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("refs")], sym("i"), 8, 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("r"), 7], 3],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("m"), sym("i64"), vec![sym("-"), sym("r"), 3]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("+"), sym("m"), 16], sym("obj")],
                                            vec![sym("ret"), vec![sym("or"), sym("p"), sym("tg")]]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("p"),
                                            vec![
                                                sym("+"),
                                                sym("p"),
                                                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 16], 8]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("w")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xf_leaf_copy",
            vec![
                vec![sym("dst"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("refs"), sym("i64")],
                vec![sym("nref"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("end"), sym("i64"), vec![sym("+"), sym("dst"), sym("n")]],
                    vec![sym("p"), sym("i64"), sym("end")],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("nref")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("r"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("refs")], sym("i"), 8, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("r"), 7], 3],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("obj"), sym("i64"), vec![sym("+"), vec![sym("-"), sym("r"), 3], 16]],
                                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]],
                                    vec![sym("sz"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]]
                                ],
                                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("p")], vec![sym("i64->ptr"), sym("obj")], sym("sz")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, vec![sym("and"), sym("hdr"), -5]],
                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), sym("sz")]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("set!"), sym("p"), sym("dst")],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("p"), sym("end")],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("fs"), sym("i64")], vec![sym("fe"), sym("i64")]],
                        vec![sym("call"), "rt_w2p_xf_fields", sym("p")],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("fs"), sym("fe")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("slot"), sym("i64"), vec![sym("+"), sym("p"), sym("fs")]],
                                    vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("slot")],
                                    0,
                                    vec![sym("call"), "rt_w2p_xf_leaf_rebase", sym("w"), sym("refs"), sym("nref"), sym("end")]
                                ]
                            ],
                            vec![sym("set!"), sym("fs"), vec![sym("+"), sym("fs"), 8]]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("p"),
                        vec![
                            sym("+"),
                            sym("p"),
                            vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0], 8]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xfer_unpack",
            vec![vec![sym("msg"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), sym("msg"), 0],
                vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), vec![None]]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("msg")]],
                    vec![sym("nref"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 40]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("nref"), 0],
                    vec![sym("tailcall"), "rt_w2p_xfer_unpack_refs", sym("msg")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("root"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 24]],
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 32]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), vec![sym("i64->val"), sym("root")]]],
                    vec![
                        sym("let"),
                        vec![vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_alloc", sym("n")]]],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), sym("dst")],
                            vec![sym("i64->ptr"), vec![sym("+"), sym("msg"), 48]],
                            sym("n")
                        ],
                        vec![sym("call"), "rt_w2p_xf_reloc_range", sym("dst"), sym("n")],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("root"), 0],
                                vec![sym("!="), vec![sym("and"), sym("root"), 7], 0]
                            ],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("i64->val"),
                                    vec![sym("+"), sym("root"), vec![sym("xor"), sym("dst"), -9223372036854775808]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), sym("root")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_xfer_unpack_refs",
            vec![vec![sym("msg"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("msg")]],
                    vec![sym("root"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 24]],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 32]],
                    vec![sym("nref"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 40]],
                    vec![sym("refs"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("msg"), 48], sym("n")]],
                    vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                    vec![
                        sym("capped"),
                        sym("b1"),
                        vec![sym("or"), vec![sym("=="), sym("sb"), 1], vec![sym("=="), sym("sb"), 2]]
                    ],
                    vec![
                        sym("extra"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), sym("capped"), vec![sym(">"), sym("nref"), 0]],
                            vec![sym("call"), "rt_w2p_xf_leaf_sum", sym("refs"), sym("nref")],
                            0
                        ]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("nref"), 0], vec![sym("not"), sym("capped")]],
                    vec![sym("call-void"), "rt_w2p_hold_gc_pressure"]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("total"), sym("i64"), vec![sym("+"), sym("n"), sym("extra")]],
                        vec![
                            sym("dst"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("=="), sym("total"), 0], 0, vec![sym("call"), "rt_alloc", sym("total")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("n"), 0],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), sym("dst")],
                            vec![sym("i64->ptr"), vec![sym("+"), sym("msg"), 48]],
                            sym("n")
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("extra"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w2p_xf_leaf_copy", sym("dst"), sym("n"), sym("refs"), sym("nref")],
                            vec![
                                sym("set!"),
                                sym("root"),
                                vec![
                                    sym("call"),
                                    "rt_w2p_xf_leaf_rebase",
                                    sym("root"),
                                    sym("refs"),
                                    sym("nref"),
                                    vec![sym("+"), sym("dst"), sym("n")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("nref")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("e"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("refs")], sym("i"), 8, 0]
                                ],
                                vec![sym("k"), sym("i64"), vec![sym("and"), sym("e"), 7]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("k"), 1],
                                    vec![sym("and"), vec![sym("=="), sym("k"), 3], vec![sym("not"), sym("capped")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("call"), "rt_w2p_sbin_register", vec![sym("-"), sym("e"), sym("k")]], 0],
                                    vec![sym("call-void"), "rt_gc_oom"]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), vec![sym("i64->val"), sym("root")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_w2p_xf_reloc_range", sym("dst"), sym("n")], 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("p"), sym("i64"), sym("dst")],
                                vec![sym("end"), sym("i64"), vec![sym("+"), sym("dst"), sym("n")]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("u<"), sym("p"), sym("end")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 176],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("pend"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 16]]],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("!="), sym("pend"), 0],
                                                    vec![sym("!="), sym("pend"), 1],
                                                    vec![sym("!="), sym("pend"), 2]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("call"), "rt_w1s_fut_weak_reg", sym("p"), sym("pend"), 0], 0],
                                                    vec![sym("call-void"), "rt_gc_oom"],
                                                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pend"), 56]], 0, 1]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), vec![sym("shr"), sym("hdr"), 8]]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("<"), sym("root"), 0],
                            vec![sym("!="), vec![sym("and"), sym("root"), 7], 0]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("i64->val"),
                                vec![sym("+"), sym("root"), vec![sym("xor"), sym("dst"), -9223372036854775808]]
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), sym("root")]]
                ]
            ]
        ]
    ]
}

/// Returns Wave 2 Parallel 5-class transfer block cache and cross-thread pack/unpack routines.
pub fn xa_air_rt_w2p_xfer_routines() -> Val {
    xa_air_rt_w2p_concat(
        vec![
            xa_air_rt_w2p_xfer_part_01(),
            xa_air_rt_w2p_xfer_part_02(),
            xa_air_rt_w2p_xfer_part_03(),
            xa_air_rt_w2p_xfer_fast_value(),
            xa_air_rt_w2p_xfer_part_04(),
            xa_air_rt_w2p_xfer_poa_routines(),
            xa_air_rt_w2p_xfer_part_05(),
            vec![xa_air_rt_w2p_xfer_pack_opt_form()],
            xa_air_rt_w2p_xfer_part_06(),
            xa_air_rt_w2p_xfer_unpack_routines()
        ]
    )
}

/// Part 1 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_env_get .. rt_w2p_ct_eq (7 routines).
// local
fn xa_air_rt_w2p_tcp_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_env_get",
            vec![vec![sym("key_ptr"), sym("i64")], vec![sym("key_len"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ep"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_envp"]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("ep"), 0], vec![sym("ret"), 0, 0]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("ent"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0]]],
                        vec![sym("if"), vec![sym("=="), sym("ent"), 0], vec![sym("ret"), 0, 0]],
                        vec![
                            sym("let"),
                            vec![vec![sym("match"), sym("i64"), 1], vec![sym("i"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("key_len")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("ce"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("ent")], sym("i")]
                                            ]
                                        ],
                                        vec![
                                            sym("ck"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("key_ptr")], sym("i")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("=="), sym("ce"), 0], vec![sym("!="), sym("ce"), sym("ck")]],
                                        vec![sym("progn"), vec![sym("set!"), sym("match"), 0], vec![sym("break")]]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("match"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("vptr"), sym("i64"), vec![sym("+"), sym("ent"), sym("key_len")]],
                                        vec![sym("vlen"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("vptr")], sym("vlen")]
                                            ],
                                            0
                                        ],
                                        vec![sym("set!"), sym("vlen"), vec![sym("+"), sym("vlen"), 1]]
                                    ],
                                    vec![sym("ret"), sym("vptr"), sym("vlen")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("ep"), vec![sym("+"), sym("ep"), 8]]
                ],
                vec![sym("ret"), 0, 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_cookie_get",
            None,
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("vp"), sym("i64")], vec![sym("vl"), sym("i64")]],
                vec![
                    sym("call"),
                    "rt_w2p_env_get",
                    vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_env_cookie"]],
                    18
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("vp"), 0],
                        vec![sym("<"), sym("vl"), 16],
                        vec![sym(">"), sym("vl"), 256]
                    ],
                    vec![sym("ret"), 0, 0]
                ],
                vec![sym("ret"), sym("vp"), sym("vl")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_parse_ipv4",
            vec![vec![sym("s_ptr"), sym("i64")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("slen"), 9],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("lc"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_localhost"]]],
                        vec![sym("eq_p"), sym("i64"), 1],
                        vec![sym("k"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), 9],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s_ptr")], sym("k")]
                                ],
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("lc")], sym("k")]
                                ]
                            ],
                            vec![sym("progn"), vec![sym("set!"), sym("eq_p"), 0], vec![sym("break")]]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("eq_p"), 0], vec![sym("ret"), 16777343]]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("out"), sym("i64"), 0],
                    vec![sym("shift"), sym("i64"), 0],
                    vec![sym("pos"), sym("i64"), 0],
                    vec![sym("oct"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("oct"), 4],
                    vec![sym("if"), vec![sym(">="), sym("pos"), sym("slen")], vec![sym("ret"), -1]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("d0"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s_ptr")], sym("pos")]
                                    ],
                                    48
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("d0"), 0], vec![sym(">"), sym("d0"), 9]],
                            vec![sym("ret"), -1]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("val_o"), sym("i64"), sym("d0")]],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("pos"), sym("slen")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("d"),
                                            sym("i64"),
                                            vec![
                                                sym("-"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s_ptr")], sym("pos")]
                                                ],
                                                48
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                        vec![sym("break")]
                                    ],
                                    vec![sym("set!"), sym("val_o"), vec![sym("+"), vec![sym("*"), sym("val_o"), 10], sym("d")]],
                                    vec![sym("if"), vec![sym(">"), sym("val_o"), 255], vec![sym("ret"), -1]],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("out"),
                                vec![sym("or"), sym("out"), vec![sym("shl"), sym("val_o"), sym("shift")]]
                            ],
                            vec![sym("set!"), sym("shift"), vec![sym("+"), sym("shift"), 8]],
                            vec![sym("set!"), sym("oct"), vec![sym("+"), sym("oct"), 1]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("oct"), 4],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym(">="), sym("pos"), sym("slen")],
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("s_ptr")], sym("pos")]
                                                ],
                                                46
                                            ]
                                        ],
                                        vec![sym("ret"), -1]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("pos"), sym("slen")], vec![sym("ret"), -1]],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_bind_addr",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("vp"), sym("i64")], vec![sym("vl"), sym("i64")]],
                vec![
                    sym("call"),
                    "rt_w2p_env_get",
                    vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_env_bind"]],
                    16
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("vp"), 0], vec![sym("=="), sym("vl"), 0]],
                    vec![sym("ret"), 16777343]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("ip"), sym("i64"), vec![sym("call"), "rt_w2p_parse_ipv4", sym("vp"), sym("vl")]]],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("ip"), 0],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_bind"]]
                    ],
                    vec![sym("ret"), sym("ip")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_hmac_sha256_raw",
            vec![
                vec![sym("k_ptr"), sym("i64")],
                vec![sym("k_len"), sym("i64")],
                vec![sym("m_ptr"), sym("i64")],
                vec![sym("m_len"), sym("i64")],
                vec![sym("out32"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_hmac_sha256_raw",
                sym("k_ptr"),
                sym("k_len"),
                sym("m_ptr"),
                sym("m_len"),
                sym("out32")
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_mac",
            vec![
                vec![sym("lbl8_ptr"), sym("i64")],
                vec![sym("n1_ptr"), sym("i64")],
                vec![sym("n2_ptr"), sym("i64")],
                vec![sym("out32"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("ck_p"), sym("i64")], vec![sym("ck_l"), sym("i64")]],
                vec![sym("call"), "rt_w2p_cookie_get"],
                vec![sym("if"), vec![sym("=="), sym("ck_p"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 72]]],
                    vec![sym("memcpy"), sym("buf"), vec![sym("i64->ptr"), sym("lbl8_ptr")], 8],
                    vec![sym("memcpy"), vec![sym("ptr+"), sym("buf"), 8], vec![sym("i64->ptr"), sym("n1_ptr")], 32],
                    vec![sym("memcpy"), vec![sym("ptr+"), sym("buf"), 40], vec![sym("i64->ptr"), sym("n2_ptr")], 32],
                    vec![
                        sym("call-void"),
                        "rt_w2p_hmac_sha256_raw",
                        sym("ck_p"),
                        sym("ck_l"),
                        vec![sym("ptr->i64"), sym("buf")],
                        72,
                        sym("out32")
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_ct_eq",
            vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("acc"), sym("i64"), 0], vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("set!"),
                        sym("acc"),
                        vec![
                            sym("or"),
                            sym("acc"),
                            vec![
                                sym("xor"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("a")], sym("i")]
                                ],
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("b")], sym("i")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("acc"), 0], 1, 0]]
            ]
        ]
    ]
}

/// Part 2 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_hs_reg .. rt_w2p_cpend_claim (3 routines).
// local
fn xa_air_rt_w2p_tcp_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_hs_reg",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("slots"), sym("i64"), vec![sym("sym-addr"), "rt_hs_slots"]],
                    vec![sym("v"), sym("i64"), vec![sym("+"), sym("fd"), 1]],
                    vec![sym("e_bit"), sym("i64"), vec![sym("shl"), 1, 40]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 32],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("slots"), vec![sym("shl"), sym("i"), 3]]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("sp"), 0], 0],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![sym("cas"), sym("i64"), sym("sp"), 0, 0, sym("v")],
                                        vec![sym("if"), sym("ok"), vec![sym("ret"), 1]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("start"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hs_next"]], 0, 1],
                                    31
                                ]
                            ],
                            vec![sym("d"), sym("i64"), 0],
                            vec![sym("ev_done"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("d"), 32],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("idx"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("start"), sym("d")], 31]],
                                    vec![
                                        sym("sp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("slots"), vec![sym("shl"), sym("idx"), 3]]]
                                    ],
                                    vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("u<"), sym("cur"), sym("e_bit")]],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![sym("cas"), sym("i64"), sym("sp"), 0, sym("cur"), vec![sym("or"), sym("cur"), sym("e_bit")]],
                                        vec![
                                            sym("if"),
                                            sym("ok"),
                                            vec![
                                                sym("progn"),
                                                vec![sym("sys-void"), sym("shutdown"), vec![sym("-"), sym("cur"), 1], 2],
                                                vec![
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    sym("sp"),
                                                    0,
                                                    vec![sym("or"), sym("cur"), vec![sym("shl"), 1, 41]]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("wt"), sym("i64"), 0]],
                                                    vec![
                                                        sym("while"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("<"), sym("wt"), 100000],
                                                            vec![sym("!="), vec![sym("load-acq"), sym("i64"), sym("sp"), 0], 0]
                                                        ],
                                                        vec![sym("sys-void"), sym("sched_yield")],
                                                        vec![sym("set!"), sym("wt"), vec![sym("+"), sym("wt"), 1]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("sp"), 0], 0],
                                                    vec![
                                                        sym("let-mv"),
                                                        vec![vec![sym("o2"), sym("i64")], vec![sym("ok2"), sym("b1")]],
                                                        vec![sym("cas"), sym("i64"), sym("sp"), 0, 0, sym("v")],
                                                        vec![sym("if"), sym("ok2"), vec![sym("ret"), 1]]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("ev_done"), 1],
                                                vec![sym("break")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("d"), vec![sym("+"), sym("d"), 1]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("ev_done"), 0], vec![sym("ret"), 0]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_hs_rel",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("slots"), sym("i64"), vec![sym("sym-addr"), "rt_hs_slots"]],
                    vec![sym("v"), sym("i64"), vec![sym("+"), sym("fd"), 1]],
                    vec![sym("e_bit"), sym("i64"), vec![sym("shl"), 1, 40]],
                    vec![sym("d_bit"), sym("i64"), vec![sym("shl"), 1, 41]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 32],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("slots"), vec![sym("shl"), sym("i"), 3]]]
                            ],
                            vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("cur"), sym("v")],
                                vec![sym("=="), sym("cur"), vec![sym("or"), sym("v"), sym("e_bit")]],
                                vec![sym("=="), sym("cur"), vec![sym("or"), sym("v"), sym("d_bit")]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("=="), 1, 1],
                                vec![sym("set!"), sym("cur"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("cur"), sym("v")],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![sym("cas"), sym("i64"), sym("sp"), 0, sym("v"), 0],
                                        vec![sym("if"), sym("ok"), vec![sym("ret"), 1]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("cur"), sym("e_bit")], 0],
                                    vec![sym("progn"), vec![sym("sys-void"), sym("sched_yield")], vec![sym("continue")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("cur"), sym("d_bit")], 0],
                                    vec![sym("progn"), vec![sym("store-rel"), sym("i64"), sym("sp"), 0, 0], vec![sym("ret"), 0]]
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_cpend_claim",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tbl"), sym("i64"), vec![sym("sym-addr"), "rt_conn_pend"]],
                    vec![
                        sym("s0"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cpend_next"]], 0, 1],
                            255
                        ]
                    ],
                    vec![sym("idx"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("s0"), 0], 1, sym("s0")]],
                    vec![sym("d"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("d"), 255],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("idx"), 3]]]
                            ],
                            vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), vec![sym("shr"), sym("cur"), 62], 1], 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("ng"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("+"), vec![sym("shr"), sym("cur"), 48], 1], 8191]
                                    ],
                                    vec![
                                        sym("nv"),
                                        sym("i64"),
                                        vec![sym("or"), vec![sym("shl"), sym("ng"), 48], vec![sym("shl"), 1, 62]]
                                    ]
                                ],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                    vec![sym("cas"), sym("i64"), sym("sp"), 0, sym("cur"), sym("nv")],
                                    vec![
                                        sym("if"),
                                        sym("ok"),
                                        vec![sym("ret"), vec![sym("or"), vec![sym("shl"), sym("ng"), 8], sym("idx")]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("idx"), vec![sym("+"), sym("idx"), 1]],
                    vec![sym("if"), vec![sym(">="), sym("idx"), 256], vec![sym("set!"), sym("idx"), 1]],
                    vec![sym("set!"), sym("d"), vec![sym("+"), sym("d"), 1]]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 3 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_read_exact .. rt_w2p_tcp_lock_until (3 routines).
// local
fn xa_air_rt_w2p_tcp_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_read_exact",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("off"), sym("i64"), 0],
                    vec![sym("pfd"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("apfd"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("ats"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("n")],
                    vec![
                        sym("impl"),
                        vec![sym("static"), vec![sym("progn")]],
                        vec![
                            sym("linux"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                                        0
                                    ],
                                    0
                                ],
                                vec![sym("ret"), 0]
                            ],
                            vec![sym("store"), sym("i32"), sym("pfd"), 0, vec![sym("trunc"), sym("i32"), sym("fd")]],
                            vec![sym("store"), sym("i16"), sym("pfd"), 4, vec![sym("trunc"), sym("i16"), 1]],
                            vec![sym("store"), sym("i16"), sym("pfd"), 6, vec![sym("trunc"), sym("i16"), 0]],
                            vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                            vec![sym("store"), sym("i64"), sym("ts"), 8, 100000000],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("prc"),
                                        sym("i64"),
                                        vec![
                                            sym("sys"),
                                            sym("ppoll"),
                                            vec![sym("ptr->i64"), sym("pfd")],
                                            1,
                                            vec![sym("ptr->i64"), sym("ts")],
                                            0,
                                            8
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("prc"), 0], vec![sym("=="), sym("prc"), -4]],
                                    vec![sym("continue")]
                                ]
                            ]
                        ],
                        vec![
                            sym("android"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                                        0
                                    ],
                                    0
                                ],
                                vec![sym("ret"), 0]
                            ],
                            vec![sym("store"), sym("i32"), sym("pfd"), 0, vec![sym("trunc"), sym("i32"), sym("fd")]],
                            vec![sym("store"), sym("i16"), sym("pfd"), 4, vec![sym("trunc"), sym("i16"), 1]],
                            vec![sym("store"), sym("i16"), sym("pfd"), 6, vec![sym("trunc"), sym("i16"), 0]],
                            vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                            vec![sym("store"), sym("i64"), sym("ts"), 8, 100000000],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("prc"),
                                        sym("i64"),
                                        vec![
                                            sym("sys"),
                                            sym("ppoll"),
                                            vec![sym("ptr->i64"), sym("pfd")],
                                            1,
                                            vec![sym("ptr->i64"), sym("ts")],
                                            0,
                                            8
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("prc"), 0], vec![sym("=="), sym("prc"), -4]],
                                    vec![sym("continue")]
                                ]
                            ]
                        ],
                        vec![
                            sym("apple"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                                        0
                                    ],
                                    0
                                ],
                                vec![sym("ret"), 0]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("apfd")],
                                0,
                                vec![sym("trunc"), sym("i32"), sym("fd")]
                            ],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("apfd")],
                                4,
                                vec![sym("trunc"), sym("i16"), 1]
                            ],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("apfd")],
                                6,
                                vec![sym("trunc"), sym("i16"), 0]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ats")], 0, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ats")], 8, 100000000],
                            vec![
                                sym("let"),
                                vec![vec![sym("prc"), sym("i64"), vec![sym("sys"), sym("ppoll"), sym("apfd"), 1, sym("ats"), 0, 8]]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("prc"), 0], vec![sym("=="), sym("prc"), -4]],
                                    vec![sym("continue")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sys"),
                                    sym("read"),
                                    sym("fd"),
                                    vec![sym("+"), sym("buf"), sym("off")],
                                    vec![sym("-"), sym("n"), sym("off")]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![sym("if"), vec![sym("<="), sym("rc"), 0], vec![sym("ret"), 0]],
                        vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]]
                    ]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_tcp_write_until",
            vec![
                vec![sym("fd"), sym("i64")],
                vec![sym("buf"), sym("i64")],
                vec![sym("cnt"), sym("i64")],
                vec![sym("dl_ns"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("off"), sym("i64"), 0],
                    vec![sym("pfd"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("off"), sym("cnt")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sys"),
                                    sym("sendto"),
                                    sym("fd"),
                                    vec![sym("+"), sym("buf"), sym("off")],
                                    vec![sym("-"), sym("cnt"), sym("off")],
                                    16448,
                                    0,
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("rc"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), sym("rc")]],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rc"), -4], vec![sym("continue")]],
                        vec![sym("if"), vec![sym("!="), sym("rc"), -11], vec![sym("ret"), -1]],
                        vec![
                            sym("let"),
                            vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("dl_ns")]],
                                vec![sym("ret"), -1]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("dl_ns"), sym("now")]]],
                                vec![sym("store"), sym("i64"), sym("ts"), 0, vec![sym("udiv"), sym("rem"), 1000000000]],
                                vec![sym("store"), sym("i64"), sym("ts"), 8, vec![sym("urem"), sym("rem"), 1000000000]],
                                vec![sym("store"), sym("i32"), sym("pfd"), 0, vec![sym("trunc"), sym("i32"), sym("fd")]],
                                vec![sym("store"), sym("i16"), sym("pfd"), 4, vec![sym("trunc"), sym("i16"), 4]],
                                vec![sym("store"), sym("i16"), sym("pfd"), 6, vec![sym("trunc"), sym("i16"), 0]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("prc"),
                                            sym("i64"),
                                            vec![
                                                sym("sys"),
                                                sym("ppoll"),
                                                vec![sym("ptr->i64"), sym("pfd")],
                                                1,
                                                vec![sym("ptr->i64"), sym("ts")],
                                                0,
                                                8
                                            ]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("prc"), -4], vec![sym("continue")]],
                                    vec![sym("if"), vec![sym("<="), sym("prc"), 0], vec![sym("ret"), -1]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("rev"),
                                                sym("i64"),
                                                vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("pfd"), 6]], 65535]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rev"), 56], 0], vec![sym("ret"), -1]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_tcp_lock_until",
            vec![vec![sym("lock_ptr"), sym("i64")], vec![sym("dl_ns"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), sym("lock_ptr")]],
                    vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("lp"), 0], 0],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![sym("cas"), sym("i64"), sym("lp"), 0, 0, 1],
                            vec![sym("if"), sym("ok"), vec![sym("ret"), 0]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("dl_ns")]],
                            vec![sym("ret"), -1]
                        ],
                        vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("ts"), 8, 100000],
                        vec![sym("sys-void"), sym("nanosleep"), vec![sym("ptr->i64"), sym("ts")], 0]
                    ]
                ],
                vec![sym("ret"), -1]
            ]
        ]
    ]
}

/// Part 4 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_nsec_server_hs .. rt_w2p_peer_lookup (3 routines).
// local
fn xa_air_rt_w2p_tcp_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_nsec_server_hs",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tv"), sym("ptr"), vec![sym("alloca"), 16]]],
                vec![sym("store"), sym("i64"), sym("tv"), 0, 5],
                vec![sym("store"), sym("i64"), sym("tv"), 8, 0],
                vec![
                    sym("if"),
                    vec![
                        sym("<"),
                        vec![sym("sys"), sym("setsockopt"), sym("fd"), 1, 20, vec![sym("ptr->i64"), sym("tv")], 16],
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("ck_p"), sym("i64")], vec![sym("ck_l"), sym("i64")]],
                    vec![sym("call"), "rt_w2p_cookie_get"],
                    vec![sym("if"), vec![sym("=="), sym("ck_p"), 0], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sbuf"), sym("ptr"), vec![sym("alloca"), 40]],
                        vec![sym("ns_p"), sym("i64"), vec![sym("+"), vec![sym("ptr->i64"), sym("sbuf")], 8]],
                        vec![sym("cbuf"), sym("ptr"), vec![sym("alloca"), 64]],
                        vec![sym("nc_p"), sym("i64"), vec![sym("ptr->i64"), sym("cbuf")]],
                        vec![sym("cmac_p"), sym("i64"), vec![sym("+"), sym("nc_p"), 32]],
                        vec![sym("exp_p"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                        vec![sym("smac_p"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]]
                    ],
                    vec![
                        sym("memcpy"),
                        sym("sbuf"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_nsec_magic"]]],
                        8
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("sys"), sym("getrandom"), sym("ns_p"), 32, 0], 32],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("wn1"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                        vec![sym("if"), vec![sym("<"), sym("wn1"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("if"),
                            vec![
                                sym("<"),
                                vec![
                                    sym("call"),
                                    "rt_w2p_tcp_write_until",
                                    sym("fd"),
                                    vec![sym("ptr->i64"), sym("sbuf")],
                                    40,
                                    vec![sym("+"), sym("wn1"), 5000000000]
                                ],
                                0
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("rrc"), sym("i64"), -4]],
                        vec![
                            sym("while"),
                            vec![sym("=="), sym("rrc"), -4],
                            vec![
                                sym("set!"),
                                sym("rrc"),
                                vec![sym("sys"), sym("recvfrom"), sym("fd"), sym("nc_p"), 64, 256, 0, 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("rrc"), 64], vec![sym("ret"), 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_w2p_mac",
                                vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_nsec_lbl_c"]],
                                sym("ns_p"),
                                sym("nc_p"),
                                sym("exp_p")
                            ],
                            0
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_w2p_ct_eq", sym("exp_p"), sym("cmac_p"), 32], 0],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_w2p_mac",
                                vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_nsec_lbl_s"]],
                                sym("nc_p"),
                                sym("ns_p"),
                                sym("smac_p")
                            ],
                            0
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_w2p_hs_rel", sym("fd")], 0],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cnt_p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_tcp_conn_cnt"]]],
                            vec![sym("prev"), sym("i64"), vec![sym("xadd"), sym("i64"), sym("cnt_p"), 0, 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("prev"), 128],
                            vec![
                                sym("progn"),
                                vec![sym("xadd"), sym("i64"), sym("cnt_p"), 0, -1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("wn_c"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("wn_c"), 0],
                                        vec![
                                            sym("call"),
                                            "rt_w2p_tcp_write_until",
                                            sym("fd"),
                                            vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_nsec_magic"]],
                                            8,
                                            vec![sym("+"), sym("wn_c"), 5000000000]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("wn2"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("<"), sym("wn2"), 0],
                                    vec![
                                        sym("<"),
                                        vec![
                                            sym("call"),
                                            "rt_w2p_tcp_write_until",
                                            sym("fd"),
                                            sym("smac_p"),
                                            32,
                                            vec![sym("+"), sym("wn2"), 5000000000]
                                        ],
                                        0
                                    ]
                                ],
                                vec![sym("progn"), vec![sym("xadd"), sym("i64"), sym("cnt_p"), 0, -1], vec![sym("ret"), 0]]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("tv"), 0, 30],
                        vec![sym("store"), sym("i64"), sym("tv"), 8, 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("<"),
                                vec![sym("sys"), sym("setsockopt"), sym("fd"), 1, 20, vec![sym("ptr->i64"), sym("tv")], 16],
                                0
                            ],
                            vec![sym("progn"), vec![sym("xadd"), sym("i64"), sym("cnt_p"), 0, -1], vec![sym("ret"), 0]]
                        ],
                        vec![sym("ret"), 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_nsec_client_hs",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tv"), sym("ptr"), vec![sym("alloca"), 16]]],
                vec![sym("store"), sym("i64"), sym("tv"), 0, 5],
                vec![sym("store"), sym("i64"), sym("tv"), 8, 0],
                vec![
                    sym("if"),
                    vec![
                        sym("<"),
                        vec![sym("sys"), sym("setsockopt"), sym("fd"), 1, 20, vec![sym("ptr->i64"), sym("tv")], 16],
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("ck_p"), sym("i64")], vec![sym("ck_l"), sym("i64")]],
                    vec![sym("call"), "rt_w2p_cookie_get"],
                    vec![sym("if"), vec![sym("=="), sym("ck_p"), 0], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sbuf"), sym("ptr"), vec![sym("alloca"), 40]],
                        vec![sym("ns_p"), sym("i64"), vec![sym("+"), vec![sym("ptr->i64"), sym("sbuf")], 8]],
                        vec![sym("cbuf"), sym("ptr"), vec![sym("alloca"), 64]],
                        vec![sym("nc_p"), sym("i64"), vec![sym("ptr->i64"), sym("cbuf")]],
                        vec![sym("cmac_p"), sym("i64"), vec![sym("+"), sym("nc_p"), 32]],
                        vec![sym("smac_rx"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]],
                        vec![sym("smac_exp"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("r1"), sym("i64"), -4]],
                        vec![
                            sym("while"),
                            vec![sym("=="), sym("r1"), -4],
                            vec![
                                sym("set!"),
                                sym("r1"),
                                vec![sym("sys"), sym("recvfrom"), sym("fd"), vec![sym("ptr->i64"), sym("sbuf")], 40, 256, 0, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("r1"), 40],
                            vec![
                                sym("progn"),
                                vec![sym("if"), vec![sym("=="), sym("r1"), 0], vec![sym("ret"), 2]],
                                vec![sym("if"), vec![sym(">"), sym("r1"), 0], vec![sym("ret"), 4]],
                                vec![sym("if"), vec![sym("=="), sym("r1"), -11], vec![sym("ret"), 3]],
                                vec![sym("ret"), 5]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), sym("sbuf"), 0],
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_nsec_magic"]]],
                                0
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("sys"), sym("getrandom"), sym("nc_p"), 32, 0], 32],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_w2p_mac",
                                vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_nsec_lbl_c"]],
                                sym("ns_p"),
                                sym("nc_p"),
                                sym("cmac_p")
                            ],
                            0
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("wn3"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                        vec![sym("if"), vec![sym("<"), sym("wn3"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("if"),
                            vec![
                                sym("<"),
                                vec![
                                    sym("call"),
                                    "rt_w2p_tcp_write_until",
                                    sym("fd"),
                                    sym("nc_p"),
                                    64,
                                    vec![sym("+"), sym("wn3"), 5000000000]
                                ],
                                0
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("r2"), sym("i64"), -4]],
                        vec![
                            sym("while"),
                            vec![sym("=="), sym("r2"), -4],
                            vec![
                                sym("set!"),
                                sym("r2"),
                                vec![sym("sys"), sym("recvfrom"), sym("fd"), sym("smac_rx"), 32, 256, 0, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("r2"), 32],
                            vec![sym("ret"), vec![sym("if"), vec![sym(">"), sym("r2"), 0], 2, 0]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_w2p_mac",
                                vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_nsec_lbl_s"]],
                                sym("nc_p"),
                                sym("ns_p"),
                                sym("smac_exp")
                            ],
                            0
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_w2p_ct_eq", sym("smac_exp"), sym("smac_rx"), 32], 0],
                        vec![sym("ret"), 0]
                    ],
                    vec![sym("store"), sym("i64"), sym("tv"), 0, 0],
                    vec![sym("store"), sym("i64"), sym("tv"), 8, 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("<"),
                            vec![sym("sys"), sym("setsockopt"), sym("fd"), 1, 20, vec![sym("ptr->i64"), sym("tv")], 16],
                            0
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_peer_lookup",
            vec![vec![sym("nid"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("plk"), sym("i64"), vec![sym("sym-addr"), "rt_peer_lock"]],
                    vec![sym("bkt"), sym("i64"), vec![sym("and"), sym("nid"), 255]],
                    vec![sym("bkts"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_peer_buckets"]]]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("plk")],
                vec![
                    sym("let"),
                    vec![vec![sym("cur"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("bkts"), sym("bkt"), 8, 0]]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("nid")],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_spin_unlock", sym("plk")],
                                vec![sym("ret"), sym("cur")]
                            ]
                        ],
                        vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("plk")],
                    vec![sym("ret"), 0]
                ]
            ]
        ]
    ]
}

/// Part 5 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_validate_wire (1 routine).
// local
fn xa_air_rt_w2p_tcp_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_validate_wire",
            vec![
                vec![sym("cur"), sym("i64")],
                vec![sym("end"), sym("i64")],
                vec![sym("depth"), sym("i64")],
                vec![sym("sym_bgt_ptr"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym(">="), sym("depth"), 256], vec![sym("u>="), sym("cur"), sym("end")]],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("sym_bgt_ptr")]],
                    vec![sym("nb"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("bp"), 8], 1]]
                ],
                vec![sym("if"), vec![sym("<"), sym("nb"), 0], vec![sym("ret"), 0]],
                vec![sym("store"), sym("i64"), sym("bp"), 8, sym("nb")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("op"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cur")], 0]]
                    ]
                ],
                vec![sym("set!"), sym("cur"), vec![sym("+"), sym("cur"), 1]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 1],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 8], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let"),
                            vec![vec![sym("xv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("sar"), vec![sym("shl"), sym("xv"), 3], 3], sym("xv")],
                                vec![sym("ret"), 0]
                            ],
                            vec![sym("ret"), vec![sym("+"), sym("cur"), 8]]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("op"), 0], vec![sym("ret"), sym("cur")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 5],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("c"), sym("i64"), sym("cur")],
                            vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("sym_bgt_ptr")]],
                            vec![sym("d1"), sym("i64"), vec![sym("+"), sym("depth"), 1]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let"),
                                vec![vec![sym("handled"), sym("i64"), 0]],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("<"), sym("d1"), 256], vec![sym("u<"), sym("c"), sym("end")]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("eop"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("c")], 0]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("eop"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("nb1"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("bp"), 8], 1]]],
                                                vec![sym("if"), vec![sym("<"), sym("nb1"), 0], vec![sym("ret"), 0]],
                                                vec![sym("store"), sym("i64"), sym("bp"), 8, sym("nb1")],
                                                vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]],
                                                vec![sym("set!"), sym("handled"), 1]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), sym("eop"), 1],
                                                    vec![sym("u<="), vec![sym("+"), sym("c"), 9], sym("end")]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![sym("nb1"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("bp"), 8], 1]],
                                                        vec![sym("xv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 1]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("<"), sym("nb1"), 0],
                                                            vec![sym("!="), vec![sym("sar"), vec![sym("shl"), sym("xv"), 3], 3], sym("xv")]
                                                        ],
                                                        vec![sym("ret"), 0]
                                                    ],
                                                    vec![sym("store"), sym("i64"), sym("bp"), 8, sym("nb1")],
                                                    vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 9]],
                                                    vec![sym("set!"), sym("handled"), 1]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("handled"), 0],
                                    vec![
                                        sym("set!"),
                                        sym("c"),
                                        vec![sym("call"), "rt_w2p_validate_wire", sym("c"), sym("end"), sym("d1"), sym("sym_bgt_ptr")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("c"), 0], vec![sym("u>="), sym("c"), sym("end")]],
                                vec![sym("ret"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("c")], 0]],
                                    5
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("nb2"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("bp"), 8], 1]]],
                                    vec![sym("if"), vec![sym("<"), sym("nb2"), 0], vec![sym("ret"), 0]],
                                    vec![sym("store"), sym("i64"), sym("bp"), 8, sym("nb2")],
                                    vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("<"), sym("d1"), 256],
                                        vec![
                                            sym("=="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("c")], 0]],
                                            0
                                        ]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("nb3"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("bp"), 8], 1]]],
                                        vec![sym("if"), vec![sym("<"), sym("nb3"), 0], vec![sym("ret"), 0]],
                                        vec![sym("store"), sym("i64"), sym("bp"), 8, sym("nb3")],
                                        vec![sym("ret"), vec![sym("+"), sym("c"), 1]]
                                    ],
                                    vec![
                                        sym("ret"),
                                        vec![sym("call"), "rt_w2p_validate_wire", sym("c"), sym("end"), sym("d1"), sym("sym_bgt_ptr")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("op"), 3], vec![sym("=="), sym("op"), 22]],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("n"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                                ],
                                vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 4]]
                            ],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("n"), vec![sym("-"), sym("end"), sym("p0")]],
                                    0,
                                    vec![sym("+"), sym("p0"), sym("n")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 4],
                    vec![
                        sym("progn"),
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("bgt"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sym_bgt_ptr")], 0]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<="), sym("bgt"), 0], vec![sym("ret"), 0]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("sym_bgt_ptr")],
                                0,
                                vec![sym("-"), sym("bgt"), 1]
                            ]
                        ],
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("n"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                                ],
                                vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 4]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u>"), sym("n"), 4096],
                                    vec![sym("u>"), sym("n"), vec![sym("-"), sym("end"), sym("p0")]]
                                ],
                                vec![sym("ret"), 0]
                            ],
                            vec![sym("ret"), vec![sym("+"), sym("p0"), sym("n")]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("op"), 6], vec![sym("=="), sym("op"), 7]],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("cnt0"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                                ],
                                vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 4]],
                                vec![sym("rem"), sym("i64"), vec![sym("-"), sym("end"), sym("p0")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("op"), 7],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("mb"),
                                            sym("i64"),
                                            vec![
                                                sym("-"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sym_bgt_ptr")], 16],
                                                sym("cnt0")
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("<"), sym("mb"), 0],
                                            vec![sym("u>"), sym("cnt0"), vec![sym("shr"), sym("rem"), 1]]
                                        ],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sym_bgt_ptr")], 16, sym("mb")],
                                    vec![sym("set!"), sym("cnt0"), vec![sym("shl"), sym("cnt0"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u>"), sym("cnt0"), sym("rem")],
                                        vec![
                                            sym("u>"),
                                            sym("cnt0"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sym_bgt_ptr")], 8]
                                        ]
                                    ],
                                    vec![sym("ret"), 0]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("c"), sym("i64"), sym("p0")], vec![sym("i"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), sym("cnt0")],
                                    vec![
                                        sym("set!"),
                                        sym("c"),
                                        vec![
                                            sym("call"),
                                            "rt_w2p_validate_wire",
                                            sym("c"),
                                            sym("end"),
                                            vec![sym("+"), sym("depth"), 1],
                                            sym("sym_bgt_ptr")
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), sym("c"), 0], vec![sym("ret"), 0]],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![sym("ret"), sym("c")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("op"), 8], vec![sym("=="), sym("op"), 11]],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym("u>"), vec![sym("+"), sym("cur"), 8], sym("end")],
                            0,
                            vec![sym("+"), sym("cur"), 8]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 2],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 12], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("sg"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                vec![
                                    sym("nl"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 8]]
                                ],
                                vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 12]],
                                vec![sym("lb"), sym("i64"), vec![sym("shl"), sym("nl"), 2]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("and"), vec![sym("!="), sym("sg"), 1], vec![sym("!="), sym("sg"), -1]],
                                    vec![sym("=="), sym("nl"), 0],
                                    vec![sym("u>"), sym("nl"), 65536],
                                    vec![sym("u>"), sym("lb"), vec![sym("-"), sym("end"), sym("p0")]]
                                ],
                                vec![sym("ret"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("p0")], vec![sym("-"), sym("nl"), 1], 4, 0],
                                    0
                                ],
                                vec![sym("ret"), 0]
                            ],
                            vec![sym("ret"), vec![sym("+"), sym("p0"), sym("lb")]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("op"), 12],
                        vec![sym("=="), sym("op"), 21],
                        vec![sym("=="), sym("op"), 15],
                        vec![sym("=="), sym("op"), 16],
                        vec![sym("=="), sym("op"), 17],
                        vec![sym("=="), sym("op"), 18]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("cnt"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                                ],
                                vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 4]],
                                vec![
                                    sym("eb"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("=="), sym("op"), 12], vec![sym("=="), sym("op"), 21]],
                                        8,
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("=="), sym("op"), 16], vec![sym("=="), sym("op"), 17]],
                                            4,
                                            1
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("maxc"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("=="), sym("op"), 12], vec![sym("=="), sym("op"), 21]],
                                        33554430,
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("=="), sym("op"), 16], vec![sym("=="), sym("op"), 17]],
                                            134217724,
                                            vec![sym("if"), vec![sym("=="), sym("op"), 15], 67108864, 268435456]
                                        ]
                                    ]
                                ],
                                vec![sym("db"), sym("i64"), vec![sym("*"), sym("cnt"), sym("eb")]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("u>"), sym("cnt"), sym("maxc")],
                                    vec![sym("u>"), sym("db"), vec![sym("-"), sym("end"), sym("p0")]]
                                ],
                                vec![sym("ret"), 0]
                            ],
                            vec![sym("ret"), vec![sym("+"), sym("p0"), sym("db")]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("op"), 13], vec![sym("=="), sym("op"), 14]],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("nf"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("u>"), sym("nf"), 33554432], vec![sym("ret"), 0]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_w2p_validate_wire",
                                            vec![sym("+"), sym("cur"), 4],
                                            sym("end"),
                                            vec![sym("+"), sym("depth"), 1],
                                            sym("sym_bgt_ptr")
                                        ]
                                    ],
                                    vec![sym("db"), sym("i64"), vec![sym("shl"), sym("nf"), 3]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("c"), 0],
                                        vec![sym("u>"), sym("db"), vec![sym("-"), sym("end"), sym("c")]]
                                    ],
                                    vec![sym("ret"), 0]
                                ],
                                vec![sym("ret"), vec![sym("+"), sym("c"), sym("db")]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 6 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcl_reserve (1 routine).
// local
fn xa_air_rt_w2p_tcp_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_tcl_reserve",
            vec![vec![sym("fd"), sym("i64")], vec![sym("tok"), sym("i64")], vec![sym("plen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("raw_ab"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("plen"), 4119], -4096]],
                    vec![sym("nsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]],
                    vec![
                        sym("ab"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<="), sym("raw_ab"), sym("nsz")], sym("nsz"), sym("raw_ab")]
                    ],
                    vec![sym("idx"), sym("i64"), vec![sym("and"), sym("tok"), 255]],
                    vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("tok"), 8]],
                    vec![
                        sym("cslot"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![sym("+"), vec![sym("sym-addr"), "rt_conn_pend"], vec![sym("shl"), sym("idx"), 3]]
                        ]
                    ],
                    vec![sym("gptr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_remote_pend"]]],
                    vec![sym("bms"), sym("i64"), 1],
                    vec![sym("waited"), sym("i64"), 0],
                    vec![sym("t0"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]],
                    vec![sym("pfd"), sym("ptr"), vec![sym("alloca"), 8]],
                    vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("avail"), sym("ptr"), vec![sym("alloca"), 8]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("c_ok"), sym("i64"), 0], vec![sym("after_c"), sym("i64"), 0]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("idx"), 0],
                            vec![sym("set!"), sym("c_ok"), 1],
                            vec![
                                sym("while"),
                                vec![sym("=="), 1, 1],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("cslot"), 0]],
                                        vec![sym("cgen"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("cur"), 48], 8191]],
                                        vec![sym("cnt"), sym("i64"), vec![sym("and"), sym("cur"), 1099511627775]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("cgen"), sym("gen")],
                                        vec![sym("progn"), vec![sym("set!"), sym("c_ok"), 1], vec![sym("break")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("cnt"), 0],
                                            vec![sym("u>"), vec![sym("+"), sym("cnt"), sym("ab")], 16777216]
                                        ],
                                        vec![sym("break")]
                                    ],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![sym("cas"), sym("i64"), sym("cslot"), 0, sym("cur"), vec![sym("+"), sym("cur"), sym("ab")]],
                                        vec![
                                            sym("if"),
                                            sym("ok"),
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("c_ok"), 1],
                                                vec![sym("set!"), sym("after_c"), vec![sym("+"), sym("cnt"), sym("ab")]],
                                                vec![sym("break")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("c_ok"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("gp"), sym("i64"), vec![sym("xadd"), sym("i64"), sym("gptr"), 0, sym("ab")]],
                                    vec![sym("gtot"), sym("i64"), vec![sym("+"), sym("gp"), sym("ab")]],
                                    vec![
                                        sym("cap"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym("!="), sym("idx"), 0], vec![sym("u<="), sym("after_c"), 262144]],
                                            301989888,
                                            268435456
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("u<="), sym("gtot"), sym("cap")], vec![sym("ret"), 1]],
                                vec![sym("xadd"), sym("i64"), sym("gptr"), 0, vec![sym("-"), 0, sym("ab")]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("idx"), 0],
                                    vec![
                                        sym("while"),
                                        vec![sym("=="), 1, 1],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("cslot"), 0]],
                                                vec![sym("cgen"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("cur"), 48], 8191]],
                                                vec![sym("cnt"), sym("i64"), vec![sym("and"), sym("cur"), 1099511627775]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("!="), sym("cgen"), sym("gen")], vec![sym("u<"), sym("cnt"), sym("ab")]],
                                                vec![sym("break")]
                                            ],
                                            vec![
                                                sym("let-mv"),
                                                vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                                vec![sym("cas"), sym("i64"), sym("cslot"), 0, sym("cur"), vec![sym("-"), sym("cur"), sym("ab")]],
                                                vec![sym("if"), sym("ok"), vec![sym("break")]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_w1s_now_ns"]]],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">="), sym("t0"), 0], vec![sym(">="), sym("now"), 0]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), vec![sym("-"), sym("now"), sym("t0")], 30000000000],
                                    vec![sym("ret"), 0]
                                ],
                                vec![sym("if"), vec![sym(">="), sym("waited"), 30000], vec![sym("ret"), 0]]
                            ]
                        ],
                        vec![sym("store"), sym("i32"), sym("pfd"), 0, vec![sym("trunc"), sym("i32"), sym("fd")]],
                        vec![
                            sym("impl"),
                            vec![sym("apple"), vec![sym("store"), sym("i16"), sym("pfd"), 4, vec![sym("trunc"), sym("i16"), 0]]],
                            vec![
                                sym("portable"),
                                vec![sym("store"), sym("i16"), sym("pfd"), 4, vec![sym("trunc"), sym("i16"), 8192]]
                            ]
                        ],
                        vec![sym("store"), sym("i16"), sym("pfd"), 6, vec![sym("trunc"), sym("i16"), 0]],
                        vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("ts"), 8, vec![sym("*"), sym("bms"), 1000000]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("prc"),
                                    sym("i64"),
                                    vec![
                                        sym("sys"),
                                        sym("ppoll"),
                                        vec![sym("ptr->i64"), sym("pfd")],
                                        1,
                                        vec![sym("ptr->i64"), sym("ts")],
                                        0,
                                        8
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("prc"), -4], vec![sym("continue")]],
                            vec![sym("if"), vec![sym("<"), sym("prc"), 0], vec![sym("ret"), 0]],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("prc"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("rev"),
                                            sym("i64"),
                                            vec![sym("and"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("pfd"), 6]], 65535]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("rev"), 56], 0], vec![sym("ret"), 0]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("and"), sym("rev"), 8192], 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), sym("avail"), 0, 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("irc"),
                                                        sym("i64"),
                                                        vec![sym("sys"), sym("ioctl"), sym("fd"), 21531, vec![sym("ptr->i64"), sym("avail")]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym(">="), sym("irc"), 0],
                                                        vec![
                                                            sym("u<"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("avail"), 0]],
                                                            sym("plen")
                                                        ]
                                                    ],
                                                    vec![sym("ret"), 0]
                                                ]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("ts"), 0, 0],
                                            vec![sym("store"), sym("i64"), sym("ts"), 8, vec![sym("*"), sym("bms"), 1000000]],
                                            vec![sym("sys-void"), sym("nanosleep"), vec![sym("ptr->i64"), sym("ts")], 0]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("waited"), vec![sym("+"), sym("waited"), sym("bms")]],
                        vec![sym("set!"), sym("bms"), vec![sym("shl"), sym("bms"), 1]],
                        vec![sym("if"), vec![sym(">"), sym("bms"), 50], vec![sym("set!"), sym("bms"), 50]]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 7 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcp_conn_loop (1 routine).
// local
fn xa_air_rt_w2p_tcp_part_07() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_tcp_conn_loop",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cnt_a_i"), sym("i64"), vec![sym("sym-addr"), "rt_tcp_conn_cnt"]],
                    vec![sym("hs_ok"), sym("i64"), 0],
                    vec![sym("tok"), sym("i64"), 0],
                    vec![sym("claimed"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cnt_a_i")], 0], 128],
                    vec![sym("set!"), sym("hs_ok"), vec![sym("call"), "rt_w2p_nsec_server_hs", sym("fd")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("hs_ok"), 1],
                    vec![sym("call"), "rt_w2p_hs_rel", sym("fd")],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("tok"), vec![sym("call"), "rt_w2p_cpend_claim"]],
                        vec![sym("set!"), sym("claimed"), 1],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("hdr_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                                vec![sym("bgt_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 24]]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("=="), 1, 1],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("call"), "rt_w2p_read_exact", sym("fd"), sym("hdr_i"), 12], 0],
                                    vec![sym("break")]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("hp"), sym("ptr"), vec![sym("i64->ptr"), sym("hdr_i")]],
                                        vec![
                                            sym("plen"),
                                            sym("i64"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("hp"), 0]]
                                        ],
                                        vec![sym("dst_pid"), sym("i64"), vec![sym("load"), sym("i64"), sym("hp"), 4]]
                                    ],
                                    vec![sym("if"), vec![sym("u>"), sym("plen"), 16777216], vec![sym("break")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("call"), "rt_w2p_tcl_reserve", sym("fd"), sym("tok"), sym("plen")], 0],
                                        vec![sym("break")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("msg"), sym("i64"), vec![sym("call"), "rt_w2p_msg_alloc", sym("plen")]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("msg"), 0],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("raw_ab"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("plen"), 4119], -4096]],
                                                    vec![sym("nsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]],
                                                    vec![
                                                        sym("ab"),
                                                        sym("i64"),
                                                        vec![sym("if"), vec![sym("<="), sym("raw_ab"), sym("nsz")], sym("nsz"), sym("raw_ab")]
                                                    ],
                                                    vec![sym("cidx"), sym("i64"), vec![sym("and"), sym("tok"), 255]],
                                                    vec![sym("cgen0"), sym("i64"), vec![sym("shr"), sym("tok"), 8]]
                                                ],
                                                vec![
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_remote_pend"]],
                                                    0,
                                                    vec![sym("-"), 0, sym("ab")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("cidx"), 0],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("csp"),
                                                                sym("ptr"),
                                                                vec![
                                                                    sym("i64->ptr"),
                                                                    vec![sym("+"), vec![sym("sym-addr"), "rt_conn_pend"], vec![sym("shl"), sym("cidx"), 3]]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("while"),
                                                            vec![sym("=="), 1, 1],
                                                            vec![
                                                                sym("let*"),
                                                                vec![
                                                                    vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("csp"), 0]],
                                                                    vec![sym("cg"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("cur"), 48], 8191]],
                                                                    vec![sym("cnt"), sym("i64"), vec![sym("and"), sym("cur"), 1099511627775]]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("or"), vec![sym("!="), sym("cg"), sym("cgen0")], vec![sym("u<"), sym("cnt"), sym("ab")]],
                                                                    vec![sym("break")]
                                                                ],
                                                                vec![
                                                                    sym("let-mv"),
                                                                    vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                                                    vec![sym("cas"), sym("i64"), sym("csp"), 0, sym("cur"), vec![sym("-"), sym("cur"), sym("ab")]],
                                                                    vec![sym("if"), sym("ok"), vec![sym("break")]]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("break")]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("msg")],
                                            16,
                                            vec![
                                                sym("or"),
                                                vec![sym("shl"), 1, 62],
                                                vec![sym("shl"), 1, 61],
                                                vec![sym("shl"), sym("tok"), 32],
                                                sym("plen")
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym(">"), sym("plen"), 0],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("call"), "rt_w2p_read_exact", sym("fd"), vec![sym("+"), sym("msg"), 24], sym("plen")],
                                                    0
                                                ]
                                            ],
                                            vec![sym("progn"), vec![sym("call-void"), "rt_w2p_msg_free", sym("msg")], vec![sym("break")]]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bgt_i")], 0, 1024],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bgt_i")], 8, 262144],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bgt_i")], 16, 65536],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("vend"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_w2p_validate_wire",
                                                        vec![sym("+"), sym("msg"), 24],
                                                        vec![sym("+"), vec![sym("+"), sym("msg"), 24], sym("plen")],
                                                        0,
                                                        sym("bgt_i")
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("vend"), vec![sym("+"), vec![sym("+"), sym("msg"), 24], sym("plen")]],
                                                vec![sym("progn"), vec![sym("call-void"), "rt_w2p_msg_free", sym("msg")], vec![sym("break")]]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("dst_node"), sym("i64"), vec![sym("shr"), sym("dst_pid"), 32]],
                                                vec![sym("dst_local"), sym("i64"), vec![sym("and"), sym("dst_pid"), 4294967295]],
                                                vec![
                                                    sym("my_node"),
                                                    sym("i64"),
                                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("dst_node"), sym("my_node")],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("act"), sym("i64"), vec![sym("call"), "rt_w2p_actor_lookup", sym("dst_local")]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("=="), sym("act"), 0],
                                                            vec![sym("=="), vec![sym("call"), "rt_w2p_actor_send_if_alive", sym("act"), sym("msg")], 0]
                                                        ],
                                                        vec![sym("call-void"), "rt_w2p_msg_free", sym("msg")]
                                                    ]
                                                ],
                                                vec![sym("call-void"), "rt_w2p_msg_free", sym("msg")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("claimed"), 0],
                        vec![sym("!="), vec![sym("and"), sym("tok"), 255], 0]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("idx"), sym("i64"), vec![sym("and"), sym("tok"), 255]],
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), vec![sym("sym-addr"), "rt_conn_pend"], vec![sym("shl"), sym("idx"), 3]]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let"),
                                vec![vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("sp"), 0]]],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                    vec![
                                        sym("cas"),
                                        sym("i64"),
                                        sym("sp"),
                                        0,
                                        sym("cur"),
                                        vec![sym("and"), sym("cur"), vec![sym("xor"), -1, vec![sym("shl"), 1, 62]]]
                                    ],
                                    vec![sym("if"), sym("ok"), vec![sym("break")]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("hs_ok"), 1],
                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("cnt_a_i")], 0, -1]
                ],
                vec![sym("sys-void"), sym("close"), sym("fd")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584]],
                        vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592]],
                        vec![sym("tid"), sym("i64"), vec![sym("call"), "rt_pal_thread_handle"]]
                    ],
                    vec![sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
                ]
            ]
        ]
    ]
}

/// Part 8 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcp_accept_loop (1 routine).
// local
fn xa_air_rt_w2p_tcp_part_08() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_tcp_accept_loop",
            vec![vec![sym("lfd"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("one_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 4]]],
                    vec![sym("ts_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                    vec![sym("pfd"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("pts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), sym("one_i")],
                    0,
                    vec![sym("trunc"), sym("i32"), 1]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts_i")], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts_i")], 8, 50000000],
                vec![
                    sym("impl"),
                    vec![sym("apple"), vec![sym("call-void"), "rt_pal_fcntl_nonblock", sym("lfd"), 1]],
                    vec![sym("portable"), vec![sym("progn")]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![sym("call-void"), "rt_w2p_reap_dead_threads"],
                    vec![
                        sym("impl"),
                        vec![
                            sym("apple"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                                        0
                                    ],
                                    0
                                ],
                                vec![sym("break")]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("pfd")],
                                0,
                                vec![sym("trunc"), sym("i32"), sym("lfd")]
                            ],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("pfd")],
                                4,
                                vec![sym("trunc"), sym("i16"), 1]
                            ],
                            vec![
                                sym("store"),
                                sym("i16"),
                                vec![sym("i64->ptr"), sym("pfd")],
                                6,
                                vec![sym("trunc"), sym("i16"), 0]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pts")], 0, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pts")], 8, 100000000],
                            vec![
                                sym("let"),
                                vec![vec![sym("prc"), sym("i64"), vec![sym("sys"), sym("ppoll"), sym("pfd"), 1, sym("pts"), 0, 8]]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("prc"), 0], vec![sym("=="), sym("prc"), -4]],
                                    vec![sym("continue")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                                        0
                                    ],
                                    0
                                ],
                                vec![sym("break")]
                            ]
                        ],
                        vec![sym("portable"), vec![sym("progn")]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("cfd"), sym("i64"), vec![sym("sys"), sym("accept4"), sym("lfd"), 0, 0, 524288]]],
                        vec![sym("if"), vec![sym("=="), sym("cfd"), -4], vec![sym("continue")]],
                        vec![
                            sym("impl"),
                            vec![sym("apple"), vec![sym("if"), vec![sym("=="), sym("cfd"), -11], vec![sym("continue")]]],
                            vec![sym("portable"), vec![sym("progn")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("cfd"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("cfd"), -9],
                                        vec![sym("=="), sym("cfd"), -22],
                                        vec![sym("=="), sym("cfd"), -88]
                                    ],
                                    vec![sym("break")]
                                ],
                                vec![sym("sys-void"), sym("nanosleep"), sym("ts_i"), 0],
                                vec![sym("continue")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("call"), "rt_w2p_hs_reg", sym("cfd")], 0],
                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("cfd")], vec![sym("continue")]]
                        ],
                        vec![sym("sys-void"), sym("setsockopt"), sym("cfd"), 6, 1, sym("one_i"), 4],
                        vec![
                            sym("impl"),
                            vec![
                                sym("apple"),
                                vec![
                                    sym("let"),
                                    vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("tc"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                            vec![sym("sys-void"), sym("close"), sym("cfd")],
                                            vec![sym("continue")]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592, 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("tid"),
                                                sym("i64"),
                                                vec![
                                                    sym("call"),
                                                    "rt_pal_thread_spawn_tc_lib",
                                                    vec![sym("sym-addr"), "rt_w2p_tcp_conn_loop"],
                                                    sym("cfd"),
                                                    sym("tc"),
                                                    vec![sym("ptr->i64"), vec![sym("alloca"), 8]],
                                                    1
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("tid"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                                vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                                vec![sym("sys-void"), sym("close"), sym("cfd")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("portable"),
                                vec![
                                    sym("let"),
                                    vec![vec![sym("stk"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 2097152, 3, 34, -1, 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("stk"), 0], vec![sym("u>"), sym("stk"), -4096]],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                            vec![sym("sys-void"), sym("close"), sym("cfd")],
                                            vec![sym("continue")]
                                        ]
                                    ],
                                    vec![sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("tc"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, vec![sym("+"), sym("stk"), 131072], 0, 0, 0]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("tc"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                                vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                                vec![sym("sys-void"), sym("close"), sym("cfd")],
                                                vec![sym("continue")]
                                            ]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584, sym("stk")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592, 2097152],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("tid"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_pal_spawn_thread",
                                                        vec![sym("sym-addr"), "rt_w2p_tcp_conn_loop"],
                                                        sym("cfd"),
                                                        sym("stk"),
                                                        2097152,
                                                        sym("tc"),
                                                        1
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u>"), sym("tid"), -4096],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                                    vec![sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                                    vec![sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                                                    vec![sym("sys-void"), sym("close"), sym("cfd")]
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
                    sym("let"),
                    vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                    vec![
                        sym("call-void"),
                        "rt_w2p_dead_push",
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592],
                        sym("tc"),
                        vec![sym("call"), "rt_pal_thread_handle"]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 9 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_b_node_listen (1 routine).
// local
fn xa_air_rt_w2p_tcp_part_09() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_node_listen",
            vec![vec![sym("node_id"), sym("val")], vec![sym("port"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 8],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_clone_err"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("node_id")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("port")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wn"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wp"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ni"), sym("i64"), vec![sym("sar"), sym("wn"), 3]],
                        vec![sym("pi"), sym("i64"), vec![sym("sar"), sym("wp"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("ni"), 0], vec![sym("=="), sym("ni"), 4294967295]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_id0"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("ni"), 0],
                            vec![sym("u>"), sym("ni"), 4294967295],
                            vec![sym("<"), sym("pi"), 0],
                            vec![sym(">"), sym("pi"), 65535]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("ck_p"), sym("i64")], vec![sym("ck_l"), sym("i64")]],
                        vec![sym("call"), "rt_w2p_cookie_get"],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ck_p"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_cookie"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("baddr"), sym("i64"), vec![sym("call"), "rt_w2p_bind_addr"]]],
                        vec![sym("call-void"), "rt_w2p_enter_multicore"],
                        vec![sym("call"), "rt_w2p_actor_ensure_self"],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]],
                            0,
                            sym("ni")
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_port"]],
                            0,
                            sym("pi")
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("lid"), sym("i64"), vec![sym("and"), vec![sym("tc-load"), sym("thread-kind")], 4294967295]]],
                            vec![
                                sym("tc-store"),
                                sym("thread-kind"),
                                vec![sym("or"), vec![sym("shl"), sym("ni"), 32], sym("lid")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("fd"), sym("i64"), vec![sym("sys"), sym("socket"), 2, 524289, 0]]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("fd"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_net_err"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("one"), sym("ptr"), vec![sym("alloca"), 4]],
                                    vec![sym("sa"), sym("ptr"), vec![sym("alloca"), 16]]
                                ],
                                vec![sym("store"), sym("i32"), sym("one"), 0, vec![sym("trunc"), sym("i32"), 1]],
                                vec![sym("sys-void"), sym("setsockopt"), sym("fd"), 1, 2, vec![sym("ptr->i64"), sym("one")], 4],
                                vec![sym("memset"), sym("sa"), vec![sym("trunc"), sym("i8"), 0], 16],
                                vec![sym("store"), sym("i16"), sym("sa"), 0, vec![sym("trunc"), sym("i16"), 2]],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("sa"),
                                    2,
                                    vec![sym("trunc"), sym("i8"), vec![sym("shr"), sym("pi"), 8]]
                                ],
                                vec![sym("store"), sym("i8"), sym("sa"), 3, vec![sym("trunc"), sym("i8"), sym("pi")]],
                                vec![sym("store"), sym("i32"), sym("sa"), 4, vec![sym("trunc"), sym("i32"), sym("baddr")]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("sys"), sym("bind"), sym("fd"), vec![sym("ptr->i64"), sym("sa")], 16], 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("sys-void"), sym("close"), sym("fd")],
                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_net_err"]],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("sys"), sym("listen"), sym("fd"), 64], 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("sys-void"), sym("close"), sym("fd")],
                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_net_err"]],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ],
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]],
                                    0,
                                    sym("fd")
                                ],
                                vec![
                                    sym("impl"),
                                    vec![
                                        sym("apple"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, 0, 0, 0, 0]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("tc"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_clone_err"]],
                                                    vec![sym("ret"), vec![None]]
                                                ]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("tid"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("call"),
                                                            "rt_pal_thread_spawn_tc_lib",
                                                            vec![sym("sym-addr"), "rt_w2p_tcp_accept_loop"],
                                                            sym("fd"),
                                                            sym("tc"),
                                                            vec![sym("ptr->i64"), vec![sym("alloca"), 8]],
                                                            1
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("<"), sym("tid"), 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                                        vec![sym("sys-void"), sym("close"), sym("fd")],
                                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_clone_err"]],
                                                        vec![sym("ret"), vec![None]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("ret"), vec![sym("true")]]
                                    ],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("stk"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 2097152, 3, 34, -1, 0]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("<="), sym("stk"), 0], vec![sym("u>"), sym("stk"), -4096]],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("sys-void"), sym("close"), sym("fd")],
                                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_clone_err"]],
                                                    vec![sym("ret"), vec![None]]
                                                ]
                                            ],
                                            vec![sym("sys-void"), sym("mprotect"), sym("stk"), 4096, 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("tc"),
                                                        sym("i64"),
                                                        vec![sym("call"), "rt_w2p_alloc_thread_tc", 0, 3, 0, vec![sym("+"), sym("stk"), 131072], 0, 0, 0]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("tc"), 0],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                                        vec![sym("sys-void"), sym("close"), sym("fd")],
                                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_clone_err"]],
                                                        vec![sym("ret"), vec![None]]
                                                    ]
                                                ],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 584, sym("stk")],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 592, 2097152],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("tid"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("call"),
                                                                "rt_pal_spawn_thread",
                                                                vec![sym("sym-addr"), "rt_w2p_tcp_accept_loop"],
                                                                sym("fd"),
                                                                sym("stk"),
                                                                2097152,
                                                                sym("tc"),
                                                                1
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("u>"), sym("tid"), -4096],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                                            vec![sym("sys-void"), sym("munmap"), sym("stk"), 2097152],
                                                            vec![sym("sys-void"), sym("close"), sym("fd")],
                                                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_clone_err"]],
                                                            vec![sym("ret"), vec![None]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("ret"), vec![sym("true")]]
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

/// Part 10 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_b_node_connect (1 routine).
// local
fn xa_air_rt_w2p_tcp_part_10() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_node_connect",
            vec![vec![sym("node_id"), sym("val")], vec![sym("host"), sym("val")], vec![sym("port"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w1s_chk_cap", 8],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_clone_err"]],
                    vec![sym("ret"), vec![None]]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("node_id")]],
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("host")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("port")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wn"), 7], 0],
                        vec![sym("!="), vec![sym("and"), sym("wp"), 7], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wh"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ni"), sym("i64"), vec![sym("sar"), sym("wn"), 3]],
                        vec![sym("pi"), sym("i64"), vec![sym("sar"), sym("wp"), 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("ni"), 0], vec![sym("=="), sym("ni"), 4294967295]],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_id0"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("ni"), 0],
                            vec![sym("u>"), sym("ni"), 4294967295],
                            vec![sym("<"), sym("pi"), 1],
                            vec![sym(">"), sym("pi"), 65535]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("ck_p"), sym("i64")], vec![sym("ck_l"), sym("i64")]],
                        vec![sym("call"), "rt_w2p_cookie_get"],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ck_p"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_cookie"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w2p_enter_multicore"],
                    vec![sym("call"), "rt_w2p_actor_ensure_self"],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ho"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("host")], 2]],
                            vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ho")], 8]],
                            vec![
                                sym("ip"),
                                sym("i64"),
                                vec![sym("call"), "rt_w2p_parse_ipv4", vec![sym("+"), sym("ho"), 16], sym("hlen")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("ip"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_net_err"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("fd"), sym("i64"), vec![sym("sys"), sym("socket"), 2, 524289, 0]]],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("fd"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_net_err"]],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("one"), sym("ptr"), vec![sym("alloca"), 4]],
                                    vec![sym("sa"), sym("ptr"), vec![sym("alloca"), 16]]
                                ],
                                vec![sym("store"), sym("i32"), sym("one"), 0, vec![sym("trunc"), sym("i32"), 1]],
                                vec![sym("sys-void"), sym("setsockopt"), sym("fd"), 6, 1, vec![sym("ptr->i64"), sym("one")], 4],
                                vec![sym("memset"), sym("sa"), vec![sym("trunc"), sym("i8"), 0], 16],
                                vec![sym("store"), sym("i16"), sym("sa"), 0, vec![sym("trunc"), sym("i16"), 2]],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("sa"),
                                    2,
                                    vec![sym("trunc"), sym("i8"), vec![sym("shr"), sym("pi"), 8]]
                                ],
                                vec![sym("store"), sym("i8"), sym("sa"), 3, vec![sym("trunc"), sym("i8"), sym("pi")]],
                                vec![sym("store"), sym("i32"), sym("sa"), 4, vec![sym("trunc"), sym("i32"), sym("ip")]],
                                vec![
                                    sym("while"),
                                    vec![sym("=="), 1, 1],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("crc"),
                                                sym("i64"),
                                                vec![sym("sys"), sym("connect"), sym("fd"), vec![sym("ptr->i64"), sym("sa")], 16]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("crc"), -4], vec![sym("continue")]],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("crc"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_net_err"]],
                                                vec![sym("ret"), vec![None]]
                                            ]
                                        ],
                                        vec![sym("break")]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("hrc"), sym("i64"), vec![sym("call"), "rt_w2p_nsec_client_hs", sym("fd")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("hrc"), 1],
                                        vec![
                                            sym("progn"),
                                            vec![sym("sys-void"), sym("close"), sym("fd")],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("emsg"), sym("val"), vec![sym("data"), "rt_d_w2p_msg_auth"]]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("hrc"), 2],
                                                    vec![sym("set!"), sym("emsg"), vec![sym("data"), "rt_d_w2p_msg_nc_cap"]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("hrc"), 3],
                                                    vec![sym("set!"), sym("emsg"), vec![sym("data"), "rt_d_w2p_msg_nc_to"]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("hrc"), 4],
                                                    vec![sym("set!"), sym("emsg"), vec![sym("data"), "rt_d_w2p_msg_nc_sh"]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("hrc"), 5],
                                                    vec![sym("set!"), sym("emsg"), vec![sym("data"), "rt_d_w2p_msg_nc_rst"]]
                                                ],
                                                vec![sym("call-void"), "rt_fatal_str", sym("emsg")]
                                            ],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("plk"), sym("i64"), vec![sym("sym-addr"), "rt_peer_lock"]],
                                        vec![sym("bkt"), sym("i64"), vec![sym("and"), sym("ni"), 255]],
                                        vec![sym("bkts_i"), sym("i64"), vec![sym("sym-addr"), "rt_peer_buckets"]],
                                        vec![sym("new_p"), sym("i64"), 0]
                                    ],
                                    vec![sym("call-void"), "rt_spin_lock", sym("plk")],
                                    vec![sym("call-void"), "rt_w2p_tc_lock_set", 64],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("cur"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8, 0]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("!="), sym("cur"), 0],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("ni")],
                                                vec![sym("break")]
                                            ],
                                            vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("cur"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_w2p_tc_lock_clr", 64],
                                                vec![sym("call-void"), "rt_spin_unlock", sym("plk")],
                                                vec![sym("call-void"), "rt_spin_lock", vec![sym("+"), sym("cur"), 16]],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("old_fd"),
                                                            sym("i64"),
                                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]
                                                        ]
                                                    ],
                                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("fd")],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym(">="), sym("old_fd"), 0],
                                                        vec![sym("sys-void"), sym("close"), sym("old_fd")]
                                                    ]
                                                ],
                                                vec![sym("call-void"), "rt_spin_unlock", vec![sym("+"), sym("cur"), 16]],
                                                vec![sym("ret"), vec![sym("true")]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("new_p"), vec![sym("call"), "rt_perm_alloc_try", 32]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("new_p"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_w2p_tc_lock_clr", 64],
                                                vec![sym("call-void"), "rt_spin_unlock", sym("plk")],
                                                vec![sym("sys-void"), sym("close"), sym("fd")],
                                                vec![sym("call-void"), "rt_gc_oom"],
                                                vec![sym("ret"), vec![None]]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("new_p")]]],
                                            vec![sym("store"), sym("i64"), sym("np"), 0, sym("ni")],
                                            vec![sym("store-rel"), sym("i64"), sym("np"), 8, sym("fd")],
                                            vec![sym("store"), sym("i64"), sym("np"), 16, 0],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("np"),
                                                24,
                                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8, 0]
                                            ],
                                            vec![
                                                sym("storex"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("bkts_i")],
                                                sym("bkt"),
                                                8,
                                                0,
                                                sym("new_p")
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_w2p_tc_lock_clr", 64],
                                        vec![sym("call-void"), "rt_spin_unlock", sym("plk")],
                                        vec![sym("ret"), vec![sym("true")]]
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

/// Returns Wave 2 Parallel authenticated TCP handshake, wire validation, and node transport routines.
pub fn xa_air_rt_w2p_tcp_routines() -> Val {
    xa_air_rt_w2p_concat(
        vec![
            xa_air_rt_w2p_tcp_part_01(),
            xa_air_rt_w2p_tcp_part_02(),
            xa_air_rt_w2p_tcp_part_03(),
            xa_air_rt_w2p_tcp_part_04(),
            xa_air_rt_w2p_tcp_part_05(),
            xa_air_rt_w2p_tcp_part_06(),
            xa_air_rt_w2p_tcp_part_07(),
            xa_air_rt_w2p_tcp_part_08(),
            xa_air_rt_w2p_tcp_part_09(),
            xa_air_rt_w2p_tcp_part_10()
        ]
    )
}

/// Part 1 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_cap_of .. rt_w2p_pool_chunk_workers (2 routines).
// local
fn xa_air_rt_w2p_grow_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_pool_cap_of",
            vec![vec![sym("ncpu"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("lim"), sym("i64"), 7]],
                vec![
                    sym("impl"),
                    vec![sym("static"), vec![sym("set!"), sym("lim"), 15]],
                    vec![sym("portable"), vec![sym("progn")]]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("ncpu"), 1],
                        1,
                        vec![sym("if"), vec![sym(">"), sym("ncpu"), sym("lim")], sym("lim"), vec![sym("-"), sym("ncpu"), 1]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_pool_chunk_workers",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![
                            sym("shr"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_inited"]], 0],
                            8
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("cap"), 15],
                        15,
                        vec![sym("if"), vec![sym("<"), sym("cap"), 1], 1, sym("cap")]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 2 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_grow (1 routine).
// local
fn xa_air_rt_w2p_grow_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_pool_grow",
            vec![vec![sym("want"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("iv"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_inited"]], 0]
                    ],
                    vec![sym("cap"), sym("i64"), vec![sym("shr"), sym("iv"), 8]],
                    vec![
                        sym("tgt"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("want"), sym("cap")], sym("want"), sym("cap")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("<="),
                        sym("tgt"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_nworkers"]],
                            0
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("plk"), sym("i64"), vec![sym("sym-addr"), "rt_pool_lock"]]],
                    vec![sym("call-void"), "rt_spin_lock", sym("plk")],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("wsz0"), sym("i64")], vec![sym("mfl0"), sym("i64")]],
                        vec![sym("call"), "rt_w2p_pool_nursery_sz"],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("nw"),
                                    sym("i64"),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_nworkers"]],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("nid"),
                                    sym("i64"),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                                ],
                                vec![sym("failed"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("nw"), sym("tgt")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("blk"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 2228224, 3, 34, -1, 0]],
                                        vec![sym("ns"), sym("i64"), 0],
                                        vec![sym("wsz"), sym("i64"), sym("wsz0")],
                                        vec![sym("mfl"), sym("i64"), sym("mfl0")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("blk"), 0], vec![sym("u>"), sym("blk"), -4096]],
                                        vec![sym("progn"), vec![sym("set!"), sym("failed"), 1], vec![sym("break")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), vec![sym("sys"), sym("mprotect"), sym("blk"), 4096, 0], 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("sys-void"), sym("munmap"), sym("blk"), 2228224],
                                            vec![sym("set!"), sym("failed"), 1],
                                            vec![sym("break")]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("ns"), vec![sym("sys"), sym("mmap"), 0, sym("wsz"), 3, sym("mfl"), -1, 0]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("or"), vec![sym("<="), sym("ns"), 0], vec![sym("u>"), sym("ns"), -4096]],
                                            vec![sym("!="), sym("mfl"), 34]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("wsz"), 16777216],
                                            vec![sym("set!"), sym("mfl"), 34],
                                            vec![sym("set!"), sym("ns"), vec![sym("sys"), sym("mmap"), 0, sym("wsz"), 3, 34, -1, 0]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("ns"), 0], vec![sym("u>"), sym("ns"), -4096]],
                                        vec![
                                            sym("progn"),
                                            vec![sym("sys-void"), sym("munmap"), sym("blk"), 2228224],
                                            vec![sym("set!"), sym("failed"), 1],
                                            vec![sym("break")]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("mfl"), 16418],
                                        vec![sym("call-void"), "rt_w1s_thp_hint", sym("ns"), sym("wsz"), 0]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("os"), sym("i64"), 0], vec![sym("oe"), sym("i64"), 0]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("mfl"), 16418],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("osz"), sym("i64"), vec![sym("shl"), sym("wsz"), 1]],
                                                    vec![sym("om"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("osz"), 3, 16418, -1, 0]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym(">"), sym("om"), 0], vec![sym("u<="), sym("om"), -4096]],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("set!"), sym("os"), sym("om")],
                                                        vec![sym("set!"), sym("oe"), vec![sym("+"), sym("om"), sym("osz")]]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("lid"), sym("i64"), vec![sym("call"), "rt_w2p_alloc_local_id"]],
                                                vec![sym("tc"), sym("i64"), vec![sym("+"), sym("blk"), 2097152]],
                                                vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("tc")]]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("tp"), 0, sym("tc")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("tp"),
                                                8,
                                                vec![sym("or"), vec![sym("shl"), sym("nid"), 32], vec![sym("and"), sym("lid"), 4294967295]]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("tp"), 16, sym("ns")],
                                            vec![sym("store"), sym("i64"), sym("tp"), 24, vec![sym("+"), sym("ns"), sym("wsz")]],
                                            vec![sym("store"), sym("i64"), sym("tp"), 32, sym("wsz")],
                                            vec![sym("store"), sym("i64"), sym("tp"), 40, sym("os")],
                                            vec![sym("store"), sym("i64"), sym("tp"), 48, sym("oe")],
                                            vec![sym("store"), sym("i64"), sym("tp"), 56, sym("os")],
                                            vec![sym("store"), sym("i64"), sym("tp"), 64, 0],
                                            vec![sym("store"), sym("i64"), sym("tp"), 72, 0],
                                            vec![sym("store"), sym("i64"), sym("tp"), 80, sym("wsz")],
                                            vec![sym("store"), sym("i64"), sym("tp"), 120, 0],
                                            vec![sym("store"), sym("i64"), sym("tp"), 136, 0],
                                            vec![sym("store"), sym("val"), sym("tp"), 232, vec![None]],
                                            vec![sym("store"), sym("val"), sym("tp"), 240, vec![None]],
                                            vec![sym("store"), sym("val"), sym("tp"), 248, vec![None]],
                                            vec![sym("store"), sym("val"), sym("tp"), 256, vec![None]],
                                            vec![sym("store"), sym("i64"), sym("tp"), 272, 2],
                                            vec![sym("store"), sym("i64"), sym("tp"), 504, vec![sym("+"), sym("blk"), 131072]],
                                            vec![sym("store"), sym("val"), sym("tp"), 65480, vec![None]],
                                            vec![sym("store"), sym("i64"), sym("tp"), 69648, 0],
                                            vec![
                                                sym("store-rel"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_nworkers"]],
                                                0,
                                                vec![sym("+"), sym("nw"), 1]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("tid"), sym("i64"), 0]],
                                                vec![
                                                    sym("impl"),
                                                    vec![
                                                        sym("apple"),
                                                        vec![
                                                            sym("let*"),
                                                            vec![
                                                                vec![sym("hout"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                                                                vec![
                                                                    sym("rc"),
                                                                    sym("i64"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_pal_thread_spawn_tc_lib",
                                                                        vec![sym("sym-addr"), "rt_pool_worker_entry"],
                                                                        0,
                                                                        sym("tc"),
                                                                        sym("hout"),
                                                                        0
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("set!"),
                                                                sym("tid"),
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("<"), sym("rc"), 0],
                                                                    sym("rc"),
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![
                                                                            sym("=="),
                                                                            vec![
                                                                                sym("load-acq"),
                                                                                sym("i64"),
                                                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                                                                0
                                                                            ],
                                                                            0
                                                                        ],
                                                                        0,
                                                                        vec![
                                                                            sym("or"),
                                                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hout")], 0],
                                                                            vec![sym("shl"), 1, 63]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("android"),
                                                        vec![
                                                            sym("let*"),
                                                            vec![
                                                                vec![sym("hout"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                                                                vec![
                                                                    sym("rc"),
                                                                    sym("i64"),
                                                                    vec![
                                                                        sym("call"),
                                                                        "rt_pal_thread_spawn_tc",
                                                                        vec![sym("sym-addr"), "rt_pool_worker_entry"],
                                                                        0,
                                                                        sym("tc"),
                                                                        sym("hout")
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![
                                                                sym("set!"),
                                                                sym("tid"),
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("<"), sym("rc"), 0],
                                                                    sym("rc"),
                                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hout")], 0]
                                                                ]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("portable"),
                                                        vec![
                                                            sym("set!"),
                                                            sym("tid"),
                                                            vec![
                                                                sym("call"),
                                                                "rt_pal_spawn_thread",
                                                                vec![sym("sym-addr"), "rt_pool_worker_entry"],
                                                                0,
                                                                sym("blk"),
                                                                2097152,
                                                                sym("tc"),
                                                                0
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("u>"), sym("tid"), -4096],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("store-rel"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_nworkers"]],
                                                            0,
                                                            sym("nw")
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]],
                                                            vec![sym("sys-void"), sym("munmap"), sym("os"), vec![sym("-"), sym("oe"), sym("os")]]
                                                        ],
                                                        vec![sym("sys-void"), sym("munmap"), sym("ns"), sym("wsz")],
                                                        vec![sym("sys-void"), sym("munmap"), sym("blk"), 2228224],
                                                        vec![sym("set!"), sym("failed"), 1],
                                                        vec![sym("break")]
                                                    ]
                                                ],
                                                vec![
                                                    sym("impl"),
                                                    vec![sym("static"), vec![sym("progn")]],
                                                    vec![
                                                        sym("linux"),
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("ep"),
                                                                    sym("ptr"),
                                                                    vec![
                                                                        sym("i64->ptr"),
                                                                        vec![sym("+"), vec![sym("sym-addr"), "rt_lib_pool_thr"], vec![sym("shl"), sym("nw"), 4]]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![sym("store"), sym("i64"), sym("ep"), 0, sym("tid")],
                                                            vec![sym("store"), sym("i64"), sym("ep"), 8, sym("tc")]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("android"),
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("ep"),
                                                                    sym("ptr"),
                                                                    vec![
                                                                        sym("i64->ptr"),
                                                                        vec![sym("+"), vec![sym("sym-addr"), "rt_lib_pool_thr"], vec![sym("shl"), sym("nw"), 4]]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![sym("store"), sym("i64"), sym("ep"), 0, sym("tid")],
                                                            vec![sym("store"), sym("i64"), sym("ep"), 8, sym("tc")]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("apple"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), sym("tid"), 0],
                                                            vec![
                                                                sym("let"),
                                                                vec![
                                                                    vec![
                                                                        sym("ep"),
                                                                        sym("ptr"),
                                                                        vec![
                                                                            sym("i64->ptr"),
                                                                            vec![sym("+"), vec![sym("sym-addr"), "rt_lib_pool_thr"], vec![sym("shl"), sym("nw"), 4]]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![sym("store"), sym("i64"), sym("ep"), 0, sym("tid")],
                                                                vec![sym("store"), sym("i64"), sym("ep"), 8, sym("tc")]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("nw"), vec![sym("+"), sym("nw"), 1]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("failed"), 0],
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_inited"]],
                                    0,
                                    vec![sym("or"), 1, vec![sym("shl"), sym("nw"), 8]]
                                ]
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", sym("plk")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 3 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_park_trim (1 routine).
// local
fn xa_air_rt_w2p_grow_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_pool_park_trim",
            vec![vec![sym("trim_gen"), sym("i64")], vec![sym("gen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("progn")]],
                vec![sym("portable"), vec![sym("ret"), -1]]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<"), sym("trim_gen"), 0], vec![sym("=="), sym("trim_gen"), sym("gen")]],
                vec![sym("ret"), sym("trim_gen")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_opt_sbworker"]], 0],
                    0
                ],
                vec![sym("ret"), -1]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                    vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                    vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]],
                    vec![sym("ks"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("ns"), 3145727], -2097152]],
                    vec![sym("nlen"), sym("i64"), vec![sym("and"), vec![sym("-"), sym("ne"), sym("ks")], -4096]],
                    vec![sym("olen"), sym("i64"), vec![sym("and"), vec![sym("-"), sym("oe"), sym("os")], -4096]]
                ],
                vec![sym("if"), vec![sym("=="), sym("ns"), 0], vec![sym("ret"), -1]],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("u>"), sym("ne"), sym("ks")], vec![sym(">"), sym("nlen"), 0]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("sys"), sym("madvise"), sym("ks"), sym("nlen"), 4], 0],
                        vec![sym("ret"), -1]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("os"), 0],
                        vec![sym("u>"), sym("oe"), sym("os")],
                        vec![sym(">"), sym("olen"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("sys"), sym("madvise"), sym("os"), sym("olen"), 4], 0],
                        vec![sym("ret"), -1]
                    ]
                ],
                vec![sym("call-void"), "rt_w2p_poa_drop", vec![sym("+"), vec![sym("tc-load"), sym("base")], 69952]],
                vec![sym("ret"), sym("gen")]
            ]
        ]
    ]
}

/// Returns Wave 2 Parallel dynamic work-steal pool growth and idle worker parking routines.
pub fn xa_air_rt_w2p_pool_grow_routines() -> Val {
    xa_air_rt_w2p_concat(vec![xa_air_rt_w2p_grow_part_01(), xa_air_rt_w2p_grow_part_02(), xa_air_rt_w2p_grow_part_03()])
}

