// [Alien pure view (rust) | 28 fns, 0 structs | 0 effectful]

/// Part 1 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_spin_lock .. rt_w2p_tc_lock_clr (4 routines).
// local
fn xa_air_rt_w2p_lock_part_01() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_spin_lock",
            vec![vec![sym("lock_ptr"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), sym("lock_ptr")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0],
                    vec![sym("ret")]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("while"),
                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), sym("lp"), 0], 0],
                        vec![sym("spin-hint")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0],
                        vec![sym("ret")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_spin_unlock",
            vec![vec![sym("lock_ptr"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lock_ptr")], 0, 0]
        ],
        vec![
            sym("routine"),
            "rt_w2p_tc_lock_set",
            vec![vec![sym("bit"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("lp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 432]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("lp"),
                    0,
                    vec![sym("or"), vec![sym("load"), sym("i64"), sym("lp"), 0], sym("bit")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_tc_lock_clr",
            vec![vec![sym("bit"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("lp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 432]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("lp"),
                    0,
                    vec![sym("and"), vec![sym("load"), sym("i64"), sym("lp"), 0], vec![sym("xor"), -1, sym("bit")]]
                ]
            ]
        ]
    ]
}

/// Part 2 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_perm_alloc_try .. rt_perm_alloc (2 routines).
// local
fn xa_air_rt_w2p_lock_part_02() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_perm_alloc_try",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("u>"), sym("nbytes"), 536870912], vec![sym("ret"), 0]],
            vec![
                sym("let*"),
                vec![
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
                    vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                    vec![
                        sym("sb"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("sb"), 2], vec![sym("u<="), sym("sz"), 4096]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("tp"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69936]], 0]
                            ],
                            vec![
                                sym("te"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69944]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u<="), sym("tp"), sym("te")],
                                vec![sym("u<="), sym("sz"), vec![sym("-"), sym("te"), sym("tp")]]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69936]],
                                    0,
                                    vec![sym("+"), sym("tp"), sym("sz")]
                                ],
                                vec![sym("ret"), sym("tp")]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("laddr"), sym("i64"), vec![sym("sym-addr"), "rt_perm_lock"]],
                                vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), sym("laddr")]],
                                vec![sym("tlp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 432]]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0],
                                vec![sym("call-void"), "rt_spin_lock", sym("laddr")]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("tlp"),
                                0,
                                vec![sym("or"), vec![sym("load"), sym("i64"), sym("tlp"), 0], 1]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("pp_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_ptr"]]],
                                    vec![sym("pe_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_end"]]],
                                    vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp_addr"), 0]],
                                    vec![sym("pend"), sym("i64"), vec![sym("load"), sym("i64"), sym("pe_addr"), 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), vec![sym("+"), sym("p"), 32768], sym("pend")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 8388608, 3, 34, -1, 0]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    sym("tlp"),
                                                    0,
                                                    vec![sym("and"), vec![sym("load"), sym("i64"), sym("tlp"), 0], -2]
                                                ],
                                                vec![sym("store-rel"), sym("i64"), sym("lp"), 0, 0],
                                                vec![sym("ret"), 0]
                                            ]
                                        ],
                                        vec![
                                            sym("impl"),
                                            vec![
                                                sym("static"),
                                                vec![sym("set!"), sym("p"), sym("m")],
                                                vec![sym("set!"), sym("pend"), vec![sym("+"), sym("m"), 8388608]],
                                                vec![sym("store"), sym("i64"), sym("pe_addr"), 0, sym("pend")]
                                            ],
                                            vec![
                                                sym("portable"),
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("hp_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_chunk_head"]]]],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        vec![sym("i64->ptr"), sym("m")],
                                                        0,
                                                        vec![sym("load"), sym("i64"), sym("hp_addr"), 0]
                                                    ],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, 8388608],
                                                    vec![sym("store"), sym("i64"), sym("hp_addr"), 0, sym("m")]
                                                ],
                                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("m"), 16]],
                                                vec![sym("set!"), sym("pend"), vec![sym("+"), sym("m"), 8388608]],
                                                vec![sym("store"), sym("i64"), sym("pe_addr"), 0, sym("pend")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("pp_addr"), 0, vec![sym("+"), sym("p"), 32768]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("tlp"),
                                    0,
                                    vec![sym("and"), vec![sym("load"), sym("i64"), sym("tlp"), 0], -2]
                                ],
                                vec![sym("store-rel"), sym("i64"), sym("lp"), 0, 0],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69936]],
                                    0,
                                    vec![sym("+"), sym("p"), sym("sz")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69944]],
                                    0,
                                    vec![sym("+"), sym("p"), 32768]
                                ],
                                vec![sym("ret"), sym("p")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sb"), 2],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur_hp"), sym("i64"), vec![sym("hp-get")]],
                            vec![
                                sym("sbhp"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 408]], 0]
                            ],
                            vec![
                                sym("used"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("cur_hp"), sym("sbhp")],
                                    vec![sym("-"), sym("cur_hp"), sym("sbhp")],
                                    0
                                ]
                            ],
                            vec![
                                sym("mlft"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("used"), sym("mlft")],
                                vec![sym("u>"), sym("sz"), vec![sym("-"), sym("mlft"), sym("used")]]
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_sandbox_mem_err"], vec![sym("ret"), 0]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("nrem"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("mlft"), sym("used")], sym("sz")]],
                                vec![
                                    sym("orig_hl"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 368]], 0]
                                ],
                                vec![
                                    sym("avail"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("u>="), sym("orig_hl"), sym("cur_hp")],
                                        vec![sym("-"), sym("orig_hl"), sym("cur_hp")],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 336]],
                                0,
                                sym("nrem")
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
                            vec![
                                sym("hl-set"),
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), sym("nrem"), sym("avail")],
                                    vec![sym("+"), sym("cur_hp"), sym("nrem")],
                                    sym("orig_hl")
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("laddr"), sym("i64"), vec![sym("sym-addr"), "rt_perm_lock"]],
                        vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), sym("laddr")]],
                        vec![sym("tlp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 432]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0],
                        vec![sym("call-void"), "rt_spin_lock", sym("laddr")]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("tlp"),
                        0,
                        vec![sym("or"), vec![sym("load"), sym("i64"), sym("tlp"), 0], 1]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("pp_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_ptr"]]],
                            vec![sym("pe_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_end"]]],
                            vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), sym("pp_addr"), 0]],
                            vec![sym("pend"), sym("i64"), vec![sym("load"), sym("i64"), sym("pe_addr"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), vec![sym("+"), sym("p"), sym("sz")], sym("pend")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("need"), sym("i64"), vec![sym("+"), sym("sz"), 16]],
                                    vec![
                                        sym("chunk"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("u<"), sym("need"), 8388608],
                                            8388608,
                                            vec![sym("and"), vec![sym("+"), sym("need"), 4095], -4096]
                                        ]
                                    ],
                                    vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("chunk"), 3, 34, -1, 0]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("tlp"),
                                            0,
                                            vec![sym("and"), vec![sym("load"), sym("i64"), sym("tlp"), 0], -2]
                                        ],
                                        vec![sym("store-rel"), sym("i64"), sym("lp"), 0, 0],
                                        vec![sym("ret"), 0]
                                    ]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![
                                        sym("static"),
                                        vec![sym("set!"), sym("p"), sym("m")],
                                        vec![sym("set!"), sym("pend"), vec![sym("+"), sym("m"), sym("chunk")]],
                                        vec![sym("store"), sym("i64"), sym("pe_addr"), 0, sym("pend")]
                                    ],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("hp_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_perm_chunk_head"]]]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("m")],
                                                0,
                                                vec![sym("load"), sym("i64"), sym("hp_addr"), 0]
                                            ],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, sym("chunk")],
                                            vec![sym("store"), sym("i64"), sym("hp_addr"), 0, sym("m")]
                                        ],
                                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("m"), 16]],
                                        vec![sym("set!"), sym("pend"), vec![sym("+"), sym("m"), sym("chunk")]],
                                        vec![sym("store"), sym("i64"), sym("pe_addr"), 0, sym("pend")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp_addr"), 0, vec![sym("+"), sym("p"), sym("sz")]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("tlp"),
                            0,
                            vec![sym("and"), vec![sym("load"), sym("i64"), sym("tlp"), 0], -2]
                        ],
                        vec![sym("store-rel"), sym("i64"), sym("lp"), 0, 0],
                        vec![sym("ret"), sym("p")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_perm_alloc",
            vec![vec![sym("nbytes"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), sym("nbytes"), 536870912],
                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
            ],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("i64"), vec![sym("call"), "rt_perm_alloc_try", sym("nbytes")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("p"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), 0]]
                ],
                vec![sym("ret"), sym("p")]
            ]
        ]
    ]
}

/// Part 3 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_alloc_local_id .. rt_w2p_perm_alloc_sym (8 routines).
// local
fn xa_air_rt_w2p_lock_part_03() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_alloc_local_id",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_next_local_id"]]]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("ap"), 0]],
                            vec![sym("base"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("cur"), 2], 2, sym("cur")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("base"), 1]]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![sym("cas"), sym("i64"), sym("ap"), 0, sym("cur"), sym("nxt")],
                            vec![sym("if"), sym("ok"), vec![sym("ret"), sym("base")]]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_semi_sz",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("s"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_semi_size"]], 0]
                    ]
                ],
                vec![sym("ret"), vec![sym("if"), vec![sym("<="), sym("s"), 0], 33554432, sym("s")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_sym_find_range",
            vec![
                vec![sym("cur_in"), sym("i64")],
                vec![sym("stop"), sym("i64")],
                vec![sym("src_bytes"), sym("i64")],
                vec![sym("slen"), sym("i64")],
                vec![sym("h"), sym("i64")],
                vec![sym("downcase_src"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("m80"), sym("i64"), -9187201950435737472],
                    vec![sym("c3f"), sym("i64"), 4557430888798830399],
                    vec![sym("c25"), sym("i64"), 2676586395008836901],
                    vec![sym("cur"), sym("i64"), sym("cur_in")]
                ],
                vec![
                    sym("while"),
                    vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("!="), sym("cur"), sym("stop")]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16], sym("h")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("nv"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("cur")], 8]],
                                vec![sym("no"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("nv")], 2]],
                                vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("no")], 8]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("nl"), sym("slen")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("sb"), sym("i64"), vec![sym("+"), sym("no"), 16]],
                                        vec![sym("k"), sym("i64"), 0],
                                        vec![sym("ok"), sym("i64"), 1]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("slen")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("q1"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("src_bytes"), sym("k")]], 0]
                                                ],
                                                vec![
                                                    sym("q2"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), sym("k")]], 0]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("q1"), sym("q2")],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("!="), sym("downcase_src"), 0],
                                                        vec![sym("=="), vec![sym("and"), sym("q1"), sym("m80")], 0]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("up"),
                                                                sym("i64"),
                                                                vec![
                                                                    sym("and"),
                                                                    vec![sym("xor"), vec![sym("+"), sym("q1"), sym("c3f")], vec![sym("+"), sym("q1"), sym("c25")]],
                                                                    sym("m80")
                                                                ]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("!="), vec![sym("or"), sym("q1"), vec![sym("shr"), sym("up"), 2]], sym("q2")],
                                                            vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("downcase_src"), 0],
                                                        vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]],
                                                        vec![sym("break")]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("ok"), 0],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), sym("slen")],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("c1"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("src_bytes")], sym("k")]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("c2"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("zext"),
                                                            sym("i64"),
                                                            vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("sb")], sym("k")]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("c1"), sym("c2")],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("or"),
                                                            vec![sym("=="), sym("downcase_src"), 0],
                                                            vec![sym("u>="), vec![sym("-"), sym("c1"), 65], 26],
                                                            vec![sym("!="), vec![sym("+"), sym("c1"), 32], sym("c2")]
                                                        ],
                                                        vec![sym("progn"), vec![sym("set!"), sym("ok"), 0], vec![sym("break")]]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("ok"), 0],
                                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 3]]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("cur"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]
                    ]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_sym_find_bucket",
            vec![
                vec![sym("bkt"), sym("i64")],
                vec![sym("src_bytes"), sym("i64")],
                vec![sym("slen"), sym("i64")],
                vec![sym("h"), sym("i64")],
                vec![sym("downcase_src"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("bkts"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                    ],
                    vec![
                        sym("cur"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("bkts"), vec![sym("shl"), sym("bkt"), 3]]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w2p_sym_find_range",
                    sym("cur"),
                    0,
                    sym("src_bytes"),
                    sym("slen"),
                    sym("h"),
                    sym("downcase_src")
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_copy_lower",
            vec![vec![sym("dst"), sym("i64")], vec![sym("buf"), sym("i64")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("m80"), sym("i64"), -9187201950435737472],
                    vec![sym("c3f"), sym("i64"), 4557430888798830399],
                    vec![sym("c25"), sym("i64"), 2676586395008836901],
                    vec![sym("j"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), vec![sym("+"), sym("j"), 8], sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("w"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("buf"), sym("j")]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("w"), sym("m80")], 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("up"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![sym("xor"), vec![sym("+"), sym("w"), sym("c3f")], vec![sym("+"), sym("w"), sym("c25")]],
                                            sym("m80")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("dst"), sym("j")]],
                                    0,
                                    vec![sym("or"), sym("w"), vec![sym("shr"), sym("up"), 2]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("e8"), sym("i64"), vec![sym("+"), sym("j"), 8]], vec![sym("k"), sym("i64"), sym("j")]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("e8")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("c"),
                                                sym("i64"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("k")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<"), vec![sym("-"), sym("c"), 65], 26],
                                            vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 32]]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), sym("dst")],
                                            sym("k"),
                                            vec![sym("trunc"), sym("i8"), sym("c")]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("buf")], sym("j")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), vec![sym("-"), sym("c"), 65], 26],
                            vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 32]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), sym("dst")],
                            sym("j"),
                            vec![sym("trunc"), sym("i8"), sym("c")]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_perm_sym_str_ptr",
            vec![vec![sym("buf"), sym("i64")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("stot"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("slen")], 8], -8]
                    ],
                    vec![sym("sp"), sym("i64"), vec![sym("call"), "rt_perm_alloc", sym("stot")]],
                    vec![sym("spp"), sym("ptr"), vec![sym("i64->ptr"), sym("sp")]]
                ],
                vec![sym("if"), vec![sym("=="), sym("sp"), 0], vec![sym("ret"), 0]],
                vec![sym("store"), sym("i64"), sym("spp"), 0, vec![sym("or"), vec![sym("shl"), sym("stot"), 8], 16]],
                vec![sym("store"), sym("i64"), sym("spp"), 8, sym("slen")],
                vec![sym("call-void"), "rt_w2p_copy_lower", vec![sym("+"), sym("sp"), 16], sym("buf"), sym("slen")],
                vec![
                    sym("store"),
                    sym("i8"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("sp"), 16]],
                    sym("slen"),
                    vec![sym("trunc"), sym("i8"), 0]
                ],
                vec![sym("ret"), sym("sp")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_perm_sym_str",
            vec![vec![sym("s"), sym("val")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("os3"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]],
                vec![sym("tailcall"), "rt_w2p_perm_sym_str_ptr", vec![sym("+"), sym("os3"), 16], sym("slen")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_perm_alloc_sym",
            vec![vec![sym("tot"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u<="), sym("tot"), 64],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![
                            sym("sb"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("sb"), 2],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("tp"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69936]], 0]
                                ],
                                vec![
                                    sym("te"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69944]], 0]
                                ],
                                vec![sym("ap"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("tp"), 63], -64]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u>="), sym("ap"), sym("tp")],
                                    vec![sym("u<="), vec![sym("+"), sym("ap"), 64], sym("te")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69936]],
                                        0,
                                        vec![sym("+"), sym("ap"), 64]
                                    ],
                                    vec![sym("ret"), sym("ap")]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_perm_alloc", sym("tot")]
        ]
    ]
}

/// Part 4 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_intern_buf_miss (1 routine).
// local
fn xa_air_rt_w2p_lock_part_04() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_intern_buf_miss",
            vec![
                vec![sym("buf"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("bkt"), sym("i64")],
                vec![sym("h"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                        0
                    ],
                    0
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("bkts"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                        ],
                        vec![sym("slot_a"), sym("i64"), vec![sym("+"), sym("bkts"), vec![sym("shl"), sym("bkt"), 3]]],
                        vec![
                            sym("head0"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("slot_a")], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("head0"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("found"),
                                    sym("val"),
                                    vec![sym("call"), "rt_w2p_sym_find_range", sym("head0"), 0, sym("buf"), sym("n"), sym("h"), 1]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("val->i64"), sym("found")], 7],
                                vec![sym("ret"), sym("found")]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("stot"), sym("i64"), vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("n")], 8], -8]],
                            vec![
                                sym("np"),
                                sym("i64"),
                                vec![sym("call"), "rt_w2p_perm_alloc_sym", vec![sym("+"), 32, sym("stot")]]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("np"), 0], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let"),
                            vec![vec![sym("sp"), sym("i64"), vec![sym("+"), sym("np"), 32]]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("sp")],
                                0,
                                vec![sym("or"), vec![sym("shl"), sym("stot"), 8], 16]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 8, sym("n")],
                            vec![sym("call-void"), "rt_w2p_copy_lower", vec![sym("+"), sym("sp"), 16], sym("buf"), sym("n")],
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("sp"), 16]],
                                sym("n"),
                                vec![sym("trunc"), sym("i8"), 0]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("np")], 0, 8216],
                            vec![
                                sym("store"),
                                sym("val"),
                                vec![sym("i64->ptr"), sym("np")],
                                8,
                                vec![sym("i64->val"), vec![sym("or"), sym("sp"), 2]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("np")], 16, sym("h")],
                            vec![
                                sym("let"),
                                vec![vec![sym("head"), sym("i64"), sym("head0")], vec![sym("checked"), sym("i64"), sym("head0")]],
                                vec![
                                    sym("while"),
                                    vec![sym("=="), 1, 1],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("head"), sym("checked")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("f2"),
                                                    sym("val"),
                                                    vec![
                                                        sym("call"),
                                                        "rt_w2p_sym_find_range",
                                                        sym("head"),
                                                        sym("checked"),
                                                        sym("buf"),
                                                        sym("n"),
                                                        sym("h"),
                                                        1
                                                    ]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("!="), vec![sym("val->i64"), sym("f2")], 7], vec![sym("ret"), sym("f2")]],
                                            vec![sym("set!"), sym("checked"), sym("head")]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("np")], 24, sym("head")],
                                    vec![
                                        sym("let-mv"),
                                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                        vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("slot_a")], 0, sym("head"), sym("np")],
                                        vec![sym("if"), sym("ok"), vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("np"), 3]]]],
                                        vec![sym("set!"), sym("head"), sym("old")]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), vec![None]]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym(">"), vec![sym("tc-load"), sym("arena-depth")], 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("stot"), sym("i64"), vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("n")], 8], -8]],
                        vec![
                            sym("np"),
                            sym("i64"),
                            vec![sym("call"), "rt_w2p_perm_alloc_sym", vec![sym("+"), 32, sym("stot")]]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("np"), 0], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("sp"), sym("i64"), vec![sym("+"), sym("np"), 32]],
                            vec![sym("spp"), sym("ptr"), vec![sym("i64->ptr"), sym("sp")]],
                            vec![sym("npp"), sym("ptr"), vec![sym("i64->ptr"), sym("np")]],
                            vec![
                                sym("bkts"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                            ],
                            vec![sym("slot_a"), sym("i64"), vec![sym("+"), sym("bkts"), vec![sym("shl"), sym("bkt"), 3]]],
                            vec![
                                sym("head"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot_a")], 0]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("spp"), 0, vec![sym("or"), vec![sym("shl"), sym("stot"), 8], 16]],
                        vec![sym("store"), sym("i64"), sym("spp"), 8, sym("n")],
                        vec![sym("call-void"), "rt_w2p_copy_lower", vec![sym("+"), sym("sp"), 16], sym("buf"), sym("n")],
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("sp"), 16]],
                            sym("n"),
                            vec![sym("trunc"), sym("i8"), 0]
                        ],
                        vec![sym("store"), sym("i64"), sym("npp"), 0, 8216],
                        vec![sym("store"), sym("val"), sym("npp"), 8, vec![sym("i64->val"), vec![sym("or"), sym("sp"), 2]]],
                        vec![sym("store"), sym("i64"), sym("npp"), 16, sym("h")],
                        vec![sym("store"), sym("i64"), sym("npp"), 24, sym("head")],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("slot_a")], 0, sym("np")],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("np"), 3]]]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("nm"), sym("val"), vec![sym("data"), "rt_d_empty"]]],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("n"), 0],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("n"), 512],
                        vec![
                            sym("let"),
                            vec![vec![sym("tmp_i"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 512]]]],
                            vec![sym("call-void"), "rt_w2p_copy_lower", sym("tmp_i"), sym("buf"), sym("n")],
                            vec![sym("set!"), sym("nm"), vec![sym("call"), "rt_str_alloc", sym("n")]],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nm")], 2], 16]],
                                vec![sym("i64->ptr"), sym("tmp_i")],
                                sym("n")
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                                    vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                                    vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                                    vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("ns"), 0],
                                            vec![sym("u>="), sym("buf"), sym("ns")],
                                            vec![sym("u<"), sym("buf"), sym("ne")]
                                        ],
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("os"), 0],
                                            vec![sym("u>="), sym("buf"), sym("os")],
                                            vec![sym("u<"), sym("buf"), sym("oe")]
                                        ]
                                    ],
                                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_intern_heap"]]
                                ]
                            ],
                            vec![sym("set!"), sym("nm"), vec![sym("call"), "rt_str_alloc", sym("n")]],
                            vec![
                                sym("call-void"),
                                "rt_w2p_copy_lower",
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nm")], 2], 16],
                                sym("buf"),
                                sym("n")
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 32]],
                        vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                        vec![
                            sym("slot_a"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0],
                                vec![sym("shl"), sym("bkt"), 3]
                            ]
                        ],
                        vec![
                            sym("head"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot_a")], 0]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("pp"), 0, 8216],
                    vec![sym("store"), sym("val"), sym("pp"), 8, sym("nm")],
                    vec![sym("store"), sym("i64"), sym("pp"), 16, sym("h")],
                    vec![sym("store"), sym("i64"), sym("pp"), 24, sym("head")],
                    vec![sym("call-void"), "rt_rem_slot", vec![sym("+"), sym("p"), 8], vec![sym("val->i64"), sym("nm")]],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("slot_a")], 0, sym("p")],
                    vec![sym("call-void"), "rt_w2p_sym_young", sym("bkt")],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 3]]]
                ]
            ]
        ]
    ]
}

/// Part 5 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enter_multicore (1 routine).
// local
fn xa_air_rt_w2p_lock_part_05() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_enter_multicore",
            None,
            sym("->"),
            None,
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![
                        sym("load-acq"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                        0
                    ],
                    0
                ],
                vec![sym("ret")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("slk"), sym("i64"), vec![sym("sym-addr"), "rt_sym_lock"]],
                    vec![sym("sb_mc"), sym("i64"), vec![sym("call"), "rt_w2s_freeze_enter"]]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("slk")],
                vec![sym("call-void"), "rt_w2p_tc_lock_set", 2],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                            0
                        ],
                        0
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w2p_tc_lock_clr", 2],
                        vec![sym("call-void"), "rt_spin_unlock", sym("slk")],
                        vec![sym("tailcall"), "rt_w2s_freeze_leave", sym("sb_mc"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("tc-load"), sym("weak-sym-dirty")], 0],
                        vec![sym("=="), vec![sym("tc-load"), sym("weak-sym-head")], 0]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("bkts0"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                                ],
                                vec![sym("poff"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("poff"), 131072],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bkts0"), sym("poff")]]]],
                                    vec![sym("store"), sym("i64"), sym("p"), 0, vec![sym("load"), sym("i64"), sym("p"), 0]]
                                ],
                                vec![sym("set!"), sym("poff"), vec![sym("+"), sym("poff"), 4096]]
                            ]
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                            0,
                            1
                        ],
                        vec![sym("call-void"), "rt_w2p_tc_lock_clr", 2],
                        vec![sym("call-void"), "rt_spin_unlock", sym("slk")],
                        vec![
                            sym("tailcall"),
                            "rt_w2s_freeze_leave",
                            sym("sb_mc"),
                            vec![sym("call"), "rt_w2s_freeze_chain_gc"]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("bkts"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_sym_buckets"]], 0]
                        ],
                        vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                        vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                        vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                        vec![sym("oe"), sym("i64"), vec![sym("tc-load"), sym("old-end")]],
                        vec![sym("need_gc"), sym("i64"), 0],
                        vec![sym("bkt"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("bkt"), 16384],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("pa"), sym("i64"), vec![sym("+"), sym("bkts"), vec![sym("shl"), sym("bkt"), 3]]],
                                vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pa")], 0]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("!="), sym("cur"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]],
                                        vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]],
                                        vec![
                                            sym("in_n"),
                                            sym("b1"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("ns"), 0],
                                                vec![sym("u>="), sym("cur"), sym("ns")],
                                                vec![sym("u<"), sym("cur"), sym("ne")]
                                            ]
                                        ],
                                        vec![
                                            sym("in_o"),
                                            sym("b1"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("os"), 0],
                                                vec![sym("u>="), sym("cur"), sym("os")],
                                                vec![sym("u<"), sym("cur"), sym("oe")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), sym("in_n"), sym("in_o")],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("nv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                                                vec![sym("fnv"), sym("i64"), vec![sym("call"), "rt_w1s_freeze_val", sym("nv")]],
                                                vec![sym("np"), sym("i64"), vec![sym("call"), "rt_perm_alloc", 32]],
                                                vec![sym("npp"), sym("ptr"), vec![sym("i64->ptr"), sym("np")]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("np"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), sym("npp"), 0, 8216],
                                                    vec![sym("store"), sym("i64"), sym("npp"), 8, sym("fnv")],
                                                    vec![sym("store"), sym("i64"), sym("npp"), 16, sym("h")],
                                                    vec![sym("store"), sym("i64"), sym("npp"), 24, sym("nxt")],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pa")], 0, sym("np")],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, vec![sym("or"), sym("np"), 1]],
                                                    vec![sym("set!"), sym("pa"), vec![sym("+"), sym("np"), 24]],
                                                    vec![sym("set!"), sym("need_gc"), 1]
                                                ],
                                                vec![sym("set!"), sym("pa"), vec![sym("+"), sym("cur"), 24]]
                                            ]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("nv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                                                vec![sym("fnv"), sym("i64"), vec![sym("call"), "rt_w1s_freeze_val", sym("nv")]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("fnv"), sym("nv")],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("fnv")],
                                                    vec![sym("set!"), sym("need_gc"), 1]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("pa"), vec![sym("+"), sym("cur"), 24]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("cur"), sym("nxt")]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("bkt"), vec![sym("+"), sym("bkt"), 1]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("wcur"), sym("i64"), vec![sym("tc-load"), sym("weak-sym-head")]]],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("wcur"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wcur")], 24]],
                                    vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wcur")], 16]],
                                    vec![sym("wbkt"), sym("i64"), vec![sym("and"), sym("h"), 16383]],
                                    vec![
                                        sym("in_n"),
                                        sym("b1"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("ns"), 0],
                                            vec![sym("u>="), sym("wcur"), sym("ns")],
                                            vec![sym("u<"), sym("wcur"), sym("ne")]
                                        ]
                                    ],
                                    vec![
                                        sym("in_o"),
                                        sym("b1"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("os"), 0],
                                            vec![sym("u>="), sym("wcur"), sym("os")],
                                            vec![sym("u<"), sym("wcur"), sym("oe")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), sym("in_n"), sym("in_o")],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("nv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wcur")], 8]],
                                            vec![sym("fnv"), sym("i64"), vec![sym("call"), "rt_w1s_freeze_val", sym("nv")]],
                                            vec![sym("np"), sym("i64"), vec![sym("call"), "rt_perm_alloc", 32]],
                                            vec![sym("npp"), sym("ptr"), vec![sym("i64->ptr"), sym("np")]],
                                            vec![
                                                sym("head"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("bkts")], sym("wbkt"), 8, 0]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("np"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), sym("npp"), 0, 8216],
                                                vec![sym("store"), sym("i64"), sym("npp"), 8, sym("fnv")],
                                                vec![sym("store"), sym("i64"), sym("npp"), 16, sym("h")],
                                                vec![sym("store"), sym("i64"), sym("npp"), 24, sym("head")],
                                                vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("bkts")], sym("wbkt"), 8, 0, sym("np")],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wcur")], 0, vec![sym("or"), sym("np"), 1]],
                                                vec![sym("set!"), sym("need_gc"), 1]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("nv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wcur")], 8]],
                                            vec![sym("fnv"), sym("i64"), vec![sym("call"), "rt_w1s_freeze_val", sym("nv")]],
                                            vec![
                                                sym("head"),
                                                sym("i64"),
                                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("bkts")], sym("wbkt"), 8, 0]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("!="), sym("fnv"), sym("nv")], vec![sym("set!"), sym("need_gc"), 1]],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wcur")], 8, sym("fnv")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("wcur")], 24, sym("head")],
                                        vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("bkts")], sym("wbkt"), 8, 0, sym("wcur")]
                                    ]
                                ],
                                vec![sym("set!"), sym("wcur"), sym("nxt")]
                            ]
                        ],
                        vec![sym("tc-store"), sym("weak-sym-head"), 0],
                        vec![sym("call-void"), "rt_w2p_sym_young_clear"]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("poff"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("poff"), 131072],
                            vec![
                                sym("let"),
                                vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bkts"), sym("poff")]]]],
                                vec![sym("store"), sym("i64"), sym("p"), 0, vec![sym("load"), sym("i64"), sym("p"), 0]]
                            ],
                            vec![sym("set!"), sym("poff"), vec![sym("+"), sym("poff"), 4096]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("tc_mc"), sym("i64"), vec![sym("tc-load"), sym("base")]]],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc_mc"), 73712]], 0, -1],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc_mc"), 73720]], 0, -1]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_multicore_active"]],
                        0,
                        1
                    ],
                    vec![sym("call-void"), "rt_w2p_tc_lock_clr", 2],
                    vec![sym("call-void"), "rt_spin_unlock", sym("slk")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("gc_mc"),
                                sym("i64"),
                                vec![sym("or"), vec![sym("call"), "rt_w2s_freeze_chain_roots"], sym("need_gc")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("gc_mc"), 0],
                            vec![sym("progn"), vec![sym("tc-store"), sym("is-major"), 1], vec![sym("call-void"), "rt_gc_entry"]]
                        ],
                        vec![sym("tailcall"), "rt_w2s_freeze_leave", sym("sb_mc"), sym("gc_mc")]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 6 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_alloc_thread_tc .. rt_w2p_dead_push (2 routines).
// local
fn xa_air_rt_w2p_lock_part_06() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_alloc_thread_tc",
            vec![
                vec![sym("local_id"), sym("i64")],
                vec![sym("kind"), sym("i64")],
                vec![sym("nursery_sz"), sym("i64")],
                vec![sym("stack_guard"), sym("i64")],
                vec![sym("cap_base"), sym("i64")],
                vec![sym("cap_bump"), sym("i64")],
                vec![sym("cap_end"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tc"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 131072, 3, 34, -1, 0]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("tc"), 0], vec![sym("u>"), sym("tc"), -4096]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("ns"), sym("i64"), 0],
                        vec![sym("ne"), sym("i64"), 0],
                        vec![sym("os"), sym("i64"), sym("cap_base")],
                        vec![sym("oe"), sym("i64"), sym("cap_end")],
                        vec![sym("ob"), sym("i64"), sym("cap_bump")],
                        vec![sym("rb"), sym("i64"), 0],
                        vec![sym("rcap"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("nursery_sz"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("ns"), vec![sym("sys"), sym("mmap"), 0, sym("nursery_sz"), 3, 34, -1, 0]],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("ns"), 0], vec![sym("u>"), sym("ns"), -4096]],
                                vec![sym("progn"), vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072], vec![sym("ret"), 0]]
                            ],
                            vec![sym("set!"), sym("ne"), vec![sym("+"), sym("ns"), sym("nursery_sz")]],
                            vec![
                                sym("let"),
                                vec![vec![sym("rbytes"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("kind"), 2], 16384, 4096]]],
                                vec![sym("set!"), sym("rcap"), vec![sym("shr"), sym("rbytes"), 3]],
                                vec![sym("set!"), sym("rb"), vec![sym("sys"), sym("mmap"), 0, sym("rbytes"), 3, 34, -1, 0]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<="), sym("rb"), 0], vec![sym("u>"), sym("rb"), -4096]],
                                    vec![
                                        sym("progn"),
                                        vec![sym("sys-void"), sym("munmap"), sym("ns"), sym("nursery_sz")],
                                        vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                                        vec![sym("ret"), 0]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("tc")]],
                            vec![
                                sym("nid"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("tp"), 0, sym("tc")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("tp"),
                            8,
                            vec![sym("or"), vec![sym("shl"), sym("nid"), 32], vec![sym("and"), sym("local_id"), 4294967295]]
                        ],
                        vec![sym("store"), sym("i64"), sym("tp"), 16, sym("ns")],
                        vec![sym("store"), sym("i64"), sym("tp"), 24, sym("ne")],
                        vec![sym("store"), sym("i64"), sym("tp"), 32, sym("nursery_sz")],
                        vec![sym("store"), sym("i64"), sym("tp"), 40, sym("os")],
                        vec![sym("store"), sym("i64"), sym("tp"), 48, sym("oe")],
                        vec![sym("store"), sym("i64"), sym("tp"), 56, sym("ob")],
                        vec![sym("store"), sym("i64"), sym("tp"), 64, 0],
                        vec![sym("store"), sym("i64"), sym("tp"), 72, 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("fb_nsz"), sym("i64"), sym("nursery_sz")]],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("fb_nsz"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("s"), sym("i64"), vec![sym("call"), "rt_w2p_semi_sz"]]],
                                    vec![
                                        sym("set!"),
                                        sym("fb_nsz"),
                                        vec![sym("if"), vec![sym("u>"), sym("s"), 2097152], 2097152, sym("s")]
                                    ]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), sym("tp"), 80, sym("fb_nsz")]
                        ],
                        vec![sym("store"), sym("i64"), sym("tp"), 120, sym("rb")],
                        vec![sym("store"), sym("i64"), sym("tp"), 136, sym("rcap")],
                        vec![sym("store"), sym("val"), sym("tp"), 232, vec![None]],
                        vec![sym("store"), sym("val"), sym("tp"), 240, vec![None]],
                        vec![sym("store"), sym("val"), sym("tp"), 248, vec![None]],
                        vec![sym("store"), sym("val"), sym("tp"), 256, vec![None]],
                        vec![sym("store"), sym("i64"), sym("tp"), 272, sym("kind")],
                        vec![sym("store"), sym("i64"), sym("tp"), 504, sym("stack_guard")],
                        vec![sym("store"), sym("val"), sym("tp"), 65480, vec![None]],
                        vec![sym("store"), sym("i64"), sym("tp"), 69648, 0],
                        vec![sym("ret"), sym("tc")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_dead_push",
            vec![
                vec![sym("sbase"), sym("i64")],
                vec![sym("ssz"), sym("i64")],
                vec![sym("tc"), sym("i64")],
                vec![sym("tid"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("node"), sym("i64"), vec![sym("call"), "rt_perm_alloc_try", 40]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("node"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("np"), sym("ptr"), vec![sym("i64->ptr"), sym("node")]],
                            vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "rt_dead_thr_lock"]],
                            vec![sym("hd_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_dead_thr_head"]]]
                        ],
                        vec![sym("store"), sym("i64"), sym("np"), 0, sym("sbase")],
                        vec![sym("store"), sym("i64"), sym("np"), 8, sym("ssz")],
                        vec![sym("store"), sym("i64"), sym("np"), 16, sym("tc")],
                        vec![sym("store"), sym("i64"), sym("np"), 24, sym("tid")],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                        vec![sym("store"), sym("i64"), sym("np"), 32, vec![sym("load"), sym("i64"), sym("hd_addr"), 0]],
                        vec![sym("store"), sym("i64"), sym("hd_addr"), 0, sym("node")],
                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
                    ]
                ]
            ],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("ret")]],
                vec![
                    sym("linux"),
                    vec![
                        sym("xadd"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]],
                        0,
                        -1
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("apple"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("tid"), 0],
                        vec![
                            sym("xadd"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]],
                            0,
                            -1
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("android"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("tid"), 0],
                        vec![
                            sym("xadd"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_lib_thr_live"]],
                            0,
                            -1
                        ]
                    ],
                    vec![sym("ret")]
                ],
                vec![sym("portable"), vec![sym("ret")]]
            ]
        ]
    ]
}

/// Part 7 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_tid_dead_p .. rt_w2p_reap_dead_threads (2 routines).
// local
fn xa_air_rt_w2p_lock_part_07() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_tid_dead_p",
            vec![vec![sym("tid"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("tid"), 0], vec![sym("ret"), 0]],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("progn")]],
                vec![sym("linux"), vec![sym("ret"), vec![sym("call"), "rt_pal_thread_tryjoin", sym("tid")]]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("pbuf"), sym("ptr"), vec![sym("alloca"), 64]],
                    vec![
                        sym("pfx"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_proc_task"]]]
                    ]
                ],
                vec![sym("memcpy"), sym("pbuf"), sym("pfx"), 16],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 32]],
                        vec![sym("u"), sym("i64"), sym("tid")],
                        vec![sym("len_d"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("u"), 0],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("tmp"),
                            sym("len_d"),
                            vec![sym("trunc"), sym("i8"), vec![sym("+"), vec![sym("urem"), sym("u"), 10], 48]]
                        ],
                        vec![sym("set!"), sym("u"), vec![sym("udiv"), sym("u"), 10]],
                        vec![sym("set!"), sym("len_d"), vec![sym("+"), sym("len_d"), 1]]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("len_d")],
                            vec![
                                sym("store"),
                                sym("i8"),
                                sym("pbuf"),
                                vec![sym("+"), 16, sym("i")],
                                vec![sym("load"), sym("i8"), sym("tmp"), vec![sym("-"), vec![sym("-"), sym("len_d"), 1], sym("i")]]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        sym("pbuf"),
                        vec![sym("+"), 16, sym("len_d")],
                        vec![sym("trunc"), sym("i8"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("fd"),
                                sym("i64"),
                                vec![sym("sys"), sym("openat"), -100, vec![sym("ptr->i64"), sym("pbuf")], 0, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("fd"), 0],
                            vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("fd")], vec![sym("ret"), 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("fd"), -2],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("dfd"),
                                        sym("i64"),
                                        vec![
                                            sym("sys"),
                                            sym("openat"),
                                            -100,
                                            vec![sym("val->i64"), vec![sym("data"), "rt_d_w2p_proc_task"]],
                                            0,
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("dfd"), 0],
                                    vec![sym("progn"), vec![sym("sys-void"), sym("close"), sym("dfd")], vec![sym("ret"), 1]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_reap_dead_threads",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("static"), vec![sym("progn")]],
                vec![sym("portable"), vec![sym("call-void"), "rt_lib_drain_orphans"]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "rt_dead_thr_lock"]],
                    vec![sym("hd_addr"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_dead_thr_head"]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), sym("hd_addr"), 0], 0],
                    vec![sym("ret")]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("let"),
                    vec![vec![sym("list"), sym("i64"), vec![sym("load"), sym("i64"), sym("hd_addr"), 0]]],
                    vec![sym("store"), sym("i64"), sym("hd_addr"), 0, 0],
                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                    vec![
                        sym("let"),
                        vec![vec![sym("keep"), sym("i64"), 0], vec![sym("cur"), sym("i64"), sym("list")]],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("cur"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32]],
                                    vec![sym("tid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 24]]
                                ],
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
                                                    vec![
                                                        sym("i64->ptr"),
                                                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16], 192]
                                                    ],
                                                    0
                                                ],
                                                0
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                                    vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                                                    vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]]
                                                ],
                                                vec![sym("call-void"), "rt_pal_thread_join", sym("tid")],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym("!="), sym("sb"), 0], vec![sym(">"), sym("ssz"), 0]],
                                                    vec![sym("sys-void"), sym("munmap"), sym("sb"), sym("ssz")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("tc"), 0],
                                                    vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072]
                                                ]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32, sym("keep")],
                                                vec![sym("set!"), sym("keep"), sym("cur")]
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
                                                    vec![
                                                        sym("i64->ptr"),
                                                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16], 192]
                                                    ],
                                                    0
                                                ],
                                                0
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                                    vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                                                    vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("<"), sym("tid"), 0],
                                                    vec![sym("call-void"), "rt_pal_thread_join", sym("tid")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym("!="), sym("sb"), 0], vec![sym(">"), sym("ssz"), 0]],
                                                    vec![sym("sys-void"), sym("munmap"), sym("sb"), sym("ssz")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("tc"), 0],
                                                    vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072]
                                                ]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32, sym("keep")],
                                                vec![sym("set!"), sym("keep"), sym("cur")]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("portable"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("call"), "rt_w2p_tid_dead_p", sym("tid")], 0],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![sym("sb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                                    vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                                                    vec![sym("tc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym("!="), sym("sb"), 0], vec![sym(">"), sym("ssz"), 0]],
                                                    vec![sym("sys-void"), sym("munmap"), sym("sb"), sym("ssz")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("tc"), 0],
                                                    vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072]
                                                ]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 32, sym("keep")],
                                                vec![sym("set!"), sym("keep"), sym("cur")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("keep"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("tail"), sym("i64"), sym("keep")]],
                                    vec![
                                        sym("while"),
                                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tail")], 32], 0],
                                        vec![
                                            sym("set!"),
                                            sym("tail"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tail")], 32]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("tail")],
                                        32,
                                        vec![sym("load"), sym("i64"), sym("hd_addr"), 0]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("hd_addr"), 0, sym("keep")]
                                ],
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 8 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_alloc (1 routine).
// local
fn xa_air_rt_w2p_lock_part_08() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_msg_alloc",
            vec![vec![sym("cap_hint"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), sym("cap_hint"), 67108864],
                vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), 0]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("need"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("+"), vec![sym("+"), sym("cap_hint"), 24], 4095], -4096]
                    ],
                    vec![sym("nsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]],
                    vec![sym("nsh"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 14, 12]],
                    vec![sym("ncap"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 64, 256]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<="), sym("need"), sym("nsz")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "rt_msg_slab_lock"]],
                            vec![sym("lkp"), sym("ptr"), vec![sym("i64->ptr"), sym("lk")]],
                            vec![sym("hd_a"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_msg_slab_head"]]],
                            vec![sym("cnt_a"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_msg_slab_cnt"]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("lkp"), 0, 1], 0],
                            vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), sym("hd_a"), 0]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("n"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("hd_a"),
                                        0,
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 0]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("cnt_a"),
                                        0,
                                        vec![sym("-"), vec![sym("load"), sym("i64"), sym("cnt_a"), 0], 1]
                                    ],
                                    vec![sym("store-rel"), sym("i64"), sym("lkp"), 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 8, sym("nsz")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 16, 0],
                                    vec![sym("ret"), sym("n")]
                                ]
                            ]
                        ],
                        vec![sym("store-rel"), sym("i64"), sym("lkp"), 0, 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("bm"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 65536, 3, 34, -1, 0]],
                                vec![sym("nper"), sym("i64"), vec![sym("shr"), 65536, sym("nsh")]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym(">"), sym("bm"), 0], vec![sym("u<="), sym("bm"), -4096]],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("k"), sym("i64"), 1]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), vec![sym("-"), sym("nper"), 1]],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("bm"), vec![sym("shl"), sym("k"), sym("nsh")]]],
                                                0,
                                                vec![sym("+"), sym("bm"), vec![sym("shl"), vec![sym("+"), sym("k"), 1], sym("nsh")]]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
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
                                            vec![sym("<"), vec![sym("+"), sym("cnt"), vec![sym("-"), sym("nper"), 1]], sym("ncap")],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("bm"), vec![sym("-"), 65536, sym("nsz")]]],
                                                    0,
                                                    vec![sym("load"), sym("i64"), sym("hd_a"), 0]
                                                ],
                                                vec![sym("store"), sym("i64"), sym("hd_a"), 0, vec![sym("+"), sym("bm"), sym("nsz")]],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    sym("cnt_a"),
                                                    0,
                                                    vec![sym("+"), sym("cnt"), vec![sym("-"), sym("nper"), 1]]
                                                ],
                                                vec![sym("store-rel"), sym("i64"), sym("lkp"), 0, 0]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store-rel"), sym("i64"), sym("lkp"), 0, 0],
                                                vec![
                                                    sym("sys-void"),
                                                    sym("munmap"),
                                                    vec![sym("+"), sym("bm"), sym("nsz")],
                                                    vec![sym("-"), 65536, sym("nsz")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bm")], 0, 0],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bm")], 8, sym("nsz")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bm")], 16, 0],
                                    vec![sym("ret"), sym("bm")]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("need"), sym("nsz")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("need"), 3, 34, -1, 0]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                        vec![sym("ret"), 0]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 0, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, sym("need")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 16, 0],
                    vec![sym("ret"), sym("m")]
                ]
            ]
        ]
    ]
}

/// Part 9 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_free_sbins (1 routine).
// local
fn xa_air_rt_w2p_lock_part_09() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_msg_free_sbins",
            vec![vec![sym("cur_in"), sym("i64")], vec![sym("end"), sym("i64")], vec![sym("depth"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym(">="), sym("depth"), 260], vec![sym("u>="), sym("cur_in"), sym("end")]],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("op"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("cur_in")], 0]]
                    ],
                    vec![sym("cur"), sym("i64"), vec![sym("+"), sym("cur_in"), 1]]
                ],
                vec![sym("if"), vec![sym("=="), sym("op"), 0], vec![sym("ret"), sym("cur")]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("op"), 1],
                        vec![sym("=="), sym("op"), 8],
                        vec![sym("=="), sym("op"), 11]
                    ],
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
                    vec![sym("=="), sym("op"), 10],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 8], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("sv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                vec![sym("m"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("sv"), 2], 16]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, -1], 1],
                                vec![
                                    sym("sys-void"),
                                    sym("munmap"),
                                    sym("m"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 0]
                                ]
                            ]
                        ],
                        vec![sym("ret"), vec![sym("+"), sym("cur"), 8]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("op"), 3],
                        vec![sym("=="), sym("op"), 4],
                        vec![sym("=="), sym("op"), 15]
                    ],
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
                    vec![sym("=="), sym("op"), 2],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 12], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("nl"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 8]]
                                ],
                                vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 12]],
                                vec![sym("lb"), sym("i64"), vec![sym("shl"), sym("nl"), 2]]
                            ],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("lb"), vec![sym("-"), sym("end"), sym("p0")]],
                                    0,
                                    vec![sym("+"), sym("p0"), sym("lb")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 5],
                    vec![
                        sym("let"),
                        vec![vec![sym("c"), sym("i64"), sym("cur")]],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("set!"),
                                sym("c"),
                                vec![sym("call"), "rt_w2p_msg_free_sbins", sym("c"), sym("end"), vec![sym("+"), sym("depth"), 1]]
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
                                vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]],
                                vec![
                                    sym("ret"),
                                    vec![sym("call"), "rt_w2p_msg_free_sbins", sym("c"), sym("end"), vec![sym("+"), sym("depth"), 1]]
                                ]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("op"), 6], vec![sym("=="), sym("op"), 7]],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("cnt"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                                ],
                                vec![sym("c"), sym("i64"), vec![sym("+"), sym("cur"), 4]],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("op"), 7],
                                vec![sym("set!"), sym("cnt"), vec![sym("shl"), sym("cnt"), 1]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("cnt")],
                                vec![
                                    sym("set!"),
                                    sym("c"),
                                    vec![sym("call"), "rt_w2p_msg_free_sbins", sym("c"), sym("end"), vec![sym("+"), sym("depth"), 1]]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("c"), 0], vec![sym("ret"), 0]],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![sym("ret"), sym("c")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("op"), 12],
                        vec![sym("=="), sym("op"), 21],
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
                                vec![sym("db"), sym("i64"), vec![sym("*"), sym("cnt"), sym("eb")]]
                            ],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("if"),
                                    vec![sym("u>"), sym("db"), vec![sym("-"), sym("end"), sym("p0")]],
                                    0,
                                    vec![sym("+"), sym("p0"), sym("db")]
                                ]
                            ]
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
                            sym("let*"),
                            vec![
                                vec![
                                    sym("nf"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                                ],
                                vec![
                                    sym("c"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_w2p_msg_free_sbins",
                                        vec![sym("+"), sym("cur"), 4],
                                        sym("end"),
                                        vec![sym("+"), sym("depth"), 1]
                                    ]
                                ],
                                vec![sym("db"), sym("i64"), vec![sym("shl"), sym("nf"), 3]]
                            ],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("c"), 0],
                                        vec![sym("u>"), sym("db"), vec![sym("-"), sym("end"), sym("c")]]
                                    ],
                                    0,
                                    vec![sym("+"), sym("c"), sym("db")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 19],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 8], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let"),
                            vec![vec![sym("pend"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("pend"), 0],
                                    vec![sym("!="), sym("pend"), 1],
                                    vec![sym("!="), sym("pend"), 2]
                                ],
                                vec![sym("call-void"), "rt_w2p_fut_release_blk", sym("pend")]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("call"),
                                "rt_w2p_msg_free_sbins",
                                vec![sym("+"), sym("cur"), 8],
                                sym("end"),
                                vec![sym("+"), sym("depth"), 1]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("op"), 20],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("cur"), 20], sym("end")], vec![sym("ret"), 0]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("cnt"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 16]],
                                        1
                                    ]
                                ],
                                vec![sym("c"), sym("i64"), vec![sym("+"), sym("cur"), 20]],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("cnt")],
                                vec![
                                    sym("set!"),
                                    sym("c"),
                                    vec![sym("call"), "rt_w2p_msg_free_sbins", sym("c"), sym("end"), vec![sym("+"), sym("depth"), 1]]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("c"), 0], vec![sym("ret"), 0]],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![sym("ret"), sym("c")]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ]
    ]
}

/// Part 10 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_free .. rt_w2p_sbin_register (4 routines).
// local
fn xa_air_rt_w2p_lock_part_10() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_msg_free",
            vec![vec![sym("msg"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("msg"), 0], vec![sym("ret")]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("msg")]],
                    vec![sym("fl"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 16]],
                    vec![sym("ab"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("fl"), 3746994889972252672], 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("fl"), 58], 1], 0],
                            vec![
                                sym("call-void"),
                                "rt_w2p_xf_release_refs",
                                vec![sym("+"), vec![sym("+"), sym("msg"), 48], vec![sym("load"), sym("i64"), sym("mp"), 32]],
                                vec![sym("load"), sym("i64"), sym("mp"), 40]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("and"), vec![sym("shr"), sym("fl"), 62], 1], 0],
                                vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("fl"), 60], 1], 0]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("plen"), sym("i64"), vec![sym("and"), sym("fl"), 4294967295]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("plen"), 0],
                                    vec![
                                        sym("call"),
                                        "rt_w2p_msg_free_sbins",
                                        vec![sym("+"), sym("msg"), 24],
                                        vec![sym("+"), vec![sym("+"), sym("msg"), 24], sym("plen")],
                                        0
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("shr"), sym("fl"), 61], 1], 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("tok"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("fl"), 32], 2097151]],
                                    vec![sym("gen"), sym("i64"), 0],
                                    vec![sym("idx"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("xadd"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_remote_pend"]],
                                    0,
                                    vec![sym("-"), 0, sym("ab")]
                                ],
                                vec![sym("set!"), sym("gen"), vec![sym("shr"), sym("tok"), 8]],
                                vec![sym("set!"), sym("idx"), vec![sym("and"), sym("tok"), 255]],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("slot_p"),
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
                                            sym("let*"),
                                            vec![
                                                vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("slot_p"), 0]],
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
                                                vec![sym("cas"), sym("i64"), sym("slot_p"), 0, sym("cur"), vec![sym("-"), sym("cur"), sym("ab")]],
                                                vec![sym("if"), sym("ok"), vec![sym("break")]]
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
                    vec![sym("=="), sym("ab"), 1],
                    vec![sym("tailcall"), "rt_w2p_poa_unref", vec![sym("load"), sym("i64"), sym("mp"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ab"), 256],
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
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("sc"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("slk"), sym("i64"), vec![sym("+"), sym("sc"), 2128]],
                                    vec![sym("slkp"), sym("ptr"), vec![sym("i64->ptr"), sym("slk")]],
                                    vec![sym("shd_a"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("sc"), 2136]]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("slkp"), 0, 1], 0],
                                    vec![sym("call-void"), "rt_spin_lock", sym("slk")]
                                ],
                                vec![sym("store"), sym("i64"), sym("mp"), 0, vec![sym("load"), sym("i64"), sym("shd_a"), 0]],
                                vec![sym("store"), sym("i64"), sym("shd_a"), 0, sym("msg")],
                                vec![sym("store-rel"), sym("i64"), sym("slkp"), 0, 0],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ab"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "rt_msg_slab_lock"]],
                            vec![sym("lkp"), sym("ptr"), vec![sym("i64->ptr"), sym("lk")]],
                            vec![sym("hd_a"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_msg_slab_head"]]],
                            vec![sym("cnt_a"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_msg_slab_cnt"]]]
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
                                vec![sym("<"), sym("cnt"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 64, 256]],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("mp"), 0, vec![sym("load"), sym("i64"), sym("hd_a"), 0]],
                                    vec![sym("store"), sym("i64"), sym("hd_a"), 0, sym("msg")],
                                    vec![sym("store"), sym("i64"), sym("cnt_a"), 0, vec![sym("+"), sym("cnt"), 1]],
                                    vec![sym("store-rel"), sym("i64"), sym("lkp"), 0, 0],
                                    vec![sym("ret")]
                                ]
                            ]
                        ],
                        vec![sym("store-rel"), sym("i64"), sym("lkp"), 0, 0]
                    ]
                ],
                vec![sym("tailcall"), "rt_w2p_xf_blk_release", sym("msg"), sym("ab")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_fut_drain_dead",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69720]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tab"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 16]]],
                    vec![sym("if"), vec![sym("=="), sym("cur"), 0], vec![sym("ret")]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 16, 0],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                vec![
                                    sym("enc"),
                                    sym("i64"),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 40]], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("and"), sym("enc"), 7], 0],
                                    vec![sym("!="), sym("enc"), 7]
                                ],
                                vec![sym("call-void"), "rt_w2p_msg_free", vec![sym("and"), sym("enc"), -8]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("cur")],
                                8,
                                vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16, 0],
                            vec![sym("call-void"), "rt_w2p_msg_free", sym("cur")],
                            vec![sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_sbin_drop",
            vec![vec![sym("m"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w1s_slab_drop_tc", vec![sym("tc-load"), sym("base")], sym("m")]
        ]
    ]
}

/// Grow the shared slab table without mutating the original on mapping failure.
// local
fn xa_air_rt_w2p_sbin_register_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_sbin_grow",
            vec![vec![sym("tc"), sym("i64")], vec![sym("tab"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tab"), 0],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0]
                        ]
                    ],
                    vec![
                        sym("len"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("tab"), 0],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]
                        ]
                    ],
                    vec![
                        sym("ncap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("=="), sym("cap"), 0], 128, vec![sym("shl"), sym("cap"), 1]]
                    ],
                    vec![sym("sz"), sym("i64"), vec![sym("call"), "rt_w1s_sbin_bytes", sym("ncap")]],
                    vec![sym("ntab"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("ntab"), 0], vec![sym("u>"), sym("ntab"), -4096]],
                    vec![sym("ret"), 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ntab")], 0, sym("ncap")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ntab")], 8, sym("len")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tab"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("ntab"), 16]],
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 16]],
                            vec![sym("shl"), sym("len"), 3]
                        ],
                        vec![sym("call-void"), "rt_w1s_sbin_reindex", sym("ntab"), sym("len")],
                        vec![sym("sys-void"), sym("munmap"), sym("tab"), vec![sym("call"), "rt_w1s_sbin_bytes", sym("cap")]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]],
                    0,
                    sym("ntab")
                ],
                vec![sym("ret"), sym("ntab")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_sbin_register_tc",
            vec![vec![sym("tc"), sym("i64")], vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0]
                    ],
                    vec![sym("slot"), sym("i64"), 0],
                    vec![sym("len"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tab"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("slot"), vec![sym("call"), "rt_w1s_sbin_slot", sym("tab"), sym("m")]],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0], 0],
                            vec![sym("ret"), 1]
                        ],
                        vec![sym("set!"), sym("len"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("tab"), 0],
                        vec![sym(">="), sym("len"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0]]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("tab"), vec![sym("call"), "rt_w2p_sbin_grow", sym("tc"), sym("tab")]],
                        vec![sym("if"), vec![sym("=="), sym("tab"), 0], vec![sym("ret"), 0]],
                        vec![sym("set!"), sym("slot"), vec![sym("call"), "rt_w1s_sbin_slot", sym("tab"), sym("m")]]
                    ]
                ],
                vec![
                    sym("storex"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), 16]],
                    sym("len"),
                    8,
                    0,
                    sym("m")
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, vec![sym("+"), sym("len"), 1]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8, vec![sym("+"), sym("len"), 1]],
                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8, 1],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69704]],
                    0,
                    vec![
                        sym("+"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69704]], 0],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 0]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69712]],
                    0,
                    vec![
                        sym("+"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69712]], 0],
                        1
                    ]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_sbin_register",
            vec![vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_w2p_sbin_register_tc", vec![sym("tc-load"), sym("base")], sym("m")]
        ]
    ]
}

/// Part 11 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_sbin_release_all_tc .. rt_w2p_enc_u64 (7 routines).
// local
fn xa_air_rt_w2p_lock_part_11() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_sbin_release_all_tc",
            vec![vec![sym("tc"), sym("i64")], vec![sym("unmap_tab"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69704]], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69712]], 0, 0],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tab"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tab"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8]],
                        vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 0]],
                        vec![sym("ep"), sym("i64"), vec![sym("+"), sym("tab"), 16]],
                        vec![
                            sym("direct"),
                            sym("b1"),
                            vec![
                                sym("or"),
                                vec![sym("!="), sym("unmap_tab"), 0],
                                vec![
                                    sym("!="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122888]], 0],
                                    0
                                ]
                            ]
                        ],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("len")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("m"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("ep")], sym("i"), 8, 0],
                                        -2
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                sym("direct"),
                                vec![sym("call-void"), "rt_w1s_los_drop", sym("m")],
                                vec![sym("call-void"), "rt_w1s_slab_drop_tc", sym("tc"), sym("m")]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tab")], 8, 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("unmap_tab"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("bytes"), sym("i64"), vec![sym("call"), "rt_w1s_sbin_bytes", sym("cap")]]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69648]], 0, 0],
                            vec![
                                sym("impl"),
                                vec![sym("apple"), vec![sym("call-void"), "rt_pal_munmap_raw", sym("tab"), sym("bytes")]],
                                vec![sym("portable"), vec![sym("sys-void"), sym("munmap"), sym("tab"), sym("bytes")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("len"), 0],
                            vec![sym("call-void"), "rt_w1s_sbin_reindex", sym("tab"), 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_sbin_release_all",
            vec![vec![sym("unmap_tab"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_w2p_sbin_release_all_tc",
                vec![sym("tc-load"), sym("base")],
                sym("unmap_tab")
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_enc_abort",
            vec![vec![sym("est"), sym("i64")], vec![sym("err_kind"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                    vec![sym("used"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]],
                    vec![sym("no_throw"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 32]]
                ],
                vec![sym("store"), sym("i64"), sym("ep"), 40, sym("err_kind")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("m"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("old_fl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 16]]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("m")],
                            16,
                            vec![sym("or"), vec![sym("and"), sym("old_fl"), vec![sym("shl"), 1, 60]], sym("used")]
                        ],
                        vec![sym("store"), sym("i64"), sym("ep"), 0, 0],
                        vec![sym("call-void"), "rt_w2p_msg_free", sym("m")]
                    ]
                ],
                vec![sym("if"), vec![sym("!="), sym("no_throw"), 0], vec![sym("ret")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("err_kind"), 1],
                    vec![sym("call-void"), "rt_prim_oob"],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("err_kind"), 2],
                        vec![sym("call-void"), "rt_gc_oom"],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("err_kind"), 3],
                            vec![sym("call-void"), "rt_sb_stack_err"],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("err_kind"), 4],
                                vec![sym("call-void"), "rt_sandbox_fuel_err"],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_unser"]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_enc_reserve",
            vec![vec![sym("est"), sym("i64")], vec![sym("need"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                    vec![sym("old_msg"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]]
                ],
                vec![sym("if"), vec![sym("=="), sym("old_msg"), 0], vec![sym("ret")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("used"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]],
                        vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 16]],
                        vec![sym("rem"), sym("i64"), vec![sym("-"), sym("cap"), sym("used")]]
                    ],
                    vec![sym("if"), vec![sym("u>="), sym("rem"), sym("need")], vec![sym("ret")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("is_rem"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 24]],
                            vec![sym("lim"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("is_rem"), 1], 16781312, 67108864]],
                            vec![
                                sym("old_ab"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("old_msg")], 8]
                            ],
                            vec![sym("req"), sym("i64"), vec![sym("+"), vec![sym("+"), 24, sym("used")], sym("need")]],
                            vec![sym("new_ab"), sym("i64"), vec![sym("shl"), sym("old_ab"), 1]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("new_ab"), sym("req")],
                            vec![sym("set!"), sym("new_ab"), vec![sym("shl"), sym("new_ab"), 1]]
                        ],
                        vec![sym("set!"), sym("new_ab"), vec![sym("and"), vec![sym("+"), sym("new_ab"), 4095], -4096]],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("new_ab"), sym("lim")],
                            vec![sym("progn"), vec![sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0], vec![sym("ret")]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("nm"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_w2p_msg_alloc", vec![sym("-"), sym("new_ab"), 24]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("nm"), 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_w2p_enc_abort", sym("est"), 2], vec![sym("ret")]]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), sym("nm")],
                                vec![sym("i64->ptr"), sym("old_msg")],
                                vec![sym("+"), 24, sym("used")]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nm")], 8, sym("new_ab")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("old_msg")], 16, 0],
                            vec![sym("call-void"), "rt_w2p_msg_free", sym("old_msg")],
                            vec![
                                sym("let"),
                                vec![vec![sym("ep2"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]]],
                                vec![sym("store"), sym("i64"), sym("ep2"), 0, sym("nm")],
                                vec![sym("store"), sym("i64"), sym("ep2"), 16, vec![sym("-"), sym("new_ab"), 24]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_enc_u8",
            vec![vec![sym("est"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]],
                    vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("m"), 0],
                        vec![sym("u>="), sym("u"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 16]]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 1],
                        vec![sym("set!"), sym("m"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]],
                        vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret")]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i8"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 24]],
                    sym("u"),
                    vec![sym("trunc"), sym("i8"), sym("b")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 8, vec![sym("+"), sym("u"), 1]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_enc_u32",
            vec![vec![sym("est"), sym("i64")], vec![sym("v"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]],
                    vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("m"), 0],
                        vec![
                            sym("u>"),
                            vec![sym("+"), sym("u"), 4],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 16]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 4],
                        vec![sym("set!"), sym("m"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]],
                        vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret")]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 24]],
                    sym("u"),
                    vec![sym("trunc"), sym("i32"), sym("v")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 8, vec![sym("+"), sym("u"), 4]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_enc_u64",
            vec![vec![sym("est"), sym("i64")], vec![sym("v"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]],
                    vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("m"), 0],
                        vec![
                            sym("u>"),
                            vec![sym("+"), sym("u"), 8],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 16]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 8],
                        vec![sym("set!"), sym("m"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]],
                        vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret")]]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 24]],
                    sym("u"),
                    sym("v")
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 8, vec![sym("+"), sym("u"), 8]]
            ]
        ]
    ]
}

/// Part 12 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enc_bytes .. rt_w2p_enc_str (2 routines).
// local
fn xa_air_rt_w2p_lock_part_12() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_enc_bytes",
            vec![vec![sym("est"), sym("i64")], vec![sym("src"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("ret")]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                    vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("m"), 0],
                        vec![sym("u>"), vec![sym("+"), sym("u"), sym("n")], vec![sym("load"), sym("i64"), sym("ep"), 16]]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w2p_enc_reserve", sym("est"), sym("n")],
                        vec![sym("set!"), sym("m"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]],
                        vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret")]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("dst"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("n"), 64],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), sym("dst")]],
                                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("src")]],
                                vec![sym("k"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("n")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dp"),
                                    sym("k"),
                                    vec![sym("load"), sym("i64"), sym("sp"), sym("k")]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("k"), sym("n")],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("dp"),
                                    sym("k"),
                                    vec![sym("load"), sym("i8"), sym("sp"), sym("k")]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                            ]
                        ],
                        vec![sym("memcpy"), vec![sym("i64->ptr"), sym("dst")], vec![sym("i64->ptr"), sym("src")], sym("n")]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("est")],
                    8,
                    vec![sym("+"), sym("u"), sym("n")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_enc_str",
            vec![vec![sym("est"), sym("i64")], vec![sym("s"), sym("val")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 2]],
                    vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                    vec![
                        sym("is_rem"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 24]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("is_rem"), 0], vec![sym("u>="), sym("slen"), 4096]],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 144],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 9],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                                    vec![sym("ret")]
                                ],
                                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("obj"), 16]], 8, 1],
                                vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 10],
                                vec![sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("w")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("m_cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("m_cur"), 0],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("m_cur")],
                                            16,
                                            vec![
                                                sym("or"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m_cur")], 16],
                                                vec![sym("shl"), 1, 60]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("slen"), 67108864],
                            vec![sym("progn"), vec![sym("call-void"), "rt_w2p_enc_abort", sym("est"), 1], vec![sym("ret")]]
                        ],
                        vec![sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 9],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                            vec![sym("ret")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("mbytes"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("slen"), 4128], -4096]],
                                vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("mbytes"), 3, 34, -1, 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                vec![sym("progn"), vec![sym("call-void"), "rt_w2p_enc_abort", sym("est"), 2], vec![sym("ret")]]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("m")]],
                                    vec![sym("atotb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("slen"), 24], -8]],
                                    vec![sym("shdr"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("atotb"), 8], 144]],
                                    vec![sym("obj2"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]
                                ],
                                vec![sym("store"), sym("i64"), sym("mp"), 0, sym("mbytes")],
                                vec![sym("store"), sym("i64"), sym("mp"), 8, 1],
                                vec![sym("store"), sym("i64"), sym("mp"), 16, sym("shdr")],
                                vec![sym("store"), sym("i64"), sym("mp"), 24, sym("slen")],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 32]],
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("obj2"), 16]],
                                    sym("slen")
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 32]],
                                    sym("slen"),
                                    vec![sym("trunc"), sym("i8"), 0]
                                ],
                                vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 10],
                                vec![
                                    sym("call-void"),
                                    "rt_w2p_enc_u64",
                                    sym("est"),
                                    vec![sym("or"), vec![sym("+"), sym("m"), 16], 2]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("m_cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("m_cur"), 0],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("m_cur")],
                                            16,
                                            vec![
                                                sym("or"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m_cur")], 16],
                                                vec![sym("shl"), 1, 60]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret")]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                        vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                        vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]],
                        vec![sym("need"), sym("i64"), vec![sym("+"), 5, sym("slen")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("m"), 0],
                            vec![sym("u>"), vec![sym("+"), sym("u"), sym("need")], vec![sym("load"), sym("i64"), sym("ep"), 16]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w2p_enc_reserve", sym("est"), sym("need")],
                            vec![sym("set!"), sym("m"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]],
                            vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret")]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("bp"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]],
                            vec![sym("src"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]]
                        ],
                        vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 0, vec![sym("trunc"), sym("i8"), 3]],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("bp")],
                            1,
                            vec![sym("trunc"), sym("i32"), sym("slen")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("slen"), 64],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 5]]],
                                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("src")]],
                                    vec![sym("k"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<="), vec![sym("+"), sym("k"), 8], sym("slen")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dp"),
                                        sym("k"),
                                        vec![sym("load"), sym("i64"), sym("sp"), sym("k")]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("slen")],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        sym("dp"),
                                        sym("k"),
                                        vec![sym("load"), sym("i8"), sym("sp"), sym("k")]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 5]],
                                vec![sym("i64->ptr"), sym("src")],
                                sym("slen")
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("est")],
                            8,
                            vec![sym("+"), sym("u"), sym("need")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Part 13 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enc_hnode (1 routine).
// local
fn xa_air_rt_w2p_lock_part_13() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_enc_hnode",
            vec![vec![sym("est"), sym("i64")], vec![sym("hn"), sym("val")], vec![sym("depth"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("hn")]]],
                vec![sym("if"), vec![sym("=="), sym("w"), 7], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]],
                        vec![
                            sym("sb_fast"),
                            sym("b1"),
                            vec![
                                sym("and"),
                                vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![sym("<="), sym("depth"), 256]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tg"), 1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 1]]],
                                vec![sym("pk"), sym("val"), vec![sym("load"), sym("val"), sym("pp"), 8]],
                                vec![sym("pv"), sym("val"), vec![sym("load"), sym("val"), sym("pp"), 16]]
                            ],
                            vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("pk"), sym("depth")],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                                vec![sym("ret")]
                            ],
                            vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("pv"), sym("depth")],
                            vec![sym("ret")]
                        ]
                    ],
                    vec![sym("if"), vec![sym("!="), sym("tg"), 5], vec![sym("ret")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("totb"),
                                sym("i64"),
                                vec![
                                    sym("shr"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                    8
                                ]
                            ],
                            vec![sym("off"), sym("i64"), 16]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("off"), sym("totb")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("el"),
                                        sym("val"),
                                        vec![
                                            sym("load"),
                                            sym("val"),
                                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("hn")], 5]],
                                            sym("off")
                                        ]
                                    ],
                                    vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("ew"), 7], 1],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew"), 1]]],
                                            vec![sym("pk"), sym("val"), vec![sym("load"), sym("val"), sym("pp"), 8]],
                                            vec![sym("pv"), sym("val"), vec![sym("load"), sym("val"), sym("pp"), 16]],
                                            vec![sym("pkw"), sym("i64"), vec![sym("val->i64"), sym("pk")]],
                                            vec![sym("kdone"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("if"),
                                            sym("sb_fast"),
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                                                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                                                    vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]],
                                                    vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 16]]
                                                ],
                                                vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret")]],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("and"), sym("pkw"), 7], 3],
                                                    vec![
                                                        sym("let*"),
                                                        vec![
                                                            vec![
                                                                sym("ns"),
                                                                sym("val"),
                                                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("pkw"), 3]], 8]
                                                            ],
                                                            vec![sym("no"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("ns")], 2]],
                                                            vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("no")], 8]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("u<="), sym("nl"), 56],
                                                                vec![sym("u<="), vec![sym("+"), vec![sym("+"), sym("u"), 13], sym("nl")], sym("cap")]
                                                            ],
                                                            vec![
                                                                sym("let"),
                                                                vec![vec![sym("bp"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]],
                                                                vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 0, vec![sym("trunc"), sym("i8"), 4]],
                                                                vec![
                                                                    sym("store"),
                                                                    sym("i32"),
                                                                    vec![sym("i64->ptr"), sym("bp")],
                                                                    1,
                                                                    vec![sym("trunc"), sym("i32"), sym("nl")]
                                                                ],
                                                                vec![
                                                                    sym("let"),
                                                                    vec![
                                                                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 5]]],
                                                                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("no"), 16]]],
                                                                        vec![sym("k"), sym("i64"), 0]
                                                                    ],
                                                                    vec![
                                                                        sym("while"),
                                                                        vec![sym("<"), sym("k"), sym("nl")],
                                                                        vec![
                                                                            sym("store"),
                                                                            sym("i64"),
                                                                            sym("dp"),
                                                                            sym("k"),
                                                                            vec![sym("load"), sym("i64"), sym("sp"), sym("k")]
                                                                        ],
                                                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                                                    ]
                                                                ],
                                                                vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), vec![sym("+"), sym("u"), 5], sym("nl")]],
                                                                vec![sym("set!"), sym("kdone"), 1]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), vec![sym("and"), sym("pkw"), 7], 0],
                                                            vec![sym("u<="), vec![sym("+"), sym("u"), 9], sym("cap")]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("bp"),
                                                                    sym("ptr"),
                                                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]
                                                                ]
                                                            ],
                                                            vec![sym("store"), sym("i8"), sym("bp"), 0, vec![sym("trunc"), sym("i8"), 1]],
                                                            vec![sym("store"), sym("i64"), sym("bp"), 1, vec![sym("sar"), sym("pkw"), 3]],
                                                            vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 9]],
                                                            vec![sym("set!"), sym("kdone"), 1]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("kdone"), 0],
                                            vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("pk"), sym("depth")]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                                                vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                                                vec![sym("vdone"), sym("i64"), 0]
                                            ],
                                            vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret")]],
                                            vec![
                                                sym("if"),
                                                sym("sb_fast"),
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![sym("pvw"), sym("i64"), vec![sym("val->i64"), sym("pv")]],
                                                        vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]],
                                                        vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 16]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), vec![sym("and"), sym("pvw"), 7], 0],
                                                            vec![sym("u<="), vec![sym("+"), sym("u"), 9], sym("cap")]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("bp"),
                                                                    sym("ptr"),
                                                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]
                                                                ]
                                                            ],
                                                            vec![sym("store"), sym("i8"), sym("bp"), 0, vec![sym("trunc"), sym("i8"), 1]],
                                                            vec![sym("store"), sym("i64"), sym("bp"), 1, vec![sym("sar"), sym("pvw"), 3]],
                                                            vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 9]],
                                                            vec![sym("set!"), sym("vdone"), 1]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("and"), vec![sym("=="), sym("pvw"), 7], vec![sym("u<"), sym("u"), sym("cap")]],
                                                            vec![
                                                                sym("progn"),
                                                                vec![
                                                                    sym("store"),
                                                                    sym("i8"),
                                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 24]],
                                                                    sym("u"),
                                                                    vec![sym("trunc"), sym("i8"), 0]
                                                                ],
                                                                vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 1]],
                                                                vec![sym("set!"), sym("vdone"), 1]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), vec![sym("and"), sym("pvw"), 7], 2],
                                                                vec![
                                                                    sym("let*"),
                                                                    vec![
                                                                        vec![sym("so"), sym("i64"), vec![sym("-"), sym("pvw"), 2]],
                                                                        vec![sym("sl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8]]
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![
                                                                            sym("and"),
                                                                            vec![sym("u<="), sym("sl"), 56],
                                                                            vec![sym("u<="), vec![sym("+"), vec![sym("+"), sym("u"), 13], sym("sl")], sym("cap")]
                                                                        ],
                                                                        vec![
                                                                            sym("let"),
                                                                            vec![vec![sym("bp"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]],
                                                                            vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 0, vec![sym("trunc"), sym("i8"), 3]],
                                                                            vec![
                                                                                sym("store"),
                                                                                sym("i32"),
                                                                                vec![sym("i64->ptr"), sym("bp")],
                                                                                1,
                                                                                vec![sym("trunc"), sym("i32"), sym("sl")]
                                                                            ],
                                                                            vec![
                                                                                sym("let"),
                                                                                vec![
                                                                                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 5]]],
                                                                                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("so"), 16]]],
                                                                                    vec![sym("k"), sym("i64"), 0]
                                                                                ],
                                                                                vec![
                                                                                    sym("while"),
                                                                                    vec![sym("<"), sym("k"), sym("sl")],
                                                                                    vec![
                                                                                        sym("store"),
                                                                                        sym("i64"),
                                                                                        sym("dp"),
                                                                                        sym("k"),
                                                                                        vec![sym("load"), sym("i64"), sym("sp"), sym("k")]
                                                                                    ],
                                                                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                                                                ]
                                                                            ],
                                                                            vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), vec![sym("+"), sym("u"), 5], sym("sl")]],
                                                                            vec![sym("set!"), sym("vdone"), 1]
                                                                        ]
                                                                    ]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("=="), vec![sym("and"), sym("pvw"), 7], 3],
                                                                    vec![
                                                                        sym("let*"),
                                                                        vec![
                                                                            vec![
                                                                                sym("ns"),
                                                                                sym("val"),
                                                                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("pvw"), 3]], 8]
                                                                            ],
                                                                            vec![sym("no"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("ns")], 2]],
                                                                            vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("no")], 8]]
                                                                        ],
                                                                        vec![
                                                                            sym("if"),
                                                                            vec![
                                                                                sym("and"),
                                                                                vec![sym("u<="), sym("nl"), 56],
                                                                                vec![sym("u<="), vec![sym("+"), vec![sym("+"), sym("u"), 13], sym("nl")], sym("cap")]
                                                                            ],
                                                                            vec![
                                                                                sym("let"),
                                                                                vec![vec![sym("bp"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]],
                                                                                vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 0, vec![sym("trunc"), sym("i8"), 4]],
                                                                                vec![
                                                                                    sym("store"),
                                                                                    sym("i32"),
                                                                                    vec![sym("i64->ptr"), sym("bp")],
                                                                                    1,
                                                                                    vec![sym("trunc"), sym("i32"), sym("nl")]
                                                                                ],
                                                                                vec![
                                                                                    sym("let"),
                                                                                    vec![
                                                                                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 5]]],
                                                                                        vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("no"), 16]]],
                                                                                        vec![sym("k"), sym("i64"), 0]
                                                                                    ],
                                                                                    vec![
                                                                                        sym("while"),
                                                                                        vec![sym("<"), sym("k"), sym("nl")],
                                                                                        vec![
                                                                                            sym("store"),
                                                                                            sym("i64"),
                                                                                            sym("dp"),
                                                                                            sym("k"),
                                                                                            vec![sym("load"), sym("i64"), sym("sp"), sym("k")]
                                                                                        ],
                                                                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                                                                    ]
                                                                                ],
                                                                                vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), vec![sym("+"), sym("u"), 5], sym("nl")]],
                                                                                vec![sym("set!"), sym("vdone"), 1]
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
                                                sym("if"),
                                                vec![sym("=="), sym("vdone"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("pv"), sym("depth")],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                                                        vec![sym("ret")]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("ew"), 7], 5],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_w2p_enc_hnode", sym("est"), sym("el"), sym("depth")],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                                                vec![sym("ret")]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("off"), vec![sym("+"), sym("off"), 8]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Piece 1 of rt_w2p_enc_val: outer let* head, fixnum/nil/t/cons/sym/str branches.
// local
fn xa_air_rt_w2p_enc_val_piece_1() -> Val {
    vec![
        sym("let*"),
        vec![
            vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]],
            vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 0],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                    vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), vec![sym("+"), sym("u"), 9], vec![sym("load"), sym("i64"), sym("ep"), 16]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("bp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]
                            ]
                        ],
                        vec![sym("store"), sym("i8"), sym("bp"), 0, vec![sym("trunc"), sym("i8"), 1]],
                        vec![sym("store"), sym("i64"), sym("bp"), 1, vec![sym("sar"), sym("w"), 3]],
                        vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 9]],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 1],
                vec![sym("call-void"), "rt_w2p_enc_u64", sym("est"), vec![sym("sar"), sym("w"), 3]],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("w"), 7],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                    vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("u"), vec![sym("load"), sym("i64"), sym("ep"), 16]],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i8"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 24]],
                            sym("u"),
                            vec![sym("trunc"), sym("i8"), 0]
                        ],
                        vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 1]],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 0],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 1],
            vec![
                sym("let"),
                vec![
                    vec![sym("cur"), sym("val"), sym("v")],
                    vec![
                        sym("sb_fast"),
                        sym("b1"),
                        vec![
                            sym("and"),
                            vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("<"), sym("depth"), 256]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("cur")], 7], 1],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("cp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("cur")], 1]]
                            ],
                            vec![sym("hd"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 8]],
                            vec![sym("tl"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 16]],
                            vec![sym("hw"), sym("i64"), vec![sym("val->i64"), sym("hd")]],
                            vec![sym("htg"), sym("i64"), vec![sym("and"), sym("hw"), 7]],
                            vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                            vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                            vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]],
                            vec![sym("cap"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 16]],
                            vec![sym("done"), sym("i64"), 0]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret")]],
                        vec![
                            sym("if"),
                            sym("sb_fast"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("htg"), 0],
                                    vec![sym("u<="), vec![sym("+"), sym("u"), 10], sym("cap")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("bp"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i8"), sym("bp"), 0, vec![sym("trunc"), sym("i8"), 5]],
                                    vec![sym("store"), sym("i8"), sym("bp"), 1, vec![sym("trunc"), sym("i8"), 1]],
                                    vec![sym("store"), sym("i64"), sym("bp"), 2, vec![sym("sar"), sym("hw"), 3]],
                                    vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 10]],
                                    vec![sym("set!"), sym("done"), 1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("hw"), 7],
                                        vec![sym("u<="), vec![sym("+"), sym("u"), 2], sym("cap")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("bp"),
                                                sym("ptr"),
                                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]
                                            ]
                                        ],
                                        vec![sym("store"), sym("i8"), sym("bp"), 0, vec![sym("trunc"), sym("i8"), 5]],
                                        vec![sym("store"), sym("i8"), sym("bp"), 1, vec![sym("trunc"), sym("i8"), 0]],
                                        vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 2]],
                                        vec![sym("set!"), sym("done"), 1]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("htg"), 3],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("ns"),
                                                    sym("val"),
                                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("hw"), 3]], 8]
                                                ],
                                                vec![sym("no"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("ns")], 2]],
                                                vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("no")], 8]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("u<="), sym("nl"), 56],
                                                    vec![sym("u<="), vec![sym("+"), vec![sym("+"), sym("u"), 14], sym("nl")], sym("cap")]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("bp"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]],
                                                    vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 0, vec![sym("trunc"), sym("i8"), 5]],
                                                    vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 1, vec![sym("trunc"), sym("i8"), 4]],
                                                    vec![
                                                        sym("store"),
                                                        sym("i32"),
                                                        vec![sym("i64->ptr"), sym("bp")],
                                                        2,
                                                        vec![sym("trunc"), sym("i32"), sym("nl")]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 6]]],
                                                            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("no"), 16]]],
                                                            vec![sym("k"), sym("i64"), 0]
                                                        ],
                                                        vec![
                                                            sym("while"),
                                                            vec![sym("<"), sym("k"), sym("nl")],
                                                            vec![
                                                                sym("store"),
                                                                sym("i64"),
                                                                sym("dp"),
                                                                sym("k"),
                                                                vec![sym("load"), sym("i64"), sym("sp"), sym("k")]
                                                            ],
                                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                                        ]
                                                    ],
                                                    vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), vec![sym("+"), sym("u"), 6], sym("nl")]],
                                                    vec![sym("set!"), sym("done"), 1]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("htg"), 2],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("so"), sym("i64"), vec![sym("-"), sym("hw"), 2]],
                                                    vec![sym("sl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("u<="), sym("sl"), 56],
                                                        vec![sym("u<="), vec![sym("+"), vec![sym("+"), sym("u"), 14], sym("sl")], sym("cap")]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("bp"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]],
                                                        vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 0, vec![sym("trunc"), sym("i8"), 5]],
                                                        vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 1, vec![sym("trunc"), sym("i8"), 3]],
                                                        vec![
                                                            sym("store"),
                                                            sym("i32"),
                                                            vec![sym("i64->ptr"), sym("bp")],
                                                            2,
                                                            vec![sym("trunc"), sym("i32"), sym("sl")]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 6]]],
                                                                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("so"), 16]]],
                                                                vec![sym("k"), sym("i64"), 0]
                                                            ],
                                                            vec![
                                                                sym("while"),
                                                                vec![sym("<"), sym("k"), sym("sl")],
                                                                vec![
                                                                    sym("store"),
                                                                    sym("i64"),
                                                                    sym("dp"),
                                                                    sym("k"),
                                                                    vec![sym("load"), sym("i64"), sym("sp"), sym("k")]
                                                                ],
                                                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                                            ]
                                                        ],
                                                        vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), vec![sym("+"), sym("u"), 6], sym("sl")]],
                                                        vec![sym("set!"), sym("done"), 1]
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
                            vec![sym("=="), sym("done"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), sym("u"), sym("cap")],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 24]],
                                            sym("u"),
                                            vec![sym("trunc"), sym("i8"), 5]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 1]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 5],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                                            vec![sym("ret")]
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("hd"), vec![sym("+"), sym("depth"), 1]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                                    vec![sym("ret")]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("cur"), sym("tl")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("cur")]],
                        vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                        vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                        vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret")]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            sym("sb_fast"),
                            vec![sym("=="), sym("cw"), 7],
                            vec![sym("u<"), sym("u"), vec![sym("load"), sym("i64"), sym("ep"), 16]]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i8"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 24]],
                                sym("u"),
                                vec![sym("trunc"), sym("i8"), 0]
                            ],
                            vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 1]],
                            vec![sym("ret")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("cur"), vec![sym("+"), sym("depth"), 1]],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Piece 2 of rt_w2p_enc_val: f64 and keyword/special immediate branches.
// local
fn xa_air_rt_w2p_enc_val_piece_2() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 3],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ns"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 3]], 8]
                    ],
                    vec![sym("no"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("ns")], 2]],
                    vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("no")], 8]],
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                    vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]],
                    vec![sym("need"), sym("i64"), vec![sym("+"), 5, sym("nl")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("m"), 0],
                        vec![sym("u>"), vec![sym("+"), sym("u"), sym("need")], vec![sym("load"), sym("i64"), sym("ep"), 16]]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w2p_enc_reserve", sym("est"), sym("need")],
                        vec![sym("set!"), sym("m"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]],
                        vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret")]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("bp"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]],
                        vec![sym("cap2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 16]]
                    ],
                    vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 0, vec![sym("trunc"), sym("i8"), 4]],
                    vec![
                        sym("store"),
                        sym("i32"),
                        vec![sym("i64->ptr"), sym("bp")],
                        1,
                        vec![sym("trunc"), sym("i32"), sym("nl")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("<"), sym("nl"), 64],
                            vec![sym("u<="), vec![sym("+"), vec![sym("+"), sym("u"), sym("need")], 8], sym("cap2")]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 5]]],
                                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("no"), 16]]],
                                vec![sym("k"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("k"), sym("nl")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("dp"),
                                    sym("k"),
                                    vec![sym("load"), sym("i64"), sym("sp"), sym("k")]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                            ]
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 5]],
                            vec![sym("i64->ptr"), vec![sym("+"), sym("no"), 16]],
                            sym("nl")
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("est")],
                        8,
                        vec![sym("+"), sym("u"), sym("need")]
                    ],
                    vec![sym("ret")]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 2],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), sym("ep"), 24], 0],
                        vec![sym("u>="), sym("slen"), 4096]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w2p_enc_str", sym("est"), sym("v")], vec![sym("ret")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                        vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]],
                        vec![sym("need"), sym("i64"), vec![sym("+"), 5, sym("slen")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("m"), 0],
                            vec![sym("u>"), vec![sym("+"), sym("u"), sym("need")], vec![sym("load"), sym("i64"), sym("ep"), 16]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w2p_enc_reserve", sym("est"), sym("need")],
                            vec![sym("set!"), sym("m"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]],
                            vec![sym("if"), vec![sym("=="), sym("m"), 0], vec![sym("ret")]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("bp"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]],
                            vec![sym("src"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 2], 16]],
                            vec![sym("cap2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 16]]
                        ],
                        vec![sym("store"), sym("i8"), vec![sym("i64->ptr"), sym("bp")], 0, vec![sym("trunc"), sym("i8"), 3]],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("bp")],
                            1,
                            vec![sym("trunc"), sym("i32"), sym("slen")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("<"), sym("slen"), 64],
                                vec![sym("u<="), vec![sym("+"), vec![sym("+"), sym("u"), sym("need")], 8], sym("cap2")]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 5]]],
                                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("src")]],
                                    vec![sym("k"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("slen")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dp"),
                                        sym("k"),
                                        vec![sym("load"), sym("i64"), sym("sp"), sym("k")]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                ]
                            ],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), 5]],
                                vec![sym("i64->ptr"), sym("src")],
                                sym("slen")
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("est")],
                            8,
                            vec![sym("+"), sym("u"), sym("need")]
                        ],
                        vec![sym("ret")]
                    ]
                ]
            ]
        ]
    ]
}

/// Piece 3 of rt_w2p_enc_val: heap tag-5 subtag dispatch (first half).
// local
fn xa_air_rt_w2p_enc_val_piece_3() -> Val {
    vec![
        sym("let*"),
        vec![
            vec![
                sym("hdr"),
                sym("i64"),
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0]
            ],
            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 104],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                    ],
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                    vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]],
                    vec![
                        sym("sb_fast"),
                        sym("b1"),
                        vec![
                            sym("and"),
                            vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("<"), sym("depth"), 256]
                        ]
                    ],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), vec![sym("+"), sym("u"), 5], vec![sym("load"), sym("i64"), sym("ep"), 16]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("bp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]
                            ]
                        ],
                        vec![sym("store"), sym("i8"), sym("bp"), 0, vec![sym("trunc"), sym("i8"), 6]],
                        vec![sym("store"), sym("i32"), sym("bp"), 1, vec![sym("trunc"), sym("i32"), sym("n")]],
                        vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 5]]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 6],
                        vec![sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("n")],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                            vec![sym("ret")]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("el"),
                                sym("val"),
                                vec![
                                    sym("loadx"),
                                    sym("val"),
                                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                                    sym("i"),
                                    8,
                                    16
                                ]
                            ],
                            vec![sym("ew"), sym("i64"), vec![sym("val->i64"), sym("el")]],
                            vec![sym("etg"), sym("i64"), vec![sym("and"), sym("ew"), 7]],
                            vec![sym("ep2"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                            vec![sym("m2"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep2"), 0]],
                            vec![sym("u2"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep2"), 8]],
                            vec![sym("cap2"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep2"), 16]],
                            vec![sym("done"), sym("i64"), 0]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("m2"), 0], vec![sym("ret")]],
                        vec![
                            sym("if"),
                            sym("sb_fast"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("etg"), 0],
                                    vec![sym("u<="), vec![sym("+"), sym("u2"), 9], sym("cap2")]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("bp2"),
                                            sym("ptr"),
                                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("m2"), 24], sym("u2")]]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i8"), sym("bp2"), 0, vec![sym("trunc"), sym("i8"), 1]],
                                    vec![sym("store"), sym("i64"), sym("bp2"), 1, vec![sym("sar"), sym("ew"), 3]],
                                    vec![sym("store"), sym("i64"), sym("ep2"), 8, vec![sym("+"), sym("u2"), 9]],
                                    vec![sym("set!"), sym("done"), 1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("=="), sym("ew"), 7], vec![sym("u<"), sym("u2"), sym("cap2")]],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("m2"), 24]],
                                            sym("u2"),
                                            vec![sym("trunc"), sym("i8"), 0]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("ep2"), 8, vec![sym("+"), sym("u2"), 1]],
                                        vec![sym("set!"), sym("done"), 1]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("etg"), 3],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![
                                                    sym("ns"),
                                                    sym("val"),
                                                    vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("ew"), 3]], 8]
                                                ],
                                                vec![sym("no"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("ns")], 2]],
                                                vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("no")], 8]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("u<="), sym("nl"), 56],
                                                    vec![sym("u<="), vec![sym("+"), vec![sym("+"), sym("u2"), 13], sym("nl")], sym("cap2")]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("bp2"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("m2"), 24], sym("u2")]]],
                                                    vec![
                                                        sym("store"),
                                                        sym("i8"),
                                                        vec![sym("i64->ptr"), sym("bp2")],
                                                        0,
                                                        vec![sym("trunc"), sym("i8"), 4]
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i32"),
                                                        vec![sym("i64->ptr"), sym("bp2")],
                                                        1,
                                                        vec![sym("trunc"), sym("i32"), sym("nl")]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp2"), 5]]],
                                                            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("no"), 16]]],
                                                            vec![sym("k"), sym("i64"), 0]
                                                        ],
                                                        vec![
                                                            sym("while"),
                                                            vec![sym("<"), sym("k"), sym("nl")],
                                                            vec![
                                                                sym("store"),
                                                                sym("i64"),
                                                                sym("dp"),
                                                                sym("k"),
                                                                vec![sym("load"), sym("i64"), sym("sp"), sym("k")]
                                                            ],
                                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("ep2"),
                                                        8,
                                                        vec![sym("+"), vec![sym("+"), sym("u2"), 5], sym("nl")]
                                                    ],
                                                    vec![sym("set!"), sym("done"), 1]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("etg"), 2],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("so"), sym("i64"), vec![sym("-"), sym("ew"), 2]],
                                                    vec![sym("sl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("so")], 8]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("u<="), sym("sl"), 56],
                                                        vec![sym("u<="), vec![sym("+"), vec![sym("+"), sym("u2"), 13], sym("sl")], sym("cap2")]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("bp2"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("m2"), 24], sym("u2")]]],
                                                        vec![
                                                            sym("store"),
                                                            sym("i8"),
                                                            vec![sym("i64->ptr"), sym("bp2")],
                                                            0,
                                                            vec![sym("trunc"), sym("i8"), 3]
                                                        ],
                                                        vec![
                                                            sym("store"),
                                                            sym("i32"),
                                                            vec![sym("i64->ptr"), sym("bp2")],
                                                            1,
                                                            vec![sym("trunc"), sym("i32"), sym("sl")]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp2"), 5]]],
                                                                vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("so"), 16]]],
                                                                vec![sym("k"), sym("i64"), 0]
                                                            ],
                                                            vec![
                                                                sym("while"),
                                                                vec![sym("<"), sym("k"), sym("sl")],
                                                                vec![
                                                                    sym("store"),
                                                                    sym("i64"),
                                                                    sym("dp"),
                                                                    sym("k"),
                                                                    vec![sym("load"), sym("i64"), sym("sp"), sym("k")]
                                                                ],
                                                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            sym("ep2"),
                                                            8,
                                                            vec![sym("+"), vec![sym("+"), sym("u2"), 5], sym("sl")]
                                                        ],
                                                        vec![sym("set!"), sym("done"), 1]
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
                            vec![sym("=="), sym("done"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("el"), vec![sym("+"), sym("depth"), 1]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                                    vec![sym("ret")]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 168],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("cnt"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                    ],
                    vec![
                        sym("root"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 16]
                    ],
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                    vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), vec![sym("+"), sym("u"), 5], vec![sym("load"), sym("i64"), sym("ep"), 16]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("bp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]
                            ]
                        ],
                        vec![sym("store"), sym("i8"), sym("bp"), 0, vec![sym("trunc"), sym("i8"), 7]],
                        vec![sym("store"), sym("i32"), sym("bp"), 1, vec![sym("trunc"), sym("i32"), sym("cnt")]],
                        vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 5]]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 7],
                        vec![sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("cnt")],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                            vec![sym("ret")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w2p_enc_hnode", sym("est"), sym("root"), vec![sym("+"), sym("depth"), 1]],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Piece 4 of rt_w2p_enc_val: heap tag-5 subtag dispatch (second half).
// local
fn xa_air_rt_w2p_enc_val_piece_4() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("sub"), 72], vec![sym("=="), sym("sub"), 216]],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("raw0"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                    ],
                    vec![sym("op"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("sub"), 72], 8, 11]],
                    vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                    vec![
                        sym("raw_v"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), sym("sub"), 72],
                                vec![sym("=="), vec![sym("load"), sym("i64"), sym("ep"), 24], 1],
                                vec![sym("=="), vec![sym("shr"), sym("raw0"), 32], 0]
                            ],
                            vec![
                                sym("or"),
                                sym("raw0"),
                                vec![
                                    sym("shl"),
                                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_node_id"]], 0],
                                    32
                                ]
                            ],
                            sym("raw0")
                        ]
                    ],
                    vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                    vec![sym("u"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), vec![sym("+"), sym("u"), 9], vec![sym("load"), sym("i64"), sym("ep"), 16]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("bp"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("+"), vec![sym("+"), sym("m"), 24], sym("u")]]
                            ]
                        ],
                        vec![sym("store"), sym("i8"), sym("bp"), 0, vec![sym("trunc"), sym("i8"), sym("op")]],
                        vec![sym("store"), sym("i64"), sym("bp"), 1, sym("raw_v")],
                        vec![sym("store"), sym("i64"), sym("ep"), 8, vec![sym("+"), sym("u"), 9]],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), sym("op")],
                vec![sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("raw_v")],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("sub"), 136], vec![sym("=="), sym("sub"), 56]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w2p_enc_u8",
                    sym("est"),
                    vec![sym("if"), vec![sym("=="), sym("sub"), 136], 12, 21]
                ],
                vec![sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("n")],
                vec![
                    sym("call-void"),
                    "rt_w2p_enc_bytes",
                    sym("est"),
                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5], 16],
                    vec![sym("shl"), sym("n"), 3]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("sub"), 88], vec![sym("=="), sym("sub"), 184]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w2p_enc_u8",
                    sym("est"),
                    vec![sym("if"), vec![sym("=="), sym("sub"), 88], 16, 17]
                ],
                vec![sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("n")],
                vec![
                    sym("call-void"),
                    "rt_w2p_enc_bytes",
                    sym("est"),
                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5], 16],
                    vec![sym("shl"), sym("n"), 2]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 248],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("n"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                    ]
                ],
                vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 18],
                vec![sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("n")],
                vec![
                    sym("call-void"),
                    "rt_w2p_enc_bytes",
                    sym("est"),
                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5], 16],
                    sym("n")
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("sub"), 120], vec![sym("=="), sym("sub"), 152]],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("nf"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 16], 3]
                    ],
                    vec![
                        sym("tval"),
                        sym("val"),
                        vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w2p_enc_u8",
                    sym("est"),
                    vec![sym("if"), vec![sym("=="), sym("sub"), 120], 13, 14]
                ],
                vec![sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("nf")],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                    vec![sym("ret")]
                ],
                vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("tval"), vec![sym("+"), sym("depth"), 1]],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                    vec![sym("ret")]
                ],
                vec![
                    sym("call-void"),
                    "rt_w2p_enc_bytes",
                    sym("est"),
                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5], 16],
                    vec![sym("shl"), sym("nf"), 3]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 64],
            vec![sym("progn"), vec![sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0], vec![sym("ret")]]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 200],
            vec![
                sym("let*"),
                vec![
                    vec![sym("op2"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]],
                    vec![sym("bstr"), sym("val"), vec![sym("load"), sym("val"), sym("op2"), 8]],
                    vec![sym("off"), sym("i64"), vec![sym("load"), sym("i64"), sym("op2"), 16]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), sym("op2"), 24]]
                ],
                vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 15],
                vec![sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("slen")],
                vec![
                    sym("call-void"),
                    "rt_w2p_enc_bytes",
                    sym("est"),
                    vec![
                        sym("+"),
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bstr")], 2], 16],
                        sym("off")
                    ],
                    sym("slen")
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("sub"), 176],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("is_rem"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 24]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("is_rem"), 1],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0], vec![sym("ret")]]
                ],
                vec![sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 9],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                    vec![sym("ret")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("pend"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 16]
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
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pend"), 64]], 0, 1],
                            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pend"), 56]], 0, 1],
                            vec![
                                sym("let"),
                                vec![vec![sym("m_cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("m_cur"), 0],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("m_cur")],
                                        16,
                                        vec![
                                            sym("or"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m_cur")], 16],
                                            vec![sym("shl"), 1, 60]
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
                                sym("fslot"),
                                sym("val"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 19],
                        vec![sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("pend")],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                            vec![sym("ret")]
                        ],
                        vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("fslot"), vec![sym("+"), sym("depth"), 1]],
                        vec![sym("ret")]
                    ]
                ]
            ]
        ]
    ]
}

/// Piece 5 of rt_w2p_enc_val: remaining immediate tags and unserializable fallback.
// local
fn xa_air_rt_w2p_enc_val_piece_5() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 6],
            vec![
                sym("let*"),
                vec![
                    vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 6]]],
                    vec![sym("sign"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 8]],
                    vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), sym("op"), 16]]
                ],
                vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 2],
                vec![sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("sign")],
                vec![sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("nl")],
                vec![
                    sym("call-void"),
                    "rt_w2p_enc_bytes",
                    sym("est"),
                    vec![sym("+"), vec![sym("-"), sym("w"), 6], 24],
                    vec![sym("shl"), sym("nl"), 2]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("tg"), 4],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("is_rem"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 24]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("is_rem"), 1],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 48], 0]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0], vec![sym("ret")]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 4]]],
                        vec![sym("fn_p"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                        vec![sym("ar"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 16]],
                        vec![sym("nenv"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 24]],
                        vec![sym("sv"), sym("val"), vec![sym("load"), sym("val"), sym("cp"), 32]],
                        vec![sym("i"), sym("i64"), 0]
                    ],
                    vec![sym("call-void"), "rt_w2p_enc_u8", sym("est"), 20],
                    vec![sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("fn_p")],
                    vec![sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("ar")],
                    vec![sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("nenv")],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                        vec![sym("ret")]
                    ],
                    vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("sv"), vec![sym("+"), sym("depth"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("nenv")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ev"),
                                    sym("val"),
                                    vec![
                                        sym("loadx"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 4]],
                                        sym("i"),
                                        8,
                                        40
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("ev"), vec![sym("+"), sym("depth"), 1]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("ret")]
                ]
            ]
        ],
        vec![sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0]
    ]
}

/// Rebuilds rt_w2p_enc_val from quoted pieces so every helper stays under the size cap.
// local
fn xa_air_rt_w2p_enc_val_form() -> Val {
    xa_air_rt_w2p_concat(
        vec![
            vec![
                sym("routine"),
                "rt_w2p_enc_val",
                vec![vec![sym("est"), sym("i64")], vec![sym("v"), sym("val")], vec![sym("depth"), sym("i64")]],
                sym("->"),
                None,
                vec![sym("attrs"), sym("noguard")],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("tc"), sym("i64"), vec![sym("tc-load"), sym("base")]],
                        vec![sym("slim"), sym("i64"), vec![sym("tc-load"), sym("stack-limit")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 320]], 0],
                            2
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("f"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0],
                                        1
                                    ]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 328]], 0, sym("f")],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("f"), 0],
                                vec![sym("progn"), vec![sym("call-void"), "rt_w2p_enc_abort", sym("est"), 4], vec![sym("ret")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("slim"), 0],
                            vec![sym("u<="), vec![sym("fp-get")], sym("slim")]
                        ],
                        vec![sym("progn"), vec![sym("call-void"), "rt_w2p_enc_abort", sym("est"), 3], vec![sym("ret")]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("est")], 0], 0],
                    vec![sym("ret")]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("depth"), 256],
                    vec![sym("progn"), vec![sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0], vec![sym("ret")]]
                ]
            ],
            vec![
                xa_air_rt_w2p_concat(
                    vec![
                        xa_air_rt_w2p_enc_val_piece_1(),
                        xa_air_rt_w2p_enc_val_piece_2(),
                        vec![
                            xa_air_rt_w2p_concat(
                                vec![
                                    vec![sym("if"), vec![sym("=="), sym("tg"), 5]],
                                    vec![xa_air_rt_w2p_concat(vec![xa_air_rt_w2p_enc_val_piece_3(), xa_air_rt_w2p_enc_val_piece_4()])]
                                ]
                            )
                        ],
                        xa_air_rt_w2p_enc_val_piece_5()
                    ]
                )
            ]
        ]
    )
}

/// Part 14 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_encode_impl .. rt_w2p_dec_fail (4 routines).
// local
fn xa_air_rt_w2p_lock_part_14() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w2p_encode_impl",
            vec![vec![sym("v"), sym("val")], vec![sym("is_remote"), sym("i64")]],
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
                vec![sym("ret"), 0, 1]
            ],
            vec![
                sym("let"),
                vec![vec![sym("msg"), sym("i64"), vec![sym("call"), "rt_w2p_msg_alloc", 0]]],
                vec![sym("if"), vec![sym("=="), sym("msg"), 0], vec![sym("ret"), 0, 2]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("est"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 56]]],
                        vec![sym("ep"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("ep"), 0, sym("msg")],
                    vec![sym("store"), sym("i64"), sym("ep"), 8, 0],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("ep"),
                        16,
                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("msg")], 8], 24]
                    ],
                    vec![sym("store"), sym("i64"), sym("ep"), 24, vec![sym("and"), sym("is_remote"), 255]],
                    vec![sym("store"), sym("i64"), sym("ep"), 32, 1],
                    vec![sym("store"), sym("i64"), sym("ep"), 40, 0],
                    vec![sym("store"), sym("i64"), sym("ep"), 48, vec![sym("shr"), sym("is_remote"), 8]],
                    vec![sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("v"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ep2"), sym("ptr"), vec![sym("i64->ptr"), sym("est")]],
                            vec![sym("fmsg"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep2"), 0]],
                            vec![sym("used"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep2"), 8]],
                            vec![sym("ek"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep2"), 40]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("fmsg"), 0], vec![sym("ret"), 0, sym("ek")]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("old_fl"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fmsg")], 16]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("fmsg")],
                                16,
                                vec![sym("or"), vec![sym("and"), sym("old_fl"), vec![sym("shl"), 1, 60]], sym("used")]
                            ],
                            vec![sym("ret"), sym("fmsg"), 0]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wire_encode_status",
            vec![vec![sym("v"), sym("val")], vec![sym("is_remote"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("fmsg"), sym("i64")], vec![sym("ek"), sym("i64")]],
                vec![sym("call"), "rt_w2p_encode_impl", sym("v"), sym("is_remote")],
                vec![sym("ret"), sym("fmsg"), vec![sym("if"), vec![sym("!="), sym("fmsg"), 0], 1, 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_wire_encode",
            vec![vec![sym("v"), sym("val")], vec![sym("is_remote"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("fmsg"), sym("i64")], vec![sym("ek"), sym("i64")]],
                vec![sym("call"), "rt_w2p_encode_impl", sym("v"), sym("is_remote")],
                vec![sym("if"), vec![sym("!="), sym("fmsg"), 0], vec![sym("ret"), sym("fmsg")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ek"), 1],
                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_eb_escape"]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ek"), 2],
                        vec![sym("call-void"), "rt_gc_oom"],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ek"), 3],
                            vec![sym("call-void"), "rt_sb_stack_err"],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ek"), 4],
                                vec![sym("call-void"), "rt_sandbox_fuel_err"],
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_unser"]]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w2p_dec_fail",
            vec![vec![sym("cst"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cst")]]],
                vec![sym("store"), sym("i64"), sym("cp"), 16, 0],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("cp"), 24], 0],
                    vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_msg_err"]]
                ],
                vec![sym("ret"), vec![None]]
            ]
        ]
    ]
}

/// Piece 1 of rt_w2p_dec_val: wire tag fetch and primitive/string/symbol decoders.
// local
fn xa_air_rt_w2p_dec_val_piece_1() -> Val {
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
        vec![sym("store"), sym("i64"), sym("cp"), 0, sym("cur")],
        vec![
            sym("if"),
            vec![sym("=="), sym("op"), 1],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("cur"), 8], sym("end")],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("xv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("cur"), 8]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("sar"), vec![sym("shl"), sym("xv"), 3], 3], sym("xv")],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("xv"), 3]]]
                ]
            ]
        ],
        vec![sym("if"), vec![sym("=="), sym("op"), 0], vec![sym("ret"), vec![None]]],
        vec![
            sym("if"),
            vec![sym("=="), sym("op"), 5],
            vec![
                sym("let"),
                vec![
                    vec![sym("rlst"), sym("val"), vec![None]],
                    vec![sym("cont"), sym("i64"), 1],
                    vec![
                        sym("sb_fast"),
                        sym("b1"),
                        vec![
                            sym("and"),
                            vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![sym("<"), sym("depth"), 256]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cont"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("el"), sym("val"), vec![None]],
                            vec![sym("c0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0]],
                            vec![sym("e0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 8]],
                            vec![sym("fast"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), sym("sb_fast"), vec![sym("u<"), sym("c0"), sym("e0")]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("eop"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("c0")], 0]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("eop"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0, vec![sym("+"), sym("c0"), 1]],
                                        vec![sym("set!"), sym("fast"), 1]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), sym("eop"), 1],
                                            vec![sym("u<="), vec![sym("+"), sym("c0"), 9], sym("e0")]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("xv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c0")], 1]]],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("xv"), 3], 3], sym("xv")],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0, vec![sym("+"), sym("c0"), 9]],
                                                    vec![sym("set!"), sym("el"), vec![sym("fix-word"), vec![sym("shl"), sym("xv"), 3]]],
                                                    vec![sym("set!"), sym("fast"), 1]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), sym("eop"), 4],
                                                vec![sym("u<="), vec![sym("+"), sym("c0"), 5], sym("e0")]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("slen"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("c0")], 1]]
                                                    ],
                                                    vec![sym("p0"), sym("i64"), vec![sym("+"), sym("c0"), 5]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("u<="), sym("slen"), 4096],
                                                        vec![sym("u<="), vec![sym("+"), sym("p0"), sym("slen")], sym("e0")]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("cst")],
                                                            0,
                                                            vec![sym("+"), sym("p0"), sym("slen")]
                                                        ],
                                                        vec![sym("set!"), sym("el"), vec![sym("call"), "rt_intern_buf_ptr", sym("p0"), sym("slen")]],
                                                        vec![sym("set!"), sym("fast"), 1]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), sym("eop"), 3],
                                                    vec![sym("u<="), vec![sym("+"), sym("c0"), 5], sym("e0")]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("slen"),
                                                            sym("i64"),
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("c0")], 1]]
                                                        ],
                                                        vec![sym("p0"), sym("i64"), vec![sym("+"), sym("c0"), 5]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("u<="), sym("slen"), 67108864],
                                                            vec![sym("u<="), vec![sym("+"), sym("p0"), sym("slen")], sym("e0")]
                                                        ],
                                                        vec![
                                                            sym("progn"),
                                                            vec![
                                                                sym("store"),
                                                                sym("i64"),
                                                                vec![sym("i64->ptr"), sym("cst")],
                                                                0,
                                                                vec![sym("+"), sym("p0"), sym("slen")]
                                                            ],
                                                            vec![sym("set!"), sym("el"), vec![sym("call"), "rt_w1s_str_from_buf", sym("p0"), sym("slen")]],
                                                            vec![sym("set!"), sym("fast"), 1]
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
                            sym("if"),
                            vec![sym("=="), sym("fast"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("el"),
                                    vec![sym("call"), "rt_w2p_dec_val", sym("cst"), vec![sym("+"), sym("depth"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 16], 0],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("hp0"), sym("i64"), vec![sym("hp-get")]],
                                vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("hp0"), 24]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u>="), sym("nxt"), sym("hp0")],
                                    vec![sym("u<="), sym("nxt"), vec![sym("hl-get")]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("hp0")]]],
                                    vec![sym("hp-set"), sym("nxt")],
                                    vec![sym("store"), sym("i64"), sym("pp"), 0, 6152],
                                    vec![sym("store"), sym("val"), sym("pp"), 8, sym("el")],
                                    vec![sym("store"), sym("val"), sym("pp"), 16, sym("rlst")],
                                    vec![sym("set!"), sym("rlst"), vec![sym("i64->val"), vec![sym("or"), sym("hp0"), 1]]]
                                ],
                                vec![sym("set!"), sym("rlst"), vec![sym("call"), "rt_b_cons", sym("el"), sym("rlst")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("nc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0]],
                            vec![sym("ne"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 8]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>="), sym("nc"), sym("ne")],
                            vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("nc")], 0]],
                                5
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0, vec![sym("+"), sym("nc"), 1]],
                            vec![sym("set!"), sym("cont"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("tl"), sym("val"), vec![None]],
                        vec![sym("c1"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0]],
                        vec![sym("e1"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 8]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            sym("sb_fast"),
                            vec![sym("u<"), sym("c1"), sym("e1")],
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("c1")], 0]],
                                0
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0, vec![sym("+"), sym("c1"), 1]],
                        vec![
                            sym("progn"),
                            vec![
                                sym("set!"),
                                sym("tl"),
                                vec![sym("call"), "rt_w2p_dec_val", sym("cst"), vec![sym("+"), sym("depth"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 16], 0],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("acc"), sym("val"), sym("tl")],
                            vec![sym("rc"), sym("val"), sym("rlst")],
                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                            vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), vec![sym("and"), vec![sym("val->i64"), sym("rc")], 7], 1],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("rc")], 1]],
                                    vec![sym("nx"), sym("val"), vec![sym("load"), sym("val"), vec![sym("i64->ptr"), sym("obj")], 16]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("u>="), sym("obj"), sym("ns")], vec![sym("u<"), sym("obj"), sym("ne")]],
                                    vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("obj")], 16, sym("acc")],
                                    vec![
                                        sym("call-void"),
                                        "rt_rem_slot",
                                        vec![sym("+"), sym("obj"), 16],
                                        vec![sym("val->i64"), sym("acc")]
                                    ]
                                ],
                                vec![sym("set!"), sym("acc"), sym("rc")],
                                vec![sym("set!"), sym("rc"), sym("nx")]
                            ]
                        ],
                        vec![sym("ret"), sym("acc")]
                    ]
                ]
            ]
        ]
    ]
}

/// Piece 2 of rt_w2p_dec_val: f64, pid, and cons/list decoders.
// local
fn xa_air_rt_w2p_dec_val_piece_2() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), sym("op"), 3],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                        ],
                        vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 4]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("slen"), 67108864],
                            vec![sym("u>"), vec![sym("+"), sym("p0"), sym("slen")], sym("end")]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p0"), sym("slen")]],
                    vec![sym("ret"), vec![sym("call"), "rt_w1s_str_from_buf", sym("p0"), sym("slen")]]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("op"), 4],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                        ],
                        vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 4]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("slen"), 4096],
                            vec![sym("u>"), vec![sym("+"), sym("p0"), sym("slen")], sym("end")]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p0"), sym("slen")]],
                    vec![sym("ret"), vec![sym("call"), "rt_intern_buf_ptr", sym("p0"), sym("slen")]]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("op"), 6],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cnt"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                        ],
                        vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 4]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("cnt"), 33554432],
                            vec![sym("u>"), sym("cnt"), vec![sym("-"), sym("end"), sym("p0")]]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, sym("p0")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
                            vec![
                                sym("sb_fast"),
                                sym("b1"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                    vec![sym("<"), sym("depth"), 256]
                                ]
                            ],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("cnt")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("el"), sym("val"), vec![None]],
                                    vec![sym("c0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0]],
                                    vec![sym("e0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 8]],
                                    vec![sym("fast"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), sym("sb_fast"), vec![sym("u<"), sym("c0"), sym("e0")]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("eop"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("c0")], 0]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("eop"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0, vec![sym("+"), sym("c0"), 1]],
                                                vec![sym("set!"), sym("fast"), 1]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), sym("eop"), 1],
                                                    vec![sym("u<="), vec![sym("+"), sym("c0"), 9], sym("e0")]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("xv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c0")], 1]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("xv"), 3], 3], sym("xv")],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0, vec![sym("+"), sym("c0"), 9]],
                                                            vec![sym("set!"), sym("el"), vec![sym("fix-word"), vec![sym("shl"), sym("xv"), 3]]],
                                                            vec![sym("set!"), sym("fast"), 1]
                                                        ]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("=="), sym("eop"), 4],
                                                        vec![sym("u<="), vec![sym("+"), sym("c0"), 5], sym("e0")]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![
                                                            vec![
                                                                sym("slen"),
                                                                sym("i64"),
                                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("c0")], 1]]
                                                            ],
                                                            vec![sym("sp0"), sym("i64"), vec![sym("+"), sym("c0"), 5]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("u<="), sym("slen"), 4096],
                                                                vec![sym("u<="), vec![sym("+"), sym("sp0"), sym("slen")], sym("e0")]
                                                            ],
                                                            vec![
                                                                sym("progn"),
                                                                vec![
                                                                    sym("store"),
                                                                    sym("i64"),
                                                                    vec![sym("i64->ptr"), sym("cst")],
                                                                    0,
                                                                    vec![sym("+"), sym("sp0"), sym("slen")]
                                                                ],
                                                                vec![sym("set!"), sym("el"), vec![sym("call"), "rt_intern_buf_ptr", sym("sp0"), sym("slen")]],
                                                                vec![sym("set!"), sym("fast"), 2]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), sym("eop"), 3],
                                                            vec![sym("u<="), vec![sym("+"), sym("c0"), 5], sym("e0")]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("slen"),
                                                                    sym("i64"),
                                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("c0")], 1]]
                                                                ],
                                                                vec![sym("sp0"), sym("i64"), vec![sym("+"), sym("c0"), 5]]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![
                                                                    sym("and"),
                                                                    vec![sym("u<="), sym("slen"), 67108864],
                                                                    vec![sym("u<="), vec![sym("+"), sym("sp0"), sym("slen")], sym("e0")]
                                                                ],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![
                                                                        sym("store"),
                                                                        sym("i64"),
                                                                        vec![sym("i64->ptr"), sym("cst")],
                                                                        0,
                                                                        vec![sym("+"), sym("sp0"), sym("slen")]
                                                                    ],
                                                                    vec![sym("set!"), sym("el"), vec![sym("call"), "rt_w1s_str_from_buf", sym("sp0"), sym("slen")]],
                                                                    vec![sym("set!"), sym("fast"), 2]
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
                                    sym("if"),
                                    vec![sym("=="), sym("fast"), 1],
                                    vec![
                                        sym("storex"),
                                        sym("val"),
                                        vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 5]],
                                        sym("i"),
                                        8,
                                        16,
                                        sym("el")
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("fast"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("set!"),
                                                    sym("el"),
                                                    vec![sym("call"), "rt_w2p_dec_val", sym("cst"), vec![sym("+"), sym("depth"), 1]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 16], 0],
                                                    vec![sym("ret"), vec![None]]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("vobj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 5]],
                                                vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                                                vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("and"), vec![sym("u>="), sym("vobj"), sym("ns")], vec![sym("u<"), sym("vobj"), sym("ne")]],
                                                vec![sym("storex"), sym("val"), vec![sym("i64->ptr"), sym("vobj")], sym("i"), 8, 16, sym("el")],
                                                vec![
                                                    sym("call-void"),
                                                    "rt_rem_slot",
                                                    vec![sym("+"), sym("vobj"), vec![sym("+"), 16, vec![sym("shl"), sym("i"), 3]]],
                                                    vec![sym("val->i64"), sym("el")]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Piece 3 of rt_w2p_dec_val: map, vector, and packed-vector decoders.
// local
fn xa_air_rt_w2p_dec_val_piece_3() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), sym("op"), 7],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("cnt"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                        ],
                        vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 4]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("cnt"), 16777216],
                            vec![sym("u>"), vec![sym("shl"), sym("cnt"), 1], vec![sym("-"), sym("end"), sym("p0")]]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, sym("p0")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("m"), sym("val"), vec![sym("call"), "rt_b_make_map"]],
                            vec![
                                sym("sb_fast"),
                                sym("b1"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 2],
                                    vec![sym("<"), sym("depth"), 256]
                                ]
                            ],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("cnt")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("mk"), sym("val"), vec![None]],
                                    vec![sym("c0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0]],
                                    vec![sym("e0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 8]],
                                    vec![sym("kfast"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), sym("sb_fast"), vec![sym("u<"), sym("c0"), sym("e0")]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("kop"),
                                                sym("i64"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("c0")], 0]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), sym("kop"), 4],
                                                vec![sym("u<="), vec![sym("+"), sym("c0"), 5], sym("e0")]
                                            ],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("slen"),
                                                        sym("i64"),
                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("c0")], 1]]
                                                    ],
                                                    vec![sym("kp0"), sym("i64"), vec![sym("+"), sym("c0"), 5]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("u<="), sym("slen"), 4096],
                                                        vec![sym("u<="), vec![sym("+"), sym("kp0"), sym("slen")], sym("e0")]
                                                    ],
                                                    vec![
                                                        sym("progn"),
                                                        vec![
                                                            sym("store"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("cst")],
                                                            0,
                                                            vec![sym("+"), sym("kp0"), sym("slen")]
                                                        ],
                                                        vec![sym("set!"), sym("mk"), vec![sym("call"), "rt_intern_buf_ptr", sym("kp0"), sym("slen")]],
                                                        vec![sym("set!"), sym("kfast"), 1]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("=="), sym("kop"), 1],
                                                    vec![sym("u<="), vec![sym("+"), sym("c0"), 9], sym("e0")]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("xv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c0")], 1]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("xv"), 3], 3], sym("xv")],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0, vec![sym("+"), sym("c0"), 9]],
                                                            vec![sym("set!"), sym("mk"), vec![sym("fix-word"), vec![sym("shl"), sym("xv"), 3]]],
                                                            vec![sym("set!"), sym("kfast"), 1]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("kfast"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("mk"),
                                            vec![sym("call"), "rt_w2p_dec_val", sym("cst"), vec![sym("+"), sym("depth"), 1]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 16], 0],
                                            vec![sym("ret"), vec![None]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("mv"), sym("val"), vec![None]],
                                        vec![sym("c1"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0]],
                                        vec![sym("e1"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 8]],
                                        vec![sym("vfast"), sym("i64"), 0]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), sym("sb_fast"), vec![sym("u<"), sym("c1"), sym("e1")]],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("vop"),
                                                    sym("i64"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("c1")], 0]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("vop"), 0],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0, vec![sym("+"), sym("c1"), 1]],
                                                    vec![sym("set!"), sym("vfast"), 1]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("and"),
                                                        vec![sym("=="), sym("vop"), 1],
                                                        vec![sym("u<="), vec![sym("+"), sym("c1"), 9], sym("e1")]
                                                    ],
                                                    vec![
                                                        sym("let"),
                                                        vec![vec![sym("xv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("c1")], 1]]],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), vec![sym("sar"), vec![sym("shl"), sym("xv"), 3], 3], sym("xv")],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0, vec![sym("+"), sym("c1"), 9]],
                                                                vec![sym("set!"), sym("mv"), vec![sym("fix-word"), vec![sym("shl"), sym("xv"), 3]]],
                                                                vec![sym("set!"), sym("vfast"), 1]
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), sym("vop"), 3],
                                                            vec![sym("u<="), vec![sym("+"), sym("c1"), 5], sym("e1")]
                                                        ],
                                                        vec![
                                                            sym("let"),
                                                            vec![
                                                                vec![
                                                                    sym("slen"),
                                                                    sym("i64"),
                                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("c1")], 1]]
                                                                ],
                                                                vec![sym("vp0"), sym("i64"), vec![sym("+"), sym("c1"), 5]]
                                                            ],
                                                            vec![
                                                                sym("if"),
                                                                vec![
                                                                    sym("and"),
                                                                    vec![sym("u<="), sym("slen"), 67108864],
                                                                    vec![sym("u<="), vec![sym("+"), sym("vp0"), sym("slen")], sym("e1")]
                                                                ],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![
                                                                        sym("store"),
                                                                        sym("i64"),
                                                                        vec![sym("i64->ptr"), sym("cst")],
                                                                        0,
                                                                        vec![sym("+"), sym("vp0"), sym("slen")]
                                                                    ],
                                                                    vec![sym("set!"), sym("mv"), vec![sym("call"), "rt_w1s_str_from_buf", sym("vp0"), sym("slen")]],
                                                                    vec![sym("set!"), sym("vfast"), 1]
                                                                ]
                                                            ]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("=="), sym("vop"), 4],
                                                                vec![sym("u<="), vec![sym("+"), sym("c1"), 5], sym("e1")]
                                                            ],
                                                            vec![
                                                                sym("let"),
                                                                vec![
                                                                    vec![
                                                                        sym("slen"),
                                                                        sym("i64"),
                                                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("c1")], 1]]
                                                                    ],
                                                                    vec![sym("vp0"), sym("i64"), vec![sym("+"), sym("c1"), 5]]
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![
                                                                        sym("and"),
                                                                        vec![sym("u<="), sym("slen"), 4096],
                                                                        vec![sym("u<="), vec![sym("+"), sym("vp0"), sym("slen")], sym("e1")]
                                                                    ],
                                                                    vec![
                                                                        sym("progn"),
                                                                        vec![
                                                                            sym("store"),
                                                                            sym("i64"),
                                                                            vec![sym("i64->ptr"), sym("cst")],
                                                                            0,
                                                                            vec![sym("+"), sym("vp0"), sym("slen")]
                                                                        ],
                                                                        vec![sym("set!"), sym("mv"), vec![sym("call"), "rt_intern_buf_ptr", sym("vp0"), sym("slen")]],
                                                                        vec![sym("set!"), sym("vfast"), 1]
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
                                        sym("if"),
                                        vec![sym("=="), sym("vfast"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("set!"),
                                                sym("mv"),
                                                vec![sym("call"), "rt_w2p_dec_val", sym("cst"), vec![sym("+"), sym("depth"), 1]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 16], 0],
                                                vec![sym("ret"), vec![None]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("m"), vec![sym("call"), "rt_fbip_map_put", sym("m"), sym("mk"), sym("mv")]]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("op"), 10],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("is_rem"), 0],
                        vec![sym("u>"), vec![sym("+"), sym("cur"), 8], sym("end")]
                    ],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sv"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                        vec![sym("m"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("sv"), 2], 16]]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("cur"), 8]],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_w2p_sbin_register", sym("m")], 0],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), vec![sym("+"), sym("m"), 16], 2]]]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("op"), 8], vec![sym("=="), sym("op"), 11]],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("cur"), 8], sym("end")],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("raw0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                        vec![sym("hdr"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("op"), 8], 4168, 4312]],
                        vec![
                            sym("raw_v"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("op"), 8],
                                    vec![sym("!="), sym("is_rem"), 0],
                                    vec![sym("=="), vec![sym("shr"), sym("raw0"), 32], 0]
                                ],
                                vec![sym("or"), sym("raw0"), -4294967296],
                                sym("raw0")
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("cur"), 8]],
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", 16]]],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, sym("hdr")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8, sym("raw_v")],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                    ]
                ]
            ]
        ]
    ]
}

/// Piece 4 of rt_w2p_dec_val: remaining container, bigint, and fallback decoders.
// local
fn xa_air_rt_w2p_dec_val_piece_4() -> Val {
    vec![
        vec![
            sym("if"),
            vec![sym("=="), sym("op"), 2],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("cur"), 12], sym("end")],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sign"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                        vec![
                            sym("nl"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 8]]
                        ],
                        vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 12]],
                        vec![sym("lbytes"), sym("i64"), vec![sym("shl"), sym("nl"), 2]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("and"), vec![sym("!="), sym("sign"), 1], vec![sym("!="), sym("sign"), -1]],
                            vec![sym("=="), sym("nl"), 0],
                            vec![sym("u>"), sym("nl"), 65536],
                            vec![sym("u>"), vec![sym("+"), sym("p0"), sym("lbytes")], sym("end")]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("loadx"), sym("i32"), vec![sym("i64->ptr"), sym("p0")], vec![sym("-"), sym("nl"), 1], 4, 0],
                            0
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p0"), sym("lbytes")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("totb"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("+"), vec![sym("+"), 24, sym("lbytes")], 7], -8]
                            ],
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                            vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 48]],
                        vec![sym("store"), sym("i64"), sym("pp"), 8, sym("sign")],
                        vec![sym("store"), sym("i64"), sym("pp"), 16, sym("nl")],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("totb"), 24],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("totb")]], -8, 0]
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 24]],
                            vec![sym("i64->ptr"), sym("p0")],
                            sym("lbytes")
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("call"), "rt_big_norm", vec![sym("i64->val"), vec![sym("or"), sym("p"), 6]]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![
                sym("or"),
                vec![sym("=="), sym("op"), 12],
                vec![sym("=="), sym("op"), 21],
                vec![sym("=="), sym("op"), 16],
                vec![sym("=="), sym("op"), 17],
                vec![sym("=="), sym("op"), 18]
            ],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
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
                                vec![sym("if"), vec![sym("=="), sym("op"), 18], 1, 4]
                            ]
                        ],
                        vec![
                            sym("maxc"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("op"), 12], vec![sym("=="), sym("op"), 21]],
                                33554430,
                                vec![sym("if"), vec![sym("=="), sym("op"), 18], 268435456, 134217724]
                            ]
                        ],
                        vec![
                            sym("sub"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("op"), 12],
                                136,
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("op"), 21],
                                    56,
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("op"), 16],
                                        88,
                                        vec![sym("if"), vec![sym("=="), sym("op"), 17], 184, 248]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("dbytes"), sym("i64"), vec![sym("*"), sym("cnt"), sym("eb")]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("cnt"), sym("maxc")],
                            vec![sym("u>"), vec![sym("+"), sym("p0"), sym("dbytes")], sym("end")]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p0"), sym("dbytes")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("totb"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("+"), vec![sym("+"), 16, sym("dbytes")], 7], -8]
                            ],
                            vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("p")],
                            0,
                            vec![sym("or"), vec![sym("shl"), sym("totb"), 8], sym("sub")]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 8, sym("cnt")],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("totb"), 16],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("totb")]], -8, 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("dbytes"), 0],
                            vec![
                                sym("memcpy"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                                vec![sym("i64->ptr"), sym("p0")],
                                sym("dbytes")
                            ]
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("or"), vec![sym("=="), sym("op"), 13], vec![sym("=="), sym("op"), 14]],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("nf"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                        ],
                        vec![sym("sub"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("op"), 13], 120, 152]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("nf"), 33554432],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("cur"), 4]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("tval"),
                                sym("val"),
                                vec![sym("call"), "rt_w2p_dec_val", sym("cst"), vec![sym("+"), sym("depth"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 16], 0],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("val->i64"), sym("tval")], 7], 3],
                            vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("c2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 0]],
                                vec![sym("e2"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 8]],
                                vec![sym("dbytes"), sym("i64"), vec![sym("shl"), sym("nf"), 3]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), vec![sym("+"), sym("c2"), sym("dbytes")], sym("e2")],
                                vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("cst")],
                                0,
                                vec![sym("+"), sym("c2"), sym("dbytes")]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, sym("dbytes")]],
                                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("p")],
                                    0,
                                    vec![sym("or"), vec![sym("shl"), sym("totb"), 8], sym("sub")]
                                ],
                                vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("p")], 8, sym("tval")],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("dbytes"), 0],
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("p"), 16]],
                                        vec![sym("i64->ptr"), sym("c2")],
                                        sym("dbytes")
                                    ]
                                ],
                                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("op"), 15],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![sym("u>"), vec![sym("+"), sym("cur"), 4], sym("end")],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("slen"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 0]]
                        ],
                        vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 4]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("slen"), 67108864],
                            vec![sym("u>"), vec![sym("+"), sym("p0"), sym("slen")], sym("end")]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("p0"), sym("slen")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("bstr"), sym("val"), vec![sym("call"), "rt_w1s_str_from_buf", sym("p0"), sym("slen")]],
                            vec![sym("sp"), sym("i64"), vec![sym("call"), "rt_alloc", 32]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0, 8392],
                        vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("sp")], 8, sym("bstr")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 16, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 24, sym("slen")],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("sp"), 5]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("op"), 19],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("is_rem"), 0],
                        vec![sym("u>"), vec![sym("+"), sym("cur"), 8], sym("end")]
                    ],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("pend"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, vec![sym("+"), sym("cur"), 8]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("fslot"),
                                sym("val"),
                                vec![sym("call"), "rt_w2p_dec_val", sym("cst"), vec![sym("+"), sym("depth"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 16], 0],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("fp"), sym("i64"), vec![sym("call"), "rt_alloc", 24]]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, 6320],
                            vec![sym("store"), sym("val"), vec![sym("i64->ptr"), sym("fp")], 8, sym("fslot")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 16, sym("pend")],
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
                                    vec![sym("=="), vec![sym("call"), "rt_w1s_fut_weak_reg", sym("fp"), sym("pend"), 0], 0],
                                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]],
                                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pend"), 56]], 0, 1]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("fp"), 5]]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("if"),
            vec![sym("=="), sym("op"), 20],
            vec![
                sym("progn"),
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), sym("is_rem"), 0],
                        vec![sym("u>"), vec![sym("+"), sym("cur"), 20], sym("end")]
                    ],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("fn_p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                        vec![sym("ar"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8]],
                        vec![
                            sym("nenv"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("cur")], 16]]
                        ],
                        vec![sym("p0"), sym("i64"), vec![sym("+"), sym("cur"), 20]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("nenv"), 65536],
                            vec![sym("u>"), sym("nenv"), vec![sym("-"), sym("end"), sym("p0")]]
                        ],
                        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                    ],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, sym("p0")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("sv"),
                                sym("val"),
                                vec![sym("call"), "rt_w2p_dec_val", sym("cst"), vec![sym("+"), sym("depth"), 1]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 16], 0],
                            vec![sym("ret"), vec![None]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("clo"),
                                    sym("val"),
                                    vec![sym("call"), "rt_alloc_clo", sym("fn_p"), sym("ar"), sym("nenv"), sym("sv")]
                                ],
                                vec![sym("i"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("nenv")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("ev"),
                                            sym("val"),
                                            vec![sym("call"), "rt_w2p_dec_val", sym("cst"), vec![sym("+"), sym("depth"), 1]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cst")], 16], 0],
                                        vec![sym("ret"), vec![None]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("cobj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("clo")], 4]],
                                            vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                                            vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym("u>="), sym("cobj"), sym("ns")], vec![sym("u<"), sym("cobj"), sym("ne")]],
                                            vec![sym("storex"), sym("val"), vec![sym("i64->ptr"), sym("cobj")], sym("i"), 8, 40, sym("ev")],
                                            vec![
                                                sym("call-void"),
                                                "rt_rem_slot",
                                                vec![sym("+"), sym("cobj"), vec![sym("+"), 40, vec![sym("shl"), sym("i"), 3]]],
                                                vec![sym("val->i64"), sym("ev")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![sym("ret"), sym("clo")]
                        ]
                    ]
                ]
            ]
        ],
        vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
    ]
}

/// Rebuilds rt_w2p_dec_val from quoted pieces so every helper stays under the size cap.
// local
fn xa_air_rt_w2p_dec_val_form() -> Val {
    xa_air_rt_w2p_concat(
        vec![
            vec![
                sym("routine"),
                "rt_w2p_dec_val",
                vec![vec![sym("cst"), sym("i64")], vec![sym("depth"), sym("i64")]],
                sym("->"),
                vec![sym("val")],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("depth"), 256],
                    vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1s_sb_tick"]
                ]
            ],
            vec![
                xa_air_rt_w2p_concat(
                    vec![
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cst")]],
                                vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 0]],
                                vec![sym("end"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 8]],
                                vec![sym("is_rem"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp"), 24]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>="), sym("cur"), sym("end")],
                                vec![sym("ret"), vec![sym("call"), "rt_w2p_dec_fail", sym("cst")]]
                            ]
                        ],
                        vec![
                            xa_air_rt_w2p_concat(
                                vec![
                                    xa_air_rt_w2p_dec_val_piece_1(),
                                    xa_air_rt_w2p_dec_val_piece_2(),
                                    xa_air_rt_w2p_dec_val_piece_3(),
                                    xa_air_rt_w2p_dec_val_piece_4()
                                ]
                            )
                        ]
                    ]
                )
            ]
        ]
    )
}

/// Part 15 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_wire_decode .. rt_xheap_copy (2 routines).
// local
fn xa_air_rt_w2p_lock_part_15() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_wire_decode",
            vec![vec![sym("msg"), sym("i64")]],
            sym("->"),
            vec![sym("val"), sym("i64")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("mp"), sym("ptr"), vec![sym("i64->ptr"), sym("msg")]],
                    vec![sym("fl"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), 16]],
                    vec![sym("is_rem"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("fl"), 62], 1]],
                    vec![sym("plen"), sym("i64"), vec![sym("and"), sym("fl"), 4294967295]],
                    vec![sym("beg"), sym("i64"), vec![sym("+"), sym("msg"), 24]],
                    vec![sym("end"), sym("i64"), vec![sym("+"), sym("beg"), sym("plen")]],
                    vec![sym("cst"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 32]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("is_rem"), 0],
                        vec![sym("!="), vec![sym("and"), sym("fl"), vec![sym("shl"), 1, 60]], 0]
                    ],
                    vec![sym("call-void"), "rt_w2p_hold_gc_pressure"]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cp"), sym("ptr"), vec![sym("i64->ptr"), sym("cst")]]],
                    vec![sym("store"), sym("i64"), sym("cp"), 0, sym("beg")],
                    vec![sym("store"), sym("i64"), sym("cp"), 8, sym("end")],
                    vec![sym("store"), sym("i64"), sym("cp"), 16, 1],
                    vec![sym("store"), sym("i64"), sym("cp"), 24, sym("is_rem")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("v"), sym("val"), vec![sym("call"), "rt_w2p_dec_val", sym("cst"), 0]],
                        vec![sym("cp2"), sym("ptr"), vec![sym("i64->ptr"), sym("cst")]],
                        vec![sym("ok"), sym("i64"), vec![sym("load"), sym("i64"), sym("cp2"), 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("ok"), 0],
                            vec![sym("!="), sym("is_rem"), 0],
                            vec![
                                sym("!="),
                                vec![sym("load"), sym("i64"), sym("cp2"), 0],
                                vec![sym("load"), sym("i64"), sym("cp2"), 8]
                            ]
                        ],
                        vec![sym("set!"), sym("ok"), 0]
                    ],
                    vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("ok"), 0], sym("v"), vec![None]], sym("ok")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_xheap_copy",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("msg"), sym("i64"), vec![sym("call"), "rt_wire_encode", sym("v"), 0]],
                    vec![sym("one"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                    vec![sym("tcr"), sym("i64"), vec![sym("tc-load"), sym("base")]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("one")], 0, vec![sym("or"), sym("msg"), 1]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcr"), 69656]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcr"), 69664]], 0, 0],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tcr"), 69672]],
                    0,
                    sym("one")
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcr"), 69680]], 0, 1],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tcr"), 69688]], 0, 0],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("out"), sym("val")], vec![sym("ok"), sym("i64")]],
                    vec![sym("call"), "rt_wire_decode", sym("msg")],
                    vec![sym("call"), "rt_w2p_pool_rec_clear"],
                    vec![sym("call-void"), "rt_w2p_msg_free", sym("msg")],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("ok"), 0],
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_w2p_msg_msg_err"]]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// Returns Wave 2 Parallel spinlocks, perm allocator, thread TC, msg/sbin, and wire codec routines.
pub fn xa_air_rt_w2p_lock_codec_routines() -> Val {
    xa_air_rt_w2p_concat(
        vec![
            xa_air_rt_w2p_lock_part_01(),
            xa_air_rt_w2p_lock_part_02(),
            xa_air_rt_w2p_lock_part_03(),
            xa_air_rt_w2p_lock_part_04(),
            xa_air_rt_w2p_lock_part_05(),
            xa_air_rt_w2p_lock_part_06(),
            xa_air_rt_w2p_lock_part_07(),
            xa_air_rt_w2p_lock_part_08(),
            xa_air_rt_w2p_lock_part_09(),
            xa_air_rt_w2p_lock_part_10(),
            xa_air_rt_w2p_sbin_register_routines(),
            xa_air_rt_w2p_lock_part_11(),
            xa_air_rt_w2p_lock_part_12(),
            xa_air_rt_w2p_lock_part_13(),
            vec![xa_air_rt_w2p_enc_val_form()],
            xa_air_rt_w2p_lock_part_14(),
            vec![xa_air_rt_w2p_dec_val_form()],
            xa_air_rt_w2p_lock_part_15()
        ]
    )
}

