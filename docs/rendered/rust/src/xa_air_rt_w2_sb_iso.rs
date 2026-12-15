// [Alien pure view (rust) | 21 fns, 0 structs | 0 effectful]

/// Part 01 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_unlock_locks.
// local
fn xa_air_rt_w2s_guard_part_01() -> Val {
    vec![vec![sym("routine"), "rt_sb_unlock_locks", vec![vec![sym("msg"), sym("val")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![
        sym("let*"),
        vec![
            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
            vec![
                sym("locks"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 432]], 0]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("locks"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("locks"), 1], 0],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_lock"]],
                        0,
                        0
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("locks"), 2], 0],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_lock"]],
                        0,
                        0
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("locks"), 4], 0],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_l0_lock"]],
                        0,
                        0
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("locks"), 8], 0],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_l1_lock"]],
                        0,
                        0
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("locks"), 16], 0],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ux_fd_lock"]],
                        0,
                        0
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("locks"), 32], 0],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_fut_lock"]],
                        0,
                        0
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("locks"), 64], 0],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_peer_lock"]],
                        0,
                        0
                    ]
                ]
            ]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 432]], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 440]], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 448]], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 456]], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 464]], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 472]], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 496]], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 504]], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 63400]], 0, 0],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65528]], 0, 0],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("jht"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69728]], 0]
                ],
                vec![
                    sym("jhsz"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69736]], 0]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69728]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69736]], 0, 0],
            vec![
                sym("store"),
                sym("val"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69744]],
                0,
                vec![None]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("jht"), 0],
                vec![sym("sys-void"), sym("munmap"), sym("jht"), sym("jhsz")]
            ]
        ],
        vec![sym("tc-store"), sym("is-major"), 0],
        vec![sym("tc-store"), sym("mv-count"), 0],
        vec![
            sym("let"),
            vec![vec![sym("mv"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 232]]]],
            vec![sym("store"), sym("val"), sym("mv"), 0, vec![None]],
            vec![sym("store"), sym("val"), sym("mv"), 8, vec![None]],
            vec![sym("store"), sym("val"), sym("mv"), 16, vec![None]],
            vec![sym("store"), sym("val"), sym("mv"), 24, vec![None]]
        ],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 3],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("stop_node"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 63408]], 0]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("node"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("node"), 0], vec![sym("=="), sym("node"), sym("stop_node")]],
                            vec![sym("break")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554352]], 0],
                                1
                            ],
                            vec![sym("break")]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554360]], 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554368]], 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554376]], 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554384]], 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554392]], 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554400]], 0]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("nxt"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554424]], 0]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0, sym("nxt")],
                            vec![sym("sys-void"), sym("munmap"), sym("node"), 33554432]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("maddr"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0]
                ],
                vec![
                    sym("msz"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("maddr"), 0],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                    vec![sym("sys-void"), sym("munmap"), sym("maddr"), sym("msz")]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("ebuf"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65504]], 0]
                ],
                vec![
                    sym("esz"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65512]], 0]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65504]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65512]], 0, 0],
            vec![
                sym("if"),
                vec![sym("!="), sym("ebuf"), 0],
                vec![sym("sys-void"), sym("munmap"), sym("ebuf"), sym("esz")]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("fdp1"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("fdp1"), 0],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                    vec![sym("sys-void"), sym("close"), vec![sym("-"), sym("fdp1"), 1]]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("pjob"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69656]], 0]
                ],
                vec![
                    sym("pmbytes"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69664]], 0]
                ],
                vec![
                    sym("pout"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69672]], 0]
                ],
                vec![
                    sym("pcnt"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69680]], 0]
                ],
                vec![
                    sym("pidx"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69688]], 0]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69656]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69664]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69672]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69680]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69688]], 0, 0],
            vec![
                sym("if"),
                vec![sym("!="), sym("pout"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), sym("pidx")]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("pcnt")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("e"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pout")], sym("i"), 8, 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("and"), sym("e"), 7], 1],
                                    vec![sym("=="), vec![sym("and"), sym("e"), 7], 3]
                                ],
                                vec![sym("call-void"), "rt_w2p_msg_free", vec![sym("and"), sym("e"), -8]]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("and"), vec![sym("!="), sym("pjob"), 0], vec![sym("!="), sym("pmbytes"), 0]],
                vec![sym("sys-void"), sym("munmap"), sym("pjob"), sym("pmbytes")]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("fblk"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69696]], 0]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69696]], 0, 0],
            vec![
                sym("while"),
                vec![sym("!="), sym("fblk"), 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("nxt_fblk"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fblk")], 72]
                        ],
                        vec![sym("fenv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fblk")], 32]]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fblk")], 72, 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("fenv"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fblk")], 32, 0],
                            vec![sym("call-void"), "rt_w2p_msg_free", sym("fenv")]
                        ]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("fenc"), sym("i64")], vec![sym("fok"), sym("i64")]],
                        vec![sym("call"), "rt_w2p_pool_try_enc", sym("msg"), 1],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("fblk")], 40, sym("fenc")]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("fblk")], 0, 3],
                    vec![sym("sys-void"), sym("futex"), sym("fblk"), 129, 2147483647, 0, 0, 0],
                    vec![sym("call-void"), "rt_w2p_fut_release_blk", sym("fblk")],
                    vec![sym("set!"), sym("fblk"), sym("nxt_fblk")]
                ]
            ]
        ]
    ]]]
}

/// Part 02 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_unwind_try_jit + rt_fatal_str.
// local
fn xa_air_rt_w2s_guard_part_02() -> Val {
    vec![vec![sym("routine"), "rt_w2s_unwind_try_jit", vec![vec![sym("msg_in"), sym("val")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("call-void"), "rt_w2s_jev_memo_end"], vec![sym("let"), vec![
        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
        vec![
            sym("stop_node"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 3],
                vec![
                    sym("load"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 63408]],
                    0
                ],
                0
            ]
        ],
        vec![sym("msg"), sym("val"), sym("msg_in")]
    ], vec![
        sym("while"),
        vec![sym("=="), 1, 1],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("node"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("node"), 0], vec![sym("=="), sym("node"), sym("stop_node")]],
                vec![sym("break")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554352]], 0],
                    1
                ],
                vec![sym("break")]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]],
                0,
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554360]], 0]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]],
                0,
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554368]], 0]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]],
                0,
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554376]], 0]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]],
                0,
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554384]], 0]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]],
                0,
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554392]], 0]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]],
                0,
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554400]], 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("nxt"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554424]], 0]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0, sym("nxt")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("maddr"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0]
                    ],
                    vec![
                        sym("msz"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("maddr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                        vec![sym("sys-void"), sym("munmap"), sym("maddr"), sym("msz")]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ebuf"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65504]], 0]
                    ],
                    vec![
                        sym("esz"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65512]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("ebuf"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65504]], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65512]], 0, 0],
                        vec![sym("sys-void"), sym("munmap"), sym("ebuf"), sym("esz")]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("fdp1"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("fdp1"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                        vec![sym("sys-void"), sym("close"), vec![sym("-"), sym("fdp1"), 1]]
                    ]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, sym("node")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 33554432],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 448]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 472]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65528]], 0, 0],
            vec![
                sym("let"),
                vec![vec![sym("stash0"), sym("val"), vec![sym("tc-load"), sym("root-stash")]]],
                vec![sym("tc-store"), sym("root-stash"), vec![None]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("msg")], 7], 4],
                    vec![sym("set!"), sym("msg"), vec![sym("data"), "rt_d_w2s_msg_clo_jit"]]
                ],
                vec![
                    sym("set!"),
                    sym("msg"),
                    vec![
                        sym("call"),
                        "rt_jit_evacuate_val",
                        sym("msg"),
                        sym("node"),
                        vec![sym("+"), sym("node"), 33554432]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("stash0")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("sw"), 7],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("sw"), 7], 0],
                            vec![sym("tc-store"), sym("root-stash"), sym("stash0")],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("sw"), 7], 4],
                                vec![
                                    sym("tc-store"),
                                    sym("root-stash"),
                                    vec![
                                        sym("call"),
                                        "rt_jit_evacuate_val",
                                        sym("stash0"),
                                        sym("node"),
                                        vec![sym("+"), sym("node"), 33554432]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
            vec![sym("sys-void"), sym("munmap"), sym("node"), 33554432]
        ]
    ], vec![sym("ret"), sym("msg")]]], vec![
        sym("routine"),
        "rt_fatal_str",
        vec![vec![sym("msg"), sym("val")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard"), sym("noreturn")],
        vec![sym("call-void"), "rt_restore_heap_regs"],
        vec![
            sym("let"),
            vec![vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]],
            vec![
                sym("if"),
                vec![sym("!="), sym("sb"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("tc"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("tc-load"), sym("base")]]]],
                    vec![sym("tc-store"), sym("stack-limit"), 0],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 2],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("tc"), 416, vec![sym("hp-get")]],
                            vec![
                                sym("let"),
                                vec![vec![sym("orig_hl"), sym("i64"), vec![sym("load"), sym("i64"), sym("tc"), 368]]],
                                vec![sym("if"), vec![sym("!="), sym("orig_hl"), 0], vec![sym("hl-set"), sym("orig_hl")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 3],
                        vec![
                            sym("let"),
                            vec![vec![sym("node"), sym("i64"), vec![sym("val->i64"), vec![sym("tc-load"), sym("jit-chain")]]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("node"), 0],
                                    vec![sym("!="), sym("node"), vec![sym("load"), sym("i64"), sym("tc"), 63408]]
                                ],
                                vec![sym("set!"), sym("msg"), vec![sym("call"), "rt_w2s_unwind_try_jit", sym("msg")]]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_sb_unlock_locks", sym("msg")],
                    vec![sym("call-void"), "rt_sb_longjmp", sym("msg")],
                    vec![sym("ret")]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("act_catch"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("tc-load"), sym("base")]], 63392]
                ]
            ],
            vec![sym("call-void"), "rt_w2s_jev_memo_end"],
            vec![
                sym("if"),
                vec![sym("!="), sym("act_catch"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("av"), sym("ptr"), vec![sym("alloca"), 8]]],
                    vec![sym("store"), sym("val"), sym("av"), 0, sym("msg")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("_ign"),
                                sym("val"),
                                vec![
                                    sym("call-rt"),
                                    "rt_jit_invoke_tramp",
                                    sym("act_catch"),
                                    1,
                                    vec![sym("ptr->i64"), sym("av")],
                                    0,
                                    0,
                                    0,
                                    0
                                ]
                            ]
                        ],
                        vec![sym("sys-void"), sym("exit_group"), 1],
                        vec![sym("ret")]
                    ]
                ]
            ]
        ],
        vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_err_pfx"]],
        vec![sym("call-void"), "rt_write_cstr", 2, sym("msg")],
        vec![sym("call-void"), "rt_fatal_nl", sym("msg")],
        vec![sym("call-void"), "rt_print_backtrace"],
        vec![sym("sys-void"), sym("exit_group"), 1],
        vec![sym("ret")]
    ]]
}

/// Part 03 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_b_error .. rt_w2s_error_uncaught.
// local
fn xa_air_rt_w2s_guard_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_error",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("let"),
                vec![vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]]],
                vec![sym("call-void"), "rt_restore_heap_regs"],
                vec![
                    sym("let"),
                    vec![vec![sym("sb"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sb"), 0],
                        vec![sym("tailcall"), "rt_w2s_error_uncaught", sym("argc"), vec![sym("i64->ptr"), sym("av")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("argc"), 0],
                        vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_error"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("argc"), 1],
                        vec![sym("tailcall"), "rt_w2s_error_join_fatal", sym("argc"), vec![sym("i64->ptr"), sym("av")]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("msg"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("av")], 0]],
                            vec![sym("tg"), sym("i64"), vec![sym("and"), vec![sym("val->i64"), sym("msg")], 7]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("tg"), 2], vec![sym("tailcall"), "rt_fatal_str", sym("msg")]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("sb"), 2],
                                vec![sym("!="), sym("tg"), 0],
                                vec![sym("!="), sym("tg"), 3],
                                vec![sym("!="), sym("tg"), 7]
                            ],
                            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_sb_err"]]
                        ],
                        vec![sym("tailcall"), "rt_w2s_error_format", sym("msg")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_error_format",
            vec![vec![sym("msg"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("let"),
                vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("msg")]]],
                vec![sym("tailcall"), "rt_fatal_str", sym("s")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_error_join_fatal",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("let"),
                vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_w2s_error_join", sym("argc"), sym("argv")]]],
                vec![sym("tailcall"), "rt_fatal_str", sym("s")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_error_join",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("<="), sym("argc"), 0],
                vec![sym("ret"), vec![sym("data"), "rt_d_msg_error"]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]], vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("argc")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("tg"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![
                                            sym("val->i64"),
                                            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("i"), 8, 0]
                                        ],
                                        7
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("tg"), 0],
                                    vec![sym("!="), sym("tg"), 2],
                                    vec![sym("!="), sym("tg"), 3],
                                    vec![sym("!="), sym("tg"), 7]
                                ],
                                vec![sym("ret"), vec![sym("data"), "rt_d_w2s_msg_sb_err"]]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("acc"),
                            sym("val"),
                            vec![
                                sym("call"),
                                "rt_w2s_error_part",
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("av")], 0]
                            ]
                        ],
                        vec![sym("j"), sym("i64"), 1]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), sym("argc")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sp"),
                                    sym("val"),
                                    vec![sym("call"), "rt_str_append2", sym("acc"), vec![sym("data"), "rt_d_sp"]]
                                ],
                                vec![
                                    sym("part"),
                                    sym("val"),
                                    vec![
                                        sym("call"),
                                        "rt_w2s_error_part",
                                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], sym("j"), 8, 0]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_str_append2", sym("sp"), sym("part")]]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                    ],
                    vec![sym("ret"), sym("acc")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_error_part",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("x")], 7], 2],
                vec![sym("ret"), sym("x")]
            ],
            vec![sym("tailcall"), "rt_b_format_sexp", sym("x")]
        ],
        vec![
            sym("routine"),
            "rt_w2s_error_uncaught",
            vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("act_catch"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("tc-load"), sym("base")]], 63392]
                    ]
                ],
                vec![sym("call-void"), "rt_w2s_jev_memo_end"],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("act_catch"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("msg"), sym("val"), vec![sym("call"), "rt_w2s_error_join", sym("argc"), sym("argv")]]],
                        vec![
                            sym("let"),
                            vec![vec![sym("av"), sym("ptr"), vec![sym("alloca"), 8]]],
                            vec![sym("store"), sym("val"), sym("av"), 0, sym("msg")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("_ign"),
                                        sym("val"),
                                        vec![
                                            sym("call-rt"),
                                            "rt_jit_invoke_tramp",
                                            sym("act_catch"),
                                            1,
                                            vec![sym("ptr->i64"), sym("av")],
                                            0,
                                            0,
                                            0,
                                            0
                                        ]
                                    ]
                                ],
                                vec![sym("sys-void"), sym("exit_group"), 1],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("av_i"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_err_pfx"]],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("argc"), 0],
                    vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_msg_error"]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("argc")],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("i"), 0],
                        vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_sp"]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("arg"),
                                sym("val"),
                                vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av_i")], sym("i"), 8, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("arg")], 7], 2],
                            vec![sym("call-void"), "rt_write_cstr", 2, sym("arg")],
                            vec![
                                sym("let"),
                                vec![vec![sym("s"), sym("val"), vec![sym("call"), "rt_b_format_sexp", sym("arg")]]],
                                vec![sym("call-void"), "rt_write_cstr", 2, sym("s")]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("call-void"), "rt_write_cstr", 2, vec![sym("data"), "rt_d_nl"]],
                vec![sym("call-void"), "rt_print_backtrace"],
                vec![sym("sys-void"), sym("exit_group"), 1],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Part 04 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_sb_stack_err .. rt_sb_chk_cap.
// local
fn xa_air_rt_w2s_guard_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_sb_stack_err",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_sb_stack"]]
            ],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_stk_ovf"]]
        ],
        vec![
            sym("routine"),
            "rt_sandbox_stack_err",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_sb_stack"]]
        ],
        vec![
            sym("routine"),
            "rt_sandbox_fuel_err",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_sb_fuel"]]
        ],
        vec![
            sym("routine"),
            "rt_sandbox_mem_err",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 424]], 0, 1]
            ],
            vec![sym("tailcall"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_sb_mem"]]
        ],
        vec![
            sym("routine"),
            "rt_sandbox_tick",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("tc-load"), sym("base")]]],
                        vec![sym("f"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("tc"), 328], 1]]
                    ],
                    vec![sym("store"), sym("i64"), sym("tc"), 328, sym("f")],
                    vec![sym("if"), vec![sym("<"), sym("f"), 0], vec![sym("tailcall"), "rt_sandbox_fuel_err"]]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("slim"), sym("i64"), vec![sym("tc-load"), sym("stack-limit")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("slim"), 0],
                        vec![sym("u<="), vec![sym("fp-get")], sym("slim")]
                    ],
                    vec![sym("call-void"), "rt_sb_stack_err"]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_sb_chk_cap",
            vec![vec![sym("need"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("need"), 0],
                        vec![sym("!="), vec![sym("and"), vec![sym("tc-load"), sym("caps-mask")], sym("need")], sym("need")]
                    ],
                    vec![sym("call-void"), "rt_sb_cap_err"]
                ]
            ]
        ]
    ]
}

/// Part 05 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_alloc_slow.
// local
fn xa_air_rt_w2s_guard_part_05() -> Val {
    vec![vec![sym("routine"), "rt_alloc_slow", vec![vec![sym("nbytes"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![
        sym("if"),
        vec![sym("u>"), sym("nbytes"), 536870912],
        vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
    ], vec![sym("let*"), vec![
        vec![
            sym("sz"),
            sym("i64"),
            vec![
                sym("if"),
                vec![sym("<="), sym("nbytes"), 0],
                8,
                vec![sym("and"), vec![sym("+"), sym("nbytes"), 7], -8]
            ]
        ],
        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]
    ], vec![
        sym("if"),
        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
        vec![
            sym("let*"),
            vec![
                vec![sym("tc_p"), sym("ptr"), vec![sym("i64->ptr"), sym("tc")]],
                vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                vec![sym("sbhp"), sym("i64"), vec![sym("load"), sym("i64"), sym("tc_p"), 408]],
                vec![sym("used"), sym("i64"), vec![sym("-"), sym("cur_hp"), sym("sbhp")]],
                vec![sym("mlft"), sym("i64"), vec![sym("load"), sym("i64"), sym("tc_p"), 336]]
            ],
            vec![
                sym("if"),
                vec![sym("u>"), sym("used"), sym("mlft")],
                vec![sym("progn"), vec![sym("call-void"), "rt_sandbox_mem_err"], vec![sym("ret"), 0]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("mlft"), sym("used")]]],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("sz"), sym("rem")],
                    vec![sym("progn"), vec![sym("call-void"), "rt_sandbox_mem_err"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("nrem"), sym("i64"), vec![sym("-"), sym("rem"), sym("sz")]],
                        vec![sym("orig_hl"), sym("i64"), vec![sym("load"), sym("i64"), sym("tc_p"), 368]],
                        vec![sym("avail"), sym("i64"), vec![sym("-"), sym("orig_hl"), sym("cur_hp")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("tc_p"), 336, sym("nrem")],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("sz"), sym("avail")],
                        vec![
                            sym("let"),
                            vec![vec![sym("nhp"), sym("i64"), vec![sym("+"), sym("cur_hp"), sym("sz")]]],
                            vec![sym("hp-set"), sym("nhp")],
                            vec![sym("store"), sym("i64"), sym("tc_p"), 408, sym("nhp")],
                            vec![sym("store"), sym("i64"), sym("tc_p"), 416, sym("nhp")],
                            vec![
                                sym("hl-set"),
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), sym("nrem"), vec![sym("-"), sym("avail"), sym("sz")]],
                                    vec![sym("+"), sym("nhp"), sym("nrem")],
                                    sym("orig_hl")
                                ]
                            ],
                            vec![sym("ret"), sym("cur_hp")]
                        ]
                    ],
                    vec![sym("hl-set"), sym("orig_hl")]
                ]
            ]
        ]
    ], vec![sym("let*"), vec![
        vec![sym("c0"), sym("i64"), vec![sym("hp-get")]],
        vec![sym("l0"), sym("i64"), vec![sym("hl-get")]],
        vec![sym("n0"), sym("i64"), vec![sym("+"), sym("c0"), sym("sz")]]
    ], vec![
        sym("if"),
        vec![
            sym("and"),
            vec![
                sym("not"),
                vec![sym("and"), vec![sym("u>="), sym("n0"), sym("c0")], vec![sym("u<="), sym("n0"), sym("l0")]]
            ],
            vec![
                sym("or"),
                vec![sym("u<"), sym("n0"), sym("c0")],
                vec![sym("=="), vec![sym("call"), "rt_w1s_arena_grow", sym("n0")], 0]
            ]
        ],
        vec![
            sym("progn"),
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("call"), "rt_w2s_large_old_p", sym("sz")], 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sbm"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
                        vec![
                            sym("ac"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0],
                                1048575
                            ]
                        ],
                        vec![sym("nsz0"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
                        vec![sym("adep"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]],
                        vec![
                            sym("ac_lim"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("adep"), 0],
                                vec![sym("-"), sym("ac"), vec![sym("shr"), sym("ac"), 2]],
                                vec![sym("shr"), sym("ac"), 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                                0
                            ],
                            vec![sym("!="), sym("ac"), 0],
                            vec![sym("u<"), sym("nsz0"), sym("ac")],
                            vec![sym("u<="), sym("sz"), 131072],
                            vec![sym("u<="), sym("sz"), sym("ac_lim")],
                            vec![
                                sym("=="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122904]], 0],
                                0
                            ],
                            vec![sym("or"), vec![sym("=="), sym("sbm"), 0], vec![sym("=="), sym("sbm"), 3]]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 123000]],
                                0,
                                sym("sz")
                            ],
                            vec![sym("call-void"), "rt_gc_entry"],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 123000]], 0, 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("cg"), sym("i64"), vec![sym("hp-get")]],
                                    vec![sym("lg"), sym("i64"), vec![sym("hl-get")]],
                                    vec![sym("ng"), sym("i64"), vec![sym("+"), sym("cg"), sym("sz")]],
                                    vec![sym("nsz1"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]],
                                    vec![
                                        sym("nlim"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("adep"), 0],
                                            vec![sym("-"), sym("nsz1"), vec![sym("shr"), sym("nsz1"), 2]],
                                            vec![sym("shr"), sym("nsz1"), 1]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("u>="), sym("ng"), sym("cg")],
                                        vec![sym("u<="), sym("ng"), sym("lg")],
                                        vec![sym("u<="), sym("sz"), sym("nlim")]
                                    ],
                                    vec![sym("progn"), vec![sym("hp-set"), sym("ng")], vec![sym("ret"), sym("cg")]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("sbm"), 2],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 408, vec![sym("hp-get")]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("lp"), sym("i64"), vec![sym("call"), "rt_w2s_alloc_old_large", sym("sz")]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sbm"), 2],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("tc_p"), sym("ptr"), vec![sym("i64->ptr"), sym("tc")]],
                                    vec![sym("lhp"), sym("i64"), vec![sym("hp-get")]],
                                    vec![sym("lhl0"), sym("i64"), vec![sym("load"), sym("i64"), sym("tc_p"), 368]],
                                    vec![
                                        sym("lhl"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("=="), sym("lhl0"), 0], vec![sym("hl-get")], sym("lhl0")]
                                    ],
                                    vec![sym("lmlft"), sym("i64"), vec![sym("load"), sym("i64"), sym("tc_p"), 336]],
                                    vec![
                                        sym("lavail"),
                                        sym("i64"),
                                        vec![sym("if"), vec![sym("u>="), sym("lhl"), sym("lhp")], vec![sym("-"), sym("lhl"), sym("lhp")], 0]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("tc_p"), 368, sym("lhl")],
                                vec![sym("store"), sym("i64"), sym("tc_p"), 408, sym("lhp")],
                                vec![sym("store"), sym("i64"), sym("tc_p"), 416, sym("lhp")],
                                vec![
                                    sym("hl-set"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), sym("lmlft"), sym("lavail")],
                                        vec![sym("+"), sym("lhp"), sym("lmlft")],
                                        sym("lhl")
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("lp")]
                    ]
                ]
            ],
            vec![sym("call-void"), "rt_gc_entry"],
            vec![
                sym("let*"),
                vec![
                    vec![sym("c1"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("l1"), sym("i64"), vec![sym("hl-get")]],
                    vec![sym("n1"), sym("i64"), vec![sym("+"), sym("c1"), sym("sz")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("not"),
                            vec![sym("and"), vec![sym("u>="), sym("n1"), sym("c1")], vec![sym("u<="), sym("n1"), sym("l1")]]
                        ],
                        vec![sym("=="), vec![sym("call"), "rt_w1s_nursery_lift", sym("n1")], 0]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_gc_grow_for", sym("sz")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("c2"), sym("i64"), vec![sym("hp-get")]],
                                vec![sym("l2"), sym("i64"), vec![sym("hl-get")]],
                                vec![sym("n2"), sym("i64"), vec![sym("+"), sym("c2"), sym("sz")]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("not"),
                                    vec![sym("and"), vec![sym("u>="), sym("n2"), sym("c2")], vec![sym("u<="), sym("n2"), sym("l2")]]
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), 0]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]], vec![
        sym("let*"),
        vec![
            vec![sym("p"), sym("i64"), vec![sym("hp-get")]],
            vec![sym("np"), sym("i64"), vec![sym("+"), sym("p"), sym("sz")]]
        ],
        vec![sym("hp-set"), sym("np")],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc_p"), sym("ptr"), vec![sym("i64->ptr"), sym("tc")]],
                    vec![sym("nhl"), sym("i64"), vec![sym("hl-get")]],
                    vec![sym("mlft2"), sym("i64"), vec![sym("load"), sym("i64"), sym("tc_p"), 336]],
                    vec![sym("avail2"), sym("i64"), vec![sym("-"), sym("nhl"), sym("np")]]
                ],
                vec![sym("store"), sym("i64"), sym("tc_p"), 368, sym("nhl")],
                vec![sym("store"), sym("i64"), sym("tc_p"), 408, sym("np")],
                vec![sym("store"), sym("i64"), sym("tc_p"), 416, sym("np")],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("mlft2"), sym("avail2")],
                    vec![sym("hl-set"), vec![sym("+"), sym("np"), sym("mlft2")]]
                ]
            ]
        ],
        vec![sym("ret"), sym("p")]
    ]]]]
}

/// Part 06 of the guard routine bundle assembled by xa-air-rt-w2s-guard-routines: rt_w2s_large_old_p .. rt_w2s_rem_push_obj.
// local
fn xa_air_rt_w2s_guard_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_large_old_p",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("nsz"), sym("i64"), vec![sym("tc-load"), sym("nursery-size")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("nsz"), 0],
                        vec![sym("=="), vec![sym("tc-load"), sym("nursery-start")], 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![
                            sym("lim"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym(">"), vec![sym("tc-load"), sym("arena-depth")], 0],
                                    vec![
                                        sym("!="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                                        0
                                    ]
                                ],
                                vec![sym("-"), sym("nsz"), vec![sym("shr"), sym("nsz"), 2]],
                                vec![sym("shr"), sym("nsz"), 1]
                            ]
                        ]
                    ],
                    vec![sym("if"), vec![sym("u<="), sym("sz"), sym("lim")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u<"), sym("nsz"), 4194304],
                            vec![sym("u>"), sym("sz"), vec![sym("shl"), sym("nsz"), 2]]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_alloc_old_large",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("i64"), vec![sym("call"), "rt_old_alloc", sym("sz")]]],
                vec![sym("if"), vec![sym("=="), sym("p"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 2],
                    vec![sym("memset"), vec![sym("i64->ptr"), sym("p")], vec![sym("trunc"), sym("i8"), 0], sym("sz")]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("p")],
                    0,
                    vec![sym("or"), vec![sym("shl"), sym("sz"), 8], 16]
                ],
                vec![sym("call-void"), "rt_w2s_rem_push_obj", sym("p")],
                vec![
                    sym("let"),
                    vec![vec![sym("ad"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("ad"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("ent"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("tc-load"), sym("base")], 63424],
                                        vec![sym("shl"), vec![sym("-"), sym("ad"), 1], 5]
                                    ]
                                ],
                                vec![sym("fl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 16]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 16, vec![sym("or"), sym("fl"), 2]]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("p")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_rem_push_obj",
            vec![vec![sym("obj"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cnt"), sym("i64"), vec![sym("tc-load"), sym("remset-count")]],
                    vec![sym("cap"), sym("i64"), vec![sym("tc-load"), sym("remset-cap")]],
                    vec![sym("buf"), sym("i64"), vec![sym("tc-load"), sym("remset-buf")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("buf"), 0], vec![sym(">="), sym("cnt"), sym("cap")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ncap"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("<="), sym("cap"), 0], 512, vec![sym("shl"), sym("cap"), 1]]
                            ],
                            vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("ncap"), 3]],
                            vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, 34, -1, 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                            vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("buf"), 0], vec![sym(">"), sym("cnt"), 0]],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), sym("m")],
                                vec![sym("i64->ptr"), sym("buf")],
                                vec![sym("shl"), sym("cnt"), 3]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("buf"), 0], vec![sym(">"), sym("cap"), 0]],
                            vec![sym("sys-void"), sym("munmap"), sym("buf"), vec![sym("shl"), sym("cap"), 3]]
                        ],
                        vec![sym("set!"), sym("buf"), sym("m")],
                        vec![sym("tc-store"), sym("remset-buf"), sym("m")],
                        vec![sym("tc-store"), sym("remset-cap"), sym("ncap")]
                    ]
                ],
                vec![
                    sym("storex"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("buf")],
                    sym("cnt"),
                    8,
                    0,
                    vec![sym("or"), sym("obj"), 1]
                ],
                vec![sym("tc-store"), sym("remset-count"), vec![sym("+"), sym("cnt"), 1]]
            ]
        ]
    ]
}

/// Returns Wave 2 Sandbox abort/unwind guards (lock cleanup, rt_fatal_str, rt_b_error),
/// fuel/stack/memory-budget traps, capability checks, and sandbox-aware rt_alloc_slow.
pub fn xa_air_rt_w2s_guard_routines() -> Val {
    xa_air_rt_w2s_concat(
        vec![
            xa_air_rt_w2s_guard_part_01(),
            xa_air_rt_w2s_guard_part_02(),
            xa_air_rt_w2s_guard_part_03(),
            xa_air_rt_w2s_guard_part_04(),
            xa_air_rt_w2s_guard_part_05(),
            xa_air_rt_w2s_guard_part_06()
        ]
    )
}

/// Part 01 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_charge .. jev_memo_sync.
// local
fn xa_air_rt_w2s_jev_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_jev_charge",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("left"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65528]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("left"), 0],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("nbytes"), sym("left")],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w2s_jev_memo_end"],
                            vec![sym("call-void"), "rt_sandbox_mem_err"]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65528]],
                            0,
                            vec![sym("-"), sym("left"), sym("nbytes")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_jev_depth_inc",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("d"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 448]], 0],
                            1
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("d"), 256],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 448]], 0, 0],
                        vec![sym("call-void"), "rt_w2s_jev_memo_end"],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_depth"]],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 448]], 0, sym("d")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_jev_depth_dec",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("d"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 448]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("d"), 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 448]],
                        0,
                        vec![sym("-"), sym("d"), 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_jev_memo_end",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("ht"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69728]], 0]
                    ],
                    vec![
                        sym("hbytes"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69736]], 0]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 448]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69728]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69736]], 0, 0],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69744]],
                    0,
                    vec![None]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("ht"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("ht"), sym("hbytes")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_jev_memo_sync",
            vec![vec![sym("ht"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ep"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], vec![sym("tc-load"), sym("gc-major-cnt")]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ep"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 32]],
                    vec![sym("ret")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 0]],
                        vec![sym("vlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 16]],
                        vec![sym("slots"), sym("i64"), vec![sym("+"), sym("ht"), 48]],
                        vec![sym("mask"), sym("i64"), vec![sym("-"), sym("cap"), 1]],
                        vec![
                            sym("vv"),
                            sym("val"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69744]], 0]
                        ],
                        vec![sym("vv_p"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("vv")], 5]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![sym("memset"), vec![sym("i64->ptr"), sym("slots")], 0, vec![sym("shl"), sym("cap"), 4]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("vlen")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("orig"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), sym("vv_p")],
                                        vec![sym("shl"), sym("i"), 1],
                                        8,
                                        16
                                    ]
                                ],
                                vec![sym("ek"), sym("i64"), vec![sym("val->i64"), sym("orig")]],
                                vec![sym("k"), sym("i64"), vec![sym("shr"), sym("ek"), 3]],
                                vec![
                                    sym("j"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("*"), vec![sym("xor"), sym("k"), vec![sym("shr"), sym("k"), 30]], -7046029254386353131],
                                        sym("mask")
                                    ]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slots")], vec![sym("shl"), sym("j"), 4]],
                                    0
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("and"), vec![sym("+"), sym("j"), 1], sym("mask")]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("off"), sym("i64"), vec![sym("shl"), sym("j"), 4]]],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slots")], sym("off"), sym("ek")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("slots")],
                                    vec![sym("+"), sym("off"), 8],
                                    vec![sym("+"), sym("i"), 1]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 32, sym("ep")]
                ]
            ]
        ]
    ]
}

/// Part 02 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_memo_get, jev_memo_put.
// local
fn xa_air_rt_w2s_jev_part_02() -> Val {
    vec![vec![
        sym("routine"),
        "rt_w2s_jev_memo_get",
        vec![vec![sym("src_val"), sym("val")]],
        sym("->"),
        vec![sym("val"), sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                vec![
                    sym("ht"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69728]], 0]
                ]
            ],
            vec![sym("if"), vec![sym("=="), sym("ht"), 0], vec![sym("ret"), vec![None], 0]],
            vec![sym("call-void"), "rt_w2s_jev_memo_sync", sym("ht")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("key"), sym("i64"), vec![sym("val->i64"), sym("src_val")]],
                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 0]],
                    vec![sym("mask"), sym("i64"), vec![sym("-"), sym("cap"), 1]],
                    vec![sym("k"), sym("i64"), vec![sym("shr"), sym("key"), 3]],
                    vec![
                        sym("idx"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("*"), vec![sym("xor"), sym("k"), vec![sym("shr"), sym("k"), 30]], -7046029254386353131],
                            sym("mask")
                        ]
                    ],
                    vec![sym("slots"), sym("i64"), vec![sym("+"), sym("ht"), 48]]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("off"), sym("i64"), vec![sym("shl"), sym("idx"), 4]],
                            vec![
                                sym("ek"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slots")], sym("off")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("ek"), 0], vec![sym("ret"), vec![None], 0]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ek"), sym("key")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("sidx"),
                                        sym("i64"),
                                        vec![
                                            sym("-"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slots")], vec![sym("+"), sym("off"), 8]],
                                            1
                                        ]
                                    ],
                                    vec![
                                        sym("vv"),
                                        sym("val"),
                                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69744]], 0]
                                    ]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("vv")], 5]],
                                        vec![sym("+"), vec![sym("shl"), sym("sidx"), 1], 1],
                                        8,
                                        16
                                    ],
                                    1
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("idx"), vec![sym("and"), vec![sym("+"), sym("idx"), 1], sym("mask")]]
                    ]
                ],
                vec![sym("ret"), vec![None], 0]
            ]
        ]
    ], vec![sym("routine"), "rt_w2s_jev_memo_put", vec![vec![sym("src_val"), sym("val")], vec![sym("ev_val"), sym("val")]], sym("->"), None, vec![sym("let*"), vec![
        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
        vec![
            sym("ht"),
            sym("i64"),
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69728]], 0]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("ht"), 0],
        vec![
            sym("let"),
            vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 0, 128],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 16, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 24, 64],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("m")],
                32,
                vec![sym("+"), vec![sym("tc-load"), sym("gc-minor-cnt")], vec![sym("tc-load"), sym("gc-major-cnt")]]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 40, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69728]], 0, sym("m")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69736]], 0, 4096],
            vec![sym("set!"), sym("ht"), sym("m")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("vp"), sym("i64"), vec![sym("call"), "rt_alloc", 1040]],
                    vec![sym("vpp"), sym("ptr"), vec![sym("i64->ptr"), sym("vp")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![sym("store"), sym("i64"), sym("vpp"), 0, vec![sym("or"), vec![sym("shl"), 1040, 8], 104]],
                vec![sym("store"), sym("i64"), sym("vpp"), 8, 128],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 128],
                    vec![sym("storex"), sym("val"), sym("vpp"), sym("i"), 8, 16, vec![None]],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69744]],
                    0,
                    vec![sym("i64->val"), vec![sym("or"), sym("vp"), 5]]
                ]
            ]
        ]
    ], vec![
        sym("let"),
        vec![
            vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 0]],
            vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 8]],
            vec![sym("vlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 16]],
            vec![sym("vcap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 24]]
        ],
        vec![
            sym("if"),
            vec![sym(">="), sym("vlen"), sym("vcap")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("nvcap"), sym("i64"), vec![sym("shl"), sym("vcap"), 1]],
                    vec![sym("nlen"), sym("i64"), vec![sym("shl"), sym("nvcap"), 1]],
                    vec![sym("ntot"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("nvcap"), 4]]],
                    vec![sym("nvp"), sym("i64"), vec![sym("call"), "rt_alloc", sym("ntot")]],
                    vec![sym("nvpp"), sym("ptr"), vec![sym("i64->ptr"), sym("nvp")]],
                    vec![
                        sym("old_vv"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69744]], 0]
                    ],
                    vec![sym("old_p"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("old_vv")], 5]],
                    vec![sym("copy_cnt"), sym("i64"), vec![sym("shl"), sym("vlen"), 1]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("nvpp"),
                    0,
                    vec![sym("or"), vec![sym("shl"), sym("ntot"), 8], 104]
                ],
                vec![sym("store"), sym("i64"), sym("nvpp"), 8, sym("nlen")],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("nlen")],
                    vec![sym("storex"), sym("val"), sym("nvpp"), sym("i"), 8, 16, vec![None]],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("set!"), sym("i"), 0],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("copy_cnt")],
                    vec![
                        sym("call-void"),
                        "rt_rem_slot",
                        vec![sym("+"), sym("nvp"), vec![sym("+"), 16, vec![sym("shl"), sym("i"), 3]]],
                        vec![
                            sym("val->i64"),
                            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("old_p")], sym("i"), 8, 16]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69744]],
                    0,
                    vec![sym("i64->val"), vec![sym("or"), sym("nvp"), 5]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 24, sym("nvcap")]
            ]
        ],
        vec![sym("call-void"), "rt_w2s_jev_memo_sync", sym("ht")],
        vec![
            sym("if"),
            vec![sym(">="), vec![sym("shl"), sym("cnt"), 1], sym("cap")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("old_bytes"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69736]], 0]
                    ],
                    vec![sym("new_bytes"), sym("i64"), vec![sym("shl"), sym("old_bytes"), 1]],
                    vec![sym("new_cap"), sym("i64"), vec![sym("shl"), sym("cap"), 1]],
                    vec![sym("nmask"), sym("i64"), vec![sym("-"), sym("new_cap"), 1]],
                    vec![sym("nht"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("new_bytes"), 3, 34, -1, 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("nht"), 0], vec![sym("u>"), sym("nht"), -4096]],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w2s_jev_memo_end"],
                        vec![sym("call-void"), "rt_gc_oom"],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nht")], 0, sym("new_cap")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nht")], 8, sym("cnt")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nht")], 16, sym("vlen")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("nht")],
                    24,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 24]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("nht")],
                    32,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 32]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nht")], 40, 0],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("oslots"), sym("i64"), vec![sym("+"), sym("ht"), 48]],
                        vec![sym("nslots"), sym("i64"), vec![sym("+"), sym("nht"), 48]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("cap")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("off"), sym("i64"), vec![sym("shl"), sym("i"), 4]],
                                vec![
                                    sym("ek"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oslots")], sym("off")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("ek"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("ev"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oslots")], vec![sym("+"), sym("off"), 8]]
                                        ],
                                        vec![sym("k"), sym("i64"), vec![sym("shr"), sym("ek"), 3]],
                                        vec![
                                            sym("j"),
                                            sym("i64"),
                                            vec![
                                                sym("and"),
                                                vec![sym("*"), vec![sym("xor"), sym("k"), vec![sym("shr"), sym("k"), 30]], -7046029254386353131],
                                                sym("nmask")
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![
                                            sym("!="),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("nslots")], vec![sym("shl"), sym("j"), 4]],
                                            0
                                        ],
                                        vec![sym("set!"), sym("j"), vec![sym("and"), vec![sym("+"), sym("j"), 1], sym("nmask")]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("noff"), sym("i64"), vec![sym("shl"), sym("j"), 4]]],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nslots")], sym("noff"), sym("ek")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("nslots")],
                                            vec![sym("+"), sym("noff"), 8],
                                            sym("ev")
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("sys-void"), sym("munmap"), sym("ht"), sym("old_bytes")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69728]],
                    0,
                    sym("nht")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69736]],
                    0,
                    sym("new_bytes")
                ],
                vec![sym("set!"), sym("ht"), sym("nht")],
                vec![sym("set!"), sym("cap"), sym("new_cap")]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("sk"), sym("i64"), vec![sym("val->i64"), sym("src_val")]],
                vec![sym("mask"), sym("i64"), vec![sym("-"), sym("cap"), 1]],
                vec![sym("k"), sym("i64"), vec![sym("shr"), sym("sk"), 3]],
                vec![
                    sym("idx"),
                    sym("i64"),
                    vec![
                        sym("and"),
                        vec![sym("*"), vec![sym("xor"), sym("k"), vec![sym("shr"), sym("k"), 30]], -7046029254386353131],
                        sym("mask")
                    ]
                ],
                vec![sym("slots"), sym("i64"), vec![sym("+"), sym("ht"), 48]],
                vec![
                    sym("vv"),
                    sym("val"),
                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69744]], 0]
                ],
                vec![sym("vp"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("vv")], 5]]
            ],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("off"), sym("i64"), vec![sym("shl"), sym("idx"), 4]],
                        vec![
                            sym("ek"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slots")], sym("off")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ek"), sym("sk")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sidx"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slots")], vec![sym("+"), sym("off"), 8]],
                                        1
                                    ]
                                ]
                            ],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), sym("vp"), vec![sym("+"), 24, vec![sym("shl"), sym("sidx"), 4]]],
                                vec![sym("val->i64"), sym("ev_val")]
                            ],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ek"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), sym("vp"), vec![sym("+"), 16, vec![sym("shl"), sym("vlen"), 4]]],
                                sym("sk")
                            ],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), sym("vp"), vec![sym("+"), 24, vec![sym("shl"), sym("vlen"), 4]]],
                                vec![sym("val->i64"), sym("ev_val")]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 16, vec![sym("+"), sym("vlen"), 1]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slots")], sym("off"), sym("sk")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("slots")],
                                vec![sym("+"), sym("off"), 8],
                                vec![sym("+"), sym("vlen"), 1]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ht")], 8, vec![sym("+"), sym("cnt"), 1]],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![sym("set!"), sym("idx"), vec![sym("and"), vec![sym("+"), sym("idx"), 1], sym("mask")]]
                ]
            ]
        ]
    ]]]]
}

/// Part 03 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rawbox, jev_tagbox1, jev_map.
// local
fn xa_air_rt_w2s_jev_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2s_jev_rawbox",
            vec![vec![sym("v"), sym("val")], vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]],
                    vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), sym("tg")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("u<"), sym("obj"), sym("lo")], vec![sym("u>="), sym("obj"), sym("hi")]],
                    vec![sym("ret"), sym("v")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]],
                        vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]]
                    ],
                    vec![sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                            vec![sym("src"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], sym("tg")]]
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), sym("dst")],
                            vec![sym("i64->ptr"), sym("src")],
                            sym("totb")
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("res"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), sym("tg")]]]],
                            vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                            vec![sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_jev_tagbox1",
            vec![vec![sym("v"), sym("val")], vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w2s_jev_depth_inc"],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w0"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("obj0"), sym("i64"), vec![sym("-"), sym("w0"), 5]],
                    vec![
                        sym("in_jit"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("u>="), sym("obj0"), sym("lo")], vec![sym("u<"), sym("obj0"), sym("hi")]],
                            1,
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("in_jit"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("hdr0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj0")], 0]],
                            vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr0"), 8]]
                        ],
                        vec![sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                vec![sym("dv"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 5]]]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), sym("dst")],
                                vec![sym("i64->ptr"), sym("obj0")],
                                sym("totb")
                            ],
                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("dst")], 8, vec![None]],
                            vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("f0"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj0")], 8]],
                                    vec![sym("f1"), sym("val"), vec![sym("call"), "rt_w2s_jev_rec", sym("f0"), sym("lo"), sym("hi")]]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("dv")], 5], 8],
                                    vec![sym("val->i64"), sym("f1")]
                                ],
                                vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
                                vec![sym("ret"), sym("dv")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("f0"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj0")], 8]],
                        vec![sym("f1"), sym("val"), vec![sym("call"), "rt_w2s_jev_rec", sym("f0"), sym("lo"), sym("hi")]],
                        vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("val->i64"), sym("f1")],
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj")], 8]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("v")],
                            vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
                            vec![sym("ret"), sym("v")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("totb"),
                                sym("i64"),
                                vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0], 8]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                vec![sym("src"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), sym("dst")],
                                vec![sym("i64->ptr"), sym("src")],
                                sym("totb")
                            ],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), sym("dst"), 8],
                                vec![sym("val->i64"), sym("f1")]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("res"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 5]]]],
                                vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                                vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
                                vec![sym("ret"), sym("res")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_jev_map",
            vec![vec![sym("v"), sym("val")], vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("call-void"), "rt_w2s_jev_depth_inc"],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                    vec![
                        sym("in_jit"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("u>="), sym("obj0"), sym("lo")], vec![sym("u<"), sym("obj0"), sym("hi")]],
                            1,
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("in_jit"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w2s_jev_charge", 24],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_alloc", 24]],
                                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]],
                                vec![sym("dv"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 5]]]
                            ],
                            vec![sym("store"), sym("i64"), sym("dp"), 0, 6312],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("dp"),
                                8,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj0")], 8]
                            ],
                            vec![sym("store"), sym("val"), sym("dp"), 16, vec![None]],
                            vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("r0"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj0")], 16]],
                                    vec![sym("r1"), sym("val"), vec![sym("call"), "rt_w2s_jev_rec", sym("r0"), sym("lo"), sym("hi")]]
                                ],
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("dv")], 5], 16],
                                    vec![sym("val->i64"), sym("r1")]
                                ],
                                vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
                                vec![sym("ret"), sym("dv")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("r0"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj0")], 16]],
                        vec![sym("r1"), sym("val"), vec![sym("call"), "rt_w2s_jev_rec", sym("r0"), sym("lo"), sym("hi")]],
                        vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("val->i64"), sym("r1")],
                            vec![sym("val->i64"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj")], 16]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("v")],
                            vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
                            vec![sym("ret"), sym("v")]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w2s_jev_charge", 24],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_alloc", 24]],
                            vec![sym("src"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("dp"), 0, 6312],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("dp"),
                            8,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("src")], 8]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![sym("+"), sym("dst"), 16],
                            vec![sym("val->i64"), sym("r1")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("res"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 5]]]],
                            vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                            vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
                            vec![sym("ret"), sym("res")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 04 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_hnode, jev_vec.
// local
fn xa_air_rt_w2s_jev_part_04() -> Val {
    vec![vec![sym("routine"), "rt_w2s_jev_hnode", vec![vec![sym("v"), sym("val")], vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w2s_jev_depth_inc"], vec![
        sym("let*"),
        vec![
            vec![sym("obj0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
            vec![sym("hdr0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj0")], 0]],
            vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr0"), 8]],
            vec![sym("nslots"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("totb"), 16], 3]],
            vec![
                sym("in_jit"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("u>="), sym("obj0"), sym("lo")], vec![sym("u<"), sym("obj0"), sym("hi")]],
                    1,
                    0
                ]
            ],
            vec![sym("dv"), sym("val"), sym("v")],
            vec![sym("cloned"), sym("i64"), 0],
            vec![sym("k"), sym("i64"), 0]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("in_jit"), 0],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                        vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("dp"),
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("dp"),
                        8,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("nslots")],
                        vec![sym("storex"), sym("val"), sym("dp"), sym("i"), 8, 16, vec![None]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("set!"), sym("dv"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 5]]],
                    vec![sym("set!"), sym("cloned"), 1],
                    vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
                ]
            ]
        ],
        vec![
            sym("while"),
            vec![sym("<"), sym("k"), sym("nslots")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("src_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                    vec![
                        sym("ov"),
                        sym("val"),
                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("src_i")], sym("k"), 8, 16]
                    ],
                    vec![sym("nv"), sym("val"), vec![sym("call"), "rt_w2s_jev_rec", sym("ov"), sym("lo"), sym("hi")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("cloned"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ov2"),
                                sym("val"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                    sym("k"),
                                    8,
                                    16
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("val->i64"), sym("nv")], vec![sym("val->i64"), sym("ov2")]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                        vec![sym("src2"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]],
                                        vec![sym("j"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dp"),
                                        0,
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("src2")], 0]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dp"),
                                        8,
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("src2")], 8]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("j"), sym("nslots")],
                                        vec![sym("storex"), sym("val"), sym("dp"), sym("j"), 8, 16, vec![None]],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                    ],
                                    vec![sym("set!"), sym("dv"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 5]]],
                                    vec![sym("set!"), sym("cloned"), 1],
                                    vec![sym("set!"), sym("j"), 0],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("j"), sym("k")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("el_j"),
                                                    sym("val"),
                                                    vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("src2")], sym("j"), 8, 16]
                                                ],
                                                vec![sym("dst_j"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("dv")], 5]]
                                            ],
                                            vec![
                                                sym("call-void"),
                                                "rt_rem_slot",
                                                vec![sym("+"), sym("dst_j"), 16, vec![sym("*"), sym("j"), 8]],
                                                vec![sym("val->i64"), sym("el_j")]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("cloned"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("dst_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("dv")], 5]]],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![sym("+"), sym("dst_i"), 16, vec![sym("*"), sym("k"), 8]],
                            vec![sym("val->i64"), sym("nv")]
                        ]
                    ]
                ]
            ],
            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("in_jit"), 0],
            vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
        ],
        vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
        vec![sym("ret"), sym("dv")]
    ]], vec![
        sym("routine"),
        "rt_w2s_jev_vec",
        vec![vec![sym("v"), sym("val")], vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_w2s_jev_depth_inc"],
        vec![
            sym("let*"),
            vec![
                vec![sym("obj0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj0")], 8]],
                vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("*"), sym("n"), 8]]],
                vec![
                    sym("in_jit"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("u>="), sym("obj0"), sym("lo")], vec![sym("u<"), sym("obj0"), sym("hi")]],
                        1,
                        0
                    ]
                ],
                vec![sym("dv"), sym("val"), sym("v")],
                vec![sym("cloned"), sym("i64"), 0],
                vec![sym("k"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("in_jit"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![sym("store"), sym("i64"), sym("dp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]],
                        vec![sym("store"), sym("i64"), sym("dp"), 8, sym("n")],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("n")],
                            vec![sym("storex"), sym("val"), sym("dp"), sym("i"), 8, 16, vec![None]],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("set!"), sym("dv"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 5]]],
                        vec![sym("set!"), sym("cloned"), 1],
                        vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
                    ]
                ]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("k"), sym("n")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("src_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                        vec![
                            sym("ov"),
                            sym("val"),
                            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("src_i")], sym("k"), 8, 16]
                        ],
                        vec![sym("nv"), sym("val"), vec![sym("call"), "rt_w2s_jev_rec", sym("ov"), sym("lo"), sym("hi")]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("cloned"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ov2"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                        sym("k"),
                                        8,
                                        16
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("val->i64"), sym("nv")], vec![sym("val->i64"), sym("ov2")]],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w2s_jev_charge", sym("totb")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("dst"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                                            vec![sym("src2"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]],
                                            vec![sym("j"), sym("i64"), 0]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("dp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 104]],
                                        vec![sym("store"), sym("i64"), sym("dp"), 8, sym("n")],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("j"), sym("n")],
                                            vec![sym("storex"), sym("val"), sym("dp"), sym("j"), 8, 16, vec![None]],
                                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                        ],
                                        vec![sym("set!"), sym("dv"), vec![sym("i64->val"), vec![sym("or"), sym("dst"), 5]]],
                                        vec![sym("set!"), sym("cloned"), 1],
                                        vec![sym("set!"), sym("j"), 0],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("j"), sym("k")],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("el_j"),
                                                        sym("val"),
                                                        vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("src2")], sym("j"), 8, 16]
                                                    ],
                                                    vec![sym("dst_j"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("dv")], 5]]
                                                ],
                                                vec![
                                                    sym("call-void"),
                                                    "rt_rem_slot",
                                                    vec![sym("+"), sym("dst_j"), 16, vec![sym("*"), sym("j"), 8]],
                                                    vec![sym("val->i64"), sym("el_j")]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("cloned"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("dst_i"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("dv")], 5]]],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), sym("dst_i"), 16, vec![sym("*"), sym("k"), 8]],
                                vec![sym("val->i64"), sym("nv")]
                            ]
                        ]
                    ]
                ],
                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("in_jit"), 0],
                vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("dv")]
            ],
            vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
            vec![sym("ret"), sym("dv")]
        ]
    ]]
}

/// Part 05 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_pair_mark_clean .. jev_pair.
// local
fn xa_air_rt_w2s_jev_part_05() -> Val {
    vec![vec![
        sym("routine"),
        "rt_w2s_jev_pair_mark_clean",
        vec![vec![sym("v"), sym("val")], vec![sym("clean_cnt"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("p"), sym("val"), sym("v")], vec![sym("i"), sym("i64"), 0]],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("clean_cnt")],
                vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("p"), sym("p")],
                vec![
                    sym("set!"),
                    sym("p"),
                    vec![
                        sym("load"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("p")], 1]],
                        16
                    ]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ]
        ],
        vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
        vec![sym("ret"), sym("v")]
    ], vec![
        sym("routine"),
        "rt_w2s_jev_pair_copy_prefix",
        vec![vec![sym("v"), sym("val")], vec![sym("clean_cnt"), sym("i64")]],
        sym("->"),
        vec![sym("val"), sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("head_res"), sym("val"), vec![None]],
                vec![sym("prev"), sym("val"), vec![None]],
                vec![sym("p"), sym("val"), sym("v")],
                vec![sym("i"), sym("i64"), 0]
            ],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), sym("clean_cnt")],
                vec![sym("call-void"), "rt_w2s_jev_charge", 24],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("hd"),
                            sym("val"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("p")], 1]],
                                8
                            ]
                        ],
                        vec![sym("nc"), sym("val"), vec![sym("call"), "rt_b_cons", sym("hd"), vec![None]]]
                    ],
                    vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("p"), sym("nc")],
                    vec![
                        sym("set!"),
                        sym("p"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("p")], 1]],
                            16
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("val->i64"), sym("prev")], 7],
                        vec![sym("set!"), sym("head_res"), sym("nc")],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("prev")], 1], 16],
                            vec![sym("val->i64"), sym("nc")]
                        ]
                    ],
                    vec![sym("set!"), sym("prev"), sym("nc")]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
            ],
            vec![sym("ret"), sym("head_res"), sym("prev")]
        ]
    ], vec![
        sym("routine"),
        "rt_w2s_jev_pair_finish_prefix",
        vec![vec![sym("v"), sym("val")], vec![sym("clean_cnt"), sym("i64")], vec![sym("tail"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![vec![sym("head_res"), sym("val"), vec![None]], vec![sym("prev"), sym("val"), vec![None]]],
            vec![
                sym("let-mv"),
                vec![vec![sym("hp"), sym("val")], vec![sym("pv"), sym("val")]],
                vec![sym("call"), "rt_w2s_jev_pair_copy_prefix", sym("v"), sym("clean_cnt")],
                vec![sym("set!"), sym("head_res"), sym("hp")],
                vec![sym("set!"), sym("prev"), sym("pv")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("val->i64"), sym("prev")], 7],
                vec![sym("set!"), sym("head_res"), sym("tail")],
                vec![
                    sym("call-void"),
                    "rt_rem_slot",
                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("prev")], 1], 16],
                    vec![sym("val->i64"), sym("tail")]
                ]
            ],
            vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
            vec![sym("ret"), sym("head_res")]
        ]
    ], vec![sym("routine"), "rt_w2s_jev_pair", vec![vec![sym("v"), sym("val")], vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("call-void"), "rt_w2s_jev_depth_inc"], vec![
        sym("let"),
        vec![
            vec![sym("cur"), sym("val"), sym("v")],
            vec![sym("clean_cnt"), sym("i64"), 0],
            vec![sym("dirty_has_eh"), sym("i64"), 0],
            vec![sym("first_eh"), sym("val"), vec![None]]
        ],
        vec![
            sym("while"),
            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
            vec![
                sym("let"),
                vec![vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]]],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("u>="), sym("obj"), sym("lo")], vec![sym("u<"), sym("obj"), sym("hi")]],
                    vec![sym("break")]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("cached"), sym("val")], vec![sym("hit"), sym("i64")]],
                    vec![sym("call"), "rt_w2s_jev_memo_get", sym("cur")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hit"), 0],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("val->i64"), sym("cached")], vec![sym("val->i64"), sym("cur")]],
                            vec![sym("tailcall"), "rt_w2s_jev_pair_mark_clean", sym("v"), sym("clean_cnt")],
                            vec![sym("tailcall"), "rt_w2s_jev_pair_finish_prefix", sym("v"), sym("clean_cnt"), sym("cached")]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("hd"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj")], 8]],
                        vec![sym("eh"), sym("val"), vec![sym("call"), "rt_w2s_jev_rec", sym("hd"), sym("lo"), sym("hi")]],
                        vec![
                            sym("hd2"),
                            sym("val"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                8
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("val->i64"), sym("eh")], vec![sym("val->i64"), sym("hd2")]],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("first_eh"), sym("eh")],
                            vec![sym("set!"), sym("dirty_has_eh"), 1],
                            vec![sym("break")]
                        ]
                    ],
                    vec![sym("set!"), sym("clean_cnt"), vec![sym("+"), sym("clean_cnt"), 1]],
                    vec![
                        sym("set!"),
                        sym("cur"),
                        vec![
                            sym("load"),
                            sym("val"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                            16
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
            vec![
                sym("let"),
                vec![vec![sym("acc"), sym("val"), vec![sym("call"), "rt_w2s_jev_rec", sym("cur"), sym("lo"), sym("hi")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("acc")], vec![sym("val->i64"), sym("cur")]],
                    vec![sym("tailcall"), "rt_w2s_jev_pair_mark_clean", sym("v"), sym("clean_cnt")],
                    vec![sym("tailcall"), "rt_w2s_jev_pair_finish_prefix", sym("v"), sym("clean_cnt"), sym("acc")]
                ]
            ]
        ],
        vec![
            sym("let"),
            vec![vec![sym("head_res"), sym("val"), vec![None]], vec![sym("prev"), sym("val"), vec![None]]],
            vec![
                sym("let-mv"),
                vec![vec![sym("hp"), sym("val")], vec![sym("pv"), sym("val")]],
                vec![sym("call"), "rt_w2s_jev_pair_copy_prefix", sym("v"), sym("clean_cnt")],
                vec![sym("set!"), sym("head_res"), sym("hp")],
                vec![sym("set!"), sym("prev"), sym("pv")]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("dirty_has_eh"), 0],
                vec![
                    sym("progn"),
                    vec![sym("call-void"), "rt_w2s_jev_charge", 24],
                    vec![
                        sym("let"),
                        vec![vec![sym("nc"), sym("val"), vec![sym("call"), "rt_b_cons", sym("first_eh"), vec![None]]]],
                        vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("cur"), sym("nc")],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("val->i64"), sym("prev")], 7],
                            vec![sym("set!"), sym("head_res"), sym("nc")],
                            vec![
                                sym("call-void"),
                                "rt_rem_slot",
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("prev")], 1], 16],
                                vec![sym("val->i64"), sym("nc")]
                            ]
                        ],
                        vec![sym("set!"), sym("prev"), sym("nc")],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                16
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("while"),
                vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("cached"), sym("val")], vec![sym("hit"), sym("i64")]],
                    vec![sym("call"), "rt_w2s_jev_memo_get", sym("cur")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hit"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("val->i64"), sym("prev")], 7],
                                vec![sym("set!"), sym("head_res"), sym("cached")],
                                vec![
                                    sym("call-void"),
                                    "rt_rem_slot",
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("prev")], 1], 16],
                                    vec![sym("val->i64"), sym("cached")]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
                            vec![sym("ret"), sym("head_res")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w2s_jev_charge", 24],
                vec![
                    sym("let"),
                    vec![vec![sym("nc"), sym("val"), vec![sym("call"), "rt_b_cons", vec![None], vec![None]]]],
                    vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("cur"), sym("nc")],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("val->i64"), sym("prev")], 7],
                        vec![sym("set!"), sym("head_res"), sym("nc")],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("prev")], 1], 16],
                            vec![sym("val->i64"), sym("nc")]
                        ]
                    ],
                    vec![sym("set!"), sym("prev"), sym("nc")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("hd"),
                                sym("val"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                    8
                                ]
                            ],
                            vec![sym("eh"), sym("val"), vec![sym("call"), "rt_w2s_jev_rec", sym("hd"), sym("lo"), sym("hi")]]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_rem_slot",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nc")], 1], 8],
                            vec![sym("val->i64"), sym("eh")]
                        ],
                        vec![
                            sym("set!"),
                            sym("cur"),
                            vec![
                                sym("load"),
                                sym("val"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                16
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("acc"), sym("val"), vec![sym("call"), "rt_w2s_jev_rec", sym("cur"), sym("lo"), sym("hi")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("prev")], 7],
                    vec![sym("set!"), sym("head_res"), sym("acc")],
                    vec![
                        sym("call-void"),
                        "rt_rem_slot",
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("prev")], 1], 16],
                        vec![sym("val->i64"), sym("acc")]
                    ]
                ],
                vec![sym("call-void"), "rt_w2s_jev_depth_dec"],
                vec![sym("ret"), sym("head_res")]
            ]
        ]
    ]]]
}

/// Part 06 of the jev routine bundle assembled by xa-air-rt-w2s-jev-routines: jev_rec, jit_evacuate_val, cleanup_jit_chain.
// local
fn xa_air_rt_w2s_jev_part_06() -> Val {
    vec![vec![sym("routine"), "rt_w2s_jev_rec", vec![vec![sym("v"), sym("val")], vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("let*"), vec![
        vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
        vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
    ], vec![
        sym("if"),
        vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("w"), 7]],
        vec![sym("ret"), sym("v")]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
            vec![
                sym("bud"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 472]], 0]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("bud"), 0],
            vec![
                sym("let"),
                vec![vec![sym("nb"), sym("i64"), vec![sym("-"), sym("bud"), 1]]],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("nb"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w2s_jev_memo_end"],
                        vec![sym("call-void"), "rt_sandbox_mem_err"]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 472]], 0, sym("nb")]
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), sym("tg"), 4],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_w2s_jev_memo_end"],
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_clo_jit"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), sym("tg")]],
            vec![
                sym("in_jit"),
                sym("i64"),
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("u>="), sym("obj"), sym("lo")], vec![sym("u<"), sym("obj"), sym("hi")]],
                    1,
                    0
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 3],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sv"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj")], 8]],
                    vec![sym("so"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("sv")], 2]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("in_jit"), 0],
                        vec![sym("and"), vec![sym("u>="), sym("so"), sym("lo")], vec![sym("u<"), sym("so"), sym("hi")]]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("cached"), sym("val")], vec![sym("hit"), sym("i64")]],
                            vec![sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                            vec![sym("if"), vec![sym("!="), sym("hit"), 0], vec![sym("ret"), sym("cached")]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8]],
                                vec![
                                    sym("chgb"),
                                    sym("i64"),
                                    vec![sym("+"), 32, vec![sym("and"), vec![sym("+"), sym("slen"), 24], -8]]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w2s_jev_charge", sym("chgb")],
                            vec![
                                sym("let"),
                                vec![vec![sym("res"), sym("val"), vec![sym("call"), "rt_b_string_to_symbol", sym("sv")]]],
                                vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                                vec![sym("ret"), sym("res")]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("v")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 6],
            vec![
                sym("progn"),
                vec![sym("if"), vec![sym("=="), sym("in_jit"), 0], vec![sym("ret"), sym("v")]],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("cached"), sym("val")], vec![sym("hit"), sym("i64")]],
                    vec![sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                    vec![sym("if"), vec![sym("!="), sym("hit"), 0], vec![sym("ret"), sym("cached")]]
                ],
                vec![sym("tailcall"), "rt_w2s_jev_rawbox", sym("v"), sym("lo"), sym("hi")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 2],
            vec![
                sym("progn"),
                vec![sym("if"), vec![sym("=="), sym("in_jit"), 0], vec![sym("ret"), sym("v")]],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("cached"), sym("val")], vec![sym("hit"), sym("i64")]],
                    vec![sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                    vec![sym("if"), vec![sym("!="), sym("hit"), 0], vec![sym("ret"), sym("cached")]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                        vec![sym("chgb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("slen"), 24], -8]]
                    ],
                    vec![sym("call-void"), "rt_w2s_jev_charge", sym("chgb")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("res"),
                                sym("val"),
                                vec![sym("call"), "rt_w2s_str_from_buf", vec![sym("+"), sym("obj"), 16], sym("slen")]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w2s_jev_memo_put", sym("v"), sym("res")],
                        vec![sym("ret"), sym("res")]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 1],
            vec![
                sym("progn"),
                vec![
                    sym("let-mv"),
                    vec![vec![sym("cached"), sym("val")], vec![sym("hit"), sym("i64")]],
                    vec![sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                    vec![sym("if"), vec![sym("!="), sym("hit"), 0], vec![sym("ret"), sym("cached")]]
                ],
                vec![sym("tailcall"), "rt_w2s_jev_pair", sym("v"), sym("lo"), sym("hi")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 5],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sub"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0], 248]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("sub"), 56],
                        vec![sym("=="), sym("sub"), 72],
                        vec![sym("=="), sym("sub"), 88],
                        vec![sym("=="), sym("sub"), 136],
                        vec![sym("=="), sym("sub"), 184],
                        vec![sym("=="), sym("sub"), 208],
                        vec![sym("=="), sym("sub"), 216],
                        vec![sym("=="), sym("sub"), 248]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("=="), sym("in_jit"), 0], vec![sym("ret"), sym("v")]],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("cached"), sym("val")], vec![sym("hit"), sym("i64")]],
                            vec![sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                            vec![sym("if"), vec![sym("!="), sym("hit"), 0], vec![sym("ret"), sym("cached")]]
                        ],
                        vec![sym("tailcall"), "rt_w2s_jev_rawbox", sym("v"), sym("lo"), sym("hi")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("sub"), 104],
                        vec![sym("=="), sym("sub"), 232],
                        vec![sym("=="), sym("sub"), 168],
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
                            sym("let-mv"),
                            vec![vec![sym("cached"), sym("val")], vec![sym("hit"), sym("i64")]],
                            vec![sym("call"), "rt_w2s_jev_memo_get", sym("v")],
                            vec![sym("if"), vec![sym("!="), sym("hit"), 0], vec![sym("ret"), sym("cached")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 104],
                            vec![sym("tailcall"), "rt_w2s_jev_vec", sym("v"), sym("lo"), sym("hi")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 232],
                            vec![sym("tailcall"), "rt_w2s_jev_hnode", sym("v"), sym("lo"), sym("hi")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sub"), 168],
                            vec![sym("tailcall"), "rt_w2s_jev_map", sym("v"), sym("lo"), sym("hi")]
                        ],
                        vec![sym("tailcall"), "rt_w2s_jev_tagbox1", sym("v"), sym("lo"), sym("hi")]
                    ]
                ]
            ]
        ],
        vec![sym("ret"), sym("v")]
    ]]], vec![
        sym("routine"),
        "rt_jit_evacuate_val",
        vec![vec![sym("v"), sym("val")], vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("if"),
            vec![
                sym("!="),
                vec![sym("call"), "rt_ext_bytes_prescan_no_host_chk", vec![sym("val->i64"), sym("v")]],
                0
            ],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
            ],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("w"), 7]],
                vec![sym("ret"), sym("v")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("res"), sym("val"), vec![sym("call"), "rt_w2s_jev_rec", sym("v"), sym("lo"), sym("hi")]]],
                vec![sym("call-void"), "rt_w2s_jev_memo_end"],
                vec![sym("ret"), sym("res")]
            ]
        ]
    ], vec![
        sym("routine"),
        "rt_w2s_cleanup_jit_chain",
        vec![vec![sym("stop_node"), sym("i64")], vec![sym("kept_in"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                vec![sym("kept"), sym("val"), sym("kept_in")]
            ],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("node"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("node"), 0], vec![sym("=="), sym("node"), sym("stop_node")]],
                        vec![sym("break")]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 448]], 0, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 472]], 0, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65528]], 0, 0],
                    vec![
                        sym("set!"),
                        sym("kept"),
                        vec![
                            sym("call"),
                            "rt_jit_evacuate_val",
                            sym("kept"),
                            sym("node"),
                            vec![sym("+"), sym("node"), 33554432]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nxt"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554424]], 0]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0, sym("nxt")],
                        vec![sym("sys-void"), sym("munmap"), sym("node"), 33554432]
                    ]
                ]
            ],
            vec![sym("ret"), sym("kept")]
        ]
    ]]
}

/// Returns Wave 2 Sandbox JIT-result evacuation helpers (memoization, raw/tagged boxing,
/// map/hnode/vec/pair/record copying) and the JIT-unit cleanup chain walker.
pub fn xa_air_rt_w2s_jev_routines() -> Val {
    xa_air_rt_w2s_concat(
        vec![
            xa_air_rt_w2s_jev_part_01(),
            xa_air_rt_w2s_jev_part_02(),
            xa_air_rt_w2s_jev_part_03(),
            xa_air_rt_w2s_jev_part_04(),
            xa_air_rt_w2s_jev_part_05(),
            xa_air_rt_w2s_jev_part_06()
        ]
    )
}

/// Part 01 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_parse_cap_tok .. sb_parse_caps.
// local
fn xa_air_rt_w2s_sb_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_sb_parse_cap_tok",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("buf")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 2],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c0"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 0]]
                            ],
                            vec![
                                sym("c1"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("c0"), 105], vec![sym("=="), sym("c1"), 111]],
                            vec![sym("ret"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("c0"), 102], vec![sym("=="), sym("c1"), 115]],
                            vec![sym("ret"), 6]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 3],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c0"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 0]]
                            ],
                            vec![
                                sym("c1"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 1]]
                            ],
                            vec![
                                sym("c2"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 2]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("c0"), 110],
                                vec![sym("=="), sym("c1"), 101],
                                vec![sym("=="), sym("c2"), 116]
                            ],
                            vec![sym("ret"), 8]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("c0"), 106],
                                vec![sym("=="), sym("c1"), 105],
                                vec![sym("=="), sym("c2"), 116]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("c0"), 102],
                                vec![sym("=="), sym("c1"), 102],
                                vec![sym("=="), sym("c2"), 105]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("c0"), 116],
                                vec![sym("=="), sym("c1"), 114],
                                vec![sym("=="), sym("c2"), 121]
                            ],
                            vec![sym("ret"), 128]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("c0"), 100],
                                vec![sym("=="), sym("c1"), 121],
                                vec![sym("=="), sym("c2"), 110]
                            ],
                            vec![sym("ret"), 256]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 4],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 0]], 101],
                            vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 1]], 120],
                            vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 2]], 101],
                            vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 3]], 99]
                        ],
                        vec![sym("ret"), 16],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 5],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 0]], 102],
                                vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 1]], 115],
                                vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 2]], 45],
                                vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 3]], 114]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c4"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 4]]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("c4"), 111], vec![sym("ret"), 2]],
                                vec![sym("if"), vec![sym("=="), sym("c4"), 119], vec![sym("ret"), 6]]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("n"), 6],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 0]], 97],
                            vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 1]], 99],
                            vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 2]], 116],
                            vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 3]], 111],
                            vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 4]], 114],
                            vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 5]], 115]
                        ],
                        vec![sym("ret"), 32]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_sb_is_all_str",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("obj")]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("slen"), 1],
                        vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), 16]], 42]
                    ],
                    vec![sym("ret"), 191]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("slen"), 3],
                        vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), 16]], 97],
                        vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), 17]], 108],
                        vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), 18]], 108]
                    ],
                    vec![sym("ret"), 191]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2s_sb_parse_str_csv",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                    vec![sym("base_p"), sym("i64"), vec![sym("+"), sym("obj"), 16]],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("mask"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![vec![sym("start"), sym("i64"), sym("i")]],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("i"), sym("slen")],
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("base_p")], sym("i")]
                                    ],
                                    44
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("set!"),
                            sym("mask"),
                            vec![
                                sym("or"),
                                sym("mask"),
                                vec![
                                    sym("call"),
                                    "rt_sb_parse_cap_tok",
                                    vec![sym("+"), sym("base_p"), sym("start")],
                                    vec![sym("-"), sym("i"), sym("start")]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("ret"), sym("mask")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_sb_parse_caps",
            vec![vec![sym("caps"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("caps")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tg"), 2], vec![sym("=="), sym("tg"), 3]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("sv"),
                                sym("val"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("tg"), 2],
                                    sym("caps"),
                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 3]], 8]
                                ]
                            ],
                            vec![sym("allm"), sym("i64"), vec![sym("call"), "rt_w2s_sb_is_all_str", sym("sv")]]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("allm"), 0], vec![sym("ret"), sym("allm")]],
                        vec![sym("tailcall"), "rt_w2s_sb_parse_str_csv", sym("sv")]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("tg"), 1], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("hd"),
                            sym("val"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 1]], 8]
                        ],
                        vec![
                            sym("tl"),
                            sym("val"),
                            vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 1]], 16]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("val->i64"), sym("tl")], 7],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("hd")]],
                                vec![sym("htg"), sym("i64"), vec![sym("and"), sym("hw"), 7]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("htg"), 2], vec![sym("=="), sym("htg"), 3]],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("sv"),
                                            sym("val"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("htg"), 2],
                                                sym("hd"),
                                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("hw"), 3]], 8]
                                            ]
                                        ],
                                        vec![sym("allm"), sym("i64"), vec![sym("call"), "rt_w2s_sb_is_all_str", sym("sv")]]
                                    ],
                                    vec![sym("if"), vec![sym("!="), sym("allm"), 0], vec![sym("ret"), sym("allm")]],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("call"),
                                            "rt_sb_parse_cap_tok",
                                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("sv")], 2], 16],
                                            vec![
                                                sym("load"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("sv")], 2]],
                                                8
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("cur"), sym("val"), sym("caps")], vec![sym("mask"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("el"),
                                        sym("val"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                            8
                                        ]
                                    ],
                                    vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]],
                                    vec![sym("etg"), sym("i64"), vec![sym("and"), sym("ew"), 7]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("etg"), 2], vec![sym("=="), sym("etg"), 3]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("sv"),
                                                sym("val"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("etg"), 2],
                                                    sym("el"),
                                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew"), 3]], 8]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("mask"),
                                            vec![
                                                sym("or"),
                                                sym("mask"),
                                                vec![
                                                    sym("call"),
                                                    "rt_sb_parse_cap_tok",
                                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("sv")], 2], 16],
                                                    vec![
                                                        sym("load"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("sv")], 2]],
                                                        8
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("cur"),
                                vec![
                                    sym("load"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]],
                                    16
                                ]
                            ]
                        ],
                        vec![sym("ret"), sym("mask")]
                    ]
                ]
            ]
        ]
    ]
}

/// Provide the original argument validation and diagnostics in standalone ELFs with no embedded JIT compiler.
// local
fn xa_air_rt_w2s_unbacked_jit_routines() -> Val {
    vec![vec![
        sym("routine"),
        "rt_aot_jit_call",
        vec![
            vec![sym("forms"), sym("val")],
            vec![sym("fn_name"), sym("val")],
            vec![sym("args"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("if"),
            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_sb_jitcall"]],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fn_name")], 7], 2],
            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
        ],
        vec![sym("call-void"), "rt_w2s_check_no_nul", sym("fn_name")],
        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_nojit"]],
        vec![sym("ret"), vec![None]]
    ], vec![
        sym("routine"),
        "rt_aot_jit_cli_exec",
        vec![
            vec![sym("forms"), sym("val")],
            vec![sym("fn_name"), sym("i64")],
            vec![sym("args"), sym("val")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_nojit"]],
        vec![sym("ret"), vec![None]]
    ], vec![
        sym("routine"),
        "rt_aot_jit_unwind",
        vec![vec![sym("msg"), sym("val")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("ret"), sym("msg")]
    ], vec![
        sym("routine"),
        "rt_sb_unlock_locks_nopar",
        vec![vec![sym("msg"), sym("val")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                vec![
                    sym("locks"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 432]], 0]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("locks"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("locks"), 1], 0],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_lock"]],
                            0,
                            0
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("locks"), 2], 0],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_lock"]],
                            0,
                            0
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("locks"), 4], 0],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_l0_lock"]],
                            0,
                            0
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("locks"), 8], 0],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_l1_lock"]],
                            0,
                            0
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("locks"), 16], 0],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ux_fd_lock"]],
                            0,
                            0
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("locks"), 32], 0],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_fut_lock"]],
                            0,
                            0
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("locks"), 64], 0],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_peer_lock"]],
                            0,
                            0
                        ]
                    ]
                ]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 432]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 440]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 448]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 456]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 464]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 472]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 496]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 504]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 63400]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65528]], 0, 0],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("jht"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69728]], 0]
                    ],
                    vec![
                        sym("jhsz"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69736]], 0]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69728]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69736]], 0, 0],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69744]],
                    0,
                    vec![None]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("jht"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("jht"), sym("jhsz")]
                ]
            ],
            vec![sym("tc-store"), sym("is-major"), 0],
            vec![sym("tc-store"), sym("mv-count"), 0],
            vec![
                sym("let"),
                vec![vec![sym("mv"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 232]]]],
                vec![sym("store"), sym("val"), sym("mv"), 0, vec![None]],
                vec![sym("store"), sym("val"), sym("mv"), 8, vec![None]],
                vec![sym("store"), sym("val"), sym("mv"), 16, vec![None]],
                vec![sym("store"), sym("val"), sym("mv"), 24, vec![None]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("maddr"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0]
                    ],
                    vec![
                        sym("msz"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("maddr"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                        vec![sym("sys-void"), sym("munmap"), sym("maddr"), sym("msz")]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ebuf"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65504]], 0]
                    ],
                    vec![
                        sym("esz"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65512]], 0]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65504]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65512]], 0, 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("ebuf"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("ebuf"), sym("esz")]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("fdp1"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("fdp1"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65520]], 0, 0],
                        vec![sym("sys-void"), sym("close"), vec![sym("-"), sym("fdp1"), 1]]
                    ]
                ]
            ]
        ]
    ]]
}

/// Part 02 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: rt_b_xa_jit_call.
// local
fn xa_air_rt_w2s_sb_part_02() -> Val {
    vec![vec![sym("routine"), "rt_b_xa_jit_call", vec![
        vec![sym("forms"), sym("val")],
        vec![sym("fn_name"), sym("val")],
        vec![sym("args"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![
        sym("if"),
        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_sb_jitcall"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fn_name")], 7], 2],
        vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
    ], vec![sym("call-void"), "rt_w2s_check_no_nul", sym("fn_name")], vec![sym("let"), vec![
        vec![
            sym("comp_clo"),
            sym("val"),
            vec![
                sym("call"),
                "rt_w2s_host_export_cached",
                8,
                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_jit_comp"]], 2], 16]
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), vec![sym("val->i64"), sym("comp_clo")], 0],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_nojit"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![sym("let*"), vec![
        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
        vec![sym("sb0"), sym("i64"), vec![sym("tc-load"), sym("sandbox")]],
        vec![
            sym("saved_jrs"),
            sym("i64"),
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]], 0]
        ],
        vec![
            sym("saved_jre"),
            sym("i64"),
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]], 0]
        ],
        vec![
            sym("saved_exp"),
            sym("i64"),
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]], 0]
        ],
        vec![
            sym("saved_ini"),
            sym("i64"),
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]], 0]
        ],
        vec![
            sym("saved_480"),
            sym("i64"),
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]], 0]
        ],
        vec![
            sym("saved_488"),
            sym("i64"),
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]], 0]
        ],
        vec![
            sym("saved_chain"),
            sym("i64"),
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
        ],
        vec![sym("jit_buf"), sym("i64"), vec![sym("call"), "rt_w2s_jit_acquire"]]
    ], vec![
        sym("if"),
        vec![sym("<="), sym("jit_buf"), 0],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_jit_oom"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554352]],
        0,
        vec![sym("if"), vec![sym("=="), sym("sb0"), 3], 1, 0]
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554360]],
        0,
        sym("saved_jrs")
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554368]],
        0,
        sym("saved_jre")
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554376]],
        0,
        sym("saved_exp")
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554384]],
        0,
        sym("saved_ini")
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554392]],
        0,
        sym("saved_480")
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554400]],
        0,
        sym("saved_488")
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554408]],
        0,
        0
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554416]],
        0,
        0
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554424]],
        0,
        sym("saved_chain")
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]],
        0,
        sym("jit_buf")
    ], vec![sym("let*"), vec![
        vec![sym("symalist"), sym("val"), vec![sym("call"), "rt_build_jit_symalist"]],
        vec![
            sym("cargs"),
            sym("val"),
            vec![
                sym("call"),
                "rt_b_cons",
                sym("forms"),
                vec![
                    sym("call"),
                    "rt_b_cons",
                    sym("symalist"),
                    vec![
                        sym("call"),
                        "rt_b_cons",
                        vec![sym("i64->val"), vec![sym("shl"), sym("jit_buf"), 3]],
                        vec![None]
                    ]
                ]
            ]
        ],
        vec![sym("pkg"), sym("val"), vec![sym("call"), "rt_apply_list", sym("comp_clo"), sym("cargs")]]
    ], vec![sym("let-mv"), vec![
        vec![sym("init_fn"), sym("i64")],
        vec![sym("jit_exp"), sym("i64")],
        vec![sym("r_start"), sym("i64")],
        vec![sym("r_end"), sym("i64")]
    ], vec![sym("call"), "rt_w2s_install_jit", sym("jit_buf"), sym("pkg")], vec![
        sym("if"),
        vec![sym("=="), sym("init_fn"), 0],
        vec![
            sym("progn"),
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]],
                0,
                sym("saved_chain")
            ],
            vec![sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_jit_oom"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("let"),
        vec![
            vec![sym("saved_ct"), sym("i64"), vec![sym("tc-load"), sym("catch-top")]],
            vec![
                sym("saved_224"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 224]], 0]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("!="), sym("saved_ct"), 0],
            vec![
                sym("let"),
                vec![vec![sym("rec"), sym("i64"), vec![sym("+"), sym("saved_ct"), 32]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("rec"), vec![sym("+"), sym("tc"), 63392]],
                    vec![sym("set!"), sym("rec"), vec![sym("+"), sym("tc"), 66624]],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("rec"), vec![sym("+"), sym("tc"), 69632]],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]],
                                0,
                                sym("saved_chain")
                            ],
                            vec![sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
                            vec![sym("call-void"), "rt_err_catch_depth"],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), sym("rec")]]],
                    vec![sym("store"), sym("i64"), sym("rp"), 0, sym("saved_ct")],
                    vec![sym("store"), sym("i64"), sym("rp"), 8, vec![sym("fp-get")]],
                    vec![sym("store"), sym("i64"), sym("rp"), 16, vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("store"), sym("i64"), sym("rp"), 24, vec![sym("sym-addr"), "rt_bad_ret"]],
                    vec![sym("tc-store"), sym("catch-top"), sym("rec")]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("saved_480"), 0],
            vec![
                sym("progn"),
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]],
                    0,
                    sym("saved_jrs")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]],
                    0,
                    sym("saved_jre")
                ]
            ]
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]],
            0,
            sym("r_start")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]],
            0,
            sym("r_end")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]],
            0,
            sym("jit_exp")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]],
            0,
            sym("init_fn")
        ],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("_init_ign"),
                    sym("val"),
                    vec![sym("call-rt"), "rt_jit_invoke_tramp", sym("init_fn"), 0, 0, 0, 0, 0, 0]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("fn_clo"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_find_export",
                            sym("jit_exp"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("fn_name")], 2], 16]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("fn_clo")], 0],
                    vec![
                        sym("progn"),
                        vec![sym("tc-store"), sym("catch-top"), sym("saved_ct")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 224]],
                            0,
                            sym("saved_224")
                        ],
                        vec![sym("tc-store"), sym("mv-count"), 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]],
                            0,
                            sym("saved_jrs")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]],
                            0,
                            sym("saved_jre")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]],
                            0,
                            sym("saved_exp")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]],
                            0,
                            sym("saved_ini")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]],
                            0,
                            sym("saved_480")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]],
                            0,
                            sym("saved_488")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]],
                            0,
                            sym("saved_chain")
                        ],
                        vec![sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_notfound"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("raw_res"), sym("val"), vec![sym("call"), "rt_apply_list", sym("fn_clo"), sym("args")]]],
                    vec![sym("tc-store"), sym("catch-top"), sym("saved_ct")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 224]],
                        0,
                        sym("saved_224")
                    ],
                    vec![sym("tc-store"), sym("mv-count"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ev_res"),
                                sym("val"),
                                vec![
                                    sym("call"),
                                    "rt_jit_evacuate_val",
                                    sym("raw_res"),
                                    sym("jit_buf"),
                                    vec![sym("+"), sym("jit_buf"), 33554432]
                                ]
                            ],
                            vec![sym("stash0"), sym("val"), vec![sym("tc-load"), sym("root-stash")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("val->i64"), sym("stash0")], 7],
                            vec![
                                sym("tc-store"),
                                sym("root-stash"),
                                vec![
                                    sym("call"),
                                    "rt_jit_evacuate_val",
                                    sym("stash0"),
                                    sym("jit_buf"),
                                    vec![sym("+"), sym("jit_buf"), 33554432]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]],
                            0,
                            sym("saved_jrs")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]],
                            0,
                            sym("saved_jre")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]],
                            0,
                            sym("saved_exp")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]],
                            0,
                            sym("saved_ini")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]],
                            0,
                            sym("saved_480")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]],
                            0,
                            sym("saved_488")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]],
                            0,
                            sym("saved_chain")
                        ],
                        vec![sym("call-void"), "rt_w2s_jit_release", sym("jit_buf")],
                        vec![sym("ret"), sym("ev_res")]
                    ]
                ]
            ]
        ]
    ]]]]]]]
}

/// Part 03 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: jit_cli_cleanup, jit_cli_exec.
// local
fn xa_air_rt_w2s_sb_part_03() -> Val {
    vec![vec![
        sym("routine"),
        "rt_w2s_jit_cli_cleanup",
        None,
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                vec![
                    sym("node"),
                    sym("i64"),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("and"),
                    vec![sym("!="), sym("node"), 0],
                    vec![
                        sym("=="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554352]], 0],
                        2
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554360]], 0]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554368]], 0]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554376]], 0]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554384]], 0]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554392]], 0]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554400]], 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nxt"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("node"), 33554424]], 0]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0, sym("nxt")],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                    0
                                ],
                                0
                            ],
                            vec![sym("sys-void"), sym("munmap"), sym("node"), 33554432]
                        ]
                    ]
                ]
            ]
        ]
    ], vec![sym("routine"), "rt_w2s_jit_cli_exec", vec![
        vec![sym("forms"), sym("val")],
        vec![sym("call_name_cstr"), sym("i64")],
        vec![sym("call_args"), sym("val")]
    ], sym("->"), vec![sym("val")], vec![sym("let"), vec![
        vec![
            sym("comp_clo"),
            sym("val"),
            vec![
                sym("call"),
                "rt_w2s_host_export_cached",
                8,
                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_jit_comp"]], 2], 16]
            ]
        ],
        vec![sym("dem_clo"), sym("val"), vec![sym("i64->val"), 0]]
    ], vec![
        sym("if"),
        vec![sym("=="), vec![sym("val->i64"), sym("comp_clo")], 0],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_nojit"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), sym("call_name_cstr"), 0],
        vec![
            sym("set!"),
            sym("dem_clo"),
            vec![
                sym("call"),
                "rt_find_export",
                vec![sym("sym-addr"), "xa_exports_table"],
                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_jit_dem"]], 2], 16]
            ]
        ]
    ], vec![
        sym("let*"),
        vec![
            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
            vec![
                sym("saved_jrs"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]], 0]
            ],
            vec![
                sym("saved_jre"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]], 0]
            ],
            vec![
                sym("saved_exp"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]], 0]
            ],
            vec![
                sym("saved_ini"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]], 0]
            ],
            vec![
                sym("saved_480"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]], 0]
            ],
            vec![
                sym("saved_488"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]], 0]
            ],
            vec![
                sym("saved_chain"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
            ],
            vec![sym("jit_buf"), sym("i64"), vec![sym("call"), "rt_w2s_jit_mmap"]]
        ],
        vec![
            sym("if"),
            vec![sym("<="), sym("jit_buf"), 0],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_jit_oom"]],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554352]],
            0,
            2
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554360]],
            0,
            sym("saved_jrs")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554368]],
            0,
            sym("saved_jre")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554376]],
            0,
            sym("saved_exp")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554384]],
            0,
            sym("saved_ini")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554392]],
            0,
            sym("saved_480")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554400]],
            0,
            sym("saved_488")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554408]],
            0,
            0
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554416]],
            0,
            0
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554424]],
            0,
            sym("saved_chain")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]],
            0,
            sym("jit_buf")
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("symalist"), sym("val"), vec![sym("call"), "rt_build_jit_symalist"]],
                vec![sym("pkg"), sym("val"), vec![None]]
            ],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("val->i64"), sym("dem_clo")], 0],
                vec![
                    sym("set!"),
                    sym("pkg"),
                    vec![
                        sym("call"),
                        "rt_apply_list",
                        sym("dem_clo"),
                        vec![
                            sym("call"),
                            "rt_b_cons",
                            sym("forms"),
                            vec![
                                sym("call"),
                                "rt_b_cons",
                                sym("symalist"),
                                vec![
                                    sym("call"),
                                    "rt_b_cons",
                                    vec![sym("i64->val"), vec![sym("shl"), sym("jit_buf"), 3]],
                                    vec![
                                        sym("call"),
                                        "rt_b_cons",
                                        vec![sym("call"), "rt_w1s_str_from_cstr", sym("call_name_cstr")],
                                        vec![None]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("set!"),
                    sym("pkg"),
                    vec![
                        sym("call"),
                        "rt_apply_list",
                        sym("comp_clo"),
                        vec![
                            sym("call"),
                            "rt_b_cons",
                            sym("forms"),
                            vec![
                                sym("call"),
                                "rt_b_cons",
                                sym("symalist"),
                                vec![
                                    sym("call"),
                                    "rt_b_cons",
                                    vec![sym("i64->val"), vec![sym("shl"), sym("jit_buf"), 3]],
                                    vec![None]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let-mv"),
                vec![
                    vec![sym("init_fn"), sym("i64")],
                    vec![sym("jit_exp"), sym("i64")],
                    vec![sym("r_start"), sym("i64")],
                    vec![sym("r_end"), sym("i64")]
                ],
                vec![sym("call"), "rt_w2s_install_jit", sym("jit_buf"), sym("pkg")],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("init_fn"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]],
                            0,
                            sym("saved_chain")
                        ],
                        vec![sym("sys-void"), sym("munmap"), sym("jit_buf"), 33554432],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_jit_oom"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("saved_480"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]],
                            0,
                            sym("saved_jrs")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]],
                            0,
                            sym("saved_jre")
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]],
                    0,
                    sym("r_start")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]],
                    0,
                    sym("r_end")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]],
                    0,
                    sym("jit_exp")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]],
                    0,
                    sym("init_fn")
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("_init_ign"),
                            sym("val"),
                            vec![sym("call-rt"), "rt_jit_invoke_tramp", sym("init_fn"), 0, 0, 0, 0, 0, 0]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w2s_cli_freeze", 1],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("call_name_cstr"), 0],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w2s_jit_cli_cleanup"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("fn_clo"),
                                sym("val"),
                                vec![sym("call"), "rt_find_export", sym("jit_exp"), sym("call_name_cstr")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("val->i64"), sym("fn_clo")], 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w2s_jit_cli_cleanup"],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_notfound"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("raw_res"),
                                    sym("val"),
                                    vec![sym("call"), "rt_apply_list", sym("fn_clo"), sym("call_args")]
                                ]
                            ],
                            vec![sym("ret"), sym("raw_res")]
                        ]
                    ]
                ]
            ]
        ]
    ]]]]
}

/// Part 04 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: capture_sb_stats, sb_runner.
// local
fn xa_air_rt_w2s_sb_part_04() -> Val {
    vec![vec![
        sym("routine"),
        "rt_w2s_capture_sb_stats",
        vec![vec![sym("stats_ptr"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("stats_ptr")]],
                vec![sym("now"), sym("i64"), vec![sym("call"), "rt_w2s_now_ns"]],
                vec![sym("t0"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 0]],
                vec![sym("ns_el"), sym("i64"), vec![sym("-"), sym("now"), sym("t0")]]
            ],
            vec![sym("if"), vec![sym("<"), sym("ns_el"), 0], vec![sym("set!"), sym("ns_el"), 0]],
            vec![sym("store"), sym("i64"), sym("sp"), 40, sym("ns_el")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("load"), sym("i64"), sym("sp"), 8], 0],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), sym("sp"), 24, 0],
                    vec![sym("store"), sym("i64"), sym("sp"), 32, 0],
                    vec![sym("store"), sym("i64"), sym("sp"), 16, 1],
                    vec![sym("ret")]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![sym("max_s"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 56]],
                    vec![
                        sym("rem_s"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0]
                    ],
                    vec![sym("st_used"), sym("i64"), vec![sym("-"), sym("max_s"), sym("rem_s")]]
                ],
                vec![sym("if"), vec![sym("<"), sym("st_used"), 0], vec![sym("set!"), sym("st_used"), 0]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("st_used"), sym("max_s")],
                    vec![sym("set!"), sym("st_used"), sym("max_s")]
                ],
                vec![sym("store"), sym("i64"), sym("sp"), 24, sym("st_used")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("mem_b"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 64]],
                        vec![
                            sym("oom_f"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 424]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("oom_f"), 0],
                        vec![sym("store"), sym("i64"), sym("sp"), 32, sym("mem_b")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("hwm"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 416]], 0]
                                ],
                                vec![
                                    sym("sbhp"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                                ],
                                vec![
                                    sym("rem_m"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                                ],
                                vec![
                                    sym("cur_used"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>"), sym("hwm"), sym("sbhp")],
                                        vec![sym("-"), sym("hwm"), sym("sbhp")],
                                        0
                                    ]
                                ],
                                vec![
                                    sym("m_used"),
                                    sym("i64"),
                                    vec![sym("-"), sym("mem_b"), vec![sym("-"), sym("rem_m"), sym("cur_used")]]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("m_used"), 0], vec![sym("set!"), sym("m_used"), 0]],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("m_used"), sym("mem_b")],
                                vec![sym("set!"), sym("m_used"), sym("mem_b")]
                            ],
                            vec![sym("store"), sym("i64"), sym("sp"), 32, sym("m_used")]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("sp"), 16, 1]
            ]
        ]
    ], vec![sym("routine"), "rt_w2s_sb_runner", vec![vec![sym("req"), sym("val")], vec![sym("stats_ptr"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("let*"), vec![
        vec![
            sym("rp"),
            sym("ptr"),
            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("req")], 5]]
        ],
        vec![sym("forms"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 16]],
        vec![sym("fn_name"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 24]],
        vec![sym("fn_args"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 32]],
        vec![sym("caps"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 40]],
        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("stats_ptr")]],
        vec![sym("want_stats"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 48]],
        vec![sym("max_steps"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 56]],
        vec![sym("mem_bytes"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 64]],
        vec![sym("caps_mask"), sym("i64"), vec![sym("load"), sym("i64"), sym("sp"), 72]],
        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
        vec![
            sym("saved_chain"),
            sym("i64"),
            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), sym("want_stats"), 0],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), sym("stats_ptr")],
            0,
            vec![sym("call"), "rt_w2s_now_ns"]
        ]
    ], vec![sym("let"), vec![vec![sym("jit_buf"), sym("i64"), vec![sym("call"), "rt_w2s_jit_mmap"]]], vec![
        sym("if"),
        vec![sym("<="), sym("jit_buf"), 0],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_jit_oom"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554376]],
        0,
        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]], 0]
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554408]],
        0,
        0
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554416]],
        0,
        0
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("jit_buf"), 33554424]],
        0,
        sym("saved_chain")
    ], vec![
        sym("store"),
        sym("i64"),
        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]],
        0,
        sym("jit_buf")
    ], vec![sym("let*"), vec![
        vec![sym("symalist"), sym("val"), vec![sym("call"), "rt_build_jit_symalist"]],
        vec![
            sym("cargs"),
            sym("val"),
            vec![
                sym("call"),
                "rt_b_cons",
                sym("forms"),
                vec![
                    sym("call"),
                    "rt_b_cons",
                    sym("symalist"),
                    vec![
                        sym("call"),
                        "rt_b_cons",
                        vec![sym("i64->val"), vec![sym("shl"), sym("jit_buf"), 3]],
                        vec![sym("call"), "rt_b_cons", sym("caps"), vec![None]]
                    ]
                ]
            ]
        ],
        vec![
            sym("comp_clo"),
            sym("val"),
            vec![
                sym("call"),
                "rt_w2s_host_export_cached",
                16,
                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_jit_sb"]], 2], 16]
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("=="), vec![sym("val->i64"), sym("comp_clo")], 0],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_nojit"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![sym("let"), vec![vec![sym("pkg"), sym("val"), vec![sym("call"), "rt_apply_list", sym("comp_clo"), sym("cargs")]]], vec![
        sym("let-mv"),
        vec![
            vec![sym("init_fn"), sym("i64")],
            vec![sym("jit_exp"), sym("i64")],
            vec![sym("r_start"), sym("i64")],
            vec![sym("r_end"), sym("i64")]
        ],
        vec![sym("call"), "rt_w2s_install_jit", sym("jit_buf"), sym("pkg")],
        vec![
            sym("if"),
            vec![sym("=="), sym("init_fn"), 0],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_jit_oom"]],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("=="),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]], 0],
                0
            ],
            vec![
                sym("progn"),
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]], 0]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]], 0]
                ]
            ]
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]],
            0,
            sym("r_start")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]],
            0,
            sym("r_end")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]],
            0,
            sym("jit_exp")
        ],
        vec![
            sym("store"),
            sym("i64"),
            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]],
            0,
            sym("init_fn")
        ],
        vec![
            sym("let"),
            vec![
                vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                vec![sym("cur_hl"), sym("i64"), vec![sym("call"), "rt_w1s_nursery_unsoft"]]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]],
                0,
                sym("max_steps")
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]],
                0,
                sym("mem_bytes")
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]],
                0,
                sym("cur_hl")
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]],
                0,
                sym("cur_hp")
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 416]],
                0,
                sym("cur_hp")
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 424]], 0, 0],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 496]],
                0,
                sym("caps_mask")
            ],
            vec![
                sym("if"),
                vec![sym("u<"), sym("mem_bytes"), vec![sym("-"), sym("cur_hl"), sym("cur_hp")]],
                vec![sym("hl-set"), vec![sym("+"), sym("cur_hp"), sym("mem_bytes")]]
            ]
        ],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stats_ptr")], 8, 1],
        vec![
            sym("if"),
            vec![sym("!="), sym("want_stats"), 0],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("stats_ptr")],
                0,
                vec![sym("call"), "rt_w2s_now_ns"]
            ]
        ],
        vec![sym("tc-store"), sym("sandbox"), 2],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("_init_ign"),
                    sym("val"),
                    vec![sym("call-rt"), "rt_jit_invoke_tramp", sym("init_fn"), 0, 0, 0, 0, 0, 0]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("fn_clo"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_find_export",
                            sym("jit_exp"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("fn_name")], 2], 16]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("val->i64"), sym("fn_clo")], 0],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_notfound"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("raw_res"), sym("val"), vec![sym("call"), "rt_apply_list", sym("fn_clo"), sym("fn_args")]]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 416]],
                        0,
                        vec![sym("hp-get")]
                    ],
                    vec![
                        sym("hl-set"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0]
                    ],
                    vec![sym("tc-store"), sym("caps-mask"), 0],
                    vec![sym("tc-store"), sym("sandbox"), 1],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stats_ptr")], 16, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 448]], 0, 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("bud0"), sym("i64"), vec![sym("shr"), sym("mem_bytes"), 3]],
                            vec![
                                sym("bud1"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("u<"), sym("bud0"), 65536], 65536, sym("bud0")]
                            ],
                            vec![
                                sym("bud2"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("u>"), sym("bud1"), 4194304], 4194304, sym("bud1")]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 472]],
                            0,
                            sym("bud2")
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cap_b"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("u<"), sym("mem_bytes"), 16777216], sym("mem_bytes"), 16777216]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65528]],
                            0,
                            vec![sym("+"), sym("cap_b"), 1]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ev_res"),
                                sym("val"),
                                vec![
                                    sym("call"),
                                    "rt_jit_evacuate_val",
                                    sym("raw_res"),
                                    sym("jit_buf"),
                                    vec![sym("+"), sym("jit_buf"), 33554432]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 472]], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65528]], 0, 0],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("want_stats"), 0],
                            vec![sym("call-void"), "rt_w2s_capture_sb_stats", sym("stats_ptr")]
                        ],
                        vec![sym("ret"), sym("ev_res")]
                    ]
                ]
            ]
        ]
    ]]]]]]]
}

/// Part 05 of the sb routine bundle assembled by xa-air-rt-w2s-sb-routines: sb_early_err, sb_common, b_xa_jit_sandbox, b_xa_jit_sandbox_stats.
// local
fn xa_air_rt_w2s_sb_part_05() -> Val {
    vec![vec![
        sym("routine"),
        "rt_w2s_sb_early_err",
        vec![vec![sym("msg"), sym("val")], vec![sym("want_stats"), sym("i64")], vec![sym("t0"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("esym"),
                    sym("val"),
                    vec![
                        sym("call"),
                        "rt_intern_buf",
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2s_err"]], 2], 16],
                        3
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("want_stats"), 0],
                vec![sym("tailcall"), "rt_w2s_iso_mk_pair", sym("esym"), sym("msg")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("el0"), sym("i64"), vec![sym("-"), vec![sym("call"), "rt_w2s_now_ns"], sym("t0")]],
                    vec![sym("el"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("el0"), 0], 0, sym("el0")]],
                    vec![sym("nv"), sym("val"), vec![sym("call-rt"), "rt_u64_to_val", sym("el")]],
                    vec![sym("vp"), sym("i64"), vec![sym("call"), "rt_alloc", 56]],
                    vec![sym("vpp"), sym("ptr"), vec![sym("i64->ptr"), sym("vp")]]
                ],
                vec![sym("store"), sym("i64"), sym("vpp"), 0, 14440],
                vec![sym("store"), sym("i64"), sym("vpp"), 8, 5],
                vec![sym("storex"), sym("val"), sym("vpp"), 0, 8, 16, sym("esym")],
                vec![sym("storex"), sym("val"), sym("vpp"), 1, 8, 16, sym("msg")],
                vec![sym("storex"), sym("val"), sym("vpp"), 2, 8, 16, vec![sym("i64->val"), 0]],
                vec![sym("storex"), sym("val"), sym("vpp"), 3, 8, 16, vec![sym("i64->val"), 0]],
                vec![sym("storex"), sym("val"), sym("vpp"), 4, 8, 16, sym("nv")],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("vp"), 5]]]
            ]
        ]
    ], vec![sym("routine"), "rt_w2s_sb_common", vec![
        vec![sym("argc"), sym("i64")],
        vec![sym("argv"), sym("ptr")],
        vec![sym("want_stats"), sym("i64")]
    ], sym("->"), vec![sym("val")], vec![
        sym("if"),
        vec![sym("!="), sym("argc"), 6],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_sb_arity"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 0],
        vec![
            sym("progn"),
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_sb_nested"]],
            vec![sym("ret"), vec![None]]
        ]
    ], vec![sym("let*"), vec![
        vec![sym("av"), sym("i64"), vec![sym("ptr->i64"), sym("argv")]],
        vec![
            sym("t0"),
            sym("i64"),
            vec![sym("if"), vec![sym("!="), sym("want_stats"), 0], vec![sym("call"), "rt_w2s_now_ns"], 0]
        ],
        vec![
            sym("forms"),
            sym("val"),
            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 0, 8, 0]
        ],
        vec![
            sym("fn_name"),
            sym("val"),
            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 1, 8, 0]
        ],
        vec![
            sym("fn_args"),
            sym("val"),
            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 2, 8, 0]
        ],
        vec![
            sym("caps"),
            sym("val"),
            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 3, 8, 0]
        ],
        vec![
            sym("mem_v"),
            sym("val"),
            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 4, 8, 0]
        ],
        vec![
            sym("steps_v"),
            sym("val"),
            vec![sym("loadx"), sym("val"), vec![sym("i64->ptr"), sym("av")], 5, 8, 0]
        ],
        vec![sym("mw"), sym("i64"), vec![sym("val->i64"), sym("mem_v")]],
        vec![sym("sw"), sym("i64"), vec![sym("val->i64"), sym("steps_v")]]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("mw"), 7], 0],
        vec![
            sym("ret"),
            vec![
                sym("call"),
                "rt_w2s_sb_early_err",
                vec![sym("data"), "rt_d_msg_not_num"],
                sym("want_stats"),
                sym("t0")
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("<="), sym("mw"), 0],
        vec![
            sym("ret"),
            vec![
                sym("call"),
                "rt_w2s_sb_early_err",
                vec![sym("data"), "rt_d_w2s_msg_sb_lim"],
                sym("want_stats"),
                sym("t0")
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), sym("sw"), 7], 0],
        vec![
            sym("ret"),
            vec![
                sym("call"),
                "rt_w2s_sb_early_err",
                vec![sym("data"), "rt_d_msg_not_num"],
                sym("want_stats"),
                sym("t0")
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("<="), sym("sw"), 0],
        vec![
            sym("ret"),
            vec![
                sym("call"),
                "rt_w2s_sb_early_err",
                vec![sym("data"), "rt_d_w2s_msg_sb_lim"],
                sym("want_stats"),
                sym("t0")
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("fn_name")], 7], 2],
        vec![
            sym("ret"),
            vec![
                sym("call"),
                "rt_w2s_sb_early_err",
                vec![sym("data"), "rt_d_msg_not_str"],
                sym("want_stats"),
                sym("t0")
            ]
        ]
    ], vec![
        sym("if"),
        vec![sym("!="), vec![sym("call"), "rt_w2s_str_has_nul", sym("fn_name")], 0],
        vec![
            sym("ret"),
            vec![
                sym("call"),
                "rt_w2s_sb_early_err",
                vec![sym("data"), "rt_d_w1s_io"],
                sym("want_stats"),
                sym("t0")
            ]
        ]
    ], vec![sym("let"), vec![
        vec![sym("mem_b0"), sym("i64"), vec![sym("sar"), sym("mw"), 3]],
        vec![sym("steps0"), sym("i64"), vec![sym("sar"), sym("sw"), 3]]
    ], vec![
        sym("let*"),
        vec![
            vec![
                sym("mem_bytes"),
                sym("i64"),
                vec![sym("if"), vec![sym(">"), sym("mem_b0"), 67108864], 67108864, sym("mem_b0")]
            ],
            vec![
                sym("max_steps"),
                sym("i64"),
                vec![sym("if"), vec![sym(">"), sym("steps0"), 1000000000], 1000000000, sym("steps0")]
            ],
            vec![sym("caps_mask"), sym("i64"), vec![sym("call"), "rt_sb_parse_caps", sym("caps")]],
            vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
            vec![
                sym("saved_jrs"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]], 0]
            ],
            vec![
                sym("saved_jre"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]], 0]
            ],
            vec![
                sym("saved_exp"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]], 0]
            ],
            vec![
                sym("saved_ini"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]], 0]
            ],
            vec![
                sym("saved_480"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]], 0]
            ],
            vec![
                sym("saved_488"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]], 0]
            ],
            vec![
                sym("saved_chain"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]], 0]
            ],
            vec![sym("saved_stash"), sym("val"), vec![sym("tc-load"), sym("root-stash")]],
            vec![sym("stats_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 96]]],
            vec![sym("sb_stk"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 16777216, 3, 16418, -1, 0]]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("<="), sym("sb_stk"), 0], vec![sym("u>"), sym("sb_stk"), -4096]],
            vec![
                sym("progn"),
                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_jit_oom"]],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("<"), vec![sym("sys"), sym("mprotect"), sym("sb_stk"), 65536, 0], 0],
            vec![
                sym("progn"),
                vec![sym("sys-void"), sym("munmap"), sym("sb_stk"), 16777216],
                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2s_msg_jit_oom"]],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![sym("tc-store"), sym("root-stash"), vec![None]],
        vec![sym("tc-store"), sym("sb-stack-limit"), vec![sym("+"), sym("sb_stk"), 131072]],
        vec![sym("memset"), vec![sym("i64->ptr"), sym("stats_i")], 0, 96],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stats_i")], 48, sym("want_stats")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stats_i")], 56, sym("max_steps")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stats_i")], 64, sym("mem_bytes")],
        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("stats_i")], 72, sym("caps_mask")],
        vec![
            sym("let*"),
            vec![
                vec![sym("req_p"), sym("i64"), vec![sym("call"), "rt_alloc", 48]],
                vec![sym("req_pp"), sym("ptr"), vec![sym("i64->ptr"), sym("req_p")]]
            ],
            vec![sym("store"), sym("i64"), sym("req_pp"), 0, 12392],
            vec![sym("store"), sym("i64"), sym("req_pp"), 8, 4],
            vec![sym("storex"), sym("val"), sym("req_pp"), 0, 8, 16, sym("forms")],
            vec![sym("storex"), sym("val"), sym("req_pp"), 1, 8, 16, sym("fn_name")],
            vec![sym("storex"), sym("val"), sym("req_pp"), 2, 8, 16, sym("fn_args")],
            vec![sym("storex"), sym("val"), sym("req_pp"), 3, 8, 16, sym("caps")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("req"), sym("val"), vec![sym("i64->val"), vec![sym("or"), sym("req_p"), 5]]],
                    vec![sym("rav"), sym("ptr"), vec![sym("alloca"), 16]]
                ],
                vec![sym("store"), sym("val"), sym("rav"), 0, sym("req")],
                vec![sym("store"), sym("i64"), sym("rav"), 8, sym("stats_i")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("res_pair"),
                            sym("val"),
                            vec![
                                sym("call-rt"),
                                "rt_jit_invoke_tramp",
                                vec![sym("sym-addr"), "rt_w2s_sb_runner"],
                                2,
                                vec![sym("ptr->i64"), sym("rav")],
                                1,
                                sym("max_steps"),
                                sym("mem_bytes"),
                                sym("caps_mask")
                            ]
                        ]
                    ],
                    vec![sym("tc-store"), sym("sb-stack-limit"), 0],
                    vec![sym("sys-void"), sym("munmap"), sym("sb_stk"), 16777216],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("want_stats"), 0],
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stats_i")], 16], 0]
                        ],
                        vec![sym("call-void"), "rt_w2s_capture_sb_stats", sym("stats_i")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("rp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("res_pair")], 5]]
                            ],
                            vec![sym("tag_s"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 16]],
                            vec![sym("payload"), sym("val"), vec![sym("load"), sym("val"), sym("rp"), 24]],
                            vec![
                                sym("ev_pl"),
                                sym("val"),
                                vec![sym("call"), "rt_w2s_cleanup_jit_chain", sym("saved_chain"), sym("payload")]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 280]],
                            0,
                            sym("saved_jrs")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 288]],
                            0,
                            sym("saved_jre")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 296]],
                            0,
                            sym("saved_exp")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 304]],
                            0,
                            sym("saved_ini")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 480]],
                            0,
                            sym("saved_480")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 488]],
                            0,
                            sym("saved_488")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 400]],
                            0,
                            sym("saved_chain")
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 424]], 0, 0],
                        vec![sym("tc-store"), sym("root-stash"), sym("saved_stash")],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("want_stats"), 0],
                            vec![sym("tailcall"), "rt_w2s_iso_mk_pair", sym("tag_s"), sym("ev_pl")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sv"),
                                    sym("val"),
                                    vec![
                                        sym("call-rt"),
                                        "rt_u64_to_val",
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stats_i")], 24]
                                    ]
                                ],
                                vec![
                                    sym("mv"),
                                    sym("val"),
                                    vec![
                                        sym("call-rt"),
                                        "rt_u64_to_val",
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stats_i")], 32]
                                    ]
                                ],
                                vec![
                                    sym("nv"),
                                    sym("val"),
                                    vec![
                                        sym("call-rt"),
                                        "rt_u64_to_val",
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stats_i")], 40]
                                    ]
                                ],
                                vec![sym("vp"), sym("i64"), vec![sym("call"), "rt_alloc", 56]],
                                vec![sym("vpp"), sym("ptr"), vec![sym("i64->ptr"), sym("vp")]]
                            ],
                            vec![sym("store"), sym("i64"), sym("vpp"), 0, 14440],
                            vec![sym("store"), sym("i64"), sym("vpp"), 8, 5],
                            vec![sym("storex"), sym("val"), sym("vpp"), 0, 8, 16, sym("tag_s")],
                            vec![sym("storex"), sym("val"), sym("vpp"), 1, 8, 16, sym("ev_pl")],
                            vec![sym("storex"), sym("val"), sym("vpp"), 2, 8, 16, sym("sv")],
                            vec![sym("storex"), sym("val"), sym("vpp"), 3, 8, 16, sym("mv")],
                            vec![sym("storex"), sym("val"), sym("vpp"), 4, 8, 16, sym("nv")],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("vp"), 5]]]
                        ]
                    ]
                ]
            ]
        ]
    ]]]], vec![
        sym("routine"),
        "rt_b_xa_jit_sandbox",
        vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("tailcall"), "rt_w2s_sb_common", sym("argc"), sym("argv"), 0]
    ], vec![
        sym("routine"),
        "rt_b_xa_jit_sandbox_stats",
        vec![vec![sym("argc"), sym("i64")], vec![sym("argv"), sym("ptr")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("tailcall"), "rt_w2s_sb_common", sym("argc"), sym("argv"), 1]
    ]]
}

/// Returns Wave 2 Sandbox capability parsing, the W^X xa-jit-call builtin,
/// xa-jit-sandbox entry/common runner, and per-sandbox stats capture.
pub fn xa_air_rt_w2s_sb_routines() -> Val {
    xa_air_rt_w2s_concat(
        vec![
            xa_air_rt_w2s_sb_part_01(),
            xa_air_rt_w2s_unbacked_jit_routines(),
            xa_air_rt_w2s_sb_part_02(),
            xa_air_rt_w2s_sb_part_03(),
            xa_air_rt_w2s_sb_part_04(),
            xa_air_rt_w2s_sb_part_05()
        ]
    )
}

