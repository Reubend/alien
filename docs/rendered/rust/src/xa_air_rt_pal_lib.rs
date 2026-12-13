// [Alien pure view (rust) | 29 fns, 0 structs | 0 effectful]

/// Provide the C ABI version, lifecycle lock, error buffer, and slab cleanup.
// local
fn xa_air_rt_pal_lib_lifecycle_state() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_abi_version",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), 1]
        ],
        vec![
            sym("routine"),
            "rt_lib_lock_acquire",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_lifecycle_lock"]]]],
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
            "rt_lib_lock_release",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_lifecycle_lock"]],
                        0,
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_set_init_err",
            vec![vec![sym("src_i"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("dst"), sym("i64"), vec![sym("sym-addr"), "rt_lib_init_errbuf"]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("src_i"), 0],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), 255],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("b"),
                                            sym("i8"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("src_i"), sym("i")]], 0]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("=="), vec![sym("zext"), sym("i64"), sym("b")], 0], vec![sym("break")]],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), sym("i")]],
                                        0,
                                        sym("b")
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), sym("i")]],
                            0,
                            vec![sym("trunc"), sym("i8"), 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_free_perm_slabs",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cur"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_chunk_head"]], 0]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("cur"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                    vec![sym("sz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                                ],
                                vec![sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("sz")],
                                vec![sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_chunk_head"]],
                            0,
                            0
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_ptr"]], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_end"]], 0, 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_free_scratch",
            vec![vec![sym("sc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), sym("sc"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![
                    vec![sym("ns"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 0]],
                    vec![sym("nsz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 16]],
                    vec![sym("os"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 24]],
                    vec![sym("oe"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 32]],
                    vec![sym("rb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 48]],
                    vec![sym("rcap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 56]],
                    vec![
                        sym("nc"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sc"), 2152]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym(">"), sym("nsz"), 0]],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("ns"), sym("nsz")]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("os"), vec![sym("-"), sym("oe"), sym("os")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("rb"), 0], vec![sym(">"), sym("rcap"), 0]],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("rb"), vec![sym("shl"), sym("rcap"), 3]]
                ],
                vec![sym("call-void"), "rt_w2p_poa_drop", vec![sym("+"), sym("sc"), 2672]],
                vec![sym("if"), vec![sym("u>"), sym("nc"), 64], vec![sym("set!"), sym("nc"), 64]],
                vec![
                    sym("let"),
                    vec![vec![sym("ci"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("ci"), sym("nc")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("slot"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("+"), sym("sc"), 2160], vec![sym("shl"), sym("ci"), 3]]
                                ],
                                vec![sym("ch"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("ch"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, 0],
                                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("ch"), 16384]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("ci"), vec![sym("+"), sym("ci"), 1]]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 8, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 24, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 32, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 48, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sc")], 56, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sc"), 2136]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sc"), 2144]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sc"), 2152]], 0, 0]
            ]
        ]
    ]
}

/// Release orphan messages and detach actors during lifecycle transitions.
// local
fn xa_air_rt_pal_lib_messages_and_actors() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_release_msgs",
            vec![vec![sym("head"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cur"), sym("i64"), sym("head")],
                            vec![sym("oh"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_orphan_msgs"]]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("!="), sym("cur"), 1]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                    vec![sym("fl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]],
                                    vec![sym("ab"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("fl"), 3746994889972252672], 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("done"), sym("i64"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![sym("=="), sym("done"), 0],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("old"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("oh"), 0]]],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("old")],
                                                vec![
                                                    sym("let-mv"),
                                                    vec![vec![sym("o2"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                                    vec![sym("cas"), sym("i64"), sym("oh"), 0, sym("old"), sym("cur")],
                                                    vec![sym("if"), sym("ok"), vec![sym("set!"), sym("done"), 1]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("ab"), 0],
                                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("ab")]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ],
                    vec![sym("ret")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_drain_orphans",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("oh"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_orphan_msgs"]]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("oh"), 0], 0],
                            vec![sym("ret")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("cur"), sym("i64"), vec![sym("xchg"), sym("i64"), sym("oh"), 0, 0]]],
                            vec![
                                sym("while"),
                                vec![sym("!="), sym("cur"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                                    vec![sym("call-void"), "rt_w2p_msg_free", sym("cur")],
                                    vec![sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_free_orphans_raw",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cur"),
                                sym("i64"),
                                vec![
                                    sym("xchg"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_orphan_msgs"]],
                                    0,
                                    0
                                ]
                            ],
                            vec![sym("nsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("cur"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                    vec![sym("ab"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("ab"), sym("nsz")],
                                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("ab")]
                                ],
                                vec![sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ],
                    vec![sym("ret")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_actor_detach",
            vec![vec![sym("act"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![sym("if"), vec![sym("=="), sym("act"), 0], vec![sym("ret")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), sym("act")]],
                            vec![
                                sym("lid"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("load"), sym("i64"), sym("ap"), 0], 4294967295]
                            ],
                            vec![sym("alp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_actor_lock"]]],
                            vec![
                                sym("slot"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        vec![sym("sym-addr"), "rt_actor_buckets"],
                                        vec![sym("shl"), vec![sym("and"), sym("lid"), 1023], 3]
                                    ]
                                ]
                            ],
                            vec![sym("mlp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("act"), 48]]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("alp"), 0, 1], 0],
                            vec![sym("spin-hint")]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), sym("slot"), 0]],
                                vec![sym("prev"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("!="), sym("cur"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("cur"), sym("act")],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("prev"), 0],
                                                vec![sym("store-rel"), sym("i64"), sym("slot"), 0, sym("nxt")],
                                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 8, sym("nxt")]
                                            ],
                                            vec![sym("break")]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("prev"), sym("cur")],
                                    vec![sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ],
                        vec![sym("store-rel"), sym("i64"), sym("alp"), 0, 0],
                        vec![
                            sym("while"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("mlp"), 0, 1], 0],
                            vec![sym("spin-hint")]
                        ],
                        vec![sym("store-rel"), sym("i64"), sym("ap"), 40, 0],
                        vec![sym("store-rel"), sym("i64"), sym("mlp"), 0, 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("stash"), sym("i64"), vec![sym("load"), sym("i64"), sym("ap"), 24]]],
                            vec![sym("store"), sym("i64"), sym("ap"), 24, 0],
                            vec![sym("call-void"), "rt_lib_release_msgs", sym("stash")]
                        ],
                        vec![sym("call-void"), "rt_lib_release_msgs", vec![sym("xchg"), sym("i64"), sym("ap"), 16, 1]]
                    ],
                    vec![sym("ret")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_actor_detach_nopar",
            vec![vec![sym("act"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret")]
        ]
    ]
}

/// Allocate, initialize, and destroy library thread contexts.
// local
fn xa_air_rt_pal_lib_thread_contexts() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_tc_free",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret")]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("eb_tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]], 0]
                    ],
                    vec![
                        sym("eb_cap"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73744]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("eb_tab"), 0], vec![sym(">"), sym("eb_cap"), 0]],
                    vec![
                        sym("let"),
                        vec![vec![sym("ei"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("ei"), sym("eb_cap")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("est"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("load"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("eb_tab"), vec![sym("shl"), sym("ei"), 6]]],
                                                0
                                            ],
                                            255
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("est"), 1], vec![sym("=="), sym("est"), 3]],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("_rc"), sym("i64"), vec![sym("call"), "rt_lib_eb_revoke_slot", sym("tc"), sym("ei"), 1, 1]]],
                                        vec![sym("progn")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("ei"), vec![sym("+"), sym("ei"), 1]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("_mu"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_pal_munmap_raw", sym("eb_tab"), vec![sym("shl"), sym("eb_cap"), 6]]
                                ]
                            ],
                            vec![sym("progn")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("eb_tab"), 0],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73728]], 0],
                            0
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73728]], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73744]], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73752]], 0, 0]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]], 0],
                        0
                    ],
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73704]], 0],
                        0
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]], 0, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73704]], 0, 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("hi"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("hi"), 62],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("sb"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("hi"), 4]]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 0, 7],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8, 0]
                            ],
                            vec![sym("set!"), sym("hi"), vec![sym("+"), sym("hi"), 1]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70048]], 0],
                    0
                ],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70048]], 0, 0],
                    vec![sym("call-void"), "rt_lib_err_active_add", -1]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 264]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("act"), 0],
                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 40], 0]
                    ],
                    vec![sym("call-void"), "rt_lib_actor_detach", sym("act")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 264]], 0, 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("cur"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70064]], 0]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70064]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 74224]], 0, 0],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![sym("sz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sz"), 1],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32, 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>="), sym("sz"), 4096],
                                vec![sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("sz")]
                            ]
                        ],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ]
            ],
            vec![sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1],
            vec![sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 1],
            vec![
                sym("call-void"),
                "rt_lib_free_scratch",
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69640]], 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("rb"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 120]], 0]
                    ],
                    vec![
                        sym("rcap"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 136]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("rb"), 0], vec![sym(">"), sym("rcap"), 0]],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("rb"), vec![sym("shl"), sym("rcap"), 3]]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("os"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 40]], 0]
                    ],
                    vec![
                        sym("oe"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 48]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("os"), vec![sym("-"), sym("oe"), sym("os")]]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("as"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 64]], 0]
                    ],
                    vec![
                        sym("ae"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 72]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("as"), 0], vec![sym("u>"), sym("ae"), sym("as")]],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("as"), vec![sym("-"), sym("ae"), sym("as")]]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("ns"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 16]], 0]
                    ],
                    vec![
                        sym("ne"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 24]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("u>"), sym("ne"), sym("ns")]],
                    vec![sym("call-void"), "rt_pal_munmap_raw", sym("ns"), vec![sym("-"), sym("ne"), sym("ns")]]
                ]
            ],
            vec![sym("call-void"), "rt_pal_munmap_raw", sym("tc"), 131072]
        ],
        vec![
            sym("routine"),
            "rt_lib_tc_destroy",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret")]],
                    vec![sym("call-void"), "rt_lib_tc_free", sym("tc")],
                    vec![sym("call-void"), "rt_lib_lock_acquire"],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_count"]]],
                            vec![sym("c"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("c"), 0],
                            vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("-"), sym("c"), 1]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_lock_release"]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_alloc_tc_raw",
            vec![vec![sym("non_main"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("slim"), sym("i64"), vec![sym("call"), "rt_pal_stack_limit_raw"]]],
                vec![sym("if"), vec![sym("=="), sym("slim"), -1], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon_raw", 131072]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("tc"), 0], vec![sym("u>"), sym("tc"), -4096]],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("nur"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon_raw", 4194304]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("nur"), 0], vec![sym("u>"), sym("nur"), -4096]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_pal_munmap_raw", sym("tc"), 131072],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 0, sym("tc")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 16]], 0, sym("nur")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 24]],
                            0,
                            vec![sym("+"), sym("nur"), 4194304]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 32]], 0, 4194304],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 80]], 0, 4194304],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 272]],
                            0,
                            sym("non_main")
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0, 3],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 504]],
                            0,
                            sym("slim")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70016]],
                            0,
                            sym("nur")
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70024]],
                            0,
                            vec![sym("+"), sym("nur"), 4194304]
                        ],
                        vec![sym("ret"), sym("tc")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_init_main_tc",
            vec![
                vec![sym("argc"), sym("i64")],
                vec![sym("argv"), sym("i64")],
                vec![sym("nursery_bytes"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("nur"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon_raw", sym("nursery_bytes")]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("nur"), 0], vec![sym("u>"), sym("nur"), -4096]],
                    vec![sym("call-void"), "rt_pal_exit", 1]
                ],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_semi_size"]],
                    0,
                    sym("nursery_bytes")
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("end"), sym("i64"), vec![sym("+"), sym("nur"), sym("nursery_bytes")]]],
                    vec![sym("tc-store"), sym("nursery-start"), sym("nur")],
                    vec![sym("tc-store"), sym("nursery-end"), sym("end")],
                    vec![sym("tc-store"), sym("nursery-size"), sym("nursery_bytes")],
                    vec![sym("tc-store"), sym("semi-size"), sym("nursery_bytes")],
                    vec![sym("tc-store"), sym("ffi-saved-hp"), sym("nur")],
                    vec![sym("tc-store"), sym("ffi-saved-hl"), sym("end")],
                    vec![sym("hp-set"), sym("nur")],
                    vec![sym("hl-set"), sym("end")]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argc"]],
                    0,
                    sym("argc")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_cli_argv"]],
                    0,
                    sym("argv")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]],
                    0,
                    -7046029254386353131
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tab"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon_raw", 135168]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("tab"), 0], vec![sym("u>"), sym("tab"), -4096]],
                        vec![sym("call-void"), "rt_pal_exit", 1]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]],
                        0,
                        sym("tab")
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_empty_str"]],
                    0,
                    vec![sym("+"), vec![sym("sym-addr"), "rt_str_empty"], 2]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tv"),
                            sym("val"),
                            vec![
                                sym("call"),
                                "rt_intern_buf",
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sym_t"]], 2], 16],
                                1
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("val"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]],
                        0,
                        sym("tv")
                    ]
                ],
                vec![sym("tc-store"), sym("ffi-saved-hp"), vec![sym("hp-get")]],
                vec![sym("tc-store"), sym("ffi-saved-hl"), vec![sym("hl-get")]],
                vec![sym("tc-store"), sym("ffi-tramp-prev"), 1]
            ]
        ]
    ]
}

/// Initialize shared globals and roll back partial library initialization.
// local
fn xa_air_rt_pal_lib_init_and_rollback() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_init_globals_on_tc",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_hash_seed"]],
                0,
                -7046029254386353131
            ],
            vec![
                sym("let"),
                vec![vec![sym("tab"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon_raw", 135168]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("tab"), 0], vec![sym("u>"), sym("tab"), -4096]],
                    vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret")]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]],
                    0,
                    sym("tab")
                ]
            ],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_empty_str"]],
                0,
                vec![sym("+"), vec![sym("sym-addr"), "rt_str_empty"], 2]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tv"),
                        sym("val"),
                        vec![
                            sym("call"),
                            "rt_intern_buf",
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sym_t"]], 2], 16],
                            1
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("val"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]],
                    0,
                    sym("tv")
                ]
            ],
            vec![sym("call-void"), "xa_init_program"],
            vec![sym("call-void"), "rt_freeze_const_globals"]
        ],
        vec![
            sym("routine"),
            "rt_lib_release_globals",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sb"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("sb"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0, 0],
                                vec![sym("call-void"), "rt_pal_munmap_raw", sym("sb"), 135168]
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ffi_state_root"]],
                        0,
                        7
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_const_frozen"]],
                        0,
                        0
                    ],
                    vec![sym("call-void"), "rt_lib_free_orphans_raw"],
                    vec![sym("call-void"), "rt_lib_free_perm_slabs"],
                    vec![
                        sym("let"),
                        vec![vec![sym("_dr"), sym("i64"), vec![sym("call"), "rt_w1s_slab_pool_op", 2, 0, 0]]],
                        vec![sym("call-void"), "rt_pal_futex_table_destroy"]
                    ],
                    vec![sym("ret")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_init_rollback",
            vec![vec![sym("itc"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), -1]],
                vec![sym("acr-lib"), vec![sym("tailcall"), "rt_acr_lib_init_rollback", sym("itc")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("src"), sym("i64"), vec![sym("call"), "rt_lib_stop_threads"]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("itc"), 0],
                            vec![sym("call-void"), "rt_lib_tc_free", sym("itc")]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("src"), 0], vec![sym("ret"), -3]],
                        vec![sym("call-void"), "rt_lib_release_globals"],
                        vec![sym("ret"), -1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_do_init",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), -1]],
                vec![
                    sym("portable"),
                    vec![sym("call-void"), "rt_pal_init_fsgsbase"],
                    vec![
                        sym("let"),
                        vec![vec![sym("frc"), sym("i64"), vec![sym("call"), "rt_pal_futex_table_init"]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("frc"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_init_fail"]], 2],
                                        16
                                    ]
                                ],
                                vec![sym("ret"), -1]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("itc"), sym("i64"), vec![sym("call"), "rt_lib_alloc_tc_raw", 1]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("itc"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_pal_futex_table_destroy"],
                                vec![
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_init_fail"]], 2],
                                        16
                                    ]
                                ],
                                vec![sym("ret"), -4]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("irc"), sym("i64"), vec![sym("call"), "rt_lib_run_init_on_tc", sym("itc")]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("irc"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("itc"), 65536]], 0]
                                            ],
                                            0
                                        ],
                                        vec![sym("call-void"), "rt_lib_set_init_err", vec![sym("+"), sym("itc"), 65536]],
                                        vec![
                                            sym("call-void"),
                                            "rt_lib_set_init_err",
                                            vec![
                                                sym("+"),
                                                vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_init_fail"]], 2],
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("rb"), sym("i64"), vec![sym("call"), "rt_lib_init_rollback", sym("itc")]],
                                            vec![sym("eb"), sym("i64"), vec![sym("sym-addr"), "rt_lib_init_errbuf"]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), sym("rb"), -1],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("eb")], 0],
                                                    8534075464491299923
                                                ],
                                                vec![
                                                    sym("=="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("eb")], 8]],
                                                    1818653285
                                                ]
                                            ],
                                            vec![sym("ret"), -4]
                                        ],
                                        vec![sym("ret"), sym("rb")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_lib_tc_free", sym("itc")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("krc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![
                                            sym("call-ext-raw"),
                                            "pthread_key_create",
                                            0,
                                            vec![sym("sym-addr"), "rt_lib_tc_key"],
                                            vec![sym("sym-addr"), "rt_lib_tc_destroy"]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("krc"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("call-void"),
                                    "rt_lib_set_init_err",
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_init_fail"]], 2],
                                        16
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("call"), "rt_lib_init_rollback", 0]]
                            ]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ]
    ]
}

/// Serialize initialization and attach caller threads to the library runtime.
// local
fn xa_air_rt_pal_lib_init_and_attach() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_ensure_init",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), -1]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("spins"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![sym("call-void"), "rt_lib_lock_acquire"],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("st"),
                                        sym("i64"),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("st"), 1],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("st"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_owner"]],
                                            0,
                                            vec![sym("call-ext-raw"), "pthread_self", 0]
                                        ],
                                        vec![
                                            sym("store-rel"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                            0,
                                            2
                                        ],
                                        vec![sym("call-void"), "rt_lib_lock_release"],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_lib_do_init"]]],
                                            vec![sym("call-void"), "rt_lib_lock_acquire"],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_owner"]],
                                                0,
                                                0
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("rc"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![
                                                        sym("store-rel"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_const_frozen"]],
                                                        0,
                                                        1
                                                    ],
                                                    vec![
                                                        sym("store-rel"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                                                        0,
                                                        1
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i8"),
                                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_errbuf"]],
                                                        0,
                                                        vec![sym("trunc"), sym("i8"), 0]
                                                    ],
                                                    vec![
                                                        sym("store-rel"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                                        0,
                                                        1
                                                    ]
                                                ],
                                                vec![
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                                    0,
                                                    vec![sym("if"), vec![sym("=="), sym("rc"), -4], 0, sym("rc")]
                                                ]
                                            ],
                                            vec![sym("call-void"), "rt_lib_lock_release"],
                                            vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("rc"), 0], 0, -1]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("st"), 2],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("=="),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_owner"]], 0],
                                                vec![sym("call-ext-raw"), "pthread_self", 0]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("call-void"),
                                                    "rt_lib_set_init_err",
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_init_reent"]], 2],
                                                        16
                                                    ]
                                                ],
                                                vec![sym("call-void"), "rt_lib_lock_release"],
                                                vec![sym("ret"), -1]
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_lib_lock_release"],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("spins"), 64],
                                            vec![sym("spin-hint")],
                                            vec![sym("call-void"), "rt_pal_sched_yield_raw"]
                                        ],
                                        vec![sym("set!"), sym("spins"), vec![sym("+"), sym("spins"), 1]],
                                        vec![sym("continue")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("st"), -2], vec![sym("=="), sym("st"), 3]],
                                    vec![
                                        sym("call-void"),
                                        "rt_lib_set_init_err",
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_shutdown_msg"]], 2],
                                            16
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_lib_lock_release"],
                                vec![sym("ret"), -1]
                            ]
                        ],
                        vec![sym("ret"), -1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_init",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("tailcall"), "rt_lib_ensure_init"]
        ],
        vec![
            sym("routine"),
            "rt_lib_attach_tc_slow",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_lib_ensure_init"], 0], vec![sym("ret"), 0]],
                    vec![sym("call-void"), "rt_lib_lock_acquire"],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                0
                            ],
                            1
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("call-void"),
                                "rt_lib_set_init_err",
                                vec![
                                    sym("+"),
                                    vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_stopping_msg"]], 2],
                                    16
                                ]
                            ],
                            vec![sym("call-void"), "rt_lib_lock_release"],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("key"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ],
                            vec![sym("tc0"), sym("i64"), vec![sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("tc0"), 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), sym("tc0")]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_lib_alloc_tc_raw", 1]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tc"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("call-void"),
                                        "rt_lib_set_init_err",
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_attach_fail"]], 2],
                                            16
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_lib_lock_release"],
                                    vec![sym("ret"), 0]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("src"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![sym("call-ext-raw"), "pthread_setspecific", 0, sym("key"), sym("tc")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("src"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                        vec![
                                            sym("call-void"),
                                            "rt_lib_set_init_err",
                                            vec![
                                                sym("+"),
                                                vec![sym("-"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_attach_fail"]], 2],
                                                16
                                            ]
                                        ],
                                        vec![sym("call-void"), "rt_lib_lock_release"],
                                        vec![sym("ret"), 0]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_count"]]]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("cp"),
                                    0,
                                    vec![sym("+"), vec![sym("load"), sym("i64"), sym("cp"), 0], 1]
                                ]
                            ],
                            vec![sym("call-void"), "rt_lib_lock_release"],
                            vec![sym("ret"), sym("tc")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_attach_tc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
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
                            1
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("key"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                ],
                                vec![sym("tc"), sym("i64"), vec![sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("tc"), 0], vec![sym("ret"), sym("tc")]]
                        ]
                    ],
                    vec![sym("tailcall"), "rt_lib_attach_tc_slow"]
                ]
            ]
        ]
    ]
}

/// Detach thread contexts and maintain thread stop bookkeeping.
// local
fn xa_air_rt_pal_lib_detach_and_stop_check() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_thread_detach",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![sym("call-void"), "rt_lib_lock_acquire"],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                0
                            ],
                            1
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), 0]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("key"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ],
                            vec![sym("tc"), sym("i64"), vec![sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tc"), 0],
                            vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70040]], 0],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70072]], 0],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]], 0],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73704]], 0],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73752]], 0],
                                    0
                                ]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), -1]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "pthread_setspecific", 0, sym("key"), 0]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("rc"), 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), -1]]
                            ]
                        ],
                        vec![sym("call-void"), "rt_lib_lock_release"],
                        vec![sym("call-void"), "rt_lib_tc_free", sym("tc")],
                        vec![sym("call-void"), "rt_lib_lock_acquire"],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_count"]]],
                                vec![sym("c"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("c"), 0],
                                vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("-"), sym("c"), 1]]
                            ]
                        ],
                        vec![sym("call-void"), "rt_lib_lock_release"],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_sched_yield_raw",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("call-ext-raw-void"), "sched_yield", 0]],
                vec![sym("portable"), vec![sym("sys-void"), sym("sched_yield")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_thr_key_set",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("linux"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70072]], 0, 1],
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
                            1
                        ],
                        vec![
                            sym("call-ext-raw-void"),
                            "pthread_setspecific",
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0],
                            sym("tc")
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_thr_key_clear",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("linux"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("st"),
                                sym("i64"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("=="), sym("st"), 1], vec![sym("=="), sym("st"), 3]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("key"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")], sym("tc")],
                                    vec![sym("call-ext-raw-void"), "pthread_setspecific", 0, sym("key"), 0]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_stop_check",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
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
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_lib_stopping_msg"]]
                    ],
                    vec![sym("ret")]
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
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_lib_stopping_msg"]]
                    ],
                    vec![sym("ret")]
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
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_lib_stopping_msg"]]
                    ],
                    vec![sym("ret")]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ]
    ]
}

/// Wake actors and evict pending handshakes during shutdown.
// local
fn xa_air_rt_pal_lib_wake_and_evict() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_wake_actors",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("linux"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("alp"), sym("i64"), vec![sym("sym-addr"), "rt_actor_lock"]],
                            vec![sym("bkts"), sym("i64"), vec![sym("sym-addr"), "rt_actor_buckets"]],
                            vec![sym("b"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("alp")], 0, 1], 0],
                            vec![sym("spin-hint")]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("b"), 1024],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("cur"),
                                        sym("i64"),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("bkts"), vec![sym("shl"), sym("b"), 3]]],
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("!="), sym("cur"), 0],
                                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32, 2],
                                    vec![sym("sys-void"), sym("futex"), vec![sym("+"), sym("cur"), 32], 129, 2147483647, 0, 0, 0],
                                    vec![
                                        sym("set!"),
                                        sym("cur"),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                        ],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("alp")], 0, 0]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("alp"), sym("i64"), vec![sym("sym-addr"), "rt_actor_lock"]],
                            vec![sym("bkts"), sym("i64"), vec![sym("sym-addr"), "rt_actor_buckets"]],
                            vec![sym("b"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("alp")], 0, 1], 0],
                            vec![sym("spin-hint")]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("b"), 1024],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("cur"),
                                        sym("i64"),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("bkts"), vec![sym("shl"), sym("b"), 3]]],
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("!="), sym("cur"), 0],
                                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32, 2],
                                    vec![sym("sys-void"), sym("futex"), vec![sym("+"), sym("cur"), 32], 129, 2147483647, 0, 0, 0],
                                    vec![
                                        sym("set!"),
                                        sym("cur"),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                        ],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("alp")], 0, 0]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("alp"), sym("i64"), vec![sym("sym-addr"), "rt_actor_lock"]],
                            vec![sym("bkts"), sym("i64"), vec![sym("sym-addr"), "rt_actor_buckets"]],
                            vec![sym("b"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("alp")], 0, 1], 0],
                            vec![sym("spin-hint")]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("b"), 1024],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("cur"),
                                        sym("i64"),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("bkts"), vec![sym("shl"), sym("b"), 3]]],
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("!="), sym("cur"), 0],
                                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32, 2],
                                    vec![sym("call-void"), "rt_pal_futex_wake", vec![sym("+"), sym("cur"), 32], 2147483647],
                                    vec![
                                        sym("set!"),
                                        sym("cur"),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                        ],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("alp")], 0, 0]
                    ],
                    vec![sym("ret")]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_evict_handshakes",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("linux"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("slots"), sym("i64"), vec![sym("sym-addr"), "rt_hs_slots"]],
                            vec![sym("e_bit"), sym("i64"), vec![sym("shl"), 1, 40]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 32],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("sp"), sym("i64"), vec![sym("+"), sym("slots"), vec![sym("shl"), sym("i"), 3]]],
                                    vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("u<"), sym("cur"), sym("e_bit")]],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![
                                            sym("cas"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("sp")],
                                            0,
                                            sym("cur"),
                                            vec![sym("or"), sym("cur"), sym("e_bit")]
                                        ],
                                        vec![
                                            sym("if"),
                                            sym("ok"),
                                            vec![
                                                sym("progn"),
                                                vec![sym("sys-void"), sym("shutdown"), vec![sym("-"), sym("cur"), 1], 2],
                                                vec![
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("sp")],
                                                    0,
                                                    vec![sym("or"), sym("cur"), vec![sym("shl"), 1, 41]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("slots"), sym("i64"), vec![sym("sym-addr"), "rt_hs_slots"]],
                            vec![sym("e_bit"), sym("i64"), vec![sym("shl"), 1, 40]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 32],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("sp"), sym("i64"), vec![sym("+"), sym("slots"), vec![sym("shl"), sym("i"), 3]]],
                                    vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("u<"), sym("cur"), sym("e_bit")]],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![
                                            sym("cas"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("sp")],
                                            0,
                                            sym("cur"),
                                            vec![sym("or"), sym("cur"), sym("e_bit")]
                                        ],
                                        vec![
                                            sym("if"),
                                            sym("ok"),
                                            vec![
                                                sym("progn"),
                                                vec![sym("sys-void"), sym("shutdown"), vec![sym("-"), sym("cur"), 1], 2],
                                                vec![
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("sp")],
                                                    0,
                                                    vec![sym("or"), sym("cur"), vec![sym("shl"), 1, 41]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("slots"), sym("i64"), vec![sym("sym-addr"), "rt_hs_slots"]],
                            vec![sym("e_bit"), sym("i64"), vec![sym("shl"), 1, 40]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 32],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("sp"), sym("i64"), vec![sym("+"), sym("slots"), vec![sym("shl"), sym("i"), 3]]],
                                    vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("u<"), sym("cur"), sym("e_bit")]],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![
                                            sym("cas"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("sp")],
                                            0,
                                            sym("cur"),
                                            vec![sym("or"), sym("cur"), sym("e_bit")]
                                        ],
                                        vec![
                                            sym("if"),
                                            sym("ok"),
                                            vec![
                                                sym("progn"),
                                                vec![sym("sys-void"), sym("shutdown"), vec![sym("-"), sym("cur"), 1], 2],
                                                vec![
                                                    sym("store-rel"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("sp")],
                                                    0,
                                                    vec![sym("or"), sym("cur"), vec![sym("shl"), 1, 41]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ]
    ]
}

/// Reap actors and release message slab and transfer block storage.
// local
fn xa_air_rt_pal_lib_reap_and_free() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_reap_all",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("linux"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("lk"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_dead_thr_lock"]]],
                            vec![sym("hd"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_dead_thr_head"]]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("lk"), 0, 1], 0],
                            vec![sym("spin-hint")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), sym("hd"), 0]]],
                            vec![sym("store"), sym("i64"), sym("hd"), 0, 0],
                            vec![sym("store-rel"), sym("i64"), sym("lk"), 0, 0],
                            vec![
                                sym("while"),
                                vec![sym("!="), sym("cur"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32]],
                                        vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                        vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                                        vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]],
                                        vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]]
                                    ],
                                    vec![sym("call-void"), "rt_pal_thread_join", sym("h")],
                                    vec![sym("if"), vec![sym("!="), sym("tc"), 0], vec![sym("call-void"), "rt_lib_tc_free", sym("tc")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("sb"), 0], vec![sym(">"), sym("ssz"), 0]],
                                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("sb"), sym("ssz")]
                                    ],
                                    vec![sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("lk"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_dead_thr_lock"]]],
                            vec![sym("hd"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_dead_thr_head"]]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("lk"), 0, 1], 0],
                            vec![sym("spin-hint")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), sym("hd"), 0]]],
                            vec![sym("store"), sym("i64"), sym("hd"), 0, 0],
                            vec![sym("store-rel"), sym("i64"), sym("lk"), 0, 0],
                            vec![
                                sym("while"),
                                vec![sym("!="), sym("cur"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32]],
                                        vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                        vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                                        vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]],
                                        vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]]
                                    ],
                                    vec![sym("call-void"), "rt_pal_thread_join", sym("h")],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">="), sym("h"), 0], vec![sym("!="), sym("tc"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![
                                                sym("=="),
                                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 192]], 0],
                                                0
                                            ],
                                            vec![sym("call-void"), "rt_pal_sched_yield_raw"]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("!="), sym("tc"), 0], vec![sym("call-void"), "rt_lib_tc_free", sym("tc")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("sb"), 0], vec![sym(">"), sym("ssz"), 0]],
                                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("sb"), sym("ssz")]
                                    ],
                                    vec![sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("lk"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_dead_thr_lock"]]],
                            vec![sym("hd"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_dead_thr_head"]]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("lk"), 0, 1], 0],
                            vec![sym("spin-hint")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), sym("hd"), 0]]],
                            vec![sym("store"), sym("i64"), sym("hd"), 0, 0],
                            vec![sym("store-rel"), sym("i64"), sym("lk"), 0, 0],
                            vec![
                                sym("while"),
                                vec![sym("!="), sym("cur"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32]],
                                        vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                        vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                                        vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]],
                                        vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]]
                                    ],
                                    vec![sym("call-void"), "rt_pal_thread_join", sym("h")],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym(">="), sym("h"), 0], vec![sym("!="), sym("tc"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![
                                                sym("=="),
                                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 192]], 0],
                                                0
                                            ],
                                            vec![sym("call-void"), "rt_pal_sched_yield_raw"]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("!="), sym("tc"), 0], vec![sym("call-void"), "rt_lib_tc_free", sym("tc")]],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("sb"), 0], vec![sym(">"), sym("ssz"), 0]],
                                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("sb"), sym("ssz")]
                                    ],
                                    vec![sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_free_msg_slabs",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("hd"), sym("i64"), vec![sym("sym-addr"), "rt_msg_slab_head"]],
                    vec![sym("nsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]],
                    vec![sym("cur"), sym("i64"), 0]
                ],
                vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, 0],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_msg_slab_cnt"]],
                    0,
                    0
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                        vec![sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("nsz")],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_free_xf_blks",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("cls"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("cls"), 5],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("hd"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("sym-addr"), "rt_xf_blk_head"], vec![sym("shl"), sym("cls"), 3]]
                            ],
                            vec![sym("bytes"), sym("i64"), vec![sym("shl"), 65536, vec![sym("shl"), sym("cls"), 1]]],
                            vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), vec![sym("sym-addr"), "rt_xf_blk_cnt"], vec![sym("shl"), sym("cls"), 3]]
                            ],
                            0,
                            0
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("cur"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                                vec![sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("bytes")],
                                vec![sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("cls"), vec![sym("+"), sym("cls"), 1]]
                ],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Stop and drain library pool workers before teardown.
// local
fn xa_air_rt_pal_lib_stop_pool() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_stop_pool",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("linux"),
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_inited"]], 0],
                            0
                        ],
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
                                vec![sym("tab"), sym("i64"), vec![sym("sym-addr"), "rt_lib_pool_thr"]],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_stop"]],
                                0,
                                1
                            ],
                            vec![
                                sym("xadd"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_wake_seq"]],
                                0,
                                1
                            ],
                            vec![
                                sym("sys-void"),
                                sym("futex"),
                                vec![sym("sym-addr"), "rt_pool_wake_seq"],
                                129,
                                2147483647,
                                0,
                                0,
                                0
                            ],
                            vec![sym("if"), vec![sym(">"), sym("nw"), 8], vec![sym("set!"), sym("nw"), 8]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("nw")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("i"), 4]]],
                                        vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0]],
                                        vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("h"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_pal_thread_join", sym("h")],
                                            vec![sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                            vec![sym("call-void"), "rt_pal_munmap_raw", vec![sym("-"), sym("tc"), 2097152], 2097152]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8, 0]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_nworkers"]],
                                0,
                                0
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_inited"]],
                                0,
                                0
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_stop"]],
                                0,
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sc"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_l0_scratch"]], 0]
                            ]
                        ],
                        vec![sym("call-void"), "rt_lib_free_scratch", sym("sc")],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_l0_scratch"]],
                            0,
                            0
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_free_msg_slabs"],
                    vec![sym("call-void"), "rt_lib_free_xf_blks"],
                    vec![sym("ret")]
                ],
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_inited"]], 0],
                            0
                        ],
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
                                vec![sym("tab"), sym("i64"), vec![sym("sym-addr"), "rt_lib_pool_thr"]],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_stop"]],
                                0,
                                1
                            ],
                            vec![
                                sym("xadd"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_wake_seq"]],
                                0,
                                1
                            ],
                            vec![sym("call-void"), "rt_pal_futex_wake", vec![sym("sym-addr"), "rt_pool_wake_seq"], 2147483647],
                            vec![sym("if"), vec![sym(">"), sym("nw"), 8], vec![sym("set!"), sym("nw"), 8]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("nw")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("i"), 4]]],
                                        vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0]],
                                        vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("h"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_pal_thread_join", sym("h")],
                                            vec![sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                            vec![sym("call-void"), "rt_pal_munmap_raw", vec![sym("-"), sym("tc"), 2097152], 2097152]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8, 0]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_nworkers"]],
                                0,
                                0
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_inited"]],
                                0,
                                0
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_stop"]],
                                0,
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sc"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_l0_scratch"]], 0]
                            ]
                        ],
                        vec![sym("call-void"), "rt_lib_free_scratch", sym("sc")],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_l0_scratch"]],
                            0,
                            0
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_free_msg_slabs"],
                    vec![sym("call-void"), "rt_lib_free_xf_blks"],
                    vec![sym("ret")]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_inited"]], 0],
                            0
                        ],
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
                                vec![sym("tab"), sym("i64"), vec![sym("sym-addr"), "rt_lib_pool_thr"]],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_stop"]],
                                0,
                                1
                            ],
                            vec![
                                sym("xadd"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_wake_seq"]],
                                0,
                                1
                            ],
                            vec![
                                sym("sys-void"),
                                sym("futex"),
                                vec![sym("sym-addr"), "rt_pool_wake_seq"],
                                129,
                                2147483647,
                                0,
                                0,
                                0
                            ],
                            vec![sym("if"), vec![sym(">"), sym("nw"), 8], vec![sym("set!"), sym("nw"), 8]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("nw")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("i"), 4]]],
                                        vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0]],
                                        vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("h"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_pal_thread_join", sym("h")],
                                            vec![sym("call-void"), "rt_lib_tc_free", sym("tc")],
                                            vec![sym("call-void"), "rt_pal_munmap_raw", vec![sym("-"), sym("tc"), 2097152], 2097152]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], 8, 0]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_nworkers"]],
                                0,
                                0
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_inited"]],
                                0,
                                0
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_stop"]],
                                0,
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sc"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_l0_scratch"]], 0]
                            ]
                        ],
                        vec![sym("call-void"), "rt_lib_free_scratch", sym("sc")],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_l0_scratch"]],
                            0,
                            0
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_free_msg_slabs"],
                    vec![sym("call-void"), "rt_lib_free_xf_blks"],
                    vec![sym("ret")]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ]
    ]
}

/// Stop and join library actor threads before teardown.
// local
fn xa_air_rt_pal_lib_stop_threads() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_stop_threads",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 0]],
                vec![
                    sym("linux"),
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                        0,
                        1
                    ],
                    vec![sym("call-void"), "rt_lib_wake_actors"],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("lfd"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("lfd"), 0],
                            vec![sym("sys-void"), sym("shutdown"), sym("lfd"), 2]
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_evict_handshakes"],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("waited"), sym("i64"), 0],
                            vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 1000000],
                        vec![
                            sym("while"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]],
                                    0
                                ],
                                0
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("waited"), 5000],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store-rel"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                                        0,
                                        0
                                    ],
                                    vec![sym("ret"), -1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("waited"), 63], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_lib_wake_actors"],
                                    vec![sym("call-void"), "rt_lib_evict_handshakes"]
                                ]
                            ],
                            vec![sym("sys-void"), sym("nanosleep"), sym("ts"), 0],
                            vec![sym("set!"), sym("waited"), vec![sym("+"), sym("waited"), 1]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_reap_all"],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("lfd2"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("lfd2"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]],
                                    0,
                                    -1
                                ],
                                vec![sym("sys-void"), sym("close"), sym("lfd2")]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_stop_pool"],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                        0,
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("apple"),
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                        0,
                        1
                    ],
                    vec![sym("call-void"), "rt_lib_wake_actors"],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("lfd"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("lfd"), 0],
                            vec![sym("sys-void"), sym("shutdown"), sym("lfd"), 2]
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_evict_handshakes"],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("waited"), sym("i64"), 0],
                            vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 1000000],
                        vec![
                            sym("while"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]],
                                    0
                                ],
                                0
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("waited"), 5000],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store-rel"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                                        0,
                                        0
                                    ],
                                    vec![sym("ret"), -1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("waited"), 63], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_lib_wake_actors"],
                                    vec![sym("call-void"), "rt_lib_evict_handshakes"]
                                ]
                            ],
                            vec![sym("sys-void"), sym("nanosleep"), sym("ts"), 0],
                            vec![sym("set!"), sym("waited"), vec![sym("+"), sym("waited"), 1]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_reap_all"],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("lfd2"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("lfd2"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]],
                                    0,
                                    -1
                                ],
                                vec![sym("sys-void"), sym("close"), sym("lfd2")]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_stop_pool"],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                        0,
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                        0,
                        1
                    ],
                    vec![sym("call-void"), "rt_lib_wake_actors"],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("lfd"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("lfd"), 0],
                            vec![sym("sys-void"), sym("shutdown"), sym("lfd"), 2]
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_evict_handshakes"],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("waited"), sym("i64"), 0],
                            vec![sym("ts"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ts")], 8, 1000000],
                        vec![
                            sym("while"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]],
                                    0
                                ],
                                0
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("waited"), 5000],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store-rel"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                                        0,
                                        0
                                    ],
                                    vec![sym("ret"), -1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("waited"), 63], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_lib_wake_actors"],
                                    vec![sym("call-void"), "rt_lib_evict_handshakes"]
                                ]
                            ],
                            vec![sym("sys-void"), sym("nanosleep"), sym("ts"), 0],
                            vec![sym("set!"), sym("waited"), vec![sym("+"), sym("waited"), 1]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_reap_all"],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("lfd2"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("lfd2"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_listen_fd"]],
                                    0,
                                    -1
                                ],
                                vec![sym("sys-void"), sym("close"), sym("lfd2")]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_lib_stop_pool"],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_stopping"]],
                        0,
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("portable"), vec![sym("ret"), 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_stop_threads_nopar",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("ret"), 0]
        ]
    ]
}

/// Finish library shutdown and retrieve the current error string.
// local
fn xa_air_rt_pal_lib_shutdown_and_error() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_shutdown",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![sym("call-void"), "rt_lib_lock_acquire"],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("st"),
                                sym("i64"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("st"), -2],
                            vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("st"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                    0,
                                    -2
                                ],
                                vec![sym("call-void"), "rt_lib_lock_release"],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("st"), -1],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("load-acq"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]],
                                                0
                                            ],
                                            0
                                        ],
                                        vec![
                                            sym("!="),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_pool_inited"]], 0],
                                            0
                                        ]
                                    ],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), -1]]
                                ],
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                    0,
                                    -2
                                ],
                                vec![sym("call-void"), "rt_lib_lock_release"],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("st"), -3],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                    0,
                                    4
                                ],
                                vec![sym("call-void"), "rt_lib_lock_release"],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("frc"), sym("i64"), vec![sym("call"), "rt_lib_stop_threads"]]],
                                    vec![sym("call-void"), "rt_lib_lock_acquire"],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("frc"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store-rel"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                                0,
                                                -3
                                            ],
                                            vec![sym("call-void"), "rt_lib_lock_release"],
                                            vec![sym("ret"), -1]
                                        ]
                                    ],
                                    vec![
                                        sym("store-rel"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                        0,
                                        -2
                                    ],
                                    vec![sym("call-void"), "rt_lib_release_globals"],
                                    vec![sym("call-void"), "rt_lib_lock_release"],
                                    vec![sym("ret"), 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("st"), 1],
                            vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), -1]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_count"]], 0],
                                0
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_lib_lock_release"], vec![sym("ret"), -1]]
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                            0,
                            3
                        ],
                        vec![sym("call-void"), "rt_lib_lock_release"]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("src"), sym("i64"), vec![sym("call"), "rt_lib_stop_threads"]]],
                        vec![sym("call-void"), "rt_lib_lock_acquire"],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), sym("src"), 0],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_count"]], 0],
                                    0
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                    0,
                                    1
                                ],
                                vec![sym("call-void"), "rt_lib_lock_release"],
                                vec![sym("ret"), -1]
                            ]
                        ]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                        0,
                        -2
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("key"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ]
                        ],
                        vec![sym("call-ext-raw-void"), "pthread_key_delete", 0, sym("key")]
                    ],
                    vec![sym("call-void"), "rt_lib_eb_reclaim_private"],
                    vec![sym("call-void"), "rt_lib_release_globals"],
                    vec![sym("call-void"), "rt_lib_lock_release"],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_last_error",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![sym("call-void"), "rt_lib_lock_acquire"],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("st"),
                                sym("i64"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                    0
                                ]
                            ],
                            vec![sym("res"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("st"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("eb0"), sym("i64"), vec![sym("sym-addr"), "rt_lib_init_errbuf"]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("eb0")], 0]],
                                        0
                                    ],
                                    vec![sym("set!"), sym("res"), sym("eb0")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("st"), 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("eb"), sym("i64"), vec![sym("sym-addr"), "rt_lib_init_errbuf"]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("eb")], 0]],
                                            0
                                        ],
                                        vec![sym("set!"), sym("res"), sym("eb")]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("key"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                                        ],
                                        vec![sym("tc"), sym("i64"), vec![sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("tc"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("eb"), sym("i64"), vec![sym("sym-addr"), "rt_lib_init_errbuf"]]],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("eb")], 0]],
                                                    0
                                                ],
                                                vec![sym("set!"), sym("res"), sym("eb")]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70048]], 0],
                                                0
                                            ],
                                            vec![sym("set!"), sym("res"), vec![sym("+"), sym("tc"), 65536]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_lib_lock_release"],
                        vec![sym("ret"), sym("res")]
                    ]
                ]
            ]
        ]
    ]
}

/// Per-thread GC-rooted R1 library handle table: 62 slots at TC+72704..73695 (16B each: val @+0, meta @+8),
/// 64-bit live-slot bitmask at TC+73696, and 64-bit busy-slot bitmask at TC+73704.
/// Fail-closed on Tier-1 sandboxes (sandbox == 2), par-pool workers (non-main == 2), and ACR green actors (TC+122888 != 0).
// local
fn xa_air_rt_pal_ffi_handles_rw() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_handle_bad_thread",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_ffi_trap_msg", vec![sym("data"), "rt_d_ffi_handle_thread"]],
            vec![sym("ret"), vec![None]]
        ],
        vec![
            sym("routine"),
            "rt_ffi_handle_poison_busy",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("bm"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73704]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("bm"), 0], vec![sym("ret")]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73704]], 0, 0],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("lm"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]], 0]
                        ],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), 62],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("bm"), vec![sym("shl"), 1, sym("i")]], 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("sb"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("i"), 4]]
                                    ],
                                    vec![sym("meta"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]]
                                ],
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("sb")], 0, vec![None]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("sb")],
                                    8,
                                    vec![sym("or"), vec![sym("and"), sym("meta"), -5], 2]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("lm"),
                                    vec![sym("and"), sym("lm"), vec![sym("xor"), vec![sym("shl"), 1, sym("i")], -1]]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]],
                        0,
                        sym("lm")
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_handle_new",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 2],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                            0
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("base"), sym("i64"), vec![sym("+"), sym("tc"), 72704]], vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), 62],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("sb"), sym("i64"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("i"), 4]]],
                                vec![sym("meta"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("meta"), 1], 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("raw_g"),
                                            sym("i64"),
                                            vec![
                                                sym("+"),
                                                vec![
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ffi_handle_next_gen"]],
                                                    0,
                                                    1
                                                ],
                                                1
                                            ]
                                        ],
                                        vec![sym("ng0"), sym("i64"), vec![sym("and"), sym("raw_g"), 281474976710655]],
                                        vec![sym("ng"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("ng0"), 0], 1, sym("ng0")]],
                                        vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("depth"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("arr"), sym("i64"), vec![sym("+"), sym("tc"), 63424]], vec![sym("ai"), sym("i64"), 0]],
                                            vec![
                                                sym("while"),
                                                vec![sym("<"), sym("ai"), sym("depth")],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("ent"), sym("i64"), vec![sym("+"), sym("arr"), vec![sym("shl"), sym("ai"), 5]]]],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), sym("ent")],
                                                        16,
                                                        vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 16], 1]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("ai"), vec![sym("+"), sym("ai"), 1]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("sb")], 0, sym("v")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("sb")],
                                        8,
                                        vec![sym("or"), vec![sym("shl"), sym("ng"), 8], 1]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]],
                                        0,
                                        vec![
                                            sym("or"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]], 0],
                                            vec![sym("shl"), 1, sym("i")]
                                        ]
                                    ],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("fix-word"),
                                            vec![sym("shl"), vec![sym("or"), vec![sym("shl"), sym("ng"), 8], vec![sym("+"), sym("i"), 1]], 3]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_handle_get",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 2],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                            0
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tok"), sym("i64"), vec![sym("sar"), sym("hw"), 3]],
                            vec![sym("slot"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("tok"), 255], 1]],
                            vec![sym("wgen"), sym("i64"), vec![sym("shr"), sym("tok"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<="), sym("tok"), 0],
                                vec![sym("<"), sym("slot"), 0],
                                vec![sym(">="), sym("slot"), 62],
                                vec![sym("=="), sym("wgen"), 0]
                            ],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sb"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("slot"), 4]]
                                ],
                                vec![sym("meta"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("and"), sym("meta"), 7], 1],
                                    vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                vec![sym("ret"), vec![None]]
                            ],
                            vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("sb")], 0]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_handle_set",
            vec![vec![sym("h"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 2],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                            0
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                        vec![sym("ret"), vec![sym("fix-word"), 0]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tok"), sym("i64"), vec![sym("sar"), sym("hw"), 3]],
                            vec![sym("slot"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("tok"), 255], 1]],
                            vec![sym("wgen"), sym("i64"), vec![sym("shr"), sym("tok"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<="), sym("tok"), 0],
                                vec![sym("<"), sym("slot"), 0],
                                vec![sym(">="), sym("slot"), 62],
                                vec![sym("=="), sym("wgen"), 0]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), 0]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sb"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("slot"), 4]]
                                ],
                                vec![sym("meta"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("and"), sym("meta"), 7], 1],
                                    vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), 0]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("depth"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("arr"), sym("i64"), vec![sym("+"), sym("tc"), 63424]], vec![sym("ai"), sym("i64"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("ai"), sym("depth")],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("ent"), sym("i64"), vec![sym("+"), sym("arr"), vec![sym("shl"), sym("ai"), 5]]]],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("ent")],
                                                    16,
                                                    vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 16], 1]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("ai"), vec![sym("+"), sym("ai"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("sb")], 0, sym("v")],
                            vec![sym("ret"), vec![sym("fix-word"), 8]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Per-thread R1 library handle busy-transition, poison, free, and status-query primitives.
// local
fn xa_air_rt_pal_ffi_handles_ctl() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ffi_handle_take",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 2],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                            0
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tok"), sym("i64"), vec![sym("sar"), sym("hw"), 3]],
                            vec![sym("slot"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("tok"), 255], 1]],
                            vec![sym("wgen"), sym("i64"), vec![sym("shr"), sym("tok"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<="), sym("tok"), 0],
                                vec![sym("<"), sym("slot"), 0],
                                vec![sym(">="), sym("slot"), 62],
                                vec![sym("=="), sym("wgen"), 0]
                            ],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sb"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("slot"), 4]]
                                ],
                                vec![sym("meta"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("and"), sym("meta"), 7], 1],
                                    vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                vec![sym("ret"), vec![None]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8, vec![sym("or"), sym("meta"), 4]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73704]],
                                0,
                                vec![
                                    sym("or"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73704]], 0],
                                    vec![sym("shl"), 1, sym("slot")]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("sb")], 0]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_handle_put",
            vec![vec![sym("h"), sym("val")], vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 2],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                            0
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                        vec![sym("ret"), vec![sym("fix-word"), 0]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tok"), sym("i64"), vec![sym("sar"), sym("hw"), 3]],
                            vec![sym("slot"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("tok"), 255], 1]],
                            vec![sym("wgen"), sym("i64"), vec![sym("shr"), sym("tok"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<="), sym("tok"), 0],
                                vec![sym("<"), sym("slot"), 0],
                                vec![sym(">="), sym("slot"), 62],
                                vec![sym("=="), sym("wgen"), 0]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), 0]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sb"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("slot"), 4]]
                                ],
                                vec![sym("meta"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), vec![sym("and"), sym("meta"), 7], 5],
                                    vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), 0]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("depth"), sym("i64"), vec![sym("tc-load"), sym("arena-depth")]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("depth"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("arr"), sym("i64"), vec![sym("+"), sym("tc"), 63424]], vec![sym("ai"), sym("i64"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("ai"), sym("depth")],
                                            vec![
                                                sym("let"),
                                                vec![vec![sym("ent"), sym("i64"), vec![sym("+"), sym("arr"), vec![sym("shl"), sym("ai"), 5]]]],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("ent")],
                                                    16,
                                                    vec![sym("or"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ent")], 16], 1]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("ai"), vec![sym("+"), sym("ai"), 1]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("sb")], 0, sym("v")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("sb")],
                                8,
                                vec![sym("and"), sym("meta"), -5]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73704]],
                                0,
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73704]], 0],
                                    vec![sym("xor"), vec![sym("shl"), 1, sym("slot")], -1]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), 8]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_handle_poison",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 2],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                            0
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                        vec![sym("ret"), vec![sym("fix-word"), 0]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tok"), sym("i64"), vec![sym("sar"), sym("hw"), 3]],
                            vec![sym("slot"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("tok"), 255], 1]],
                            vec![sym("wgen"), sym("i64"), vec![sym("shr"), sym("tok"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<="), sym("tok"), 0],
                                vec![sym("<"), sym("slot"), 0],
                                vec![sym(">="), sym("slot"), 62],
                                vec![sym("=="), sym("wgen"), 0]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), 0]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sb"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("slot"), 4]]
                                ],
                                vec![sym("meta"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("and"), sym("meta"), 1], 0],
                                    vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), 0]]
                            ],
                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("sb")], 0, vec![None]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("sb")],
                                8,
                                vec![sym("or"), vec![sym("and"), sym("meta"), -5], 2]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]],
                                0,
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]], 0],
                                    vec![sym("xor"), vec![sym("shl"), 1, sym("slot")], -1]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73704]],
                                0,
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73704]], 0],
                                    vec![sym("xor"), vec![sym("shl"), 1, sym("slot")], -1]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), 8]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_handle_free",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 2],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                            0
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                        vec![sym("ret"), vec![sym("fix-word"), 0]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tok"), sym("i64"), vec![sym("sar"), sym("hw"), 3]],
                            vec![sym("slot"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("tok"), 255], 1]],
                            vec![sym("wgen"), sym("i64"), vec![sym("shr"), sym("tok"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<="), sym("tok"), 0],
                                vec![sym("<"), sym("slot"), 0],
                                vec![sym(">="), sym("slot"), 62],
                                vec![sym("=="), sym("wgen"), 0]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), 0]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sb"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("slot"), 4]]
                                ],
                                vec![sym("meta"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("and"), sym("meta"), 1], 0],
                                    vec![sym("!="), vec![sym("and"), sym("meta"), 4], 0],
                                    vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), 0]]
                            ],
                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("sb")], 0, vec![None]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("sb")],
                                8,
                                vec![sym("and"), sym("meta"), -8]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]],
                                0,
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73696]], 0],
                                    vec![sym("xor"), vec![sym("shl"), 1, sym("slot")], -1]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), 8]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ffi_handle_valid_p",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_ffi_sb_cap_val"]
            ],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("non-main")], 2],
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                            0
                        ]
                    ],
                    vec![sym("tailcall"), "rt_ffi_handle_bad_thread"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("h")]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("hw"), 7], 0],
                        vec![sym("ret"), vec![sym("fix-word"), 0]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tok"), sym("i64"), vec![sym("sar"), sym("hw"), 3]],
                            vec![sym("slot"), sym("i64"), vec![sym("-"), vec![sym("and"), sym("tok"), 255], 1]],
                            vec![sym("wgen"), sym("i64"), vec![sym("shr"), sym("tok"), 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<="), sym("tok"), 0],
                                vec![sym("<"), sym("slot"), 0],
                                vec![sym(">="), sym("slot"), 62],
                                vec![sym("=="), sym("wgen"), 0]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), 0]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("sb"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("+"), sym("tc"), 72704], vec![sym("shl"), sym("slot"), 4]]
                                ],
                                vec![sym("meta"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("and"), sym("meta"), 1], 0],
                                    vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("meta"), 8], 281474976710655], sym("wgen")]
                                ],
                                vec![sym("ret"), vec![sym("fix-word"), 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("meta"), 2], 0],
                                vec![sym("ret"), vec![sym("fix-word"), -8]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("meta"), 4], 0],
                                vec![sym("ret"), vec![sym("fix-word"), 16]]
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), 8]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// R2 ext-bytes C-ABI registry helpers: active registry lookup, spinlock, page size, TC validation, table growth.
// local
fn xa_air_rt_pal_ext_bytes_core() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_eb_reg",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("p"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_reg_ptr"]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("p"), 0], vec![sym("ret"), sym("p")]],
                vec![sym("ret"), vec![sym("sym-addr"), "rt_ext_bytes_default_reg"]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_eb_lock",
            vec![vec![sym("reg"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                    vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("reg"), 16]], 0, 0, 1],
                    vec![sym("if"), sym("ok"), vec![sym("break")]]
                ],
                vec![sym("call-void"), "rt_pal_sched_yield_raw"]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_lib_eb_unlock",
            vec![vec![sym("reg"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("reg"), 16]], 0, 0],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_lib_eb_pagesz",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 4096]],
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_pagesz"]]]
                            ],
                            vec![sym("c"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("cp"), 0]]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("c"), 0], vec![sym("ret"), sym("c")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("pg0"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "getpagesize", 0]]
                                    ]
                                ],
                                vec![
                                    sym("pg"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym(">="), sym("pg0"), 4096],
                                            vec![sym("=="), vec![sym("and"), sym("pg0"), vec![sym("-"), sym("pg0"), 1]], 0]
                                        ],
                                        sym("pg0"),
                                        4096
                                    ]
                                ]
                            ],
                            vec![sym("store-rel"), sym("i64"), sym("cp"), 0, sym("pg")],
                            vec![sym("ret"), sym("pg")]
                        ]
                    ]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_lib_pagesz"]]]
                            ],
                            vec![sym("c"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("cp"), 0]]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("c"), 0], vec![sym("ret"), sym("c")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("pg0"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "getpagesize", 0]]
                                    ]
                                ],
                                vec![
                                    sym("pg"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym(">="), sym("pg0"), 4096],
                                            vec![sym("=="), vec![sym("and"), sym("pg0"), vec![sym("-"), sym("pg0"), 1]], 0]
                                        ],
                                        sym("pg0"),
                                        4096
                                    ]
                                ]
                            ],
                            vec![sym("store-rel"), sym("i64"), sym("cp"), 0, sym("pg")],
                            vec![sym("ret"), sym("pg")]
                        ]
                    ]
                ],
                vec![sym("windows"), vec![sym("ret"), 4096]],
                vec![sym("x86-64"), vec![sym("ret"), 4096]],
                vec![sym("portable"), vec![sym("tailcall"), "rt_pal_auxv_query", 0, 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_eb_peek_tc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), -1]],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                0
                            ],
                            1
                        ],
                        vec![sym("ret"), -1]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("key"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ],
                            vec![sym("tc"), sym("i64"), vec![sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 272]], 0],
                                    2
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                                    2
                                ],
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
                            vec![sym("ret"), -1]
                        ],
                        vec![sym("ret"), sym("tc")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_eb_get_tc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_init_state"]],
                                0
                            ],
                            1
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("key"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_tc_key"]], 0]
                            ],
                            vec![sym("tc0"), sym("i64"), vec![sym("call-ext-raw"), "pthread_getspecific", 0, sym("key")]],
                            vec![
                                sym("tc"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("!="), sym("tc0"), 0], sym("tc0"), vec![sym("call"), "rt_lib_attach_tc"]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 272]], 0],
                                    2
                                ],
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                                    2
                                ],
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
                            vec![sym("ret"), 0]
                        ],
                        vec![sym("ret"), sym("tc")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_eb_ensure_f_cap",
            vec![vec![sym("reg"), sym("i64")], vec![sym("need"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("fcap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 104]]],
                vec![sym("if"), vec![sym("u>="), sym("fcap"), sym("need")], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("ncap"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("fcap"), 0], 64, sym("fcap")]]],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("ncap"), sym("need")],
                        vec![sym("set!"), sym("ncap"), vec![sym("shl"), sym("ncap"), 1]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nbytes"), sym("i64"), vec![sym("*"), sym("ncap"), 48]],
                            vec![sym("nbuf"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon_raw", sym("nbytes")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("nbuf"), 0], vec![sym("u>"), sym("nbuf"), -4096]],
                            vec![sym("ret"), -3]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("fptr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 88]],
                                vec![sym("flen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 96]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("fptr"), 0], vec![sym(">"), sym("flen"), 0]],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("nbuf")],
                                    vec![sym("i64->ptr"), sym("fptr")],
                                    vec![sym("*"), sym("flen"), 48]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("fptr"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("_u"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_pal_munmap_raw", sym("fptr"), vec![sym("*"), sym("fcap"), 48]]
                                        ]
                                    ],
                                    vec![sym("progn")]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 88, sym("nbuf")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 104, sym("ncap")],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_eb_ensure_r_cap",
            vec![vec![sym("reg"), sym("i64")], vec![sym("need"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("rcap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 72]]],
                vec![sym("if"), vec![sym("u>="), sym("rcap"), sym("need")], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("ncap"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("rcap"), 0], 64, sym("rcap")]]],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("ncap"), sym("need")],
                        vec![sym("set!"), sym("ncap"), vec![sym("shl"), sym("ncap"), 1]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nbytes"), sym("i64"), vec![sym("shl"), sym("ncap"), 4]],
                            vec![sym("nbuf"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon_raw", sym("nbytes")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("nbuf"), 0], vec![sym("u>"), sym("nbuf"), -4096]],
                            vec![sym("ret"), -3]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("rptr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 56]],
                                vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 64]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("rptr"), 0], vec![sym(">"), sym("rlen"), 0]],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("nbuf")],
                                    vec![sym("i64->ptr"), sym("rptr")],
                                    vec![sym("shl"), sym("rlen"), 4]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("rptr"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("_u"),
                                            sym("i64"),
                                            vec![sym("call"), "rt_pal_munmap_raw", sym("rptr"), vec![sym("shl"), sym("rcap"), 4]]
                                        ]
                                    ],
                                    vec![sym("progn")]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 56, sym("nbuf")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 72, sym("ncap")],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// R2 ext-bytes C-ABI registry init/bind/disable and VA cap/reserve/release/quarantine routines.
// local
fn xa_air_rt_pal_ext_bytes_va() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_registry_init",
            vec![
                vec![sym("reg"), sym("i64")],
                vec![sym("reg_size"), sym("i64")],
                vec![sym("abi_ver"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("av"), sym("i64"), vec![sym("and"), sym("abi_ver"), 4294967295]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("reg"), 0],
                        vec![sym("!="), sym("reg_size"), 128],
                        vec![sym("!="), sym("av"), 1]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), sym("reg")]],
                        vec![sym("magic"), sym("i64"), vec![sym("or"), vec![sym("shl"), 1379026264, 32], 1413634388]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("rp"), 0], sym("magic")],
                        vec![sym("ret"), -2]
                    ],
                    vec![sym("memset"), sym("rp"), vec![sym("trunc"), sym("i8"), 0], 128],
                    vec![sym("store"), sym("i64"), sym("rp"), 8, 549755813889],
                    vec![sym("store"), sym("i64"), sym("rp"), 24, 1],
                    vec![sym("store"), sym("i64"), sym("rp"), 32, 1],
                    vec![sym("store"), sym("i64"), sym("rp"), 40, 536870912],
                    vec![sym("store"), sym("i64"), sym("rp"), 80, 1],
                    vec![sym("store-rel"), sym("i64"), sym("rp"), 0, sym("magic")],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_bind_registry",
            vec![vec![sym("reg"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), sym("reg"), 0], vec![sym("ret"), -1]],
            vec![
                sym("let"),
                vec![
                    vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), sym("reg")]],
                    vec![sym("magic"), sym("i64"), vec![sym("or"), vec![sym("shl"), 1379026264, 32], 1413634388]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), sym("rp"), 0], sym("magic")],
                        vec![sym("!="), vec![sym("load"), sym("i64"), sym("rp"), 8], 549755813889],
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("rp"), 24], 0],
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("rp"), 32], 0],
                        vec![sym("!="), vec![sym("load"), sym("i64"), sym("rp"), 120], 0]
                    ],
                    vec![sym("ret"), -1]
                ]
            ],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("st"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_state"]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("st"), 8], 0],
                        vec![sym("call-void"), "rt_pal_sched_yield_raw"],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("st"), 0],
                            vec![sym("ret"), -2],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![
                                    sym("cas"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_state"]],
                                    0,
                                    0,
                                    8
                                ],
                                vec![
                                    sym("if"),
                                    sym("ok"),
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store-rel"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_reg_ptr"]],
                                            0,
                                            sym("reg")
                                        ],
                                        vec![
                                            sym("store-rel"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_state"]],
                                            0,
                                            1
                                        ],
                                        vec![sym("ret"), 0]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), -2]
        ],
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_disable_host_reg",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("st"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_state"]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("st"), 8], 0],
                        vec![sym("call-void"), "rt_pal_sched_yield_raw"],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("st"), 6], 0],
                            vec![sym("ret"), -2],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                vec![
                                    sym("cas"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_state"]],
                                    0,
                                    sym("st"),
                                    vec![sym("or"), sym("st"), 4]
                                ],
                                vec![sym("if"), sym("ok"), vec![sym("ret"), 0]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), -2]
        ],
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_set_va_cap",
            vec![vec![sym("cap_bytes"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("reg"), sym("i64"), vec![sym("call"), "rt_lib_eb_reg"]]],
                vec![sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 40, sym("cap_bytes")],
                vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_va_reserve",
            vec![vec![sym("byte_len"), sym("i64")], vec![sym("out_res_id"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("=="), sym("out_res_id"), 0],
                    vec![sym("<="), sym("byte_len"), 0],
                    vec![sym("u>"), sym("byte_len"), 1073741824]
                ],
                vec![sym("ret"), -1]
            ],
            vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_lib_eb_mark_used"], 0], vec![sym("ret"), -1]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pg"), sym("i64"), vec![sym("call"), "rt_lib_eb_pagesz"]],
                    vec![sym("pm"), sym("i64"), vec![sym("-"), sym("pg"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("byte_len"), vec![sym("-"), -1, sym("pm")]],
                    vec![sym("ret"), -5]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("rounded"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("+"), sym("byte_len"), sym("pm")], vec![sym("xor"), sym("pm"), -1]]
                        ],
                        vec![sym("reg"), sym("i64"), vec![sym("call"), "rt_lib_eb_reg"]]
                    ],
                    vec![sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("vcap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 40]],
                            vec![sym("vres"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 48]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("vcap"), 0],
                                vec![sym("u>"), sym("rounded"), sym("vcap")],
                                vec![sym("u>"), sym("vres"), vec![sym("-"), sym("vcap"), sym("rounded")]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")], vec![sym("ret"), -4]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("flen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 96]],
                                vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 64]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_lib_eb_ensure_f_cap",
                                        sym("reg"),
                                        vec![sym("+"), vec![sym("+"), sym("flen"), sym("rlen")], 1]
                                    ],
                                    0
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")], vec![sym("ret"), -3]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![sym("call"), "rt_lib_eb_ensure_r_cap", sym("reg"), vec![sym("+"), sym("rlen"), 1]],
                                    0
                                ],
                                vec![sym("progn"), vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")], vec![sym("ret"), -3]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("rid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 80]]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("rid"), 0], vec![sym("=="), sym("rid"), -1]],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")], vec![sym("ret"), -5]]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 80, vec![sym("+"), sym("rid"), 1]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("re"),
                                            sym("ptr"),
                                            vec![
                                                sym("i64->ptr"),
                                                vec![
                                                    sym("+"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 56],
                                                    vec![sym("shl"), sym("rlen"), 4]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("re"), 0, sym("rid")],
                                    vec![sym("store"), sym("i64"), sym("re"), 8, sym("rounded")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("reg")],
                                    64,
                                    vec![sym("+"), sym("rlen"), 1]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("reg")],
                                    48,
                                    vec![sym("+"), sym("vres"), sym("rounded")]
                                ],
                                vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("out_res_id")], 0, sym("rid")],
                                vec![sym("ret"), 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// R2 ext-bytes C-ABI VA release, quarantine_raw, state CAS, and private table reclaim routines.
// local
fn xa_air_rt_pal_ext_bytes_va_rel() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_eb_reclaim_private",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_reg_ptr"]],
                        0
                    ],
                    0
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![vec![sym("reg"), sym("i64"), vec![sym("sym-addr"), "rt_ext_bytes_default_reg"]]],
                vec![sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 64], 0],
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 96], 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("rptr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 56]],
                            vec![sym("rcap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 72]],
                            vec![sym("fptr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 88]],
                            vec![sym("fcap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 104]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("rptr"), 0], vec![sym(">"), sym("rcap"), 0]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("_ur"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_pal_munmap_raw", sym("rptr"), vec![sym("shl"), sym("rcap"), 4]]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 56, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 72, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("!="), sym("fptr"), 0], vec![sym(">"), sym("fcap"), 0]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("_uf"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_pal_munmap_raw", sym("fptr"), vec![sym("*"), sym("fcap"), 48]]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 88, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 104, 0]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_eb_mark_used",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("while"),
                vec![sym("=="), 1, 1],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("st"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_state"]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("st"), 8], 0],
                        vec![sym("call-void"), "rt_pal_sched_yield_raw"],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), sym("st"), 4], 0],
                            vec![sym("ret"), -1],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), sym("st"), 2], 0],
                                vec![sym("ret"), 0],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                    vec![
                                        sym("cas"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_ext_bytes_state"]],
                                        0,
                                        sym("st"),
                                        vec![sym("or"), sym("st"), 2]
                                    ],
                                    vec![sym("if"), sym("ok"), vec![sym("ret"), 0]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), -1]
        ],
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_va_release",
            vec![vec![sym("res_id"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), sym("res_id"), 0], vec![sym("ret"), -1]],
            vec![
                sym("let"),
                vec![vec![sym("reg"), sym("i64"), vec![sym("call"), "rt_lib_eb_reg"]]],
                vec![sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), sym("reg")]],
                        vec![sym("rptr"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 56]],
                        vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 64]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("rlen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("re"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("rptr"), vec![sym("shl"), sym("i"), 4]]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), sym("re"), 0], sym("res_id")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("rounded"), sym("i64"), vec![sym("load"), sym("i64"), sym("re"), 8]],
                                        vec![sym("last"), sym("i64"), vec![sym("-"), sym("rlen"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("i"), sym("last")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("le"),
                                                    sym("ptr"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("rptr"), vec![sym("shl"), sym("last"), 4]]]
                                                ]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("re"), 0, vec![sym("load"), sym("i64"), sym("le"), 0]],
                                            vec![sym("store"), sym("i64"), sym("re"), 8, vec![sym("load"), sym("i64"), sym("le"), 8]]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("rp"), 64, sym("last")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("rp"),
                                        48,
                                        vec![sym("-"), vec![sym("load"), sym("i64"), sym("rp"), 48], sym("rounded")]
                                    ],
                                    vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                                    vec![sym("ret"), 0]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                vec![sym("ret"), -1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_va_quarantine_raw",
            vec![
                vec![sym("res_id"), sym("i64")],
                vec![sym("foot_lo"), sym("i64")],
                vec![sym("foot_hi"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("res_id"), 0], vec![sym("u>="), sym("foot_lo"), sym("foot_hi")]],
                vec![sym("ret"), -1]
            ],
            vec![
                sym("let"),
                vec![vec![sym("reg"), sym("i64"), vec![sym("call"), "rt_lib_eb_reg"]]],
                vec![sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), sym("reg")]],
                        vec![sym("rptr"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 56]],
                        vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 64]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("rlen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("re"),
                                    sym("ptr"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("rptr"), vec![sym("shl"), sym("i"), 4]]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), sym("re"), 0], sym("res_id")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("rounded"), sym("i64"), vec![sym("load"), sym("i64"), sym("re"), 8]],
                                        vec![sym("last"), sym("i64"), vec![sym("-"), sym("rlen"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("-"), sym("foot_hi"), sym("foot_lo")], sym("rounded")],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")], vec![sym("ret"), -1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("i"), sym("last")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("le"),
                                                    sym("ptr"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("rptr"), vec![sym("shl"), sym("last"), 4]]]
                                                ]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("re"), 0, vec![sym("load"), sym("i64"), sym("le"), 0]],
                                            vec![sym("store"), sym("i64"), sym("re"), 8, vec![sym("load"), sym("i64"), sym("le"), 8]]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("rp"), 64, sym("last")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("flen"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 96]],
                                            vec![
                                                sym("fe"),
                                                sym("ptr"),
                                                vec![
                                                    sym("i64->ptr"),
                                                    vec![sym("+"), vec![sym("load"), sym("i64"), sym("rp"), 88], vec![sym("*"), sym("flen"), 48]]
                                                ]
                                            ]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("fe"), 0, 0],
                                        vec![sym("store"), sym("i64"), sym("fe"), 8, 0],
                                        vec![sym("store"), sym("i64"), sym("fe"), 16, sym("foot_lo")],
                                        vec![sym("store"), sym("i64"), sym("fe"), 24, sym("foot_hi")],
                                        vec![sym("store"), sym("i64"), sym("fe"), 32, sym("rounded")],
                                        vec![sym("store"), sym("i64"), sym("fe"), 40, 13],
                                        vec![sym("store"), sym("i64"), sym("rp"), 96, vec![sym("+"), sym("flen"), 1]]
                                    ],
                                    vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                                    vec![sym("ret"), 0]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                vec![sym("ret"), -1]
            ]
        ]
    ]
}

/// R2 ext-bytes per-TC slot preparation and C-ABI register routine.
// local
fn xa_air_rt_pal_ext_bytes_reg() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_eb_prep_slot",
            vec![vec![sym("tc"), sym("i64")], vec![sym("reg"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("oid"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73728]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("oid"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("got"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("=="), sym("got"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("cur"),
                                        sym("i64"),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("reg"), 24]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("cur"), 0], vec![sym("=="), sym("cur"), -1]],
                                    vec![sym("ret"), -8]
                                ],
                                vec![
                                    sym("let-mv"),
                                    vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                    vec![
                                        sym("cas"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("reg"), 24]],
                                        0,
                                        sym("cur"),
                                        vec![sym("+"), sym("cur"), 1]
                                    ],
                                    vec![sym("if"), sym("ok"), vec![sym("set!"), sym("got"), sym("cur")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73728]],
                            0,
                            sym("got")
                        ]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tptr"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]], 0]
                    ],
                    vec![
                        sym("tcap"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73744]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tptr"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("nb"), sym("i64"), vec![sym("call"), "rt_pal_mmap_anon_raw", 4096]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("nb"), 0], vec![sym("u>"), sym("nb"), -4096]],
                            vec![sym("ret"), -3]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]],
                            0,
                            sym("nb")
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73744]], 0, 64],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("tcap")],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tptr"), vec![sym("shl"), sym("i"), 6]]],
                                        0
                                    ],
                                    255
                                ],
                                0
                            ],
                            vec![sym("ret"), sym("i")]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![sym("if"), vec![sym(">="), sym("tcap"), 4096], vec![sym("ret"), -14]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ncap"), sym("i64"), vec![sym("shl"), sym("tcap"), 1]],
                        vec![
                            sym("nb"),
                            sym("i64"),
                            vec![sym("call"), "rt_pal_mmap_anon_raw", vec![sym("shl"), sym("ncap"), 6]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("nb"), 0], vec![sym("u>"), sym("nb"), -4096]],
                        vec![sym("ret"), -3]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("nb")],
                        vec![sym("i64->ptr"), sym("tptr")],
                        vec![sym("shl"), sym("tcap"), 6]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("_u"),
                                sym("i64"),
                                vec![sym("call"), "rt_pal_munmap_raw", sym("tptr"), vec![sym("shl"), sym("tcap"), 6]]
                            ]
                        ],
                        vec![sym("progn")]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]],
                        0,
                        sym("nb")
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73744]],
                        0,
                        sym("ncap")
                    ],
                    vec![sym("ret"), sym("tcap")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_eb_check_overlap",
            vec![
                vec![sym("reg"), sym("i64")],
                vec![sym("tc_oid"), sym("i64")],
                vec![sym("foot_lo"), sym("i64")],
                vec![sym("foot_hi"), sym("i64")],
                vec![sym("umode"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), sym("reg")]],
                    vec![sym("fptr"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 88]],
                    vec![sym("flen"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 96]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("flen")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("fe"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("fptr"), vec![sym("*"), sym("i"), 48]]]
                            ],
                            vec![sym("elo"), sym("i64"), vec![sym("load"), sym("i64"), sym("fe"), 16]],
                            vec![sym("ehi"), sym("i64"), vec![sym("load"), sym("i64"), sym("fe"), 24]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u<"), sym("foot_lo"), sym("ehi")],
                                vec![sym("u<"), sym("elo"), sym("foot_hi")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("umode"), 1],
                                vec![sym("ret"), -7],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("ms"), sym("i64"), vec![sym("load"), sym("i64"), sym("fe"), 40]],
                                        vec![sym("em"), sym("i64"), vec![sym("and"), sym("ms"), 3]],
                                        vec![sym("es"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("ms"), 2], 3]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("em"), 1],
                                            vec![sym("=="), sym("es"), 3],
                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("fe"), 0], sym("tc_oid")]
                                        ],
                                        vec![sym("ret"), -7]
                                    ]
                                ]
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
            "rt_lib_ext_bytes_register",
            vec![
                vec![sym("base"), sym("i64")],
                vec![sym("blen"), sym("i64")],
                vec![sym("owner_tag"), sym("i64")],
                vec![sym("umode_raw"), sym("i64")],
                vec![sym("res_id"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("umode"), sym("i64"), vec![sym("and"), sym("umode_raw"), 4294967295]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("base"), 0],
                        vec![sym("<="), sym("blen"), 0],
                        vec![sym("u>"), sym("blen"), 1073741824],
                        vec![sym("and"), vec![sym("!="), sym("umode"), 0], vec![sym("!="), sym("umode"), 1]]
                    ],
                    vec![sym("ret"), -1]
                ],
                vec![sym("if"), vec![sym("!="), vec![sym("call"), "rt_lib_eb_mark_used"], 0], vec![sym("ret"), -1]],
                vec![
                    sym("let"),
                    vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_lib_eb_get_tc"]]],
                    vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret"), -1]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("pg"), sym("i64"), vec![sym("call"), "rt_lib_eb_pagesz"]],
                            vec![sym("pm"), sym("i64"), vec![sym("-"), sym("pg"), 1]],
                            vec![sym("va_chg"), sym("i64"), 0],
                            vec![sym("foot_hi"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("umode"), 1],
                            vec![
                                sym("progn"),
                                vec![sym("if"), vec![sym("=="), sym("res_id"), 0], vec![sym("ret"), -1]],
                                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("base"), sym("pm")], 0], vec![sym("ret"), -6]],
                                vec![sym("if"), vec![sym("u>"), sym("blen"), vec![sym("-"), -1, sym("pm")]], vec![sym("ret"), -5]],
                                vec![
                                    sym("set!"),
                                    sym("va_chg"),
                                    vec![sym("and"), vec![sym("+"), sym("blen"), sym("pm")], vec![sym("xor"), sym("pm"), -1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("va_chg"), vec![sym("-"), -1, sym("base")]],
                                    vec![sym("ret"), -5]
                                ],
                                vec![sym("set!"), sym("foot_hi"), vec![sym("+"), sym("base"), sym("va_chg")]]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("if"), vec![sym("!="), sym("res_id"), 0], vec![sym("ret"), -1]],
                                vec![sym("if"), vec![sym("u>"), sym("blen"), vec![sym("-"), -1, sym("base")]], vec![sym("ret"), -5]],
                                vec![sym("set!"), sym("foot_hi"), vec![sym("+"), sym("base"), sym("blen")]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("reg"), sym("i64"), vec![sym("call"), "rt_lib_eb_reg"]],
                                vec![sym("sidx"), sym("i64"), vec![sym("call"), "rt_lib_eb_prep_slot", sym("tc"), sym("reg")]]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("sidx"), 0], vec![sym("ret"), sym("sidx")]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("tc_oid"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73728]], 0]
                                    ],
                                    vec![sym("ridx"), sym("i64"), -1]
                                ],
                                vec![sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("umode"), 1],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("rptr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 56]],
                                            vec![sym("rlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 64]],
                                            vec![sym("ri"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("ri"), sym("rlen")],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("re"),
                                                        sym("ptr"),
                                                        vec![sym("i64->ptr"), vec![sym("+"), sym("rptr"), vec![sym("shl"), sym("ri"), 4]]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("re"), 0], sym("res_id")],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("re"), 8], sym("va_chg")],
                                                            vec![sym("set!"), sym("ridx"), sym("ri")]
                                                        ],
                                                        vec![sym("break")]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("ri"), vec![sym("+"), sym("ri"), 1]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("ridx"), 0],
                                            vec![sym("progn"), vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")], vec![sym("ret"), -1]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("call"),
                                            "rt_lib_eb_check_overlap",
                                            sym("reg"),
                                            sym("tc_oid"),
                                            sym("base"),
                                            sym("foot_hi"),
                                            sym("umode")
                                        ],
                                        0
                                    ],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")], vec![sym("ret"), -7]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("umode"), 0],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("call"),
                                                "rt_lib_eb_ensure_f_cap",
                                                sym("reg"),
                                                vec![
                                                    sym("+"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 96],
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 64]
                                                    ],
                                                    1
                                                ]
                                            ],
                                            0
                                        ],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")], vec![sym("ret"), -3]]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("gen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 32]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("=="), sym("gen"), 0], vec![sym("u>="), sym("gen"), 281474976710655]],
                                        vec![sym("progn"), vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")], vec![sym("ret"), -9]]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 32, vec![sym("+"), sym("gen"), 1]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("umode"), 1],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("rptr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 56]],
                                                vec![
                                                    sym("last"),
                                                    sym("i64"),
                                                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 64], 1]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), sym("ridx"), sym("last")],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("re"),
                                                            sym("ptr"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("rptr"), vec![sym("shl"), sym("ridx"), 4]]]
                                                        ],
                                                        vec![
                                                            sym("le"),
                                                            sym("ptr"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("rptr"), vec![sym("shl"), sym("last"), 4]]]
                                                        ]
                                                    ],
                                                    vec![sym("store"), sym("i64"), sym("re"), 0, vec![sym("load"), sym("i64"), sym("le"), 0]],
                                                    vec![sym("store"), sym("i64"), sym("re"), 8, vec![sym("load"), sym("i64"), sym("le"), 8]]
                                                ]
                                            ],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 64, sym("last")]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("flen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 96]],
                                            vec![
                                                sym("fe"),
                                                sym("ptr"),
                                                vec![
                                                    sym("i64->ptr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("reg")], 88],
                                                        vec![sym("*"), sym("flen"), 48]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("fe"), 0, sym("tc_oid")],
                                        vec![sym("store"), sym("i64"), sym("fe"), 8, sym("sidx")],
                                        vec![sym("store"), sym("i64"), sym("fe"), 16, sym("base")],
                                        vec![sym("store"), sym("i64"), sym("fe"), 24, sym("foot_hi")],
                                        vec![sym("store"), sym("i64"), sym("fe"), 32, sym("va_chg")],
                                        vec![sym("store"), sym("i64"), sym("fe"), 40, sym("umode")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("reg")],
                                            96,
                                            vec![sym("+"), sym("flen"), 1]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("sl"),
                                                sym("ptr"),
                                                vec![
                                                    sym("i64->ptr"),
                                                    vec![
                                                        sym("+"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]], 0],
                                                        vec![sym("shl"), sym("sidx"), 6]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("sl"), 8, sym("base")],
                                        vec![sym("store"), sym("i64"), sym("sl"), 16, sym("blen")],
                                        vec![sym("store"), sym("i64"), sym("sl"), 24, 1],
                                        vec![sym("store"), sym("i64"), sym("sl"), 32, sym("owner_tag")],
                                        vec![sym("store"), sym("i64"), sym("sl"), 40, sym("umode")],
                                        vec![sym("store"), sym("i64"), sym("sl"), 48, sym("va_chg")],
                                        vec![sym("store"), sym("i64"), sym("sl"), 56, 0],
                                        vec![sym("store"), sym("i64"), sym("sl"), 0, vec![sym("or"), vec![sym("shl"), sym("gen"), 8], 1]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73752]],
                                        0,
                                        vec![
                                            sym("+"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73752]], 0],
                                            1
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("or"), vec![sym("shl"), sym("gen"), 12], sym("sidx")]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread routines.
// local
fn xa_air_rt_pal_ext_bytes_revoke() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_eb_f_update",
            vec![
                vec![sym("reg"), sym("i64")],
                vec![sym("tc_oid"), sym("i64")],
                vec![sym("sidx"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("new_st"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("call-void"), "rt_lib_eb_lock", sym("reg")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rp"), sym("ptr"), vec![sym("i64->ptr"), sym("reg")]],
                    vec![sym("fptr"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 88]],
                    vec![sym("flen"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 96]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("flen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("fe"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("fptr"), vec![sym("*"), sym("i"), 48]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), sym("fe"), 0], sym("tc_oid")],
                                vec![sym("=="), vec![sym("load"), sym("i64"), sym("fe"), 8], sym("sidx")]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("op"), 0],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("fe"),
                                        40,
                                        vec![
                                            sym("or"),
                                            vec![sym("and"), vec![sym("load"), sym("i64"), sym("fe"), 40], 3],
                                            vec![sym("shl"), sym("new_st"), 2]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("op"), 1],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("vc"), sym("i64"), vec![sym("load"), sym("i64"), sym("fe"), 32]],
                                                vec![sym("last"), sym("i64"), vec![sym("-"), sym("flen"), 1]]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("rp"),
                                                48,
                                                vec![sym("-"), vec![sym("load"), sym("i64"), sym("rp"), 48], sym("vc")]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("<"), sym("i"), sym("last")],
                                                vec![
                                                    sym("memcpy"),
                                                    sym("fe"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("fptr"), vec![sym("*"), sym("last"), 48]]],
                                                    48
                                                ]
                                            ],
                                            vec![sym("store"), sym("i64"), sym("rp"), 96, sym("last")]
                                        ],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), sym("fe"), 0, 0],
                                            vec![sym("store"), sym("i64"), sym("fe"), 8, 0],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                sym("fe"),
                                                40,
                                                vec![sym("or"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("fe"), 40], 3], 12]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("break")]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ],
            vec![sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_lib_eb_revoke_slot",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("sidx"), sym("i64")],
                vec![sym("force_p"), sym("i64")],
                vec![sym("quar_p"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("tptr"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]], 0]
                    ],
                    vec![sym("sl_a"), sym("i64"), vec![sym("+"), sym("tptr"), vec![sym("shl"), sym("sidx"), 6]]],
                    vec![sym("sg"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sl_a")], 0]],
                    vec![sym("st"), sym("i64"), vec![sym("and"), sym("sg"), 255]],
                    vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("sg"), 8]],
                    vec![
                        sym("tc_oid"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73728]], 0]
                    ],
                    vec![sym("reg"), sym("i64"), vec![sym("call"), "rt_lib_eb_reg"]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("st"), 1],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("force_p"), 0],
                                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sl_a")], 24], 0]
                            ],
                            vec![sym("ret"), -11]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("sl_a")],
                            0,
                            vec![sym("or"), vec![sym("shl"), sym("gen"), 8], 2]
                        ],
                        vec![sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 0, 1]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("st"), 3], vec![sym("ret"), -12]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bptr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sl_a")], 8]],
                        vec![sym("mlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sl_a")], 16]],
                        vec![
                            sym("umode"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sl_a")], 40]
                        ],
                        vec![
                            sym("rc"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("umode"), 1],
                                vec![sym("call"), "rt_pal_munmap_raw", sym("bptr"), sym("mlen")],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("rc"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 1, 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("sl"), sym("ptr"), vec![sym("i64->ptr"), sym("sl_a")]]],
                                vec![sym("store"), sym("i64"), sym("sl"), 0, vec![sym("shl"), sym("gen"), 8]],
                                vec![sym("store"), sym("i64"), sym("sl"), 8, 0],
                                vec![sym("store"), sym("i64"), sym("sl"), 16, 0],
                                vec![sym("store"), sym("i64"), sym("sl"), 24, 0],
                                vec![sym("store"), sym("i64"), sym("sl"), 32, 0],
                                vec![sym("store"), sym("i64"), sym("sl"), 40, 0],
                                vec![sym("store"), sym("i64"), sym("sl"), 48, 0]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73752]],
                                0,
                                vec![
                                    sym("-"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73752]], 0],
                                    1
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("quar_p"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 2, 3],
                            vec![
                                sym("let"),
                                vec![vec![sym("sl"), sym("ptr"), vec![sym("i64->ptr"), sym("sl_a")]]],
                                vec![sym("store"), sym("i64"), sym("sl"), 0, vec![sym("shl"), sym("gen"), 8]],
                                vec![sym("store"), sym("i64"), sym("sl"), 8, 0],
                                vec![sym("store"), sym("i64"), sym("sl"), 16, 0],
                                vec![sym("store"), sym("i64"), sym("sl"), 24, 0],
                                vec![sym("store"), sym("i64"), sym("sl"), 32, 0],
                                vec![sym("store"), sym("i64"), sym("sl"), 40, 0],
                                vec![sym("store"), sym("i64"), sym("sl"), 48, 0]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73752]],
                                0,
                                vec![
                                    sym("-"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73752]], 0],
                                    1
                                ]
                            ],
                            vec![sym("ret"), -13]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("sl_a")],
                        0,
                        vec![sym("or"), vec![sym("shl"), sym("gen"), 8], 3]
                    ],
                    vec![sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 0, 2],
                    vec![sym("ret"), -13]
                ]
            ]
        ]
    ]
}

/// R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread public entrypoints.
// local
fn xa_air_rt_pal_ext_bytes_revoke_api() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_pin",
            vec![vec![sym("tok"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_lib_eb_peek_tc"]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("tc"), 0], vec![sym("<="), sym("tok"), 0]],
                    vec![sym("ret"), -12]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sidx"), sym("i64"), vec![sym("and"), sym("tok"), 4095]],
                        vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("tok"), 12]],
                        vec![
                            sym("tptr"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]], 0]
                        ],
                        vec![
                            sym("tcap"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73744]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("tptr"), 0], vec![sym("u>="), sym("sidx"), sym("tcap")]],
                        vec![sym("ret"), -12]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sl"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tptr"), vec![sym("shl"), sym("sidx"), 6]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), sym("sl"), 0],
                                vec![sym("or"), vec![sym("shl"), sym("gen"), 8], 1]
                            ],
                            vec![sym("ret"), -12]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("pc"), sym("i64"), vec![sym("load"), sym("i64"), sym("sl"), 24]]],
                            vec![sym("if"), vec![sym("=="), sym("pc"), -1], vec![sym("ret"), -5]],
                            vec![sym("store"), sym("i64"), sym("sl"), 24, vec![sym("+"), sym("pc"), 1]],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_unpin",
            vec![vec![sym("tok"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_lib_eb_peek_tc"]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("tc"), 0], vec![sym("<="), sym("tok"), 0]],
                    vec![sym("ret"), -12]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sidx"), sym("i64"), vec![sym("and"), sym("tok"), 4095]],
                        vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("tok"), 12]],
                        vec![
                            sym("tptr"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]], 0]
                        ],
                        vec![
                            sym("tcap"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73744]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("tptr"), 0], vec![sym("u>="), sym("sidx"), sym("tcap")]],
                        vec![sym("ret"), -12]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sl"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tptr"), vec![sym("shl"), sym("sidx"), 6]]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), sym("sl"), 0],
                                vec![sym("or"), vec![sym("shl"), sym("gen"), 8], 1]
                            ],
                            vec![sym("ret"), -12]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("pc"), sym("i64"), vec![sym("load"), sym("i64"), sym("sl"), 24]]],
                            vec![sym("if"), vec![sym("=="), sym("pc"), 0], vec![sym("ret"), -5]],
                            vec![sym("store"), sym("i64"), sym("sl"), 24, vec![sym("-"), sym("pc"), 1]],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_revoke",
            vec![vec![sym("tok"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_lib_eb_peek_tc"]]],
                vec![sym("if"), vec![sym("<"), sym("tc"), 0], vec![sym("ret"), -1]],
                vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret"), -12]],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70040]], 0],
                        0
                    ],
                    vec![sym("ret"), -10]
                ],
                vec![sym("if"), vec![sym("<="), sym("tok"), 0], vec![sym("ret"), -12]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sidx"), sym("i64"), vec![sym("and"), sym("tok"), 4095]],
                        vec![sym("gen"), sym("i64"), vec![sym("shr"), sym("tok"), 12]],
                        vec![
                            sym("tptr"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]], 0]
                        ],
                        vec![
                            sym("tcap"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73744]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("tptr"), 0], vec![sym("u>="), sym("sidx"), sym("tcap")]],
                        vec![sym("ret"), -12]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("sg"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tptr"), vec![sym("shl"), sym("sidx"), 6]]],
                                    0
                                ]
                            ],
                            vec![sym("st"), sym("i64"), vec![sym("and"), sym("sg"), 255]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("shr"), sym("sg"), 8], sym("gen")],
                                vec![sym("and"), vec![sym("!="), sym("st"), 1], vec![sym("!="), sym("st"), 3]]
                            ],
                            vec![sym("ret"), -12]
                        ],
                        vec![sym("tailcall"), "rt_lib_eb_revoke_slot", sym("tc"), sym("sidx"), 0, 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_force_revoke_tag",
            vec![vec![sym("owner_tag"), sym("i64")], vec![sym("flags_raw"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("flags"), sym("i64"), vec![sym("and"), sym("flags_raw"), 4294967295]]],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("flags"), 0], vec![sym("!="), sym("flags"), 1]],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_lib_eb_peek_tc"]]],
                    vec![sym("if"), vec![sym("<"), sym("tc"), 0], vec![sym("ret"), -1]],
                    vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70040]], 0],
                            0
                        ],
                        vec![sym("ret"), -10]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("tptr"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]], 0]
                            ],
                            vec![
                                sym("tcap"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73744]], 0]
                            ],
                            vec![sym("i"), sym("i64"), 0],
                            vec![sym("res"), sym("i64"), 0]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("tptr"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("tcap")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("sl"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tptr"), vec![sym("shl"), sym("i"), 6]]]
                                    ],
                                    vec![sym("st"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("sl"), 0], 255]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("or"), vec![sym("=="), sym("st"), 1], vec![sym("=="), sym("st"), 3]],
                                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("sl"), 32], sym("owner_tag")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("call"), "rt_lib_eb_revoke_slot", sym("tc"), sym("i"), 1, sym("flags")], 0],
                                        vec![sym("set!"), sym("res"), -13]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_ext_bytes_force_revoke_thread",
            vec![vec![sym("flags_raw"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("flags"), sym("i64"), vec![sym("and"), sym("flags_raw"), 4294967295]]],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("flags"), 0], vec![sym("!="), sym("flags"), 1]],
                    vec![sym("ret"), -1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_lib_eb_peek_tc"]]],
                    vec![sym("if"), vec![sym("<"), sym("tc"), 0], vec![sym("ret"), -1]],
                    vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70040]], 0],
                            0
                        ],
                        vec![sym("ret"), -10]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("tptr"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73736]], 0]
                            ],
                            vec![
                                sym("tcap"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 73744]], 0]
                            ],
                            vec![sym("i"), sym("i64"), 0],
                            vec![sym("res"), sym("i64"), 0]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("tptr"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("tcap")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("sl"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tptr"), vec![sym("shl"), sym("i"), 6]]]
                                    ],
                                    vec![sym("st"), sym("i64"), vec![sym("and"), vec![sym("load"), sym("i64"), sym("sl"), 0], 255]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("st"), 1], vec![sym("=="), sym("st"), 3]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("call"), "rt_lib_eb_revoke_slot", sym("tc"), sym("i"), 1, sym("flags")], 0],
                                        vec![sym("set!"), sym("res"), -13]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("ret"), sym("res")]
                    ]
                ]
            ]
        ]
    ]
}

/// No-TC page-safe SIMD c-str length and single-byte scan helpers for zero-copy export-c leaves.
// local
fn xa_air_rt_pal_lib_cstr_len_byte() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_cstr_len",
            vec![vec![sym("p"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("if"), vec![sym("=="), sym("p"), 0], vec![sym("ret"), -1]],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("aligned"), sym("i64"), vec![sym("and"), sym("p"), -16]],
                            vec![sym("off"), sym("i64"), vec![sym("and"), sym("p"), 15]],
                            vec![
                                sym("vz"),
                                vec![sym("vec"), sym("i8"), 16],
                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 0]
                            ],
                            vec![
                                sym("m0"),
                                sym("i64"),
                                vec![
                                    sym("shr"),
                                    vec![
                                        sym("vmask"),
                                        vec![
                                            sym("veq"),
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], vec![sym("i64->ptr"), sym("aligned")], 0],
                                            sym("vz")
                                        ]
                                    ],
                                    sym("off")
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("m0"), 0], vec![sym("ret"), vec![sym("ctz"), sym("m0")]]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("n"), sym("i64"), vec![sym("-"), 16, sym("off")]],
                                vec![
                                    sym("m1"),
                                    sym("i64"),
                                    vec![
                                        sym("vmask"),
                                        vec![
                                            sym("veq"),
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], vec![sym("i64->ptr"), sym("aligned")], 16],
                                            sym("vz")
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("m1"), 0],
                                vec![sym("ret"), vec![sym("+"), sym("n"), vec![sym("ctz"), sym("m1")]]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("q"), sym("i64"), vec![sym("+"), sym("aligned"), 32]]],
                                vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 16]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("and"), sym("q"), 16], 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("m2"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("vmask"),
                                                        vec![
                                                            sym("veq"),
                                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], vec![sym("i64->ptr"), sym("q")], 0],
                                                            sym("vz")
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("m2"), 0],
                                                vec![sym("ret"), vec![sym("+"), sym("n"), vec![sym("ctz"), sym("m2")]]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("q"), vec![sym("+"), sym("q"), 16]],
                                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 16]]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("n"), 16777216],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("v0"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![
                                                    sym("veq"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], vec![sym("i64->ptr"), sym("q")], 0],
                                                    sym("vz")
                                                ]
                                            ],
                                            vec![
                                                sym("v1"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![
                                                    sym("veq"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], vec![sym("i64->ptr"), sym("q")], 16],
                                                    sym("vz")
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("vmask"), vec![sym("vor"), sym("v0"), sym("v1")]], 0],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("ma"), sym("i64"), vec![sym("vmask"), sym("v0")]],
                                                    vec![
                                                        sym("res"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), sym("ma"), 0],
                                                            vec![sym("+"), sym("n"), vec![sym("ctz"), sym("ma")]],
                                                            vec![sym("+"), vec![sym("+"), sym("n"), 16], vec![sym("ctz"), vec![sym("vmask"), sym("v1")]]]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("ret"), vec![sym("if"), vec![sym("<"), sym("res"), 16777216], sym("res"), -1]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("q"), vec![sym("+"), sym("q"), 32]],
                                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 32]]
                                ],
                                vec![sym("ret"), -1]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("n"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("n"), 16777216],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("n")]], 0]
                                    ],
                                    0
                                ],
                                vec![sym("ret"), sym("n")]
                            ],
                            vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                        ],
                        vec![sym("ret"), -1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_cstr_find_byte_raw",
            vec![
                vec![sym("sp"), sym("ptr")],
                vec![sym("pos"), sym("i64")],
                vec![sym("slen"), sym("i64")],
                vec![sym("target"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("impl"),
                vec![
                    sym("x86-64"),
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("vt"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], sym("target")]
                                ],
                                vec![
                                    sym("m0"),
                                    sym("i64"),
                                    vec![
                                        sym("vmask"),
                                        vec![
                                            sym("veq"),
                                            vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")],
                                            sym("vt")
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("m0"), 0],
                                vec![
                                    sym("ret"),
                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m0")]], 3]]
                                ]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]],
                            vec![
                                sym("while"),
                                vec![sym("<="), vec![sym("+"), sym("pos"), 32], sym("slen")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("v0"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![
                                                sym("veq"),
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")],
                                                sym("vt")
                                            ]
                                        ],
                                        vec![
                                            sym("v1"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![
                                                sym("veq"),
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), vec![sym("+"), sym("pos"), 16]],
                                                sym("vt")
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("vmask"), vec![sym("vor"), sym("v0"), sym("v1")]], 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("ma"), sym("i64"), vec![sym("vmask"), sym("v0")]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("ma"), 0],
                                                vec![
                                                    sym("ret"),
                                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("ma")]], 3]]
                                                ],
                                                vec![
                                                    sym("ret"),
                                                    vec![
                                                        sym("fix-word"),
                                                        vec![
                                                            sym("shl"),
                                                            vec![sym("+"), vec![sym("+"), sym("pos"), 16], vec![sym("ctz"), vec![sym("vmask"), sym("v1")]]],
                                                            3
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 32]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("m1"),
                                            sym("i64"),
                                            vec![
                                                sym("vmask"),
                                                vec![
                                                    sym("veq"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")],
                                                    sym("vt")
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("m1"), 0],
                                        vec![
                                            sym("ret"),
                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m1")]], 3]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("pos"), sym("slen")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("tpos"), sym("i64"), vec![sym("-"), sym("slen"), 16]],
                                        vec![
                                            sym("mt"),
                                            sym("i64"),
                                            vec![
                                                sym("shr"),
                                                vec![
                                                    sym("vmask"),
                                                    vec![
                                                        sym("veq"),
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("tpos")],
                                                        sym("vt")
                                                    ]
                                                ],
                                                vec![sym("-"), sym("pos"), sym("tpos")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("mt"), 0],
                                        vec![
                                            sym("ret"),
                                            vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("mt")]], 3]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("slen"), 16],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tpos"), sym("i64"), vec![sym("-"), sym("slen"), 16]],
                                vec![
                                    sym("vt"),
                                    vec![sym("vec"), sym("i8"), 16],
                                    vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], sym("target")]
                                ],
                                vec![
                                    sym("mt"),
                                    sym("i64"),
                                    vec![
                                        sym("shr"),
                                        vec![
                                            sym("vmask"),
                                            vec![
                                                sym("veq"),
                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("tpos")],
                                                sym("vt")
                                            ]
                                        ],
                                        vec![sym("-"), sym("pos"), sym("tpos")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("mt"), 0],
                                vec![
                                    sym("ret"),
                                    vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("mt")]], 3]]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), -8]]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("pos"), sym("slen")],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                sym("target")
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), -8]]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("pos"), sym("slen")],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                                sym("target")
                            ],
                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), -8]]
                ]
            ]
        ]
    ]
}

/// No-TC zero-copy string-find and string-eq-at helpers accepting borrowed c-str descriptors or static strings.
// local
fn xa_air_rt_pal_lib_cstr_find() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_cstr_find_multi",
            vec![
                vec![sym("hp"), sym("ptr")],
                vec![sym("hlen"), sym("i64")],
                vec![sym("np"), sym("ptr")],
                vec![sym("nlen"), sym("i64")],
                vec![sym("si"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("lim"), sym("i64"), vec![sym("-"), sym("hlen"), sym("nlen")]]],
                vec![sym("if"), vec![sym(">"), sym("si"), sym("lim")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("last"), sym("i64"), vec![sym("-"), sym("nlen"), 1]],
                        vec![
                            sym("c0"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), 0]]
                        ],
                        vec![
                            sym("cl"),
                            sym("i64"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i8"), sym("np"), vec![sym("-"), sym("nlen"), 1]]
                            ]
                        ]
                    ],
                    vec![
                        sym("impl"),
                        vec![
                            sym("x86-64"),
                            vec![
                                sym("if"),
                                vec![sym("<="), vec![sym("+"), sym("si"), 15], sym("lim")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("vc0"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], sym("c0")]
                                        ],
                                        vec![
                                            sym("vcl"),
                                            vec![sym("vec"), sym("i8"), 16],
                                            vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], sym("cl")]
                                        ]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<="), vec![sym("+"), sym("si"), 15], sym("lim")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("m"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("and"),
                                                        vec![
                                                            sym("vmask"),
                                                            vec![
                                                                sym("veq"),
                                                                vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("hp"), sym("si")],
                                                                sym("vc0")
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("vmask"),
                                                            vec![
                                                                sym("veq"),
                                                                vec![
                                                                    sym("vload"),
                                                                    vec![sym("vec"), sym("i8"), 16],
                                                                    sym("hp"),
                                                                    vec![sym("+"), sym("si"), sym("last")]
                                                                ],
                                                                sym("vcl")
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("!="), sym("m"), 0],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("cand"), sym("i64"), vec![sym("+"), sym("si"), vec![sym("ctz"), sym("m")]]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("nlen"), 2],
                                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("cand"), 3]]]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("ok"), sym("i64"), 1], vec![sym("k"), sym("i64"), 1]],
                                                        vec![
                                                            sym("while"),
                                                            vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("last")],
                                                            vec![
                                                                sym("if"),
                                                                vec![
                                                                    sym("!="),
                                                                    vec![sym("load"), sym("i64"), sym("hp"), vec![sym("+"), sym("cand"), sym("k")]],
                                                                    vec![sym("load"), sym("i64"), sym("np"), sym("k")]
                                                                ],
                                                                vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                                            ],
                                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), sym("ok"), 0],
                                                            vec![
                                                                sym("while"),
                                                                vec![sym("<"), sym("k"), sym("last")],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![
                                                                        sym("!="),
                                                                        vec![
                                                                            sym("zext"),
                                                                            sym("i64"),
                                                                            vec![sym("load"), sym("i8"), sym("hp"), vec![sym("+"), sym("cand"), sym("k")]]
                                                                        ],
                                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), sym("k")]]
                                                                    ],
                                                                    vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                                                ],
                                                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), sym("ok"), 0],
                                                            vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("cand"), 3]]]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("m"), vec![sym("and"), sym("m"), vec![sym("-"), sym("m"), 1]]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 16]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("portable"), vec![sym("progn")]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<="), sym("si"), sym("lim")],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("=="),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("hp"), sym("si")]],
                                    sym("c0")
                                ],
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), sym("hp"), vec![sym("+"), sym("si"), sym("last")]]
                                    ],
                                    sym("cl")
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("nlen"), 2],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("si"), 3]]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ok"), sym("i64"), 1], vec![sym("k"), sym("i64"), 1]],
                                    vec![
                                        sym("while"),
                                        vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("last")],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("load"), sym("i64"), sym("hp"), vec![sym("+"), sym("si"), sym("k")]],
                                                vec![sym("load"), sym("i64"), sym("np"), sym("k")]
                                            ],
                                            vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("ok"), 0],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), sym("last")],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("!="),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), sym("hp"), vec![sym("+"), sym("si"), sym("k")]]
                                                    ],
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), sym("k")]]
                                                ],
                                                vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("ok"), 0],
                                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("si"), 3]]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("si"), vec![sym("+"), sym("si"), 1]]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), -8]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_cstr_find",
            vec![vec![sym("hay"), sym("val")], vec![sym("needle"), sym("val")], vec![sym("start"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wh"), sym("i64"), vec![sym("val->i64"), sym("hay")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("needle")]],
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("start")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("or"), vec![sym("xor"), sym("wh"), 2], vec![sym("xor"), sym("wn"), 2]],
                                sym("ws")
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), 15]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("hlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wh")], 6]],
                        vec![sym("nlen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wn")], 6]],
                        vec![sym("si"), sym("i64"), vec![sym("sar"), sym("ws"), 3]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("si"), 0], vec![sym("set!"), sym("si"), 0]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("nlen"), 0],
                        vec![
                            sym("ret"),
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("si"), sym("hlen")],
                                vec![sym("i64->val"), -8],
                                vec![sym("fix-word"), vec![sym("shl"), sym("si"), 3]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("hh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wh")], -2]],
                            vec![sym("nh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wn")], -2]],
                            vec![
                                sym("hp"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("hh"), 0],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wh")], 14],
                                        vec![sym("+"), sym("wh"), 14]
                                    ]
                                ]
                            ],
                            vec![
                                sym("np"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("nh"), 0],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wn")], 14],
                                        vec![sym("+"), sym("wn"), 14]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("nlen"), 1],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("si"), sym("hlen")],
                                    vec![sym("ret"), vec![sym("i64->val"), -8]]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_lib_cstr_find_byte_raw",
                                    sym("hp"),
                                    sym("si"),
                                    sym("hlen"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("np"), 0]]
                                ]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_lib_cstr_find_multi",
                            sym("hp"),
                            sym("hlen"),
                            sym("np"),
                            sym("nlen"),
                            sym("si")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_cstr_eq_at",
            vec![vec![sym("s"), sym("val")], vec![sym("idx"), sym("val")], vec![sym("sub"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wsub"), sym("i64"), vec![sym("val->i64"), sym("sub")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("or"), vec![sym("xor"), sym("ws"), 2], vec![sym("xor"), sym("wsub"), 2]],
                                sym("wi")
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), 15]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wsub")], 6]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("<"), sym("slen"), sym("n")],
                            vec![sym("u>"), sym("i"), vec![sym("-"), sym("slen"), sym("n")]]
                        ],
                        vec![sym("ret"), vec![None]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("tv"),
                                sym("val"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_val_t"]], 0]
                            ],
                            vec![sym("sh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], -2]],
                            vec![sym("bh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wsub")], -2]],
                            vec![
                                sym("a"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("sh"), 0],
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 14],
                                            vec![sym("+"), sym("ws"), 14]
                                        ],
                                        sym("i")
                                    ]
                                ]
                            ],
                            vec![
                                sym("b"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("bh"), 0],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wsub")], 14],
                                        vec![sym("+"), sym("wsub"), 14]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("n"), 16],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("n"), 8],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("select"),
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("or"),
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("load"), sym("i64"), sym("a"), 0],
                                                        vec![sym("load"), sym("i64"), sym("b"), 0]
                                                    ],
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("load"), sym("i64"), sym("a"), vec![sym("-"), sym("n"), 8]],
                                                        vec![sym("load"), sym("i64"), sym("b"), vec![sym("-"), sym("n"), 8]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            sym("tv"),
                                            vec![None]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("n"), 4],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("select"),
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("or"),
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("a"), 0]],
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("b"), 0]]
                                                    ],
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("a"), vec![sym("-"), sym("n"), 4]]],
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("b"), vec![sym("-"), sym("n"), 4]]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            sym("tv"),
                                            vec![None]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("n"), 2],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("select"),
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("or"),
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("a"), 0]],
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("b"), 0]]
                                                    ],
                                                    vec![
                                                        sym("xor"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("a"), vec![sym("-"), sym("n"), 2]]],
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), sym("b"), vec![sym("-"), sym("n"), 2]]]
                                                    ]
                                                ],
                                                0
                                            ],
                                            sym("tv"),
                                            vec![None]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("n"), 1],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("select"),
                                            vec![
                                                sym("=="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("a"), 0]],
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("b"), 0]]
                                            ],
                                            sym("tv"),
                                            vec![None]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), sym("tv")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("k"), sym("i64"), 0]],
                            vec![
                                sym("impl"),
                                vec![
                                    sym("x86-64"),
                                    vec![
                                        sym("while"),
                                        vec![sym("<="), vec![sym("+"), sym("k"), 16], sym("n")],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![
                                                    sym("vmask"),
                                                    vec![
                                                        sym("veq"),
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), sym("k")],
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), sym("k")]
                                                    ]
                                                ],
                                                65535
                                            ],
                                            vec![sym("ret"), vec![None]]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 16]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("vmask"),
                                                vec![
                                                    sym("veq"),
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("a"), vec![sym("-"), sym("n"), 16]],
                                                    vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("b"), vec![sym("-"), sym("n"), 16]]
                                                ]
                                            ],
                                            65535
                                        ],
                                        vec![sym("ret"), vec![None]]
                                    ],
                                    vec![sym("ret"), sym("tv")]
                                ],
                                vec![
                                    sym("portable"),
                                    vec![
                                        sym("while"),
                                        vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("n")],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("load"), sym("i64"), sym("a"), sym("k")],
                                                vec![sym("load"), sym("i64"), sym("b"), sym("k")]
                                            ],
                                            vec![sym("ret"), vec![None]]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("k"), sym("n")],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("!="),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("a"), sym("k")]],
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("b"), sym("k")]]
                                            ],
                                            vec![sym("ret"), vec![None]]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                    ],
                                    vec![sym("ret"), sym("tv")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// No-TC zero-copy byte/whitespace/JSON/HTML scanner helpers for c-str export-c leaves.
// local
fn xa_air_rt_pal_lib_cstr_scan() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_lib_cstr_find_byte",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")], vec![sym("byte_v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wstart"), sym("i64"), vec![sym("val->i64"), sym("start")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("byte_v")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("xor"), sym("ws"), 2], vec![sym("or"), sym("wstart"), sym("wb")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), 15]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wstart"), 3]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("pos"), 0], vec![sym("ret"), vec![sym("i64->val"), 15]]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("pos"), sym("slen")],
                        vec![sym("ret"), vec![sym("i64->val"), -8]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], -2]],
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("sh"), 0],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 14],
                                        vec![sym("+"), sym("ws"), 14]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_lib_cstr_find_byte_raw",
                            sym("sp"),
                            sym("pos"),
                            sym("slen"),
                            vec![sym("and"), vec![sym("sar"), sym("wb"), 3], 255]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_cstr_find_byte_in",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("start"), sym("val")],
                vec![sym("end"), sym("val")],
                vec![sym("ch"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("a"), sym("i64"), vec![sym("val->i64"), sym("start")]],
                    vec![sym("b"), sym("i64"), vec![sym("val->i64"), sym("end")]],
                    vec![sym("wch"), sym("i64"), vec![sym("val->i64"), sym("ch")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![
                                sym("or"),
                                vec![sym("or"), vec![sym("xor"), sym("ws"), 2], sym("a")],
                                vec![sym("or"), sym("b"), sym("wch")]
                            ],
                            7
                        ],
                        0
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), 15]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                        vec![sym("lo"), sym("i64"), vec![sym("sar"), sym("a"), 3]],
                        vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("b"), 3]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("hi"), 0], vec![sym("set!"), sym("hi"), 0]],
                    vec![sym("if"), vec![sym(">"), sym("hi"), sym("n")], vec![sym("set!"), sym("hi"), sym("n")]],
                    vec![sym("if"), vec![sym("<"), sym("lo"), 0], vec![sym("set!"), sym("lo"), 0]],
                    vec![sym("if"), vec![sym(">"), sym("lo"), sym("hi")], vec![sym("set!"), sym("lo"), sym("hi")]],
                    vec![sym("if"), vec![sym("=="), sym("lo"), sym("hi")], vec![sym("ret"), vec![sym("i64->val"), -8]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], -2]],
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("sh"), 0],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 14],
                                        vec![sym("+"), sym("ws"), 14]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_lib_cstr_find_byte_raw",
                            sym("sp"),
                            sym("lo"),
                            sym("hi"),
                            vec![sym("and"), vec![sym("sar"), sym("wch"), 3], 255]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_cstr_skip_ws",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wstart"), sym("i64"), vec![sym("val->i64"), sym("start")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("or"), vec![sym("xor"), sym("ws"), 2], sym("wstart")], 7],
                        0
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), 15]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wstart"), 3]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("pos"), 0], vec![sym("ret"), vec![sym("i64->val"), 15]]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("pos"), sym("slen")],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], -2]],
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("sh"), 0],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 14],
                                        vec![sym("+"), sym("ws"), 14]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("pos"), sym("slen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("c"), 32],
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("c"), 9],
                                            vec![sym("and"), vec![sym("!="), sym("c"), 10], vec![sym("!="), sym("c"), 13]]
                                        ]
                                    ],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                ]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("slen"), 3]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_cstr_find_json_special",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")], vec![sym("end"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("a"), sym("i64"), vec![sym("val->i64"), sym("start")]],
                    vec![sym("b"), sym("i64"), vec![sym("val->i64"), sym("end")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("xor"), sym("ws"), 2], vec![sym("or"), sym("a"), sym("b")]],
                            7
                        ],
                        0
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), 15]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]],
                        vec![sym("lo"), sym("i64"), vec![sym("sar"), sym("a"), 3]],
                        vec![sym("hi"), sym("i64"), vec![sym("sar"), sym("b"), 3]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("hi"), 0], vec![sym("set!"), sym("hi"), 0]],
                    vec![sym("if"), vec![sym(">"), sym("hi"), sym("n")], vec![sym("set!"), sym("hi"), sym("n")]],
                    vec![sym("if"), vec![sym("<"), sym("lo"), 0], vec![sym("set!"), sym("lo"), 0]],
                    vec![sym("if"), vec![sym(">"), sym("lo"), sym("hi")], vec![sym("set!"), sym("lo"), sym("hi")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("lo"), sym("hi")],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("hi"), 3]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], -2]],
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("sh"), 0],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 14],
                                        vec![sym("+"), sym("ws"), 14]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("impl"),
                            vec![
                                sym("x86-64"),
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("lo"), 16], sym("hi")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("v32"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 32]
                                            ],
                                            vec![
                                                sym("vq"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 34]
                                            ],
                                            vec![
                                                sym("vs"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 92]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<="), vec![sym("+"), sym("lo"), 16], sym("hi")],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("w"),
                                                        vec![sym("vec"), sym("i8"), 16],
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("lo")]
                                                    ],
                                                    vec![
                                                        sym("m"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("vmask"),
                                                            vec![
                                                                sym("vor"),
                                                                vec![sym("vgt"), sym("v32"), sym("w")],
                                                                vec![sym("vor"), vec![sym("veq"), sym("w"), sym("vq")], vec![sym("veq"), sym("w"), sym("vs")]]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("m"), 0],
                                                    vec![
                                                        sym("ret"),
                                                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("lo"), vec![sym("ctz"), sym("m")]], 3]]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("lo"), vec![sym("+"), sym("lo"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("portable"), vec![sym("progn")]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("lo"), sym("hi")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("lo")]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("<"), sym("c"), 32],
                                        vec![sym(">="), sym("c"), 128],
                                        vec![sym("=="), sym("c"), 34],
                                        vec![sym("=="), sym("c"), 92]
                                    ],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("lo"), 3]]]
                                ]
                            ],
                            vec![sym("set!"), sym("lo"), vec![sym("+"), sym("lo"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("hi"), 3]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_lib_cstr_find_html_special",
            vec![vec![sym("s"), sym("val")], vec![sym("start"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wstart"), sym("i64"), vec![sym("val->i64"), sym("start")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("or"), vec![sym("xor"), sym("ws"), 2], sym("wstart")], 7],
                        0
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), 15]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("pos"), sym("i64"), vec![sym("sar"), sym("wstart"), 3]],
                        vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 6]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("pos"), 0], vec![sym("set!"), sym("pos"), 0]],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("pos"), sym("slen")],
                        vec![sym("ret"), vec![sym("i64->val"), -8]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sh"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], -2]],
                            vec![
                                sym("sp"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("sh"), 0],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ws")], 14],
                                        vec![sym("+"), sym("ws"), 14]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("impl"),
                            vec![
                                sym("x86-64"),
                                vec![
                                    sym("if"),
                                    vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("k34"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 34]
                                            ],
                                            vec![
                                                sym("k1"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 1]
                                            ],
                                            vec![
                                                sym("k39"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 39]
                                            ],
                                            vec![
                                                sym("k2"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 2]
                                            ],
                                            vec![
                                                sym("k62"),
                                                vec![sym("vec"), sym("i8"), 16],
                                                vec![sym("vbcast"), vec![sym("vec"), sym("i8"), 16], 62]
                                            ]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("slen")],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("v"),
                                                        vec![sym("vec"), sym("i8"), 16],
                                                        vec![sym("vload"), vec![sym("vec"), sym("i8"), 16], sym("sp"), sym("pos")]
                                                    ],
                                                    vec![
                                                        sym("m"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("vmask"),
                                                            vec![
                                                                sym("vor"),
                                                                vec![sym("veq"), sym("v"), sym("k34")],
                                                                vec![
                                                                    sym("vor"),
                                                                    vec![sym("veq"), vec![sym("vor"), sym("v"), sym("k1")], sym("k39")],
                                                                    vec![sym("veq"), vec![sym("vor"), sym("v"), sym("k2")], sym("k62")]
                                                                ]
                                                            ]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("m"), 0],
                                                    vec![
                                                        sym("ret"),
                                                        vec![sym("fix-word"), vec![sym("shl"), vec![sym("+"), sym("pos"), vec![sym("ctz"), sym("m")]], 3]]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("portable"), vec![sym("progn")]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("pos"), sym("slen")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("pos")]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("c"), 34],
                                        vec![sym("=="), vec![sym("or"), sym("c"), 1], 39],
                                        vec![sym("=="), vec![sym("or"), sym("c"), 2], 62]
                                    ],
                                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("pos"), 3]]]
                                ]
                            ],
                            vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 1]]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), -8]]
                    ]
                ]
            ]
        ]
    ]
}

/// Return linearizable --lib lifecycle routines (rt_lib_lifecycle_lock, init, attach, detach, shutdown, last_error).
pub fn xa_air_rt_pal_lib_routines() -> Val {
    let __th_1 = xa_air_rt_pal_lib_shutdown_and_error();
    let __th_2 = xa_append_fast(xa_air_rt_pal_lib_cstr_scan(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_pal_lib_cstr_find(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_pal_lib_cstr_len_byte(), __th_3);
    let __th_5 = xa_append_fast(xa_air_rt_pal_ext_bytes_revoke_api(), __th_4);
    let __th_6 = xa_append_fast(xa_air_rt_pal_ext_bytes_revoke(), __th_5);
    let __th_7 = xa_append_fast(xa_air_rt_pal_ext_bytes_reg(), __th_6);
    let __th_8 = xa_append_fast(xa_air_rt_pal_ext_bytes_va_rel(), __th_7);
    let __th_9 = xa_append_fast(xa_air_rt_pal_ext_bytes_va(), __th_8);
    let __th_10 = xa_append_fast(xa_air_rt_pal_ext_bytes_core(), __th_9);
    let __th_11 = xa_append_fast(xa_air_rt_pal_ffi_handles_ctl(), __th_10);
    let __th_12 = xa_append_fast(xa_air_rt_pal_ffi_handles_rw(), __th_11);
    let __th_13 = xa_append_fast(xa_air_rt_pal_lib_stop_threads(), __th_12);
    let __th_14 = xa_append_fast(xa_air_rt_pal_lib_stop_pool(), __th_13);
    let __th_15 = xa_append_fast(xa_air_rt_pal_lib_reap_and_free(), __th_14);
    let __th_16 = xa_append_fast(xa_air_rt_pal_lib_wake_and_evict(), __th_15);
    let __th_17 = xa_append_fast(xa_air_rt_pal_lib_detach_and_stop_check(), __th_16);
    let __th_18 = xa_append_fast(xa_air_rt_pal_lib_init_and_attach(), __th_17);
    let __th_19 = xa_append_fast(xa_air_rt_pal_lib_init_and_rollback(), __th_18);
    let __th_20 = xa_append_fast(xa_air_rt_pal_lib_thread_contexts(), __th_19);
    let __th_21 = xa_append_fast(xa_air_rt_pal_lib_messages_and_actors(), __th_20);
    xa_append_fast(xa_air_rt_pal_lib_lifecycle_state(), __th_21)
}

/// Provide fd I/O and normalize path and fd stat results.
// local
fn xa_air_rt_pal_fs_file_io() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_open",
            vec![
                vec![sym("path"), sym("i64")],
                vec![sym("pal_flags"), sym("i64")],
                vec![sym("mode"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("os_fl"), sym("i64"), vec![sym("call"), "rt_pal_map_open_flags", sym("pal_flags")]]],
                vec![
                    sym("impl"),
                    vec![
                        sym("apple"),
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("fd"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![sym("call-ext-raw"), "open", 2, sym("path"), sym("os_fl"), sym("mode")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("fd"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                            vec![sym("ret"), sym("fd")]
                        ]
                    ],
                    vec![
                        sym("portable"),
                        vec![sym("ret"), vec![sym("sys"), sym("openat"), -100, sym("path"), sym("os_fl"), sym("mode")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_close",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "close", 0, sym("fd")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("close"), sym("fd")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_read",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), vec![sym("call-ext-raw"), "read", 0, sym("fd"), sym("buf"), sym("n")]]],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), sym("rc")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("read"), sym("fd"), sym("buf"), sym("n")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_write",
            vec![vec![sym("fd"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("rc"), sym("i64"), vec![sym("call-ext-raw"), "write", 0, sym("fd"), sym("buf"), sym("n")]]],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), sym("rc")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("write"), sym("fd"), sym("buf"), sym("n")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_stat",
            vec![
                vec![sym("path"), sym("i64")],
                vec![sym("nofollow"), sym("i64")],
                vec![sym("out_i"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sb_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 160]]],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("nofollow"), 0],
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "lstat", 0, sym("path"), sym("sb_i")]]
                                    ],
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "stat", 0, sym("path"), sym("sb_i")]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("sbp"), sym("ptr"), vec![sym("i64->ptr"), sym("sb_i")]],
                                vec![sym("out"), sym("ptr"), vec![sym("i64->ptr"), sym("out_i")]],
                                vec![
                                    sym("sdev"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("sbp"), 0]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                0,
                                vec![sym("zext"), sym("i32"), vec![sym("load"), sym("i16"), sym("sbp"), 4]]
                            ],
                            vec![sym("store"), sym("i32"), sym("out"), 4, vec![sym("trunc"), sym("i32"), 0]],
                            vec![sym("store"), sym("i64"), sym("out"), 8, vec![sym("load"), sym("i64"), sym("sbp"), 96]],
                            vec![sym("store"), sym("i64"), sym("out"), 16, vec![sym("load"), sym("i64"), sym("sbp"), 48]],
                            vec![sym("store"), sym("i64"), sym("out"), 24, vec![sym("load"), sym("i64"), sym("sbp"), 56]],
                            vec![sym("store"), sym("i64"), sym("out"), 32, vec![sym("load"), sym("i64"), sym("sbp"), 8]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("out"),
                                40,
                                vec![
                                    sym("or"),
                                    vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("sdev"), 24], 255], 32],
                                    vec![sym("and"), sym("sdev"), 16777215]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 48]],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1s_stat_path", sym("path"), sym("nofollow"), sym("tmp")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("rc"), 0], vec![sym("ret"), sym("rc")]],
                        vec![
                            sym("let"),
                            vec![vec![sym("out"), sym("ptr"), vec![sym("i64->ptr"), sym("out_i")]]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                0,
                                vec![sym("trunc"), sym("i32"), vec![sym("load"), sym("i64"), sym("tmp"), 0]]
                            ],
                            vec![sym("store"), sym("i32"), sym("out"), 4, vec![sym("trunc"), sym("i32"), 0]],
                            vec![sym("store"), sym("i64"), sym("out"), 8, vec![sym("load"), sym("i64"), sym("tmp"), 8]],
                            vec![sym("store"), sym("i64"), sym("out"), 16, vec![sym("load"), sym("i64"), sym("tmp"), 16]],
                            vec![sym("store"), sym("i64"), sym("out"), 24, 0],
                            vec![sym("store"), sym("i64"), sym("out"), 32, vec![sym("load"), sym("i64"), sym("tmp"), 24]],
                            vec![sym("store"), sym("i64"), sym("out"), 40, vec![sym("load"), sym("i64"), sym("tmp"), 32]],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_fstat",
            vec![vec![sym("fd"), sym("i64")], vec![sym("out_i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sb_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 160]]],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "fstat", 0, sym("fd"), sym("sb_i")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("sbp"), sym("ptr"), vec![sym("i64->ptr"), sym("sb_i")]],
                                vec![sym("out"), sym("ptr"), vec![sym("i64->ptr"), sym("out_i")]],
                                vec![
                                    sym("sdev"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("sbp"), 0]]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                0,
                                vec![sym("zext"), sym("i32"), vec![sym("load"), sym("i16"), sym("sbp"), 4]]
                            ],
                            vec![sym("store"), sym("i32"), sym("out"), 4, vec![sym("trunc"), sym("i32"), 0]],
                            vec![sym("store"), sym("i64"), sym("out"), 8, vec![sym("load"), sym("i64"), sym("sbp"), 96]],
                            vec![sym("store"), sym("i64"), sym("out"), 16, vec![sym("load"), sym("i64"), sym("sbp"), 48]],
                            vec![sym("store"), sym("i64"), sym("out"), 24, vec![sym("load"), sym("i64"), sym("sbp"), 56]],
                            vec![sym("store"), sym("i64"), sym("out"), 32, vec![sym("load"), sym("i64"), sym("sbp"), 8]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("out"),
                                40,
                                vec![
                                    sym("or"),
                                    vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("sdev"), 24], 255], 32],
                                    vec![sym("and"), sym("sdev"), 16777215]
                                ]
                            ],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 48]],
                            vec![sym("rc"), sym("i64"), vec![sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("tmp")]]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("rc"), 0], vec![sym("ret"), sym("rc")]],
                        vec![
                            sym("let"),
                            vec![vec![sym("out"), sym("ptr"), vec![sym("i64->ptr"), sym("out_i")]]],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("out"),
                                0,
                                vec![sym("trunc"), sym("i32"), vec![sym("load"), sym("i64"), sym("tmp"), 0]]
                            ],
                            vec![sym("store"), sym("i32"), sym("out"), 4, vec![sym("trunc"), sym("i32"), 0]],
                            vec![sym("store"), sym("i64"), sym("out"), 8, vec![sym("load"), sym("i64"), sym("tmp"), 8]],
                            vec![sym("store"), sym("i64"), sym("out"), 16, vec![sym("load"), sym("i64"), sym("tmp"), 16]],
                            vec![sym("store"), sym("i64"), sym("out"), 24, 0],
                            vec![sym("store"), sym("i64"), sym("out"), 32, vec![sym("load"), sym("i64"), sym("tmp"), 24]],
                            vec![sym("store"), sym("i64"), sym("out"), 40, vec![sym("load"), sym("i64"), sym("tmp"), 32]],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Wrap path operations and descriptor flag changes in the PAL ABI.
// local
fn xa_air_rt_pal_fs_paths_and_flags() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_mkdir",
            vec![vec![sym("path"), sym("i64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "mkdir", 0, sym("path"), sym("mode")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("mkdirat"), -100, sym("path"), sym("mode")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_unlink",
            vec![vec![sym("path"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "unlink", 0, sym("path")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("unlinkat"), -100, sym("path"), 0]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_rename",
            vec![vec![sym("src"), sym("i64")], vec![sym("dst"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "rename", 0, sym("src"), sym("dst")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("renameat"), -100, sym("src"), -100, sym("dst")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_readlink",
            vec![vec![sym("path"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("buflen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![sym("call-ext-raw"), "readlink", 0, sym("path"), sym("buf"), sym("buflen")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), sym("rc")]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("readlinkat"), -100, sym("path"), sym("buf"), sym("buflen")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_getcwd",
            vec![vec![sym("buf"), sym("i64")], vec![sym("buflen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("i64"), vec![sym("call-ext-raw"), "getcwd", 0, sym("buf"), sym("buflen")]]],
                        vec![sym("if"), vec![sym("=="), sym("p"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![
                                    sym("and"),
                                    vec![sym("<"), sym("n"), sym("buflen")],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("n")]], 0]
                                        ],
                                        0
                                    ]
                                ],
                                vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                            ],
                            vec![sym("ret"), vec![sym("+"), sym("n"), 1]]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("getcwd"), sym("buf"), sym("buflen")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_chmod",
            vec![vec![sym("path"), sym("i64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "chmod", 0, sym("path"), sym("mode")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![sym("ret"), vec![sym("sys"), sym("fchmodat"), -100, sym("path"), sym("mode"), 0]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_fcntl_nonblock",
            vec![vec![sym("fd"), sym("i64")], vec![sym("on"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("fl"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "fcntl", 2, sym("fd"), 3]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("fl"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("nfl"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("on"), 0],
                                        vec![sym("or"), sym("fl"), 4],
                                        vec![sym("and"), sym("fl"), -5]
                                    ]
                                ],
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "fcntl", 2, sym("fd"), 4, sym("nfl")]]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let"),
                        vec![vec![sym("fl"), sym("i64"), vec![sym("sys"), sym("fcntl"), sym("fd"), 3, 0]]],
                        vec![sym("if"), vec![sym("<"), sym("fl"), 0], vec![sym("ret"), sym("fl")]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("nfl"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("on"), 0],
                                        vec![sym("or"), sym("fl"), 2048],
                                        vec![sym("and"), sym("fl"), -2049]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("sys"), sym("fcntl"), sym("fd"), 4, sym("nfl")]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_fcntl_cloexec",
            vec![vec![sym("fd"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "fcntl", 2, sym("fd"), 2, 1]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("fcntl"), sym("fd"), 2, 1]]]
            ]
        ]
    ]
}

/// Provide clocks, RNG, exit, pipes, and executable path lookup.
// local
fn xa_air_rt_pal_fs_process_basics() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_clock_ns",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ts_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "clock_gettime", 0, 6, sym("ts_i")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("let"),
                            vec![vec![sym("ts"), sym("ptr"), vec![sym("i64->ptr"), sym("ts_i")]]],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("+"),
                                    vec![sym("*"), vec![sym("load"), sym("i64"), sym("ts"), 0], 1000000000],
                                    vec![sym("load"), sym("i64"), sym("ts"), 8]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ts"), sym("ptr"), vec![sym("alloca"), 16]],
                            vec![
                                sym("_rc"),
                                sym("i64"),
                                vec![sym("sys"), sym("clock_gettime"), 1, vec![sym("ptr->i64"), sym("ts")]]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("+"),
                                vec![sym("*"), vec![sym("load"), sym("i64"), sym("ts"), 0], 1000000000],
                                vec![sym("load"), sym("i64"), sym("ts"), 8]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_nanosleep",
            vec![vec![sym("ns"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("ns"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ts_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 16]]],
                    vec![sym("ts"), sym("ptr"), vec![sym("i64->ptr"), sym("ts_i")]]
                ],
                vec![sym("store"), sym("i64"), sym("ts"), 0, vec![sym("sdiv"), sym("ns"), 1000000000]],
                vec![sym("store"), sym("i64"), sym("ts"), 8, vec![sym("srem"), sym("ns"), 1000000000]],
                vec![
                    sym("impl"),
                    vec![
                        sym("apple"),
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "nanosleep", 0, sym("ts_i"), 0]]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("nanosleep"), sym("ts_i"), 0]]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_getrandom",
            vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![sym("call-ext-raw-void"), "arc4random_buf", 0, sym("buf"), sym("n")],
                    vec![sym("ret"), sym("n")]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("getrandom"), sym("buf"), sym("n"), 0]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_exit",
            vec![vec![sym("code"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("call-ext-raw-void"), "_exit", 0, sym("code")]],
                vec![sym("portable"), vec![sym("sys-void"), sym("exit_group"), sym("code")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_pipe",
            vec![vec![sym("fds_ptr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "pipe", 0, sym("fds_ptr")]]
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("rc"), 0], vec![sym("tailcall"), "rt_pal_neg_errno"]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rfd"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("fds_ptr")], 0]
                                    ]
                                ],
                                vec![
                                    sym("wfd"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("fds_ptr")], 4]
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_pal_fcntl_cloexec", sym("rfd")],
                            vec![sym("call-void"), "rt_pal_fcntl_cloexec", sym("wfd")],
                            vec![sym("ret"), 0]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![sym("sys"), sym("pipe2"), sym("fds_ptr"), 524288]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_self_exe",
            vec![vec![sym("buf"), sym("i64")], vec![sym("buflen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("darwin"),
                    vec![
                        sym("let"),
                        vec![vec![sym("sz_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("sz_i")],
                            0,
                            vec![sym("trunc"), sym("i32"), sym("buflen")]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![sym("call-ext-raw"), "_NSGetExecutablePath", 0, sym("buf"), sym("sz_i")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("rc"), 0], vec![sym("ret"), -34]],
                            vec![
                                sym("let"),
                                vec![vec![sym("n"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("and"),
                                        vec![sym("<"), sym("n"), sym("buflen")],
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("n")]], 0]
                                            ],
                                            0
                                        ]
                                    ],
                                    vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                                ],
                                vec![sym("ret"), sym("n")]
                            ]
                        ]
                    ]
                ],
                vec![sym("ios"), vec![sym("ret"), -38]],
                vec![sym("ios-sim"), vec![sym("ret"), -38]],
                vec![sym("portable"), vec![sym("ret"), -38]]
            ]
        ]
    ]
}

/// Enumerate directory entries through the native filesystem ABI.
// local
fn xa_air_rt_pal_fs_directory_list() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_dir_list",
            vec![vec![sym("path_cstr"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("apple"),
                    vec![
                        sym("let"),
                        vec![vec![sym("dirp"), sym("i64"), vec![sym("call-ext-raw"), "opendir", 0, sym("path_cstr")]]],
                        vec![sym("if"), vec![sym("=="), sym("dirp"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("buf"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 65536, 3, 34, -1, 0]],
                                vec![sym("cap"), sym("i64"), 65536],
                                vec![sym("used"), sym("i64"), 0],
                                vec![sym("oom"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("buf"), 0], vec![sym("u>"), sym("buf"), -4096]],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-ext-raw-void"), "closedir", 0, sym("dirp")],
                                    vec![sym("call-void"), "rt_gc_oom"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("=="), 1, 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ent"), sym("i64"), vec![sym("call-ext-raw"), "readdir", 0, sym("dirp")]]],
                                    vec![sym("if"), vec![sym("=="), sym("ent"), 0], vec![sym("break")]],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("namlen"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("ent")], 18]]
                                            ],
                                            vec![sym("name_p"), sym("i64"), vec![sym("+"), sym("ent"), 21]],
                                            vec![sym("skip"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("namlen"), 1],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("=="),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("name_p")], 0]],
                                                    46
                                                ],
                                                vec![sym("set!"), sym("skip"), 1]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("namlen"), 2],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("name_p")], 0]],
                                                        46
                                                    ],
                                                    vec![
                                                        sym("=="),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("name_p")], 1]],
                                                        46
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("skip"), 1]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("skip"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("u>"), vec![sym("+"), vec![sym("+"), sym("used"), sym("namlen")], 2], sym("cap")],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("nb"),
                                                                sym("i64"),
                                                                vec![sym("sys"), sym("mmap"), 0, vec![sym("shl"), sym("cap"), 1], 3, 34, -1, 0]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("or"), vec![sym("<="), sym("nb"), 0], vec![sym("u>"), sym("nb"), -4096]],
                                                            vec![sym("progn"), vec![sym("set!"), sym("oom"), 1], vec![sym("break")]]
                                                        ],
                                                        vec![
                                                            sym("memcpy"),
                                                            vec![sym("i64->ptr"), sym("nb")],
                                                            vec![sym("i64->ptr"), sym("buf")],
                                                            sym("used")
                                                        ],
                                                        vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                                        vec![sym("set!"), sym("buf"), sym("nb")],
                                                        vec![sym("set!"), sym("cap"), vec![sym("shl"), sym("cap"), 1]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i16"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("used")]],
                                                    0,
                                                    vec![sym("trunc"), sym("i16"), sym("namlen")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym(">"), sym("namlen"), 0],
                                                    vec![
                                                        sym("memcpy"),
                                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("buf"), sym("used")], 2]],
                                                        vec![sym("i64->ptr"), sym("name_p")],
                                                        sym("namlen")
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("used"), vec![sym("+"), vec![sym("+"), sym("used"), sym("namlen")], 2]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("call-ext-raw-void"), "closedir", 0, sym("dirp")],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("oom"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                    vec![sym("call-void"), "rt_gc_oom"],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                                    vec![sym("acc"), sym("val"), vec![None]],
                                    vec![sym("off"), sym("i64"), 0]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, sym("buf")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, sym("cap")],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("off"), sym("used")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("nl"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("off")]], 0]
                                                ]
                                            ],
                                            vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("nl")]],
                                            vec![sym("dst"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">"), sym("nl"), 0],
                                            vec![
                                                sym("memcpy"),
                                                vec![sym("i64->ptr"), sym("dst")],
                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("buf"), sym("off")], 2]],
                                                sym("nl")
                                            ]
                                        ],
                                        vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_b_cons", sym("s"), sym("acc")]],
                                        vec![sym("set!"), sym("off"), vec![sym("+"), vec![sym("+"), sym("off"), sym("nl")], 2]]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 88]], 0, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 312]], 0, 0],
                                vec![sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                                vec![sym("ret"), sym("acc")]
                            ]
                        ]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), vec![None]]]
            ]
        ]
    ]
}

/// Provide process spawning and PATH-based executable lookup.
// local
fn xa_air_rt_pal_fs_spawn() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_pal_posix_spawn",
            vec![
                vec![sym("pid_out"), sym("i64")],
                vec![sym("path"), sym("i64")],
                vec![sym("file_actions"), sym("i64")],
                vec![sym("attrp"), sym("i64")],
                vec![sym("argv"), sym("i64")],
                vec![sym("envp"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("darwin"),
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![
                                            sym("call-ext-raw"),
                                            "posix_spawn",
                                            0,
                                            sym("pid_out"),
                                            sym("path"),
                                            sym("file_actions"),
                                            sym("attrp"),
                                            sym("argv"),
                                            sym("envp")
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rc"), 0],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc")]]]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![sym("ios"), vec![sym("ret"), -38]],
                vec![sym("ios-sim"), vec![sym("ret"), -38]],
                vec![sym("portable"), vec![sym("ret"), -38]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_spawn_exec",
            vec![
                vec![sym("path"), sym("i64")],
                vec![sym("argv"), sym("i64")],
                vec![sym("envp"), sym("i64")],
                vec![sym("in_fd"), sym("i64")],
                vec![sym("out_fd"), sym("i64")],
                vec![sym("err_fd"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("darwin"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("attr_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![sym("fa_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![sym("sigset_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![sym("pid_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![
                                sym("rc1"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "posix_spawnattr_init", 0, sym("attr_i")]]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("rc1"), 0],
                            vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
                        ],
                        vec![sym("call-ext-raw-void"), "posix_spawnattr_setflags", 0, sym("attr_i"), 16388],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("sigset_i")],
                            0,
                            vec![sym("trunc"), sym("i32"), 16781312]
                        ],
                        vec![sym("call-ext-raw-void"), "posix_spawnattr_setsigdefault", 0, sym("attr_i"), sym("sigset_i")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("rc2"),
                                    sym("i64"),
                                    vec![
                                        sym("sext"),
                                        sym("i64"),
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![sym("call-ext-raw"), "posix_spawn_file_actions_init", 0, sym("fa_i")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("rc2"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-ext-raw-void"), "posix_spawnattr_destroy", 0, sym("attr_i")],
                                    vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">="), sym("in_fd"), 0], vec![sym("!="), sym("in_fd"), 0]],
                                vec![sym("call-ext-raw-void"), "posix_spawn_file_actions_adddup2", 0, sym("fa_i"), sym("in_fd"), 0],
                                vec![sym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0, sym("fa_i"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">="), sym("out_fd"), 0], vec![sym("!="), sym("out_fd"), 1]],
                                vec![sym("call-ext-raw-void"), "posix_spawn_file_actions_adddup2", 0, sym("fa_i"), sym("out_fd"), 1],
                                vec![sym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0, sym("fa_i"), 1]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">="), sym("err_fd"), 0], vec![sym("!="), sym("err_fd"), 2]],
                                vec![sym("call-ext-raw-void"), "posix_spawn_file_actions_adddup2", 0, sym("fa_i"), sym("err_fd"), 2],
                                vec![sym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0, sym("fa_i"), 2]
                            ],
                            vec![
                                sym("store"),
                                sym("i32"),
                                vec![sym("i64->ptr"), sym("pid_i")],
                                0,
                                vec![sym("trunc"), sym("i32"), 0]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc3"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![
                                                    sym("call-ext-raw"),
                                                    "posix_spawn",
                                                    0,
                                                    sym("pid_i"),
                                                    sym("path"),
                                                    sym("fa_i"),
                                                    sym("attr_i"),
                                                    sym("argv"),
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("envp"), 0],
                                                        sym("envp"),
                                                        vec![
                                                            sym("load"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), vec![sym("call-ext-raw"), "_NSGetEnviron", 0]],
                                                            0
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("call-ext-raw-void"), "posix_spawn_file_actions_destroy", 0, sym("fa_i")],
                                vec![sym("call-ext-raw-void"), "posix_spawnattr_destroy", 0, sym("attr_i")],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("rc3"), 0],
                                    vec![sym("ret"), vec![sym("-"), 0, vec![sym("call"), "rt_pal_map_os_errno", sym("rc3")]]]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("sext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("pid_i")], 0]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("ios"), vec![sym("ret"), -38]],
                vec![sym("ios-sim"), vec![sym("ret"), -38]],
                vec![sym("portable"), vec![sym("ret"), -38]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_pal_spawn_exec_search",
            vec![
                vec![sym("cmd"), sym("i64")],
                vec![sym("argv"), sym("i64")],
                vec![sym("envp"), sym("i64")],
                vec![sym("in_fd"), sym("i64")],
                vec![sym("out_fd"), sym("i64")],
                vec![sym("err_fd"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![
                    sym("darwin"),
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("clen"), sym("i64"), 0],
                            vec![sym("has_slash"), sym("i64"), 0],
                            vec![sym("pid"), sym("i64"), -2],
                            vec![sym("k"), sym("i64"), 0],
                            vec![sym("pbuf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]],
                            vec![sym("st_buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 160]]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("clen"), 4096],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cmd")], sym("clen")]
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("c"), 0], vec![sym("break")]],
                                vec![sym("if"), vec![sym("=="), sym("c"), 47], vec![sym("set!"), sym("has_slash"), 1]]
                            ],
                            vec![sym("set!"), sym("clen"), vec![sym("+"), sym("clen"), 1]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("clen"), 0], vec![sym("ret"), -2]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("has_slash"), 0],
                            vec![
                                sym("tailcall"),
                                "rt_pal_spawn_exec",
                                sym("cmd"),
                                sym("argv"),
                                sym("envp"),
                                sym("in_fd"),
                                sym("out_fd"),
                                sym("err_fd")
                            ]
                        ],
                        vec![sym("if"), vec![sym(">="), sym("clen"), 480], vec![sym("ret"), -36]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), 3],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("pv"),
                                        sym("val"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("k"), 0],
                                            vec![sym("data"), "rt_d_w1s_usrbin"],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("k"), 1],
                                                vec![sym("data"), "rt_d_w1s_bin"],
                                                vec![sym("data"), "rt_d_w1s_usrlocbin"]
                                            ]
                                        ]
                                    ],
                                    vec![sym("po"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("pv")], 2]],
                                    vec![sym("pl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("po")], 8]]
                                ],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("pbuf")],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("po"), 16]],
                                    sym("pl")
                                ],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("pbuf"), sym("pl")]],
                                    vec![sym("i64->ptr"), sym("cmd")],
                                    vec![sym("+"), sym("clen"), 1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![sym("trunc"), sym("i32"), vec![sym("call-ext-raw"), "stat", 0, sym("pbuf"), sym("st_buf")]]
                                        ],
                                        0
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("pid"),
                                            vec![
                                                sym("call"),
                                                "rt_pal_spawn_exec",
                                                sym("pbuf"),
                                                sym("argv"),
                                                sym("envp"),
                                                sym("in_fd"),
                                                sym("out_fd"),
                                                sym("err_fd")
                                            ]
                                        ],
                                        vec![sym("break")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("ret"), sym("pid")]
                    ]
                ],
                vec![sym("portable"), vec![sym("ret"), -38]]
            ]
        ]
    ]
}

/// Return PAL file, filesystem, time, RNG, and process routines.
pub fn xa_air_rt_pal_fs_routines() -> Val {
    let __th_1 = xa_air_rt_pal_fs_spawn();
    let __th_2 = xa_append_fast(xa_air_rt_pal_fs_directory_list(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_pal_fs_process_basics(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_pal_fs_paths_and_flags(), __th_3);
    xa_append_fast(xa_air_rt_pal_fs_file_io(), __th_4)
}

