// [Alien pure view (rust) | 29 fns, 0 structs | 0 effectful]

/// Emit configuration parsing, simulator RNG, and TC cleanup routines.
// local
fn xa_acr_rt_core_env_and_tc_cleanup() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_parse_env_u64",
            vec![
                vec![sym("key_ptr"), sym("i64")],
                vec![sym("key_len"), sym("i64")],
                vec![sym("def_val"), sym("i64")],
                vec![sym("min_val"), sym("i64")],
                vec![sym("max_val"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("vp"), sym("i64")], vec![sym("vl"), sym("i64")]],
                vec![sym("call"), "rt_w2p_env_get", sym("key_ptr"), sym("key_len")],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("vp"), 0], vec![sym("<="), sym("vl"), 0]],
                    vec![sym("ret"), sym("def_val")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("acc"), sym("i64"), 0], vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("vl")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("c"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("vp")], sym("i")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("c"), 48], vec![sym(">"), sym("c"), 57]],
                                vec![sym("ret"), sym("def_val")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("acc"), 900000000000000000],
                                vec![sym("set!"), sym("acc"), sym("max_val")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("set!"),
                                        sym("acc"),
                                        vec![sym("+"), vec![sym("*"), sym("acc"), 10], vec![sym("-"), sym("c"), 48]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("acc"), sym("max_val")],
                                        vec![sym("set!"), sym("acc"), sym("max_val")]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("acc"), sym("min_val")], vec![sym("ret"), sym("min_val")]],
                    vec![sym("if"), vec![sym(">"), sym("acc"), sym("max_val")], vec![sym("ret"), sym("max_val")]],
                    vec![sym("ret"), sym("acc")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_parse_sim_seed",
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
                    vec![sym("val->i64"), vec![sym("data"), "acr_d_env_sim_seed"]],
                    19
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("vp"), 0], vec![sym("<="), sym("vl"), 0]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("acc"), sym("i64"), 0], vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("vl")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("c"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("vp")], sym("i")]
                                    ]
                                ],
                                vec![sym("digit"), sym("i64"), vec![sym("-"), sym("c"), 48]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("c"), 48], vec![sym(">"), sym("c"), 57]],
                                vec![sym("ret"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("acc"), vec![sym("udiv"), vec![sym("-"), -1, sym("digit")], 10]],
                                vec![sym("ret"), 0]
                            ],
                            vec![sym("set!"), sym("acc"), vec![sym("+"), vec![sym("*"), sym("acc"), 10], sym("digit")]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![sym("ret"), sym("acc")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_sim_rand",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("rp"), sym("i64"), vec![sym("sym-addr"), "acr_sim_rng"]],
                    vec![sym("x0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rp")], 0]],
                    vec![sym("x1"), sym("i64"), vec![sym("xor"), sym("x0"), vec![sym("shr"), sym("x0"), 12]]],
                    vec![sym("x2"), sym("i64"), vec![sym("xor"), sym("x1"), vec![sym("shl"), sym("x1"), 25]]],
                    vec![sym("x3"), sym("i64"), vec![sym("xor"), sym("x2"), vec![sym("shr"), sym("x2"), 27]]]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rp")], 0, sym("x3")],
                vec![sym("ret"), vec![sym("*"), sym("x3"), 2685821657736338717]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_scrub_qwords",
            vec![vec![sym("p"), sym("i64")], vec![sym("n"), sym("i64")]],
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
                        sym("if"),
                        vec![sym("!="), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("p")], sym("i"), 8, 0], 0],
                        vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("p")], sym("i"), 8, 0, 0]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_scrub_tc",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_acr_scrub_qwords", sym("tc"), 64],
            vec![sym("call-void"), "rt_acr_scrub_qwords", vec![sym("+"), sym("tc"), 63392], 4],
            vec![sym("call-void"), "rt_acr_scrub_qwords", vec![sym("+"), sym("tc"), 65472], 8],
            vec![sym("call-void"), "rt_acr_scrub_qwords", vec![sym("+"), sym("tc"), 69632], 21],
            vec![sym("call-void"), "rt_acr_scrub_qwords", vec![sym("+"), sym("tc"), 72704], 126],
            vec![sym("call-void"), "rt_acr_scrub_qwords", vec![sym("+"), sym("tc"), 122880], 16]
        ],
        vec![
            sym("routine"),
            "rt_acr_tc_ffi_release",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("cur"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70064]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("progn"),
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
                                        vec![sym("sys-void"), sym("munmap"), sym("cur"), sym("sz")]
                                    ]
                                ],
                                vec![sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70080]], 0],
                    0
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 70080]], 0, 0]
            ]
        ]
    ]
}

/// Emit the cold-slot ledger and actor-region allocator.
// local
fn xa_acr_rt_core_slab_alloc() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_slab_cold_push_locked",
            vec![vec![sym("stk"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cp"), sym("i64"), vec![sym("sym-addr"), "acr_slab_cold_pages"]],
                    vec![sym("pg"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("pg"), 0],
                        vec![sym(">="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 8], 510]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("np"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("np"), 0], vec![sym("u>"), sym("np"), -4096]],
                            vec![sym("ret")]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("np")], 0, sym("pg")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("np")], 8, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0, sym("np")],
                        vec![sym("set!"), sym("pg"), sym("np")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 8]]],
                    vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], sym("cnt"), 8, 16, sym("stk")],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 8, vec![sym("+"), sym("cnt"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_slab_cold_pop_locked",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cp"), sym("i64"), vec![sym("sym-addr"), "acr_slab_cold_pages"]],
                    vec![sym("pg"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0]]
                ],
                vec![sym("if"), vec![sym("=="), sym("pg"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 8]]],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("cnt"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("cp")],
                                0,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 0]
                            ],
                            vec![sym("sys-void"), sym("munmap"), sym("pg"), 4096],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ni"), sym("i64"), vec![sym("-"), sym("cnt"), 1]],
                            vec![
                                sym("stk"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], sym("ni"), 8, 16]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ni"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("cp")],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 0]
                                ],
                                vec![sym("sys-void"), sym("munmap"), sym("pg"), 4096]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pg")], 8, sym("ni")]
                        ],
                        vec![sym("ret"), sym("stk")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_alloc_actor_region",
            None,
            sym("->"),
            vec![sym("i64"), sym("i64"), sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("ssz"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stack_bytes"]],
                            0
                        ]
                    ],
                    vec![
                        sym("nsz"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_bytes"]],
                            0
                        ]
                    ],
                    vec![
                        sym("slab"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_enabled"]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("slab"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("slot_sz"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("+"),
                                        sym("ssz"),
                                        vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 147456, 135168]
                                    ],
                                    sym("nsz")
                                ]
                            ],
                            vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("slot_sz"), 3, 34, -1, 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                            vec![sym("ret"), 0, 0, 0, 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("<"),
                                vec![
                                    sym("sys"),
                                    sym("mprotect"),
                                    sym("m"),
                                    vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096],
                                    0
                                ],
                                0
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("sys-void"), sym("munmap"), sym("m"), sym("slot_sz")],
                                vec![sym("ret"), 0, 0, 0, 0]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("tc"), sym("i64"), vec![sym("+"), sym("m"), sym("ssz")]],
                                vec![sym("ns"), sym("i64"), vec![sym("+"), sym("tc"), 123008]]
                            ],
                            vec![sym("ret"), sym("m"), sym("tc"), sym("ns"), vec![sym("+"), sym("ns"), sym("nsz")]]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("slot_sz"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), sym("ssz"), sym("nsz")],
                                vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 12288]
                            ]
                        ],
                        vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_slab_lock"]],
                        vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_slab_free"]],
                        vec![sym("stk"), sym("i64"), 0]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("mw"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                                    0
                                ]
                            ],
                            vec![
                                sym("mslot"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("mw"), 0],
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48], 124064],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mslot"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("b"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_acr_mag_pop",
                                            sym("mslot"),
                                            112,
                                            120,
                                            sym("lk"),
                                            vec![sym("sym-addr"), "acr_slab_batches"]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("b"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("ns"), sym("i64"), vec![sym("+"), sym("b"), 896]]],
                                        vec![
                                            sym("ret"),
                                            vec![sym("-"), vec![sym("-"), sym("b"), sym("ssz")], 2560],
                                            0,
                                            sym("ns"),
                                            vec![sym("+"), sym("ns"), sym("nsz")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_glob_pop", sym("fp"), vec![sym("sym-addr"), "acr_slab_batches"], 112, 120]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("b"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_slab_warm_add_locked", -1],
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ns"), sym("i64"), vec![sym("+"), sym("b"), 896]]],
                                    vec![
                                        sym("ret"),
                                        vec![sym("-"), vec![sym("-"), sym("b"), sym("ssz")], 2560],
                                        0,
                                        sym("ns"),
                                        vec![sym("+"), sym("ns"), sym("nsz")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("cstk"), sym("i64"), vec![sym("call"), "rt_acr_slab_cold_pop_locked"]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("cstk"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ns"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("cstk"), sym("ssz")], 3456]]],
                                    vec![sym("ret"), sym("cstk"), 0, sym("ns"), vec![sym("+"), sym("ns"), sym("nsz")]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("chunk_sz"), sym("i64"), vec![sym("*"), sym("slot_sz"), 256]]],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("cur"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_cur"]], 0]
                                    ],
                                    vec![
                                        sym("end"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_end"]], 0]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("cur"), 0],
                                        vec![sym("u<="), vec![sym("+"), sym("cur"), sym("slot_sz")], sym("end")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("stk"), sym("cur")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_cur"]],
                                            0,
                                            vec![sym("+"), sym("cur"), sym("slot_sz")]
                                        ],
                                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                        vec![sym("break")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_growing"]], 0],
                                        0
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("store-rel"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_growing"]],
                                            0,
                                            1
                                        ],
                                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("chunk_sz"), 3, 34, -1, 0]]],
                                            vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                            vec![
                                                sym("store-rel"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_growing"]],
                                                0,
                                                0
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                                    vec![sym("ret"), 0, 0, 0, 0]
                                                ]
                                            ],
                                            vec![
                                                sym("impl"),
                                                vec![sym("acr-lib"), vec![sym("call-void"), "rt_acr_lib_track", sym("m"), sym("chunk_sz")]]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_end"]],
                                                0,
                                                vec![sym("+"), sym("m"), sym("chunk_sz")]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_cur"]],
                                                0,
                                                vec![sym("+"), sym("m"), sym("slot_sz")]
                                            ],
                                            vec![sym("set!"), sym("stk"), sym("m")],
                                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                            vec![sym("break")]
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("spn"), sym("i64"), 0]],
                                    vec![
                                        sym("while"),
                                        vec![
                                            sym("!="),
                                            vec![
                                                sym("load-acq"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_growing"]],
                                                0
                                            ],
                                            0
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("spn"), 64],
                                            vec![
                                                sym("progn"),
                                                vec![sym("spin-hint")],
                                                vec![sym("set!"), sym("spn"), vec![sym("+"), sym("spn"), 1]]
                                            ],
                                            vec![sym("progn"), vec![sym("sys-void"), sym("sched_yield")], vec![sym("set!"), sym("spn"), 0]]
                                        ]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("ns"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("stk"), sym("ssz")], 3456]]],
                        vec![sym("ret"), sym("stk"), 0, sym("ns"), vec![sym("+"), sym("ns"), sym("nsz")]]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit slot release and bounded slab reclamation on yield.
// local
fn xa_acr_rt_core_slab_release() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_free_actor_region",
            vec![
                vec![sym("stk"), sym("i64")],
                vec![sym("tc"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("rb"), sym("i64")],
                vec![sym("ssz"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("stk"), 0], vec![sym("<="), sym("ssz"), 0]],
                vec![sym("ret")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("nsz"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_bytes"]],
                            0
                        ]
                    ],
                    vec![
                        sym("slab"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_enabled"]],
                            0
                        ]
                    ],
                    vec![sym("b"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("stk"), sym("ssz")], 2560]],
                    vec![
                        sym("cns"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("slab"), 0],
                            vec![sym("+"), sym("tc"), 123008],
                            vec![sym("+"), sym("b"), 896]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("ns"), 0], vec![sym("!="), sym("ns"), sym("cns")]],
                    vec![sym("call-void"), "rt_acr_nur_free", sym("ns"), sym("nsz")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("rb"), 0],
                        vec![sym("!="), sym("rb"), vec![sym("+"), sym("cns"), sym("nsz")]]
                    ],
                    vec![sym("sys-void"), sym("munmap"), sym("rb"), 4096]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("slab"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_slab_lock"]],
                            vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_slab_free"]],
                            vec![
                                sym("mw"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                                    0
                                ]
                            ],
                            vec![
                                sym("mslot"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("mw"), 0],
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48], 124064],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mslot"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("call-void"),
                                    "rt_acr_mag_push",
                                    sym("mslot"),
                                    sym("b"),
                                    112,
                                    120,
                                    sym("lk"),
                                    vec![sym("sym-addr"), "acr_slab_batches"]
                                ],
                                vec![sym("ret")]
                            ]
                        ],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("b")],
                            112,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, sym("b")],
                        vec![sym("call-void"), "rt_acr_slab_warm_add_locked", 1],
                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tc"), vec![sym("+"), sym("stk"), sym("ssz")]],
                    vec![
                        sym("sys-void"),
                        sym("munmap"),
                        sym("stk"),
                        vec![
                            sym("+"),
                            vec![
                                sym("+"),
                                sym("ssz"),
                                vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 147456, 135168]
                            ],
                            sym("nsz")
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                        vec![sym("sys-void"), sym("munmap"), sym("stk"), sym("ssz")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_slab_warm_add_locked",
            vec![vec![sym("delta"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_warm_count"]]]],
                vec![
                    sym("store-rel"),
                    sym("i64"),
                    sym("p"),
                    0,
                    vec![sym("+"), vec![sym("load"), sym("i64"), sym("p"), 0], sym("delta")]
                ],
                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_act"]], 0, 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_slab_detach_excess",
            vec![vec![sym("gb"), sym("i64")], vec![sym("fp"), sym("i64")], vec![sym("keep"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("bp"), sym("i64"), sym("gb")],
                    vec![sym("sp"), sym("i64"), sym("fp")],
                    vec![sym("room"), sym("i64"), sym("keep")]
                ],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("room"), 32],
                    vec![
                        sym("let"),
                        vec![vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0]]],
                        vec![sym("if"), vec![sym("=="), sym("b"), 0], vec![sym("break")]],
                        vec![sym("set!"), sym("bp"), vec![sym("+"), sym("b"), 120]],
                        vec![sym("set!"), sym("room"), vec![sym("-"), sym("room"), 32]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("b"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("bp")],
                                0,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 120]
                            ],
                            vec![sym("call-void"), "rt_acr_slab_warm_add_locked", -32],
                            vec![sym("ret"), sym("b")]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("room"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("s"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]]],
                        vec![sym("if"), vec![sym("=="), sym("s"), 0], vec![sym("ret"), 0]],
                        vec![sym("set!"), sym("sp"), vec![sym("+"), sym("s"), 112]],
                        vec![sym("set!"), sym("room"), vec![sym("-"), sym("room"), 1]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("s"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sp")], 0]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("s"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("last"), sym("i64"), sym("s")], vec![sym("k"), sym("i64"), 1]],
                            vec![
                                sym("while"),
                                vec![
                                    sym("and"),
                                    vec![sym("<"), sym("k"), 32],
                                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("last")], 112], 0]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("last"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("last")], 112]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("sp")],
                                0,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("last")], 112]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("last")], 112, 0],
                            vec![sym("call-void"), "rt_acr_slab_warm_add_locked", vec![sym("-"), 0, sym("k")]]
                        ]
                    ],
                    vec![sym("ret"), sym("s")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_slab_reclaim_yield",
            vec![
                vec![sym("w"), sym("i64")],
                vec![sym("wseq_s"), sym("i64")],
                vec![sym("dl"), sym("i64")],
                vec![sym("epfd"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("!="),
                    vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32],
                    sym("wseq_s")
                ],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("if"),
                vec![sym(">"), sym("dl"), 0],
                vec![
                    sym("let"),
                    vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]]],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("now"), 0], vec![sym(">="), sym("now"), sym("dl")]],
                        vec![sym("ret"), 1]
                    ]
                ]
            ],
            vec![
                sym("impl"),
                vec![sym("acr-no-reactor"), vec![sym("progn")]],
                vec![
                    sym("portable"),
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("epfd"), 0],
                        vec![
                            sym("if"),
                            vec![sym(">"), vec![sym("call"), "rt_w1s_ppoll_fd", sym("epfd"), 1, 0], 0],
                            vec![sym("ret"), 1]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), 0]
        ]
    ]
}

/// Set the idle reclaimer's optional epoll fd; no shard state exists in the actor-only variant.
// local
fn xa_acr_rt_core_idle_epfd() -> Val {
    vec![
        sym("impl"),
        vec![sym("acr-no-reactor"), vec![sym("progn")]],
        vec![
            sym("portable"),
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("shs"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                            0
                        ]
                    ],
                    vec![sym("wid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72]],
                    vec![
                        sym("sh"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("shs"), 0],
                                vec![sym(">="), sym("wid"), 0],
                                vec![
                                    sym("<"),
                                    sym("wid"),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                                        0
                                    ]
                                ]
                            ],
                            vec![sym("+"), sym("shs"), vec![sym("shl"), sym("wid"), 7]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("sh"), 0],
                        vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 32], 0]
                    ],
                    vec![sym("set!"), sym("epfd"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 8]]
                ]
            ]
        ]
    ]
}

/// Emit the idle slab reclamation path.
// local
fn xa_acr_rt_core_slab_idle() -> Val {
    vec![vec![sym("routine"), "rt_acr_slab_reclaim_idle", vec![vec![sym("w"), sym("i64")], vec![sym("wseq_s"), sym("i64")], vec![sym("dl"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_enabled"]], 0], 0], vec![sym("progn"), vec![sym("call-void"), "rt_acr_msg_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), -1], vec![sym("call-void"), "rt_acr_old_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), -1], vec![sym("ret")]]], vec![sym("let*"), vec![vec![sym("ssz"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_stack_bytes"]], 0]], vec![sym("nsz"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_bytes"]], 0]], vec![sym("slot_sz"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("ssz"), sym("nsz")], vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 12288]]], vec![sym("pcap"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0]], vec![sym("nw_r"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]], vec![sym("keep"), sym("i64"), vec![sym("if"), vec![sym("<="), sym("pcap"), 16], 0, vec![sym("if"), vec![sym(">"), sym("nw_r"), 16], vec![sym("shl"), sym("nw_r"), 2], 64]]], vec![sym("warm"), sym("i64"), vec![sym("sym-addr"), "acr_slab_warm_count"]], vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_slab_lock"]], vec![sym("gb"), sym("i64"), vec![sym("sym-addr"), "acr_slab_batches"]], vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_slab_free"]], vec![sym("sp_buf"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 256]]], vec![sym("epfd"), sym("i64"), -1], vec![sym("trim_ok"), sym("i64"), 0]], xa_acr_rt_core_idle_epfd(), vec![sym("if"), vec![sym("<="), sym("pcap"), 16], vec![sym("let"), vec![vec![sym("mslot"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48], 124064]]], vec![sym("while"), vec![sym("and"), vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], sym("pcap")], vec![sym("=="), vec![sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], vec![sym("let*"), vec![vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]], vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 112]], vec![sym("s0"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("b"), sym("ssz")], 2560]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0, sym("nxt")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], 1]], vec![sym("call-void"), "rt_acr_madvise_inward", sym("s0"), vec![sym("+"), sym("s0"), sym("slot_sz")]], vec![sym("call-void"), "rt_spin_lock", sym("lk")], vec![sym("call-void"), "rt_acr_slab_cold_push_locked", sym("s0")], vec![sym("call-void"), "rt_spin_unlock", sym("lk")]]]]], vec![sym("if"), vec![sym("or"), vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("warm")], 0], sym("keep")], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_batches"]], 0], 0]], vec![sym("set!"), sym("trim_ok"), vec![sym("call"), "rt_acr_slab_trim_ready"]]], vec![sym("while"), vec![sym("and"), vec![sym("!="), sym("trim_ok"), 0], vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("warm")], 0], sym("keep")], vec![sym("=="), vec![sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], vec![sym("let"), vec![vec![sym("batch"), sym("i64"), 0], vec![sym("cnt"), sym("i64"), 0]], vec![sym("call-void"), "rt_spin_lock", sym("lk")], vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32], sym("wseq_s")], vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("warm")], 0], sym("keep")]], vec![sym("set!"), sym("batch"), vec![sym("call"), "rt_acr_slab_detach_excess", sym("gb"), sym("fp"), sym("keep")]]], vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("if"), vec![sym("=="), sym("batch"), 0], vec![sym("break")]], vec![sym("let"), vec![vec![sym("cur"), sym("i64"), sym("batch")]], vec![sym("while"), vec![sym("!="), sym("cur"), 0], vec![sym("let"), vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 112]], vec![sym("s0"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("cur"), sym("ssz")], 2560]]], vec![sym("call-void"), "rt_acr_madvise_inward", sym("s0"), vec![sym("+"), sym("s0"), sym("slot_sz")]], vec![sym("if"), vec![sym("<"), sym("cnt"), 32], vec![sym("progn"), vec![sym("storex"), sym("i64"), vec![sym("i64->ptr"), sym("sp_buf")], sym("cnt"), 8, 0, sym("s0")], vec![sym("set!"), sym("cnt"), vec![sym("+"), sym("cnt"), 1]]], vec![sym("progn"), vec![sym("call-void"), "rt_spin_lock", sym("lk")], vec![sym("call-void"), "rt_acr_slab_cold_push_locked", sym("s0")], vec![sym("call-void"), "rt_spin_unlock", sym("lk")]]], vec![sym("set!"), sym("cur"), sym("nxt")]]]], vec![sym("if"), vec![sym(">"), sym("cnt"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_spin_lock", sym("lk")], vec![sym("let"), vec![vec![sym("j"), sym("i64"), 0]], vec![sym("while"), vec![sym("<"), sym("j"), sym("cnt")], vec![sym("call-void"), "rt_acr_slab_cold_push_locked", vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("sp_buf")], sym("j"), 8, 0]], vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]]], vec![sym("call-void"), "rt_spin_unlock", sym("lk")]]]]], vec![sym("let"), vec![vec![sym("tlk"), sym("i64"), vec![sym("sym-addr"), "acr_tcp_lock"]], vec![sym("tgb"), sym("i64"), vec![sym("sym-addr"), "acr_tcp_batches"]], vec![sym("keep_b"), sym("i64"), vec![sym("if"), vec![sym("<="), sym("pcap"), 16], 0, vec![sym("if"), vec![sym(">"), sym("nw_r"), 16], vec![sym("shr"), vec![sym("+"), sym("nw_r"), 15], 4], 2]]]], vec![sym("while"), vec![sym("and"), vec![sym("!="), sym("trim_ok"), 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tgb")], 0], 0], vec![sym("=="), vec![sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], vec![sym("let"), vec![vec![sym("tb"), sym("i64"), 0]], vec![sym("call-void"), "rt_spin_lock", sym("tlk")], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32], sym("wseq_s")], vec![sym("let"), vec![vec![sym("prev"), sym("i64"), 0], vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tgb")], 0]], vec![sym("seen"), sym("i64"), 0]], vec![sym("while"), vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("<"), sym("seen"), sym("keep_b")]], vec![sym("set!"), sym("prev"), sym("cur")], vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 122952]], 0]], vec![sym("set!"), sym("seen"), vec![sym("+"), sym("seen"), 1]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 122992]], 0], 0]], vec![sym("let"), vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 122952]], 0]]], vec![sym("if"), vec![sym("=="), sym("prev"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tgb")], 0, sym("nxt")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("prev"), 122952]], 0, sym("nxt")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 122952]], 0, 0], vec![sym("set!"), sym("tb"), sym("cur")]]]]], vec![sym("call-void"), "rt_spin_unlock", sym("tlk")], vec![sym("if"), vec![sym("=="), sym("tb"), 0], vec![sym("break")]], vec![sym("let"), vec![vec![sym("c"), sym("i64"), sym("tb")]], vec![sym("while"), vec![sym("!="), sym("c"), 0], vec![sym("let"), vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("c"), 122944]], 0]]], vec![sym("call-void"), "rt_acr_tc_drop_cold_pages", sym("c")], vec![sym("set!"), sym("c"), sym("nx")]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tb"), 122992]], 0, 1], vec![sym("call-void"), "rt_spin_lock", sym("tlk")], vec![sym("let"), vec![vec![sym("tail"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tgb")], 0]]], vec![sym("if"), vec![sym("=="), sym("tail"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tgb")], 0, sym("tb")], vec![sym("progn"), vec![sym("while"), vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tail"), 122952]], 0], 0], vec![sym("set!"), sym("tail"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tail"), 122952]], 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tail"), 122952]], 0, sym("tb")]]]], vec![sym("call-void"), "rt_spin_unlock", sym("tlk")]]]], vec![sym("if"), vec![sym("!="), sym("trim_ok"), 0], vec![sym("if"), vec![sym("and"), vec![sym("<="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("warm")], 0], sym("keep")], vec![sym("=="), vec![sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_trim_ns"]], 0, 0]]], vec![sym("call-void"), "rt_acr_msg_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], vec![sym("call-void"), "rt_acr_old_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], vec![sym("call-void"), "rt_acr_nur_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")]]]]
}

/// Emit batch and TC acquisition plus cold-page advice.
// local
fn xa_acr_rt_core_tc_pool_get() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_glob_pop",
            vec![
                vec![sym("fp"), sym("i64")],
                vec![sym("gbatch"), sym("i64")],
                vec![sym("link"), sym("i64")],
                vec![sym("blink"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("h"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("fp")],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("h"), sym("link")]], 0]
                        ],
                        vec![sym("ret"), sym("h")]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("gbatch")], 0]]],
                vec![sym("if"), vec![sym("=="), sym("b"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("gbatch")],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("b"), sym("blink")]], 0]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("fp")],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("b"), sym("link")]], 0]
                ],
                vec![sym("ret"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tc_bump",
            vec![vec![sym("cp"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("while"),
                vec![sym("=="), 0, 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0]],
                        vec![sym("slot"), sym("i64"), vec![sym("and"), sym("cur"), 63]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("=="), sym("cur"), 0], vec![sym("=="), sym("slot"), 32]],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("_old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                        vec![
                            sym("cas"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("cp")],
                            0,
                            sym("cur"),
                            vec![sym("+"), sym("cur"), 1]
                        ],
                        vec![
                            sym("if"),
                            sym("ok"),
                            vec![
                                sym("ret"),
                                vec![sym("+"), vec![sym("-"), sym("cur"), sym("slot")], vec![sym("*"), sym("slot"), 135168]]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_acr_tc_get_ex",
            None,
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_tcp_lock"]],
                    vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_tcp_free"]],
                    vec![sym("batches"), sym("i64"), vec![sym("sym-addr"), "acr_tcp_batches"]],
                    vec![sym("cp"), sym("i64"), vec![sym("sym-addr"), "acr_tcp_cur"]],
                    vec![
                        sym("mw"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ],
                    vec![
                        sym("mslot"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mw"), 0],
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48], 124088],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("mslot"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("tc"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_mag_pop", sym("mslot"), 122944, 122952, sym("lk"), sym("batches")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("tc"), 0], vec![sym("ret"), sym("tc"), 0]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0], 0],
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("batches")], 0], 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_acr_tc_bump", sym("cp")]]],
                        vec![sym("if"), vec![sym("!="), sym("tc"), 0], vec![sym("ret"), sym("tc"), 1]]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tc"),
                            sym("i64"),
                            vec![sym("call"), "rt_acr_glob_pop", sym("fp"), sym("batches"), 122944, 122952]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("tc"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("ret"), sym("tc"), 0]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("tc"), sym("i64"), vec![sym("call"), "rt_acr_tc_bump", sym("cp")]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("tc"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![sym("ret"), sym("tc"), 1]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_growing"]], 0],
                            0
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_growing"]],
                                0,
                                1
                            ],
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![
                                sym("let"),
                                vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 4325376, 3, 34, -1, 0]]],
                                vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                vec![
                                    sym("store-rel"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_growing"]],
                                    0,
                                    0
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                    vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret"), 0, 0]]
                                ],
                                vec![
                                    sym("impl"),
                                    vec![
                                        sym("acr-lib"),
                                        vec![
                                            sym("call-void"),
                                            "rt_acr_lib_track",
                                            sym("m"),
                                            vec![sym("or"), 4325376, vec![sym("shl"), 1, 62]]
                                        ]
                                    ]
                                ],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0, vec![sym("+"), sym("m"), 1]],
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![sym("ret"), sym("m"), 1]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                    vec![
                        sym("let"),
                        vec![vec![sym("spn"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tcp_growing"]],
                                    0
                                ],
                                0
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("spn"), 64],
                                vec![
                                    sym("progn"),
                                    vec![sym("spin-hint")],
                                    vec![sym("set!"), sym("spn"), vec![sym("+"), sym("spn"), 1]]
                                ],
                                vec![sym("progn"), vec![sym("sys-void"), sym("sched_yield")], vec![sym("set!"), sym("spn"), 0]]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")]
                ],
                vec![sym("ret"), 0, 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tc_get",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("tc"), sym("i64")], vec![sym("_fresh"), sym("i64")]],
                vec![sym("call"), "rt_acr_tc_get_ex"],
                vec![sym("ret"), sym("tc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_madvise_pages",
            vec![vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")], vec![sym("pg"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("a"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("+"), sym("lo"), vec![sym("-"), sym("pg"), 1]],
                            vec![sym("-"), 0, sym("pg")]
                        ]
                    ],
                    vec![sym("b"), sym("i64"), vec![sym("and"), sym("hi"), vec![sym("-"), 0, sym("pg")]]]
                ],
                vec![sym("if"), vec![sym("u>="), sym("a"), sym("b")], vec![sym("ret"), 0]],
                vec![
                    sym("ret"),
                    vec![sym("call"), "rt_acr_madvise", sym("a"), vec![sym("-"), sym("b"), sym("a")], 4]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_pagesz",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("pg"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_pgsz"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("pg"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("pg"), vec![sym("call"), "rt_acr_probe_pagesz"]],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_pgsz"]],
                            0,
                            vec![sym("if"), vec![sym("=="), sym("pg"), 0], -1, sym("pg")]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("if"), vec![sym("<"), sym("pg"), 0], 0, sym("pg")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_madvise_inward",
            vec![vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("pg"), sym("i64"), 0]],
                vec![
                    sym("impl"),
                    vec![sym("apple"), vec![sym("set!"), sym("pg"), 16384]],
                    vec![sym("portable"), vec![sym("set!"), sym("pg"), vec![sym("call"), "rt_acr_pagesz"]]]
                ],
                vec![sym("ret"), vec![sym("call"), "rt_acr_madvise_pages", sym("lo"), sym("hi"), sym("pg")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tc_drop_cold_pages",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("pg"), sym("i64"), 0],
                    vec![
                        sym("room"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![
                                sym("u<"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69936]], 0],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69944]], 0]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                vec![
                    sym("impl"),
                    vec![sym("apple"), vec![sym("set!"), sym("pg"), 16384]],
                    vec![sym("portable"), vec![sym("set!"), sym("pg"), vec![sym("call"), "rt_acr_pagesz"]]]
                ],
                vec![sym("if"), vec![sym("=="), sym("pg"), 0], vec![sym("ret")]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("room"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_acr_madvise_pages",
                            sym("tc"),
                            vec![sym("+"), sym("tc"), 69632],
                            sym("pg")
                        ],
                        vec![
                            sym("call-void"),
                            "rt_acr_madvise_pages",
                            vec![sym("+"), sym("tc"), 73760],
                            vec![sym("+"), sym("tc"), 122880],
                            sym("pg")
                        ]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_acr_madvise_pages",
                        sym("tc"),
                        vec![sym("+"), sym("tc"), 122880],
                        sym("pg")
                    ]
                ],
                vec![sym("ret")]
            ]
        ]
    ]
}

/// Emit TC pooling, acquisition policy, and state snapshots.
// local
fn xa_acr_rt_core_tc_pool_state() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_tc_put",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_tcp_lock"]],
                    vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_tcp_free"]],
                    vec![
                        sym("mw"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ],
                    vec![
                        sym("mslot"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mw"), 0],
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48], 124088],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("mslot"), 0],
                        vec![
                            sym(">="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_cache"]], 0],
                            64
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("mslot"), 24]]],
                            vec![sym("d"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("dp"), 0], 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("d"), -16],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), sym("dp"), 0, 0],
                                vec![
                                    sym("xadd"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_attached"]],
                                    0,
                                    sym("d")
                                ]
                            ],
                            vec![sym("store"), sym("i64"), sym("dp"), 0, sym("d")]
                        ]
                    ],
                    vec![
                        sym("xadd"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_attached"]],
                        0,
                        -1
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 123000]], 0, 0],
                vec![
                    sym("if"),
                    vec![
                        sym("<="),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0],
                        16
                    ],
                    vec![sym("call-void"), "rt_acr_tc_drop_cold_pages", sym("tc")]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("mslot"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_acr_mag_push",
                            sym("mslot"),
                            sym("tc"),
                            122944,
                            122952,
                            sym("lk"),
                            vec![sym("sym-addr"), "acr_tcp_batches"]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122944]],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, sym("tc")],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tc_fresh",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("tc"), sym("i64")], vec![sym("fresh"), sym("i64")]],
                vec![sym("call"), "rt_acr_tc_alloc_ex"],
                vec![sym("if"), vec![sym("=="), sym("tc"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("fresh"), 0],
                    vec![sym("call-void"), "rt_acr_clear_tc", sym("tc")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 0, sym("tc")],
                vec![sym("ret"), sym("tc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tc_alloc_ex",
            None,
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("tc"), sym("i64")], vec![sym("fresh"), sym("i64")]],
                vec![sym("call"), "rt_acr_tc_get_ex"],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("tc"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("fresh"), 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122992]], 0, 0]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("mslot"), sym("i64"), vec![sym("call"), "rt_acr_mag_slot", 124088]]],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("mslot"), 0],
                                    vec![
                                        sym(">="),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_cache"]], 0],
                                        64
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("dp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("mslot"), 24]]],
                                        vec![sym("d"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), sym("dp"), 0], 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("d"), 16],
                                        vec![
                                            sym("progn"),
                                            vec![sym("store"), sym("i64"), sym("dp"), 0, 0],
                                            vec![
                                                sym("xadd"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_attached"]],
                                                0,
                                                sym("d")
                                            ]
                                        ],
                                        vec![sym("store"), sym("i64"), sym("dp"), 0, sym("d")]
                                    ]
                                ],
                                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tc_attached"]], 0, 1]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), sym("tc"), sym("fresh")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tc_alloc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let-mv"),
                vec![vec![sym("tc"), sym("i64")], vec![sym("_fresh"), sym("i64")]],
                vec![sym("call"), "rt_acr_tc_alloc_ex"],
                vec![sym("ret"), sym("tc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_fn_needs_tc",
            vec![vec![sym("fn"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("fn")], 4]],
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("hp"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                    vec![sym("ob"), sym("i64"), vec![sym("tc-load"), sym("old-bump")]]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("ns"), 0],
                                vec![sym("u>="), sym("obj"), sym("ns")],
                                vec![sym("u<"), sym("obj"), sym("hp")]
                            ],
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("os"), 0],
                                vec![sym("u>="), sym("obj"), sym("os")],
                                vec![sym("u<"), sym("obj"), sym("ob")]
                            ]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tc_clean",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("tc")]]],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 208], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 200], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 320], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 400], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 65472], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 65496], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 69632], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 70040], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 70056], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 70064], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 73696], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 73704], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 122904], 0],
                            vec![sym("!="), vec![sym("load"), sym("i64"), sym("tp"), 122984], 0]
                        ],
                        0,
                        1
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tc_snapshot",
            vec![vec![sym("tc"), sym("i64")], vec![sym("b"), sym("i64")], vec![sym("restore"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("restore"), 0],
                vec![
                    sym("progn"),
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("b")],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122880]],
                        112
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("b"), 112]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 8]],
                        504
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("b"), 616]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 63392]],
                        32
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("b"), 648]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65472]],
                        64
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("b"), 712]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69632]],
                        168
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 122880]],
                        vec![sym("i64->ptr"), sym("b")],
                        112
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 8]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("b"), 112]],
                        504
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 63392]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("b"), 616]],
                        32
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 65472]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("b"), 648]],
                        64
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tc"), 69632]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("b"), 712]],
                        168
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 0, sym("tc")]
                ]
            ]
        ]
    ]
}

/// Emit allocation and recycling for compact parked-actor blocks.
// local
fn xa_acr_rt_core_compact_blocks() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_cblk_alloc",
            vec![vec![sym("cls"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_cblk_lock"]],
                    vec![
                        sym("fp"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("sym-addr"), "acr_cblk_free"], vec![sym("shl"), sym("cls"), 3]]
                    ],
                    vec![
                        sym("gb"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("sym-addr"), "acr_cblk_batches"], vec![sym("shl"), sym("cls"), 3]]
                    ],
                    vec![sym("bsz"), sym("i64"), vec![sym("shl"), vec![sym("+"), sym("cls"), 1], 6]],
                    vec![
                        sym("mw"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ],
                    vec![
                        sym("stc"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mw"), 0],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48],
                            0
                        ]
                    ],
                    vec![
                        sym("mslot"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("stc"), 0],
                            vec![sym("+"), sym("stc"), vec![sym("+"), 124128, vec![sym("shl"), sym("cls"), 4]]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("mslot"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("mb"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_mag_pop", sym("mslot"), 0, 8, sym("lk"), sym("gb")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("mb"), 0], vec![sym("ret"), sym("mb")]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("cls"), 31],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("ub"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_acr_mag_pop",
                                            vec![sym("+"), sym("mslot"), 16],
                                            0,
                                            8,
                                            sym("lk"),
                                            vec![sym("+"), sym("gb"), 8]
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("!="), sym("ub"), 0], vec![sym("ret"), sym("ub")]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("bp"), sym("i64"), vec![sym("+"), sym("stc"), 124640]],
                                vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0]]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("p"), 0],
                                    vec![
                                        sym("u>"),
                                        vec![sym("+"), sym("p"), sym("bsz")],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 8]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 262144, 3, 32802, -1, 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                        vec![sym("ret"), 0]
                                    ],
                                    vec![sym("set!"), sym("p"), sym("m")],
                                    vec![
                                        sym("impl"),
                                        vec![sym("acr-lib"), vec![sym("call-void"), "rt_acr_lib_track", sym("m"), 262144]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("bp")],
                                        8,
                                        vec![sym("+"), sym("m"), 262144]
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("bp")],
                                0,
                                vec![sym("+"), sym("p"), sym("bsz")]
                            ],
                            vec![sym("ret"), sym("p")]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                vec![
                    sym("let"),
                    vec![vec![sym("gbk"), sym("i64"), vec![sym("call"), "rt_acr_glob_pop", sym("fp"), sym("gb"), 0, 8]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("gbk"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("ret"), sym("gbk")]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("p"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cblk_ptr"]], 0]
                        ],
                        vec![
                            sym("e"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cblk_end"]], 0]
                        ],
                        vec![sym("drop_m"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("p"), 0],
                            vec![sym("u>"), vec![sym("+"), sym("p"), sym("bsz")], sym("e")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![
                                sym("let"),
                                vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 1048576, 3, 34, -1, 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                    vec![sym("ret"), 0]
                                ],
                                vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                vec![
                                    sym("set!"),
                                    sym("p"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cblk_ptr"]], 0]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("e"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cblk_end"]], 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("p"), 0],
                                        vec![sym("u<="), vec![sym("+"), sym("p"), sym("bsz")], sym("e")]
                                    ],
                                    vec![sym("set!"), sym("drop_m"), sym("m")],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("p"), sym("m")],
                                        vec![
                                            sym("impl"),
                                            vec![sym("acr-lib"), vec![sym("call-void"), "rt_acr_lib_track", sym("m"), 1048576]]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cblk_end"]],
                                            0,
                                            vec![sym("+"), sym("m"), 1048576]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cblk_ptr"]],
                        0,
                        vec![sym("+"), sym("p"), sym("bsz")]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("drop_m"), 0],
                        vec![sym("sys-void"), sym("munmap"), sym("drop_m"), 1048576]
                    ],
                    vec![sym("ret"), sym("p")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_cblk_pop_free",
            vec![vec![sym("cls"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_cblk_lock"]],
                    vec![
                        sym("fp"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("sym-addr"), "acr_cblk_free"], vec![sym("shl"), sym("cls"), 3]]
                    ],
                    vec![
                        sym("gb"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("sym-addr"), "acr_cblk_batches"], vec![sym("shl"), sym("cls"), 3]]
                    ],
                    vec![
                        sym("mslot"),
                        sym("i64"),
                        vec![sym("call"), "rt_acr_mag_slot", vec![sym("+"), 124128, vec![sym("shl"), sym("cls"), 4]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("mslot"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("mb"),
                                sym("i64"),
                                vec![sym("call"), "rt_acr_mag_pop", sym("mslot"), 0, 8, sym("lk"), sym("gb")]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("mb"), 0], vec![sym("ret"), sym("mb")]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0], 0],
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("gb")], 0], 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("let"),
                    vec![vec![sym("gbk"), sym("i64"), vec![sym("call"), "rt_acr_glob_pop", sym("fp"), sym("gb"), 0, 8]]],
                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                    vec![sym("ret"), sym("gbk")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_cblk_shrink",
            vec![
                vec![sym("act"), sym("i64")],
                vec![sym("b"), sym("i64")],
                vec![sym("ncls"), sym("i64")],
                vec![sym("used_bytes"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("cls"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 0]],
                    vec![sym("bp"), sym("i64"), vec![sym("call"), "rt_acr_mag_slot", 124640]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("bp"), 0],
                        vec![sym("<"), sym("ncls"), 0],
                        vec![sym(">="), sym("ncls"), sym("cls")]
                    ],
                    vec![sym("ret")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("newest"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0],
                                    vec![sym("+"), sym("b"), vec![sym("shl"), vec![sym("+"), sym("cls"), 1], 6]]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("mslot"),
                            sym("i64"),
                            vec![sym("call"), "rt_acr_mag_slot", vec![sym("+"), 124128, vec![sym("shl"), sym("ncls"), 4]]]
                        ],
                        vec![
                            sym("has_free"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("mslot"), 0],
                                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0], 0]
                                    ],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![
                                                sym("i64->ptr"),
                                                vec![sym("+"), vec![sym("sym-addr"), "acr_cblk_batches"], vec![sym("shl"), sym("ncls"), 3]]
                                            ],
                                            0
                                        ],
                                        0
                                    ],
                                    vec![
                                        sym("!="),
                                        vec![
                                            sym("load-acq"),
                                            sym("i64"),
                                            vec![
                                                sym("i64->ptr"),
                                                vec![sym("+"), vec![sym("sym-addr"), "acr_cblk_free"], vec![sym("shl"), sym("ncls"), 3]]
                                            ],
                                            0
                                        ],
                                        0
                                    ]
                                ],
                                1,
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("has_free"), 0],
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 16], 0]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("nb"), sym("i64"), vec![sym("call"), "rt_acr_cblk_pop_free", sym("ncls")]]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("nb"), 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("memcpy"),
                                        vec![sym("i64->ptr"), sym("nb")],
                                        vec![sym("i64->ptr"), sym("b")],
                                        sym("used_bytes")
                                    ],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("nb")], 0, sym("ncls")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248, sym("nb")],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("newest"), 0],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bp")], 0, sym("b")],
                                        vec![sym("call-void"), "rt_acr_cblk_free", sym("b")]
                                    ],
                                    vec![sym("ret")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("newest"), 0],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("bp")],
                                0,
                                vec![sym("+"), sym("b"), vec![sym("shl"), vec![sym("+"), sym("ncls"), 1], 6]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 0, sym("ncls")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_cblk_free",
            vec![vec![sym("b"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cls"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 0]],
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_cblk_lock"]],
                    vec![
                        sym("fp"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("sym-addr"), "acr_cblk_free"], vec![sym("shl"), sym("cls"), 3]]
                    ],
                    vec![
                        sym("mw"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ],
                    vec![
                        sym("mslot"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mw"), 0],
                            vec![
                                sym("+"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48],
                                vec![sym("+"), 124128, vec![sym("shl"), sym("cls"), 4]]
                            ],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("mslot"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_acr_mag_push",
                            sym("mslot"),
                            sym("b"),
                            0,
                            8,
                            sym("lk"),
                            vec![sym("+"), vec![sym("sym-addr"), "acr_cblk_batches"], vec![sym("shl"), sym("cls"), 3]]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("b")],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, sym("b")],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ]
    ]
}

/// Emit the per-worker message-node magazine: a lock-free [head, count] list at sched TC+127600 that refills from
/// and spills to acr_msg_batches in B-node batches (B = 32 x 4 KiB on x86-64, 8 x 16 KiB on AArch64), so steady fanout
/// takes acr_msg_lock once per B nodes. A magazine keeps at most 2B nodes (256 KiB) warm per worker and is never trimmed;
/// the global pool counts only nodes on acr_msg_head and acr_msg_batches (acr_msg_cnt = |head| + B * |batches|).
// local
fn xa_acr_rt_core_msg_mag() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_msg_mag",
            vec![vec![sym("cap"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("<"), sym("cap"), 512], vec![sym("ret"), 0]],
            vec![sym("tailcall"), "rt_acr_mag_slot", 127600]
        ],
        vec![
            sym("routine"),
            "rt_acr_msg_node_init",
            vec![vec![sym("n"), sym("i64")], vec![sym("nsz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 0, 0],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 8, sym("nsz")],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("n")], 16, 0],
            vec![sym("ret"), sym("n")]
        ],
        vec![
            sym("routine"),
            "rt_acr_msg_refill",
            vec![vec![sym("ms"), sym("i64")], vec![sym("nsz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_msg_lock"]],
                    vec![sym("hd"), sym("i64"), vec![sym("sym-addr"), "acr_msg_head"]],
                    vec![sym("gb"), sym("i64"), vec![sym("sym-addr"), "acr_msg_batches"]],
                    vec![sym("ca"), sym("i64"), vec![sym("sym-addr"), "acr_msg_cnt"]],
                    vec![sym("ga"), sym("i64"), vec![sym("sym-addr"), "acr_msg_gact"]],
                    vec![sym("bsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 8, 32]],
                    vec![sym("fst"), sym("i64"), 0],
                    vec![sym("n"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("gb")], 0], 0],
                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0], 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                    vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                ],
                vec![sym("set!"), sym("fst"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("gb")], 0]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("fst"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("gb")],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fst")], 8]
                        ],
                        vec![sym("set!"), sym("n"), sym("bsz")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]],
                            vec![sym("lst"), sym("i64"), 0]
                        ],
                        vec![sym("set!"), sym("fst"), sym("cur")],
                        vec![
                            sym("while"),
                            vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("<"), sym("n"), sym("bsz")]],
                            vec![sym("set!"), sym("lst"), sym("cur")],
                            vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("lst"), 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("lst")], 0, 0]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, sym("cur")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("n"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("ca")],
                            0,
                            vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ca")], 0], sym("n")]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("ga")],
                            0,
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ga")], 0], 1]
                        ]
                    ]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                vec![sym("if"), vec![sym("=="), sym("n"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("ms")],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fst")], 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 8, vec![sym("-"), sym("n"), 1]],
                vec![sym("tailcall"), "rt_acr_msg_node_init", sym("fst"), sym("nsz")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_msg_spill",
            vec![vec![sym("ms"), sym("i64")], vec![sym("cap"), sym("i64")], vec![sym("nsz"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 0]],
                    vec![sym("lst"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 0]],
                    vec![sym("bsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 8, 32]],
                    vec![sym("i"), sym("i64"), 1],
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_msg_lock"]],
                    vec![sym("ca"), sym("i64"), vec![sym("sym-addr"), "acr_msg_cnt"]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("bsz")],
                    vec![sym("set!"), sym("lst"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("lst")], 0]],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("ms")],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("lst")], 0]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("ms")],
                    8,
                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 8], sym("bsz")]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("lst")], 0, 0],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                    vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ca")], 0]]],
                    vec![
                        sym("if"),
                        vec![sym("<="), vec![sym("+"), sym("cnt"), sym("bsz")], sym("cap")],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("gb"), sym("i64"), vec![sym("sym-addr"), "acr_msg_batches"]],
                                vec![sym("ga"), sym("i64"), vec![sym("sym-addr"), "acr_msg_gact"]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("b")],
                                8,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("gb")], 0]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("gb")], 0, sym("b")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("ca")],
                                0,
                                vec![sym("+"), sym("cnt"), sym("bsz")]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("ga")],
                                0,
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ga")], 0], 1]
                            ],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                            vec![sym("ret")]
                        ]
                    ]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("b"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 0]]],
                        vec![sym("sys-void"), sym("munmap"), sym("b"), sym("nsz")],
                        vec![sym("set!"), sym("b"), sym("nx")]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit ACR-dedicated message-node pool (page-size-aware 16 MiB default cap, overridable via
/// ALIEN_ACR_MSG_POOL_CAP) and wire encoder so high-fanout non-immediate bursts reuse nodes without
/// 256-node munmap TLB shootdowns or touching stock w2_par.
// local
fn xa_acr_rt_core_msg_pool() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_msg_alloc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("nsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]],
                    vec![
                        sym("raw_cap"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_cap"]], 0]
                    ],
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("raw_cap"), 0],
                            vec![sym("-"), sym("raw_cap"), 1],
                            vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 1024, 4096]
                        ]
                    ],
                    vec![sym("ms"), sym("i64"), vec![sym("call"), "rt_acr_msg_mag", sym("cap")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("ms"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 0]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("h"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("ms")],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 0]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("ms")],
                                    8,
                                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 8], 1]
                                ],
                                vec![sym("tailcall"), "rt_acr_msg_node_init", sym("h"), sym("nsz")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("r"), sym("i64"), vec![sym("call"), "rt_acr_msg_refill", sym("ms"), sym("nsz")]]],
                            vec![sym("if"), vec![sym("!="), sym("r"), 0], vec![sym("ret"), sym("r")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("!="),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_head"]], 0],
                                0
                            ],
                            vec![
                                sym("!="),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_batches"]],
                                    0
                                ],
                                0
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_msg_lock"]],
                                vec![sym("n"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                            ],
                            vec![
                                sym("set!"),
                                sym("n"),
                                vec![
                                    sym("call"),
                                    "rt_acr_glob_pop",
                                    vec![sym("sym-addr"), "acr_msg_head"],
                                    vec![sym("sym-addr"), "acr_msg_batches"],
                                    0,
                                    8
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("n"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![sym("ca"), sym("i64"), vec![sym("sym-addr"), "acr_msg_cnt"]],
                                        vec![sym("ga"), sym("i64"), vec![sym("sym-addr"), "acr_msg_gact"]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("ca")],
                                        0,
                                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ca")], 0], 1]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("ga")],
                                        0,
                                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ga")], 0], 1]
                                    ]
                                ]
                            ],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("n"), 0],
                                vec![sym("tailcall"), "rt_acr_msg_node_init", sym("n"), sym("nsz")]
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_acr_msg_alloc_fresh", sym("ms"), sym("cap"), sym("nsz")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_msg_alloc_fresh",
            vec![vec![sym("ms"), sym("i64")], vec![sym("cap"), sym("i64")], vec![sym("nsz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("nsh"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("nsz"), 16384], 14, 12]],
                    vec![sym("nper"), sym("i64"), vec![sym("shr"), 65536, sym("nsh")]],
                    vec![sym("bm"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 65536, 3, 34, -1, 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<="), sym("bm"), 0], vec![sym("u>"), sym("bm"), -4096]],
                    vec![sym("tailcall"), "rt_w2p_msg_alloc", 0]
                ],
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
                    vec![sym("!="), sym("ms"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("ms")],
                            0,
                            vec![sym("+"), sym("bm"), sym("nsz")]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 8, vec![sym("-"), sym("nper"), 1]],
                        vec![sym("tailcall"), "rt_acr_msg_node_init", sym("bm"), sym("nsz")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_msg_lock"]],
                        vec![sym("hd"), sym("i64"), vec![sym("sym-addr"), "acr_msg_head"]],
                        vec![sym("ca"), sym("i64"), vec![sym("sym-addr"), "acr_msg_cnt"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ca")], 0]]],
                        vec![
                            sym("if"),
                            vec![sym("<"), vec![sym("+"), sym("cnt"), vec![sym("-"), sym("nper"), 1]], sym("cap")],
                            vec![
                                sym("let"),
                                vec![vec![sym("ga"), sym("i64"), vec![sym("sym-addr"), "acr_msg_gact"]]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("bm"), vec![sym("-"), 65536, sym("nsz")]]],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("hd")],
                                    0,
                                    vec![sym("+"), sym("bm"), sym("nsz")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("ca")],
                                    0,
                                    vec![sym("+"), sym("cnt"), vec![sym("-"), sym("nper"), 1]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("ga")],
                                    0,
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ga")], 0], 1]
                                ],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                                vec![
                                    sym("sys-void"),
                                    sym("munmap"),
                                    vec![sym("+"), sym("bm"), sym("nsz")],
                                    vec![sym("-"), 65536, sym("nsz")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_acr_msg_node_init", sym("bm"), sym("nsz")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_msg_free",
            vec![vec![sym("msg"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("msg"), 0], vec![sym("ret")]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("msg")], 16]],
                    vec![sym("ab"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("msg")], 8]],
                    vec![sym("nsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]],
                    vec![
                        sym("raw_cap"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_cap"]], 0]
                    ],
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("raw_cap"), 0],
                            vec![sym("-"), sym("raw_cap"), 1],
                            vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 1024, 4096]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), vec![sym("and"), sym("fl"), 3746994889972252672], 0],
                        vec![sym("=="), sym("ab"), sym("nsz")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("ms"), sym("i64"), vec![sym("call"), "rt_acr_msg_mag", sym("cap")]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("ms"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("c"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 8], 1]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("msg")],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 0]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 0, sym("msg")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ms")], 8, sym("c")],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("c"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16, 64]],
                                    vec![sym("ret")]
                                ],
                                vec![sym("tailcall"), "rt_acr_msg_spill", sym("ms"), sym("cap"), sym("nsz")]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_msg_lock"]],
                                vec![sym("hd"), sym("i64"), vec![sym("sym-addr"), "acr_msg_head"]],
                                vec![sym("ca"), sym("i64"), vec![sym("sym-addr"), "acr_msg_cnt"]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ca")], 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("cnt"), sym("cap")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("ga"), sym("i64"), vec![sym("sym-addr"), "acr_msg_gact"]]],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("msg")],
                                            0,
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, sym("msg")],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ca")], 0, vec![sym("+"), sym("cnt"), 1]],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("ga")],
                                            0,
                                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ga")], 0], 1]
                                        ],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                                        vec![sym("ret")]
                                    ]
                                ]
                            ],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w2p_msg_free", sym("msg")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_wire_encode",
            vec![vec![sym("v"), sym("val")], vec![sym("is_remote"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_ext_bytes_prescan_no_host", vec![sym("val->i64"), sym("v")]],
            vec![
                sym("let"),
                vec![vec![sym("msg"), sym("i64"), vec![sym("call"), "rt_acr_msg_alloc"]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("msg"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_gc_oom"], vec![sym("ret"), 0]]
                ],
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
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("fmsg"), 0],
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
                                vec![sym("ret"), sym("fmsg")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ek"), 1],
                            vec![sym("call-void"), "rt_prim_oob"],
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
                                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "acr_d_msg_unser"]]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit ACR message-node pool shutdown drain (no-TC, for --acr --lib) and the hysteresis-gated idle trimmer.
// local
fn xa_acr_rt_core_msg_pool_maint() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_msg_pool_drain",
            None,
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("nsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]],
                    vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_lock"]]],
                    vec![sym("hd"), sym("i64"), vec![sym("sym-addr"), "acr_msg_head"]],
                    vec![sym("gb"), sym("i64"), vec![sym("sym-addr"), "acr_msg_batches"]],
                    vec![sym("cur"), sym("i64"), 0],
                    vec![sym("bat"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), vec![sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0],
                    vec![
                        sym("while"),
                        vec![sym("!="), vec![sym("load-acq"), sym("i64"), sym("lp"), 0], 0],
                        vec![sym("spin-hint")]
                    ]
                ],
                vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]],
                vec![sym("set!"), sym("bat"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("gb")], 0]],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("gb")], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_cnt"]], 0, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_gact"]], 0, 0],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_trim_act"]],
                    0,
                    0
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_trim_ns"]],
                    0,
                    0
                ],
                vec![sym("store-rel"), sym("i64"), sym("lp"), 0, 0],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("bat"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("nb"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bat")], 8]]],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("bat"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bat")], 0]]],
                                vec![sym("call-void"), "rt_pal_munmap_raw", sym("bat"), sym("nsz")],
                                vec![sym("set!"), sym("bat"), sym("nx")]
                            ]
                        ],
                        vec![sym("set!"), sym("bat"), sym("nb")]
                    ]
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
            "rt_acr_msg_trim_ready",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("act"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_gact"]], 0]
                    ],
                    vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]],
                    vec![
                        sym("ts"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_trim_ns"]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("<="), sym("now"), 0], vec![sym("ret"), 1]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("ts"), 0],
                        vec![
                            sym("!="),
                            sym("act"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_trim_act"]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_trim_act"]],
                            0,
                            sym("act")
                        ],
                        vec![
                            sym("store-rel"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_trim_ns"]],
                            0,
                            sym("now")
                        ],
                        vec![sym("ret"), 0]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![sym("if"), vec![sym(">="), vec![sym("-"), sym("now"), sym("ts")], 250000000], 1, 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_msg_trim_due",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("keep"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 64, 256]],
                    vec![
                        sym("ts"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_trim_ns"]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("ts"), 0],
                        vec![
                            sym("<="),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_msg_cnt"]], 0],
                            sym("keep")
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_now_ns"]],
                        vec![sym("due"), sym("i64"), vec![sym("+"), sym("ts"), 251000000]]
                    ],
                    vec![sym("if"), vec![sym("<="), sym("now"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("due"), sym("now")],
                            sym("due"),
                            vec![sym("+"), sym("now"), 10000000]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_msg_trim_detach",
            vec![vec![sym("keep"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_msg_lock"]],
                    vec![sym("hd"), sym("i64"), vec![sym("sym-addr"), "acr_msg_head"]],
                    vec![sym("gb"), sym("i64"), vec![sym("sym-addr"), "acr_msg_batches"]],
                    vec![sym("ca"), sym("i64"), vec![sym("sym-addr"), "acr_msg_cnt"]],
                    vec![sym("batch"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                    vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ca")], 0]],
                        vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("gb")], 0]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym(">"), sym("cnt"), sym("keep")],
                            vec![sym("!="), sym("b"), 0],
                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0], 0]
                        ],
                        vec![
                            sym("progn"),
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("gb")],
                                0,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("b")], 8]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("ca")],
                                0,
                                vec![sym("-"), sym("cnt"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 8, 32]]
                            ],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                            vec![sym("ret"), sym("b")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("cur"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]],
                            vec![sym("n"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("cnt"), sym("keep")],
                                vec![sym("!="), sym("cur"), 0],
                                vec![sym("<"), sym("n"), 64]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]]],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, sym("batch")],
                                vec![sym("set!"), sym("batch"), sym("cur")],
                                vec![sym("set!"), sym("cur"), sym("nxt")],
                                vec![sym("set!"), sym("cnt"), vec![sym("-"), sym("cnt"), 1]],
                                vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, sym("cur")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ca")], 0, sym("cnt")]
                    ]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                vec![sym("ret"), sym("batch")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_msg_pool_trim_idle",
            vec![
                vec![sym("w"), sym("i64")],
                vec![sym("wseq_s"), sym("i64")],
                vec![sym("dl"), sym("i64")],
                vec![sym("epfd"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("nsz"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]],
                    vec![sym("keep"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 64, 256]],
                    vec![sym("ca"), sym("i64"), vec![sym("sym-addr"), "acr_msg_cnt"]],
                    vec![sym("done"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("<="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ca")], 0], sym("keep")],
                    vec![sym("ret")]
                ],
                vec![sym("if"), vec![sym("=="), vec![sym("call"), "rt_acr_msg_trim_ready"], 0], vec![sym("ret")]],
                vec![
                    sym("while"),
                    vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("ca")], 0], sym("keep")],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("w"), 0], vec![sym(">="), sym("done"), 256]],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("w"), 0],
                            vec![
                                sym("!="),
                                vec![sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                                0
                            ]
                        ],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("batch"), sym("i64"), vec![sym("call"), "rt_acr_msg_trim_detach", sym("keep")]]],
                        vec![sym("if"), vec![sym("=="), sym("batch"), 0], vec![sym("ret")]],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("batch"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("batch")], 0]]],
                                vec![sym("sys-void"), sym("munmap"), sym("batch"), sym("nsz")],
                                vec![sym("set!"), sym("batch"), sym("nxt")],
                                vec![sym("set!"), sym("done"), vec![sym("+"), sym("done"), 1]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit the sparse TC encoding used for parked actors.
// local
fn xa_acr_rt_core_sparse_snapshot() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_nz_range",
            vec![vec![sym("p"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0], vec![sym("c"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("p")], sym("i"), 8, 0], 0],
                        vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("c")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_snap_nnz",
            vec![vec![sym("tc"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("+"),
                    vec![
                        sym("+"),
                        vec![
                            sym("+"),
                            vec![sym("call"), "rt_acr_nz_range", vec![sym("+"), sym("tc"), 122880], 14],
                            vec![sym("call"), "rt_acr_nz_range", vec![sym("+"), sym("tc"), 8], 63]
                        ],
                        vec![
                            sym("+"),
                            vec![sym("call"), "rt_acr_nz_range", vec![sym("+"), sym("tc"), 63392], 4],
                            vec![sym("call"), "rt_acr_nz_range", vec![sym("+"), sym("tc"), 65472], 8]
                        ]
                    ],
                    vec![sym("call"), "rt_acr_nz_range", vec![sym("+"), sym("tc"), 69632], 21]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_spk_pack",
            vec![
                vec![sym("p"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("bm"), sym("i64")],
                vec![sym("bit0"), sym("i64")],
                vec![sym("d"), sym("i64")],
                vec![sym("lim"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("d"), 0], vec![sym("ret"), 0]],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0], vec![sym("q"), sym("i64"), sym("d")]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("v"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("p")], sym("i"), 8, 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("v"), 0],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("bit"), sym("i64"), vec![sym("+"), sym("bit0"), sym("i")]],
                                    vec![
                                        sym("wp"),
                                        sym("i64"),
                                        vec![sym("+"), sym("bm"), vec![sym("shl"), vec![sym("shr"), sym("bit"), 6], 3]]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("u>"), vec![sym("+"), sym("q"), 8], sym("lim")], vec![sym("ret"), 0]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("wp")],
                                    0,
                                    vec![
                                        sym("or"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wp")], 0],
                                        vec![sym("shl"), 1, vec![sym("and"), sym("bit"), 63]]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("q")], 0, sym("v")],
                                vec![sym("set!"), sym("q"), vec![sym("+"), sym("q"), 8]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("ret"), sym("q")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_spk_unpack",
            vec![
                vec![sym("p"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("bm"), sym("i64")],
                vec![sym("bit0"), sym("i64")],
                vec![sym("q0"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0], vec![sym("q"), sym("i64"), sym("q0")]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("bit"), sym("i64"), vec![sym("+"), sym("bit0"), sym("i")]],
                            vec![sym("sh"), sym("i64"), vec![sym("and"), sym("bit"), 63]],
                            vec![sym("room"), sym("i64"), vec![sym("-"), 64, sym("sh")]],
                            vec![
                                sym("take"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("<"), vec![sym("-"), sym("n"), sym("i")], sym("room")],
                                    vec![sym("-"), sym("n"), sym("i")],
                                    sym("room")
                                ]
                            ],
                            vec![
                                sym("wv0"),
                                sym("i64"),
                                vec![
                                    sym("shr"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![sym("+"), sym("bm"), vec![sym("shl"), vec![sym("shr"), sym("bit"), 6], 3]]
                                        ],
                                        0
                                    ],
                                    sym("sh")
                                ]
                            ],
                            vec![
                                sym("wv"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("take"), 64],
                                    vec![sym("and"), sym("wv0"), vec![sym("-"), vec![sym("shl"), 1, sym("take")], 1]],
                                    sym("wv0")
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("wv"), 0],
                            vec![
                                sym("storex"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("p")],
                                vec![sym("+"), sym("i"), vec![sym("ctz"), sym("wv")]],
                                8,
                                0,
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("q")], 0]
                            ],
                            vec![sym("set!"), sym("q"), vec![sym("+"), sym("q"), 8]],
                            vec![sym("set!"), sym("wv"), vec![sym("and"), sym("wv"), vec![sym("-"), sym("wv"), 1]]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("take")]]
                    ]
                ],
                vec![sym("ret"), sym("q")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_snap_sparse",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("s"), sym("i64")],
                vec![sym("restore"), sym("i64")],
                vec![sym("lim"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("restore"), 0],
                vec![
                    sym("progn"),
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("s")], 0, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("s")], 8, 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("d0"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_spk_pack",
                                    vec![sym("+"), sym("tc"), 122880],
                                    14,
                                    sym("s"),
                                    0,
                                    vec![sym("+"), sym("s"), 16],
                                    sym("lim")
                                ]
                            ],
                            vec![
                                sym("d1"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_spk_pack",
                                    vec![sym("+"), sym("tc"), 8],
                                    63,
                                    sym("s"),
                                    14,
                                    sym("d0"),
                                    sym("lim")
                                ]
                            ],
                            vec![
                                sym("d2"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_spk_pack",
                                    vec![sym("+"), sym("tc"), 63392],
                                    4,
                                    sym("s"),
                                    77,
                                    sym("d1"),
                                    sym("lim")
                                ]
                            ],
                            vec![
                                sym("d3"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_spk_pack",
                                    vec![sym("+"), sym("tc"), 65472],
                                    8,
                                    sym("s"),
                                    81,
                                    sym("d2"),
                                    sym("lim")
                                ]
                            ]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("call"),
                                "rt_acr_spk_pack",
                                vec![sym("+"), sym("tc"), 69632],
                                21,
                                sym("s"),
                                89,
                                sym("d3"),
                                sym("lim")
                            ]
                        ]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("q0"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_spk_unpack",
                            vec![sym("+"), sym("tc"), 122880],
                            14,
                            sym("s"),
                            0,
                            vec![sym("+"), sym("s"), 16]
                        ]
                    ],
                    vec![
                        sym("q1"),
                        sym("i64"),
                        vec![sym("call"), "rt_acr_spk_unpack", vec![sym("+"), sym("tc"), 8], 63, sym("s"), 14, sym("q0")]
                    ],
                    vec![
                        sym("q2"),
                        sym("i64"),
                        vec![sym("call"), "rt_acr_spk_unpack", vec![sym("+"), sym("tc"), 63392], 4, sym("s"), 77, sym("q1")]
                    ],
                    vec![
                        sym("q3"),
                        sym("i64"),
                        vec![sym("call"), "rt_acr_spk_unpack", vec![sym("+"), sym("tc"), 65472], 8, sym("s"), 81, sym("q2")]
                    ],
                    vec![
                        sym("q4"),
                        sym("i64"),
                        vec![
                            sym("call"),
                            "rt_acr_spk_unpack",
                            vec![sym("+"), sym("tc"), 69632],
                            21,
                            sym("s"),
                            89,
                            sym("q3")
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 0, sym("tc")],
                vec![sym("ret"), sym("q4")]
            ]
        ]
    ]
}

/// Emit stack detachment and restoration routines.
// local
fn xa_acr_rt_core_stack_image() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_stk_detach",
            vec![vec![sym("act"), sym("i64")], vec![sym("atc"), sym("i64")], vec![sym("blk"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("stk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 40]],
                    vec![
                        sym("top"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), sym("stk"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 48]],
                            2560
                        ]
                    ],
                    vec![sym("srsp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 24]],
                    vec![sym("used"), sym("i64"), vec![sym("-"), sym("top"), sym("srsp")]],
                    vec![sym("prev"), sym("i64"), sym("srsp")],
                    vec![
                        sym("fp"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), sym("srsp"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 0], 40, 0]]
                            ],
                            0
                        ]
                    ],
                    vec![
                        sym("sv"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("atc"), 122920]], 0]
                    ],
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![
                            sym("shl"),
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 0], 1],
                            6
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 24], 0],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("atc")], 128], 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("<="), sym("used"), 0],
                        vec![sym(">"), sym("used"), 4096],
                        vec![sym("!="), vec![sym("and"), sym("used"), 7], 0]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("sv"), sym("srsp")],
                        vec![sym("u>"), vec![sym("+"), sym("sv"), 48], sym("top")]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("fp"), 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("fp"), 7], 0],
                            vec![sym("u<="), sym("fp"), sym("prev")],
                            vec![sym("u>"), vec![sym("+"), sym("fp"), 16], sym("top")]
                        ],
                        vec![sym("ret"), 0]
                    ],
                    vec![sym("set!"), sym("prev"), sym("fp")],
                    vec![sym("set!"), sym("fp"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("soff"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                64,
                                vec![
                                    sym("and"),
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 16], 15],
                                    -16
                                ]
                            ]
                        ],
                        vec![
                            sym("hkey"),
                            sym("i64"),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 56],
                                1099511627775
                            ]
                        ],
                        vec![
                            sym("hinted"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 56], 40]
                        ],
                        vec![
                            sym("dend"),
                            sym("i64"),
                            vec![
                                sym("call"),
                                "rt_acr_dimg_store",
                                sym("act"),
                                sym("atc"),
                                sym("blk"),
                                sym("soff"),
                                sym("srsp"),
                                sym("used"),
                                sym("top"),
                                vec![sym("+"), sym("blk"), sym("cap")]
                            ]
                        ],
                        vec![
                            sym("send"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), sym("dend"), 0],
                                    vec![
                                        sym("u>"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), 96, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 16]],
                                            sym("used")
                                        ],
                                        sym("cap")
                                    ]
                                ],
                                0,
                                vec![
                                    sym("call"),
                                    "rt_acr_snap_sparse",
                                    sym("atc"),
                                    vec![sym("+"), sym("blk"), sym("soff")],
                                    0,
                                    vec![sym("+"), sym("blk"), vec![sym("and"), vec![sym("-"), sym("cap"), sym("used")], -16]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("dend"), 0],
                        vec![sym("call-void"), "rt_acr_dimg_learn", sym("hkey"), -1]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("dend"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 32, sym("used")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 40, sym("top")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 48, sym("soff")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 56, 0],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 24, 1],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("hinted"), 0],
                                vec![
                                    sym("call-void"),
                                    "rt_acr_cblk_shrink",
                                    sym("act"),
                                    sym("blk"),
                                    vec![sym("shr"), vec![sym("+"), vec![sym("-"), sym("dend"), sym("blk")], 31], 6],
                                    vec![sym("-"), sym("dend"), sym("blk")]
                                ]
                            ],
                            vec![sym("ret"), 1]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("send"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("stoff"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("+"), vec![sym("-"), sym("send"), sym("blk")], 15], -16]
                            ]
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("blk"), sym("stoff")]],
                            vec![sym("i64->ptr"), sym("srsp")],
                            sym("used")
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 32, sym("used")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 40, sym("top")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 48, sym("soff")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 56, sym("stoff")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 24, 1],
                        vec![
                            sym("call-void"),
                            "rt_acr_cblk_shrink",
                            sym("act"),
                            sym("blk"),
                            vec![sym("shr"), vec![sym("-"), vec![sym("+"), sym("stoff"), sym("used")], 1], 6],
                            vec![sym("+"), sym("stoff"), sym("used")]
                        ],
                        vec![sym("ret"), 1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_snap_word",
            vec![vec![sym("s"), sym("i64")], vec![sym("idx"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0], vec![sym("q"), sym("i64"), vec![sym("+"), sym("s"), 16]]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("idx")],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("s"), vec![sym("shl"), vec![sym("shr"), sym("i"), 6], 3]]],
                                    0
                                ],
                                vec![sym("shl"), 1, vec![sym("and"), sym("i"), 63]]
                            ],
                            0
                        ],
                        vec![sym("set!"), sym("q"), vec![sym("+"), sym("q"), 8]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("and"),
                            vec![
                                sym("load"),
                                sym("i64"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), sym("s"), vec![sym("shl"), vec![sym("shr"), sym("idx"), 6], 3]]
                                ],
                                0
                            ],
                            vec![sym("shl"), 1, vec![sym("and"), sym("idx"), 63]]
                        ],
                        0
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("ret"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("q")], 0]]
            ]
        ]
    ]
}

/// Emit the release and the re-attach of a stack-detached parked image.
// local
fn xa_acr_rt_core_stack_attach() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_stk_drop",
            vec![vec![sym("act"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("blk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248]],
                    vec![sym("os"), sym("i64"), vec![sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 18]],
                    vec![sym("oe"), sym("i64"), vec![sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 19]],
                    vec![sym("ob"), sym("i64"), vec![sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 20]],
                    vec![sym("os_split"), sym("i64"), vec![sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 36]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("!="), sym("os"), 0], vec![sym("u>"), sym("oe"), sym("os")]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("os_split"), 0],
                        vec![sym("sys-void"), sym("munmap"), sym("os"), vec![sym("-"), sym("oe"), sym("os")]],
                        vec![
                            sym("call-void"),
                            "rt_acr_old_free",
                            sym("os"),
                            vec![sym("-"), sym("oe"), sym("os")],
                            vec![
                                sym("if"),
                                vec![sym("u>="), sym("ob"), sym("os")],
                                vec![sym("-"), sym("ob"), sym("os")],
                                vec![sym("-"), sym("oe"), sym("os")]
                            ]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248, 0],
                vec![sym("call-void"), "rt_acr_cblk_free", sym("blk")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_stk_attach",
            vec![vec![sym("act"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("blk"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248]],
                    vec![
                        sym("bend"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            sym("blk"),
                            vec![
                                sym("shl"),
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 0], 1],
                                6
                            ]
                        ]
                    ],
                    vec![sym("tp"), sym("i64"), vec![sym("+"), sym("blk"), 64]],
                    vec![sym("tch"), sym("i64"), 0],
                    vec![sym("ntc"), sym("i64"), 0],
                    vec![sym("nfresh"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("tp"), sym("bend")],
                    vec![
                        sym("set!"),
                        sym("tch"),
                        vec![sym("xor"), sym("tch"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0]]
                    ],
                    vec![sym("set!"), sym("tp"), vec![sym("+"), sym("tp"), 64]]
                ],
                vec![sym("if"), vec![sym("=="), sym("tch"), 1], vec![sym("spin-hint")]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sim_tc_oom"]], 0],
                        0
                    ],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("tc0"), sym("i64")], vec![sym("fr0"), sym("i64")]],
                        vec![sym("call"), "rt_acr_tc_alloc_ex"],
                        vec![sym("set!"), sym("ntc"), sym("tc0")],
                        vec![sym("set!"), sym("nfresh"), sym("fr0")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("ntc"), 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_acr_stk_drop", sym("act")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let-mv"),
                    vec![
                        vec![sym("stk"), sym("i64")],
                        vec![sym("_tc0"), sym("i64")],
                        vec![sym("ns"), sym("i64")],
                        vec![sym("rb"), sym("i64")]
                    ],
                    vec![sym("call"), "rt_acr_alloc_actor_region"],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("stk"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_tc_put", sym("ntc")],
                            vec![sym("call-void"), "rt_acr_stk_drop", sym("act")],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ssz"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 48]],
                            vec![sym("top"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("stk"), sym("ssz")], 2560]],
                            vec![sym("used"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 32]],
                            vec![sym("otop"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 40]],
                            vec![sym("ostk"), sym("i64"), vec![sym("-"), vec![sym("-"), sym("otop"), 2560], sym("ssz")]],
                            vec![sym("delta"), sym("i64"), vec![sym("-"), sym("top"), sym("otop")]],
                            vec![
                                sym("srsp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 24], sym("delta")]
                            ],
                            vec![
                                sym("nsz"),
                                sym("i64"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_bytes"]],
                                    0
                                ]
                            ],
                            vec![sym("x64"), sym("i64"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 0], 1, 0]],
                            vec![
                                sym("slot"),
                                sym("i64"),
                                vec![sym("+"), sym("srsp"), vec![sym("if"), vec![sym("!="), sym("x64"), 0], 40, 0]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 8], 0],
                            vec![
                                sym("call-void"),
                                "rt_acr_dimg_restore",
                                sym("act"),
                                sym("blk"),
                                sym("ntc"),
                                sym("top"),
                                sym("nfresh")
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("nfresh"), 0],
                                    vec![sym("call-void"), "rt_acr_clear_tc", sym("ntc")]
                                ],
                                vec![
                                    sym("call"),
                                    "rt_acr_snap_sparse",
                                    sym("ntc"),
                                    vec![sym("+"), sym("blk"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 48]],
                                    1,
                                    0
                                ],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), vec![sym("-"), sym("top"), sym("used")]],
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), sym("blk"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 56]]
                                    ],
                                    sym("used")
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let"),
                                vec![vec![sym("ofp"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]],
                                vec![sym("if"), vec![sym("=="), sym("ofp"), 0], vec![sym("break")]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("slot")],
                                    0,
                                    vec![sym("+"), sym("ofp"), sym("delta")]
                                ],
                                vec![sym("set!"), sym("slot"), vec![sym("+"), sym("ofp"), sym("delta")]]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("sv"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 122920]], 0]
                                ],
                                vec![
                                    sym("mvm"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 224]], 0]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 122920]],
                                0,
                                vec![sym("+"), sym("sv"), sym("delta")]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("u>="), sym("mvm"), sym("ostk")],
                                    vec![sym("u<"), sym("mvm"), sym("otop")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 224]],
                                    0,
                                    vec![sym("+"), sym("mvm"), sym("delta")]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 16]], 0, sym("ns")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 24]],
                            0,
                            vec![sym("+"), sym("ns"), sym("nsz")]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 120]], 0, sym("rb")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 504]],
                            0,
                            vec![
                                sym("+"),
                                sym("stk"),
                                vec![
                                    sym("load-acq"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_guard_bytes"]],
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("hd"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_acr_park_heap_direct", sym("ntc"), sym("blk"), sym("srsp"), sym("ns")]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), sym("srsp"), vec![sym("if"), vec![sym("!="), sym("x64"), 0], 24, 80]]
                                ],
                                0,
                                vec![
                                    sym("+"),
                                    sym("ns"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("hd"), 0],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 16],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![sym("+"), sym("srsp"), vec![sym("if"), vec![sym("!="), sym("x64"), 0], 16, 72]]
                                ],
                                0,
                                vec![sym("+"), sym("ns"), sym("nsz")]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("blk")], 24, 0],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("hd"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 248, 0],
                                    vec![sym("call-void"), "rt_acr_cblk_free", sym("blk")]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("pol"),
                                    sym("i64"),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nursery_max"]],
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 122992]],
                                0,
                                vec![sym("if"), vec![sym("<"), sym("pol"), 0], vec![sym("-"), 0, sym("pol")], sym("pol")]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("ntc"), 123000]], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 24, sym("srsp")],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 40, sym("stk")],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 32, sym("ntc")],
                        vec![sym("ret"), 1]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit inline and compact spawn-argument handling.
// local
fn xa_acr_rt_core_spawn_args() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_sarg_try_inline",
            vec![vec![sym("args"), sym("val")]],
            sym("->"),
            vec![sym("i64"), sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("aw"), sym("i64"), vec![sym("val->i64"), sym("args")]]],
                vec![sym("if"), vec![sym("=="), sym("aw"), 7], vec![sym("ret"), 0, 0, 0]],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("aw"), 7], 1], vec![sym("ret"), -1, 0, 0]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("true_w"), sym("i64"), vec![sym("val->i64"), vec![sym("true")]]],
                        vec![
                            sym("a0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("aw"), 1]], 8]
                        ],
                        vec![
                            sym("tl1"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("aw"), 1]], 16]
                        ],
                        vec![sym("w0"), sym("i64"), 0],
                        vec![sym("p0"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), vec![sym("and"), sym("a0"), 7], 0],
                            vec![sym("=="), vec![sym("and"), sym("a0"), 7], 3],
                            vec![sym("=="), sym("a0"), 7],
                            vec![sym("=="), sym("a0"), sym("true_w")]
                        ],
                        vec![
                            sym("set!"),
                            sym("w0"),
                            vec![sym("if"), vec![sym("=="), sym("a0"), sym("true_w")], 6, sym("a0")]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("and"), sym("a0"), 7], 5],
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("a0"), 5]], 0],
                                        248
                                    ],
                                    72
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("w0"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("a0"), 5]], 8]
                                ],
                                vec![sym("set!"), sym("p0"), 4]
                            ],
                            vec![sym("ret"), -1, 0, 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tl1"), 7],
                        vec![sym("ret"), vec![sym("or"), 1, sym("p0")], sym("w0"), 0]
                    ],
                    vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("tl1"), 7], 1], vec![sym("ret"), -1, 0, 0]],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("tl2"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("tl1"), 1]], 16]
                            ]
                        ],
                        vec![sym("if"), vec![sym("!="), sym("tl2"), 7], vec![sym("ret"), -1, 0, 0]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("a1"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("tl1"), 1]], 8]
                                ],
                                vec![sym("w1"), sym("i64"), 0],
                                vec![sym("p1"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), vec![sym("and"), sym("a1"), 7], 0],
                                    vec![sym("=="), vec![sym("and"), sym("a1"), 7], 3],
                                    vec![sym("=="), sym("a1"), 7],
                                    vec![sym("=="), sym("a1"), sym("true_w")]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("w1"),
                                    vec![sym("if"), vec![sym("=="), sym("a1"), sym("true_w")], 6, sym("a1")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), vec![sym("and"), sym("a1"), 7], 5],
                                        vec![
                                            sym("=="),
                                            vec![
                                                sym("and"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("a1"), 5]], 0],
                                                248
                                            ],
                                            72
                                        ]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("w1"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("a1"), 5]], 8]
                                        ],
                                        vec![sym("set!"), sym("p1"), 8]
                                    ],
                                    vec![sym("ret"), -1, 0, 0]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("or"), vec![sym("or"), 2, sym("p0")], sym("p1")], sym("w0"), sym("w1")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_sarg_compact",
            vec![vec![sym("m"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("u<="), sym("m"), 15], vec![sym("ret"), sym("m")]],
            vec![
                sym("let*"),
                vec![
                    vec![sym("fl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 16]],
                    vec![sym("plen"), sym("i64"), vec![sym("and"), sym("fl"), 4294967295]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("shr"), sym("fl"), 32], 0],
                        vec![sym("u>"), sym("plen"), 232]
                    ],
                    vec![sym("ret"), sym("m")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_sarg_lock"]],
                        vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_sarg_free"]],
                        vec![sym("slot"), sym("i64"), vec![sym("call"), "rt_acr_mag_slot", 124048]],
                        vec![sym("c"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("slot"), 0],
                        vec![
                            sym("set!"),
                            sym("c"),
                            vec![
                                sym("call"),
                                "rt_acr_mag_pop",
                                sym("slot"),
                                0,
                                16,
                                sym("lk"),
                                vec![sym("sym-addr"), "acr_sarg_batches"]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("c"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                            vec![
                                sym("set!"),
                                sym("c"),
                                vec![sym("call"), "rt_acr_glob_pop", sym("fp"), vec![sym("sym-addr"), "acr_sarg_batches"], 0, 16]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("drop_m"), sym("i64"), 0]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("c"), 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("p"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sarg_ptr"]], 0]
                                            ],
                                            vec![
                                                sym("e"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sarg_end"]], 0]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("or"),
                                                vec![sym("=="), sym("p"), 0],
                                                vec![sym("u>"), vec![sym("+"), sym("p"), 256], sym("e")]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("nm"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 1048576, 3, 34, -1, 0]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("or"), vec![sym("<="), sym("nm"), 0], vec![sym("u>"), sym("nm"), -4096]],
                                                        vec![sym("ret"), sym("m")]
                                                    ],
                                                    vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                                    vec![
                                                        sym("set!"),
                                                        sym("p"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sarg_ptr"]], 0]
                                                    ],
                                                    vec![
                                                        sym("set!"),
                                                        sym("e"),
                                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sarg_end"]], 0]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("!="), sym("p"), 0],
                                                            vec![sym("u<="), vec![sym("+"), sym("p"), 256], sym("e")]
                                                        ],
                                                        vec![sym("set!"), sym("drop_m"), sym("nm")],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("set!"), sym("p"), sym("nm")],
                                                            vec![
                                                                sym("impl"),
                                                                vec![sym("acr-lib"), vec![sym("call-void"), "rt_acr_lib_track", sym("nm"), 1048576]]
                                                            ],
                                                            vec![
                                                                sym("store"),
                                                                sym("i64"),
                                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sarg_end"]],
                                                                0,
                                                                vec![sym("+"), sym("nm"), 1048576]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_sarg_ptr"]],
                                            0,
                                            vec![sym("+"), sym("p"), 256]
                                        ],
                                        vec![sym("set!"), sym("c"), sym("p")]
                                    ]
                                ],
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("drop_m"), 0],
                                    vec![sym("sys-void"), sym("munmap"), sym("drop_m"), 1048576]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 0, 0],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 8, 256],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("c")], 16, sym("fl")],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("c"), 24]],
                        vec![sym("i64->ptr"), vec![sym("+"), sym("m"), 24]],
                        sym("plen")
                    ],
                    vec![sym("call-void"), "rt_acr_msg_free", sym("m")],
                    vec![sym("ret"), sym("c")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_sarg_free",
            vec![vec![sym("m"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("u<="), sym("m"), 15], vec![sym("ret")]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("m")], 8], 256],
                vec![sym("tailcall"), "rt_acr_msg_free", sym("m")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_sarg_lock"]],
                    vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_sarg_free"]],
                    vec![sym("slot"), sym("i64"), vec![sym("call"), "rt_acr_mag_slot", 124048]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("slot"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_acr_mag_push",
                            sym("slot"),
                            sym("m"),
                            0,
                            16,
                            sym("lk"),
                            vec![sym("sym-addr"), "acr_sarg_batches"]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("m")],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, sym("m")],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ]
    ]
}

/// Emit slab magazines and descriptor allocation and recycling.
// local
fn xa_acr_rt_core_descriptors() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_mag_slot",
            vec![vec![sym("off"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("w"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("w"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("ret"),
                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48], sym("off")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_mag_pop",
            vec![
                vec![sym("slot"), sym("i64")],
                vec![sym("link"), sym("i64")],
                vec![sym("blink"), sym("i64")],
                vec![sym("glock"), sym("i64")],
                vec![sym("gbatch"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("h"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("slot")],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("h"), sym("link")]], 0]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("slot")],
                            8,
                            vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8], 1]
                        ],
                        vec![sym("ret"), sym("h")]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("gbatch")], 0], 0],
                vec![sym("ret"), 0]
            ],
            vec![sym("call-void"), "rt_acr_pool_lock", sym("glock")],
            vec![
                sym("let"),
                vec![vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("gbatch")], 0]]],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("b"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("gbatch")],
                            0,
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("b"), sym("blink")]], 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("gbatch"), vec![sym("sym-addr"), "acr_slab_batches"]],
                            vec![sym("call-void"), "rt_acr_slab_warm_add_locked", -32],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("gbatch"), vec![sym("sym-addr"), "acr_tcp_batches"]],
                                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_act"]], 0, 1]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_unlock", sym("glock")],
                vec![sym("if"), vec![sym("=="), sym("b"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("slot")],
                    0,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("b"), sym("link")]], 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8, 31],
                vec![sym("ret"), sym("b")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_mag_push",
            vec![
                vec![sym("slot"), sym("i64")],
                vec![sym("node"), sym("i64")],
                vec![sym("link"), sym("i64")],
                vec![sym("blink"), sym("i64")],
                vec![sym("glock"), sym("i64")],
                vec![sym("gbatch"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("node"), sym("link")]],
                0,
                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]
            ],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, sym("node")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("c"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8], 1]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("c"), 64],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8, sym("c")],
                        vec![sym("ret")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("last"), sym("i64"), sym("node")], vec![sym("i"), sym("i64"), 1]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), 32],
                        vec![
                            sym("set!"),
                            sym("last"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("last"), sym("link")]], 0]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("slot")],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("last"), sym("link")]], 0]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8, 32],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("last"), sym("link")]],
                        0,
                        0
                    ],
                    vec![sym("call-void"), "rt_acr_pool_lock", sym("glock")],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("node"), sym("blink")]],
                        0,
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("gbatch")], 0]
                    ],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("gbatch")], 0, sym("node")],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("gbatch"), vec![sym("sym-addr"), "acr_slab_batches"]],
                        vec![sym("call-void"), "rt_acr_slab_warm_add_locked", 32],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("gbatch"), vec![sym("sym-addr"), "acr_tcp_batches"]],
                            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_slab_act"]], 0, 1]
                        ]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("glock")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_desc_alloc",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_desc_lock"]],
                    vec![sym("pp"), sym("i64"), vec![sym("sym-addr"), "acr_desc_ptr"]],
                    vec![sym("pe"), sym("i64"), vec![sym("sym-addr"), "acr_desc_end"]],
                    vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_desc_free"]],
                    vec![
                        sym("mw"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ],
                    vec![
                        sym("slot"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mw"), 0],
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48], 124032],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("slot"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("mp"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_mag_pop",
                                    sym("slot"),
                                    160,
                                    168,
                                    sym("lk"),
                                    vec![sym("sym-addr"), "acr_desc_batches"]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mp"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_acr_clear_desc", sym("mp")],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("mp")], 208, 1],
                                vec![sym("ret"), sym("mp")]
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("free"),
                            sym("i64"),
                            vec![sym("call"), "rt_acr_glob_pop", sym("fp"), vec![sym("sym-addr"), "acr_desc_batches"], 160, 168]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("free"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("call-void"), "rt_acr_clear_desc", sym("free")],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("free")], 208, 1],
                            vec![sym("ret"), sym("free")]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("p"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pp")], 0]],
                        vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pe")], 0]],
                        vec![sym("want"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("slot"), 0], 8192, 256]],
                        vec![sym("drop_m"), sym("i64"), 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), sym("p"), 0],
                            vec![sym("u>"), vec![sym("+"), sym("p"), sym("want")], sym("e")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![
                                sym("let"),
                                vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 1048576, 3, 34, -1, 0]]],
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                                    vec![sym("ret"), 0]
                                ],
                                vec![sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                vec![sym("set!"), sym("p"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pp")], 0]],
                                vec![sym("set!"), sym("e"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pe")], 0]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("p"), 0],
                                        vec![sym("u<="), vec![sym("+"), sym("p"), sym("want")], sym("e")]
                                    ],
                                    vec![sym("set!"), sym("drop_m"), sym("m")],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("p"), sym("m")],
                                        vec![sym("set!"), sym("e"), vec![sym("+"), sym("m"), 1048576]],
                                        vec![
                                            sym("impl"),
                                            vec![sym("acr-lib"), vec![sym("call-void"), "rt_acr_lib_track", sym("m"), 1048576]]
                                        ],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pe")], 0, sym("e")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("pp")],
                        0,
                        vec![sym("+"), sym("p"), sym("want")]
                    ],
                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("drop_m"), 0],
                        vec![sym("sys-void"), sym("munmap"), sym("drop_m"), 1048576]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("slot"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("i"), sym("i64"), 1]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), 32],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("d"), sym("i64"), vec![sym("+"), sym("p"), vec![sym("*"), sym("i"), 256]]]],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("d")],
                                        160,
                                        vec![sym("if"), vec![sym("<"), sym("i"), 31], vec![sym("+"), sym("d"), 256], 0]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, vec![sym("+"), sym("p"), 256]],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 8, 31]
                        ]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 208, 1],
                    vec![sym("ret"), sym("p")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_desc_recycle",
            vec![vec![sym("act"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_desc_lock"]],
                    vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_desc_free"]],
                    vec![
                        sym("mw"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122896]],
                            0
                        ]
                    ],
                    vec![
                        sym("slot"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("mw"), 0],
                            vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mw")], 48], 124032],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("slot"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_acr_mag_push",
                            sym("slot"),
                            sym("act"),
                            160,
                            168,
                            sym("lk"),
                            vec![sym("sym-addr"), "acr_desc_batches"]
                        ],
                        vec![sym("ret")]
                    ]
                ],
                vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("act")],
                    160,
                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, sym("act")],
                vec![sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ]
    ]
}

/// Emit sharded actor-table operations and reference acquisition.
// local
fn xa_acr_rt_core_actor_table() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_tbl_ensure",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("tp"), sym("i64"), vec![sym("sym-addr"), "acr_tbl_ptr"]],
                    vec![sym("tbl"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0]]
                ],
                vec![sym("if"), vec![sym("!="), sym("tbl"), 0], vec![sym("ret"), sym("tbl")]],
                vec![
                    sym("let"),
                    vec![vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_tbl_lock"]]],
                    vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                    vec![
                        sym("set!"),
                        sym("tbl"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("tbl"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                            vec![sym("ret"), sym("tbl")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, 2113536, 3, 34, -1, 0]]],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                vec![sym("call-void"), "rt_gc_oom"],
                                vec![sym("ret"), 0]
                            ]
                        ],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("tp")], 0, sym("m")],
                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                        vec![sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tbl_insert",
            vec![vec![sym("act"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tbl"), sym("i64"), vec![sym("call"), "rt_acr_tbl_ensure"]]],
                vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("lid"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 0], 4294967295]
                        ],
                        vec![sym("bkt"), sym("i64"), vec![sym("and"), sym("lid"), 262143]],
                        vec![
                            sym("lk"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), sym("tbl"), 2097152],
                                vec![sym("shl"), vec![sym("and"), sym("bkt"), 255], 6]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        vec![sym("i64->ptr"), sym("act")],
                        160,
                        vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("tbl")], sym("bkt"), 8, 0]
                    ],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("bkt"), 3]]],
                        0,
                        sym("act")
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tbl_lookup",
            vec![vec![sym("local_id"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("local_id"), 1],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("main"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_main_act"]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("main"), 0],
                        vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("main")], 208, 1]
                    ],
                    vec![sym("ret"), sym("main")]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tbl_ptr"]], 0]
                    ],
                    vec![sym("lid"), sym("i64"), vec![sym("and"), sym("local_id"), 4294967295]]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tbl"), 0], vec![sym("=="), sym("lid"), 0]],
                    vec![sym("ret"), 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("bkt"), sym("i64"), vec![sym("and"), sym("lid"), 262143]],
                        vec![
                            sym("lk"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), sym("tbl"), 2097152],
                                vec![sym("shl"), vec![sym("and"), sym("bkt"), 255], 6]
                            ]
                        ],
                        vec![sym("sqp"), sym("i64"), vec![sym("+"), sym("lk"), 8]],
                        vec![sym("hdp"), sym("i64"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("bkt"), 3]]],
                        vec![sym("tries"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("tries"), 4],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("s1"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sqp")], 0]],
                                vec![sym("cur"), sym("i64"), 0],
                                vec![sym("steps"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("and"), sym("s1"), 1], 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("set!"),
                                        sym("cur"),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hdp")], 0]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("<"), sym("steps"), 64]],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("lid")],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("r"),
                                                        sym("i64"),
                                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 208]
                                                    ]
                                                ],
                                                vec![
                                                    sym("while"),
                                                    vec![sym(">"), sym("r"), 0],
                                                    vec![
                                                        sym("let-mv"),
                                                        vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                                                        vec![
                                                            sym("cas"),
                                                            sym("i64"),
                                                            vec![sym("i64->ptr"), sym("cur")],
                                                            208,
                                                            sym("r"),
                                                            vec![sym("+"), sym("r"), 1]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            sym("ok"),
                                                            vec![
                                                                sym("progn"),
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("lid")],
                                                                    vec![sym("ret"), sym("cur")]
                                                                ],
                                                                vec![sym("call-void"), "rt_acr_desc_release", sym("cur")],
                                                                vec![sym("set!"), sym("r"), 0]
                                                            ],
                                                            vec![sym("set!"), sym("r"), sym("old")]
                                                        ]
                                                    ]
                                                ],
                                                vec![sym("ret"), 0]
                                            ]
                                        ],
                                        vec![
                                            sym("set!"),
                                            sym("cur"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 160]
                                        ],
                                        vec![sym("set!"), sym("steps"), vec![sym("+"), sym("steps"), 1]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), sym("cur"), 0],
                                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sqp")], 0], sym("s1")]
                                        ],
                                        vec![sym("ret"), 0]
                                    ]
                                ],
                                vec![sym("spin-hint")]
                            ],
                            vec![sym("set!"), sym("tries"), vec![sym("+"), sym("tries"), 1]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_spin_lock", sym("lk")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cur"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("tbl")], sym("bkt"), 8, 0]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("cur"), 0],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("lid")],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 88], 2],
                                        vec![sym("spin-hint")]
                                    ],
                                    vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 208, 1],
                                    vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                                    vec![sym("ret"), sym("cur")]
                                ]
                            ],
                            vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 160]]
                        ],
                        vec![sym("call-void"), "rt_spin_unlock", sym("lk")],
                        vec![sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit lock-free actor liveness and stripe-unlinked removal routines.
// local
fn xa_acr_rt_core_actor_table_unlink() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_tbl_alive_lf",
            vec![vec![sym("local_id"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("lid"), sym("i64"), vec![sym("and"), sym("local_id"), 4294967295]]],
                vec![sym("if"), vec![sym("=="), sym("lid"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("lid"), 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("main"),
                                sym("i64"),
                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_main_act"]], 0]
                            ]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("main"), 0], vec![sym("ret"), 0]],
                        vec![
                            sym("ret"),
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("main")], 88], 0],
                                1,
                                0
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tbl"),
                            sym("i64"),
                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tbl_ptr"]], 0]
                        ]
                    ],
                    vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("bkt"), sym("i64"), vec![sym("and"), sym("lid"), 262143]],
                            vec![
                                sym("sqp"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), sym("tbl"), 2097152],
                                        vec![sym("shl"), vec![sym("and"), sym("bkt"), 255], 6]
                                    ],
                                    8
                                ]
                            ],
                            vec![sym("hdp"), sym("i64"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("bkt"), 3]]],
                            vec![sym("tries"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("tries"), 4],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("s1"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sqp")], 0]],
                                    vec![sym("cur"), sym("i64"), 0],
                                    vec![sym("steps"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("s1"), 1], 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("set!"),
                                            sym("cur"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("hdp")], 0]
                                        ],
                                        vec![
                                            sym("while"),
                                            vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("<"), sym("steps"), 64]],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("lid")],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("live"),
                                                            sym("i64"),
                                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 88]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("ret"),
                                                        vec![
                                                            sym("if"),
                                                            vec![
                                                                sym("and"),
                                                                vec![sym("!="), sym("live"), 0],
                                                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0], sym("lid")]
                                                            ],
                                                            1,
                                                            0
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("set!"),
                                                sym("cur"),
                                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 160]
                                            ],
                                            vec![sym("set!"), sym("steps"), vec![sym("+"), sym("steps"), 1]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("=="), sym("cur"), 0],
                                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sqp")], 0], sym("s1")]
                                            ],
                                            vec![sym("ret"), 0]
                                        ]
                                    ],
                                    vec![sym("spin-hint")]
                                ],
                                vec![sym("set!"), sym("tries"), vec![sym("+"), sym("tries"), 1]]
                            ]
                        ],
                        vec![sym("ret"), -1]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_tbl_unlink",
            vec![vec![sym("act"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("tbl"),
                        sym("i64"),
                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_tbl_ptr"]], 0]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tbl"), 0], vec![sym("ret")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("lid"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 0], 4294967295]
                        ],
                        vec![sym("bkt"), sym("i64"), vec![sym("and"), sym("lid"), 262143]],
                        vec![
                            sym("lk"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), sym("tbl"), 2097152],
                                vec![sym("shl"), vec![sym("and"), sym("bkt"), 255], 6]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                        vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("cur"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), vec![sym("i64->ptr"), sym("tbl")], sym("bkt"), 8, 0]
                            ],
                            vec![sym("prev"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("cur"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 160]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("cur"), sym("act")],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("sq"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 8]]],
                                        vec![
                                            sym("store-rel"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("lk")],
                                            8,
                                            vec![sym("+"), sym("sq"), 1]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("prev"), 0],
                                            vec![
                                                sym("store-rel"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("tbl"), vec![sym("shl"), sym("bkt"), 3]]],
                                                0,
                                                sym("nxt")
                                            ],
                                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 160, sym("nxt")]
                                        ],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 160, 0],
                                        vec![
                                            sym("store-rel"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), sym("lk")],
                                            8,
                                            vec![sym("+"), sym("sq"), 2]
                                        ],
                                        vec![sym("break")]
                                    ]
                                ],
                                vec![sym("set!"), sym("prev"), sym("cur")],
                                vec![sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ],
                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0]
                ]
            ]
        ]
    ]
}

/// Emit runqueue push and timer-heap bookkeeping.
// local
fn xa_acr_rt_core_timer_heap() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_runq_push_locked",
            vec![vec![sym("w"), sym("i64")], vec![sym("act"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]],
                    vec![sym("ap"), sym("ptr"), vec![sym("i64->ptr"), sym("act")]]
                ],
                vec![sym("store"), sym("i64"), sym("ap"), 56, 0],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("wp"),
                    152,
                    vec![sym("+"), vec![sym("load"), sym("i64"), sym("wp"), 152], 1]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("tl"), sym("i64"), vec![sym("load"), sym("i64"), sym("wp"), 16]]],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("tl"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("wp"), 8, sym("act")],
                            vec![sym("store"), sym("i64"), sym("wp"), 16, sym("act")]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tl")], 56, sym("act")],
                            vec![sym("store"), sym("i64"), sym("wp"), 16, sym("act")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_theap_up",
            vec![
                vec![sym("h"), sym("i64")],
                vec![sym("i"), sym("i64")],
                vec![sym("dl"), sym("i64")],
                vec![sym("act"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("hp"), sym("ptr"), vec![sym("i64->ptr"), sym("h")]],
                    vec![sym("j"), sym("i64"), sym("i")]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("j"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("p"), sym("i64"), vec![sym("shr"), vec![sym("-"), sym("j"), 1], 1]],
                            vec![
                                sym("pdl"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), sym("hp"), vec![sym("shl"), sym("p"), 1], 8, 16]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<="), sym("pdl"), sym("dl")], vec![sym("break")]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("pact"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i64"), sym("hp"), vec![sym("shl"), sym("p"), 1], 8, 24]
                                ]
                            ],
                            vec![sym("storex"), sym("i64"), sym("hp"), vec![sym("shl"), sym("j"), 1], 8, 16, sym("pdl")],
                            vec![sym("storex"), sym("i64"), sym("hp"), vec![sym("shl"), sym("j"), 1], 8, 24, sym("pact")],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("pact")], 136, sym("j")]
                        ],
                        vec![sym("set!"), sym("j"), sym("p")]
                    ]
                ],
                vec![sym("storex"), sym("i64"), sym("hp"), vec![sym("shl"), sym("j"), 1], 8, 16, sym("dl")],
                vec![sym("storex"), sym("i64"), sym("hp"), vec![sym("shl"), sym("j"), 1], 8, 24, sym("act")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 136, sym("j")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_theap_down",
            vec![
                vec![sym("h"), sym("i64")],
                vec![sym("i"), sym("i64")],
                vec![sym("dl"), sym("i64")],
                vec![sym("act"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("hp"), sym("ptr"), vec![sym("i64->ptr"), sym("h")]],
                    vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 0]],
                    vec![sym("j"), sym("i64"), sym("i")]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("c"), sym("i64"), vec![sym("+"), vec![sym("shl"), sym("j"), 1], 1]]],
                        vec![sym("if"), vec![sym(">="), sym("c"), sym("n")], vec![sym("break")]],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("cdl"),
                                    sym("i64"),
                                    vec![sym("loadx"), sym("i64"), sym("hp"), vec![sym("shl"), sym("c"), 1], 8, 16]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), vec![sym("+"), sym("c"), 1], sym("n")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("c2dl"),
                                            sym("i64"),
                                            vec![sym("loadx"), sym("i64"), sym("hp"), vec![sym("shl"), vec![sym("+"), sym("c"), 1], 1], 8, 16]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("c2dl"), sym("cdl")],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("c"), vec![sym("+"), sym("c"), 1]],
                                            vec![sym("set!"), sym("cdl"), sym("c2dl")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("if"), vec![sym(">="), sym("cdl"), sym("dl")], vec![sym("break")]],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("cact"),
                                        sym("i64"),
                                        vec![sym("loadx"), sym("i64"), sym("hp"), vec![sym("shl"), sym("c"), 1], 8, 24]
                                    ]
                                ],
                                vec![sym("storex"), sym("i64"), sym("hp"), vec![sym("shl"), sym("j"), 1], 8, 16, sym("cdl")],
                                vec![sym("storex"), sym("i64"), sym("hp"), vec![sym("shl"), sym("j"), 1], 8, 24, sym("cact")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cact")], 136, sym("j")]
                            ],
                            vec![sym("set!"), sym("j"), sym("c")]
                        ]
                    ]
                ],
                vec![sym("storex"), sym("i64"), sym("hp"), vec![sym("shl"), sym("j"), 1], 8, 16, sym("dl")],
                vec![sym("storex"), sym("i64"), sym("hp"), vec![sym("shl"), sym("j"), 1], 8, 24, sym("act")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 136, sym("j")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_theap_delete",
            vec![vec![sym("h"), sym("i64")], vec![sym("i"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("hp"), sym("ptr"), vec![sym("i64->ptr"), sym("h")]],
                    vec![sym("last"), sym("i64"), vec![sym("-"), vec![sym("load"), sym("i64"), sym("hp"), 0], 1]]
                ],
                vec![sym("store"), sym("i64"), sym("hp"), 0, sym("last")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("i"), sym("last")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ldl"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), sym("hp"), vec![sym("shl"), sym("last"), 1], 8, 16]
                            ],
                            vec![
                                sym("lact"),
                                sym("i64"),
                                vec![sym("loadx"), sym("i64"), sym("hp"), vec![sym("shl"), sym("last"), 1], 8, 24]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("i"), 0],
                                vec![
                                    sym("<"),
                                    sym("ldl"),
                                    vec![
                                        sym("loadx"),
                                        sym("i64"),
                                        sym("hp"),
                                        vec![sym("shl"), vec![sym("shr"), vec![sym("-"), sym("i"), 1], 1], 1],
                                        8,
                                        16
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_acr_theap_up", sym("h"), sym("i"), sym("ldl"), sym("lact")],
                            vec![sym("call-void"), "rt_acr_theap_down", sym("h"), sym("i"), sym("ldl"), sym("lact")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_timer_insert_locked",
            vec![vec![sym("w"), sym("i64")], vec![sym("act"), sym("i64")], vec![sym("dl"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("h"), 0],
                        vec![
                            sym(">="),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 0],
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 8]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ocap"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("h"), 0],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 8]
                                ]
                            ],
                            vec![sym("obytes"), sym("i64"), vec![sym("+"), vec![sym("shl"), sym("ocap"), 4], 16]],
                            vec![
                                sym("nbytes"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("=="), sym("h"), 0], 4096, vec![sym("shl"), sym("obytes"), 1]]
                            ],
                            vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, 34, -1, 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("h"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("m")],
                                    vec![sym("i64->ptr"), sym("h")],
                                    vec![
                                        sym("+"),
                                        vec![sym("shl"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 0], 4],
                                        16
                                    ]
                                ],
                                vec![sym("sys-void"), sym("munmap"), sym("h"), sym("obytes")]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("m")],
                            8,
                            vec![sym("-"), vec![sym("shr"), sym("nbytes"), 4], 1]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24, sym("m")],
                        vec![sym("set!"), sym("h"), sym("m")]
                    ]
                ],
                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 208, 1],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 144, 1],
                vec![
                    sym("let"),
                    vec![vec![sym("n"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 0]]],
                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 0, vec![sym("+"), sym("n"), 1]],
                    vec![sym("call-void"), "rt_acr_theap_up", sym("h"), sym("n"), sym("dl"), sym("act")]
                ],
                vec![sym("ret"), 1]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_timer_update_locked",
            vec![vec![sym("w"), sym("i64")], vec![sym("act"), sym("i64")], vec![sym("dl"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24]],
                    vec![sym("i"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 136]],
                    vec![
                        sym("old"),
                        sym("i64"),
                        vec![
                            sym("loadx"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("h")],
                            vec![sym("shl"), sym("i"), 1],
                            8,
                            16
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("dl"), sym("old")],
                    vec![sym("call-void"), "rt_acr_theap_up", sym("h"), sym("i"), sym("dl"), sym("act")],
                    vec![sym("call-void"), "rt_acr_theap_down", sym("h"), sym("i"), sym("dl"), sym("act")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_timer_remove_locked",
            vec![vec![sym("w"), sym("i64")], vec![sym("act"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 144], 0],
                vec![sym("ret")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 24]],
                    vec![sym("i"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 136]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), sym("h"), 0],
                        vec![sym("u>="), sym("i"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("h")], 0]],
                        vec![
                            sym("!="),
                            vec![
                                sym("loadx"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("h")],
                                vec![sym("shl"), sym("i"), 1],
                                8,
                                24
                            ],
                            sym("act")
                        ]
                    ],
                    vec![sym("progn"), vec![sym("sys-void"), sym("exit_group"), 125], vec![sym("ret")]]
                ],
                vec![sym("call-void"), "rt_acr_theap_delete", sym("h"), sym("i")],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 144, 0],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 136, 0],
                vec![sym("call-void"), "rt_acr_desc_release", sym("act")]
            ]
        ]
    ]
}

/// Emit runqueue accounting and ready-actor selection.
// local
fn xa_acr_rt_core_runqueue_pop() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_runq_dec_locked",
            vec![vec![sym("w"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("l"),
                        sym("i64"),
                        vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 152], sym("n")]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 152, sym("l")],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("l"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("stc"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("stc"), 0],
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("<="),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128064]], 0],
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127936]], 0]
                                    ],
                                    vec![
                                        sym("=="),
                                        vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 130304]], 0],
                                        0
                                    ]
                                ]
                            ],
                            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 160, 1]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_pop_ready",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wp"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]],
                    vec![sym("sim"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 184]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sim"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), sym("wp"), 80]]],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("act"), 0],
                            vec![sym("store"), sym("i64"), sym("wp"), 80, 0],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("act"), vec![sym("load"), sym("i64"), sym("wp"), 8]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("act"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 56]]],
                                        vec![sym("store"), sym("i64"), sym("wp"), 8, sym("nxt")],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("wp"),
                                            152,
                                            vec![sym("-"), vec![sym("load"), sym("i64"), sym("wp"), 152], 1]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), vec![sym("load"), sym("i64"), sym("wp"), 152], 0],
                                            vec![
                                                sym("store-rel"),
                                                sym("i64"),
                                                sym("wp"),
                                                160,
                                                vec![sym("+"), vec![sym("load"), sym("i64"), sym("wp"), 160], 1]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("=="), sym("nxt"), 0], vec![sym("store"), sym("i64"), sym("wp"), 16, 0]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("act"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 56, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 1]
                            ]
                        ],
                        vec![sym("ret"), sym("act")]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("rn"), sym("i64"), vec![sym("load"), sym("i64"), sym("wp"), 80]]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("rn"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("wp"), 80, 0],
                            vec![sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("rn")]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("head"), sym("i64"), vec![sym("load"), sym("i64"), sym("wp"), 8]]],
                    vec![sym("if"), vec![sym("=="), sym("head"), 0], vec![sym("ret"), 0]],
                    vec![
                        sym("let"),
                        vec![vec![sym("qlen"), sym("i64"), 0], vec![sym("cur"), sym("i64"), sym("head")]],
                        vec![
                            sym("while"),
                            vec![sym("!="), sym("cur"), 0],
                            vec![sym("set!"), sym("qlen"), vec![sym("+"), sym("qlen"), 1]],
                            vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 56]]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("pick"), sym("i64"), vec![sym("urem"), vec![sym("call"), "rt_acr_sim_rand"], sym("qlen")]],
                                vec![sym("prev"), sym("i64"), 0]
                            ],
                            vec![sym("set!"), sym("cur"), sym("head")],
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("pick"), 0],
                                vec![sym("set!"), sym("prev"), sym("cur")],
                                vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 56]],
                                vec![sym("set!"), sym("pick"), vec![sym("-"), sym("pick"), 1]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 56]]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("prev"), 0],
                                    vec![sym("store"), sym("i64"), sym("wp"), 8, sym("nxt")],
                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 56, sym("nxt")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("wp"),
                                    152,
                                    vec![sym("-"), vec![sym("load"), sym("i64"), sym("wp"), 152], 1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("wp"), 152], 0],
                                    vec![
                                        sym("store-rel"),
                                        sym("i64"),
                                        sym("wp"),
                                        160,
                                        vec![sym("+"), vec![sym("load"), sym("i64"), sym("wp"), 160], 1]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("load"), sym("i64"), sym("wp"), 16], sym("cur")],
                                    vec![sym("store"), sym("i64"), sym("wp"), 16, sym("prev")]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 56, 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16, 1],
                                vec![sym("ret"), sym("cur")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit idle peer wakeups and runnext probes.
// local
fn xa_acr_rt_core_peer_wake() -> Val {
    vec![vec![sym("routine"), "rt_acr_wake_sleeping_peer", vec![vec![sym("skip_w"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_steal_enabled"]], 0], 0], vec![sym("ret")]], vec![sym("let"), vec![vec![sym("cl_q"), sym("i64"), 0], vec![sym("stc_q"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("skip_w")], 48]]], xa_acr_cl_len_set_form(sym("skip_w"), sym("cl_q")), vec![sym("let"), vec![vec![sym("ql"), sym("i64"), vec![sym("+"), vec![sym("+"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("skip_w")], 152], sym("cl_q")], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("stc_q"), 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc_q"), 130304]], 0], 0]], 1, 0]]]], vec![sym("if"), vec![sym("<="), sym("ql"), 0], vec![sym("ret")]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("ql"), 2], vec![sym("or"), vec![sym("<"), sym("ql"), 256], vec![sym("!="), vec![sym("and"), sym("ql"), 255], 0]]], vec![sym("progn"), vec![sym("fence")], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], vec![sym("ret")]]]]]], vec![sym("tailcall"), "rt_acr_signal_sleeping_peer", sym("skip_w")]], vec![sym("routine"), "rt_acr_wake_sleeping_peer_io", vec![vec![sym("w"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_steal_enabled"]], 0], 0], vec![sym("ret")]], vec![sym("let"), vec![vec![sym("cl_q"), sym("i64"), 0]], xa_acr_cl_len_set_form(sym("w"), sym("cl_q")), vec![sym("let"), vec![vec![sym("ql"), sym("i64"), vec![sym("+"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 152], sym("cl_q")]]], vec![sym("if"), vec![sym("<="), sym("ql"), 0], vec![sym("ret")]], vec![sym("fence")], vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_nappers"]], 0], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_idle_sleepers"]], 0], 0]], vec![sym("tailcall"), "rt_acr_signal_sleeping_peer", sym("w")]], vec![sym("if"), vec![sym("<="), sym("ql"), 1], vec![sym("ret")]], vec![sym("let"), vec![vec![sym("ep"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 160]], vec![sym("slot"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48], 124120]]], vec![sym("if"), vec![sym("!="), sym("ep"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0]], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("slot")], 0, sym("ep")], vec![sym("ret")]]]], vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("ql"), 2], vec![sym("and"), vec![sym(">="), sym("ql"), 256], vec![sym("=="), vec![sym("and"), sym("ql"), 255], 0]]], vec![sym("tailcall"), "rt_acr_signal_sleeping_peer", sym("w")]]]]], vec![sym("routine"), "rt_acr_peer_runnext_locked", vec![vec![sym("w"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("nw"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]], vec![sym("warr"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]], 0]], vec![sym("k"), sym("i64"), 0]], vec![sym("if"), vec![sym("or"), vec![sym("<="), sym("nw"), 1], vec![sym("=="), sym("warr"), 0]], vec![sym("ret"), 0]], vec![sym("fence")], vec![sym("while"), vec![sym("<"), sym("k"), sym("nw")], vec![sym("let*"), vec![vec![sym("peer"), sym("i64"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("k"), 192]]], vec![sym("stc"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 48]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("peer"), sym("w")], vec![sym("or"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 80], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("peer")], 152], 0], vec![sym("and"), vec![sym("!="), sym("stc"), 0], vec![sym("or"), vec![sym("<"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 127936]], 0], vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 128000]], 0]], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 130304]], 0], 0]]]]], vec![sym("ret"), 1]]], vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]], vec![sym("ret"), 0]]], vec![sym("routine"), "rt_acr_rn_tag", vec![vec![sym("w"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("ret"), vec![sym("or"), vec![sym("shl"), vec![sym("+"), vec![sym("shl"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 144], 7], vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 120]], 1], 1]]]]
}

/// Emit the cross-worker stealing path (lock-free Chase-Lev steal first, then overflow FIFO & runnext rescue).
// local
fn xa_acr_rt_core_steal() -> Val {
    vec![vec![sym("routine"), "rt_acr_try_steal", vec![vec![sym("w"), sym("i64")], vec![sym("full"), sym("i64")]], sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_steal_enabled"]], 0], 0], vec![sym("ret"), 0]], vec![sym("let"), vec![vec![sym("nw_s"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]]], vec![sym("if"), vec![sym("<="), sym("nw_s"), 1], vec![sym("ret"), 0]], vec![sym("let*"), vec![vec![sym("wid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72]], vec![sym("warr_s"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]], 0]], vec![sym("stc"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48]], vec![sym("bounded"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("full"), 0], vec![sym(">"), sym("nw_s"), 17]], 1, 0]], vec![sym("max_k"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("bounded"), 0], 16, vec![sym("-"), sym("nw_s"), 1]]], vec![sym("cur_c"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("bounded"), 0], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 123008]], 0], 0]], vec![sym("vid"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("bounded"), 0], vec![sym(">"), sym("cur_c"), 0], vec![sym("<="), sym("cur_c"), sym("nw_s")]], vec![sym("-"), sym("cur_c"), 1], vec![sym("+"), sym("wid"), 1]]], vec![sym("seen"), sym("i64"), 0], vec![sym("k"), sym("i64"), 0]], vec![sym("if"), vec![sym("=="), sym("warr_s"), 0], vec![sym("ret"), 0]], vec![sym("if"), vec![sym(">="), sym("vid"), sym("nw_s")], vec![sym("set!"), sym("vid"), 0]], vec![sym("if"), vec![sym("!="), sym("bounded"), 0], vec![sym("let"), vec![vec![sym("nc"), sym("i64"), vec![sym("+"), sym("vid"), 16]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("stc"), 123008]], 0, vec![sym("+"), vec![sym("if"), vec![sym(">="), sym("nc"), sym("nw_s")], vec![sym("-"), sym("nc"), sym("nw_s")], sym("nc")], 1]]]], vec![sym("while"), vec![sym("<"), sym("k"), sym("max_k")], vec![sym("if"), vec![sym(">="), sym("vid"), sym("nw_s")], vec![sym("set!"), sym("vid"), 0]], vec![sym("if"), vec![sym("=="), sym("vid"), sym("wid")], vec![sym("progn"), vec![sym("set!"), sym("vid"), vec![sym("+"), sym("vid"), 1]], vec![sym("if"), vec![sym(">="), sym("vid"), sym("nw_s")], vec![sym("set!"), sym("vid"), 0]]]], vec![sym("let*"), vec![vec![sym("victim"), sym("i64"), vec![sym("+"), sym("warr_s"), vec![sym("*"), sym("vid"), 192]]], vec![sym("v_stc"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 48]], vec![sym("v_cl0"), sym("i64"), vec![sym("if"), vec![sym("!="), sym("v_stc"), 0], vec![sym("-"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("v_stc"), 128000]], 0], vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("v_stc"), 127936]], 0]], 0]], vec![sym("v_cl"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("v_cl0"), 0], sym("v_cl0"), 0]], vec![sym("v_inb"), sym("i64"), vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("v_stc"), 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("v_stc"), 130304]], 0], 0]], 1, 0]], vec![sym("vlen"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("v_cl"), sym("v_inb")], vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 152]]], vec![sym("vrn_h"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("vlen"), 0], 0, vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 80]]], vec![sym("snap"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("stc"), 114688], vec![sym("shl"), vec![sym("and"), sym("vid"), 255], 4]]], vec![sym("go"), sym("i64"), vec![sym("if"), vec![sym(">="), sym("vlen"), 256], 1, 0]]], vec![sym("if"), vec![sym(">"), sym("vlen"), 0], vec![sym("set!"), sym("seen"), vec![sym("or"), sym("seen"), 1]]], vec![sym("if"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 176], 0], vec![sym("set!"), sym("seen"), vec![sym("or"), sym("seen"), 2]]], vec![sym("if"), vec![sym("and"), vec![sym("or"), vec![sym(">"), sym("vlen"), 0], vec![sym("!="), sym("vrn_h"), 0]], vec![sym("=="), sym("go"), 0]], vec![sym("let"), vec![vec![sym("tag"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("vlen"), 0], vec![sym("shl"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 160], 1], vec![sym("call"), "rt_acr_rn_tag", sym("victim")]]]], vec![sym("if"), vec![sym("!="), sym("tag"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 0]], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 0, sym("tag")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 8, 0], vec![sym("if"), vec![sym("!="), sym("vrn_h"), 0], vec![sym("set!"), sym("seen"), vec![sym("or"), sym("seen"), 2]]]], vec![sym("let"), vec![vec![sym("now"), sym("i64"), vec![sym("call"), "rt_acr_clock_now", sym("stc")]], vec![sym("t0"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 8]]], vec![sym("set!"), sym("seen"), vec![sym("or"), sym("seen"), 1]], vec![sym("if"), vec![sym("=="), sym("t0"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 8, vec![sym("if"), vec![sym("=="), sym("now"), 0], 1, sym("now")]], vec![sym("if"), vec![sym("or"), vec![sym("<"), sym("now"), sym("t0")], vec![sym(">="), vec![sym("-"), sym("now"), sym("t0")], 200000]], vec![sym("set!"), sym("go"), 1]]]]]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("go"), 0], vec![sym(">"), sym("v_cl"), 0], vec![sym("!="), sym("v_stc"), 0]], xa_acr_cl_steal_victim_form(
        sym("w"),
        sym("wid"),
        sym("victim"),
        sym("v_stc"),
        sym("v_cl"),
        sym("snap")
    )], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("go"), 0], vec![sym("!="), sym("v_inb"), 0], vec![sym("!="), sym("v_stc"), 0]], vec![sym("let"), vec![vec![sym("isa"), sym("i64"), vec![sym("call"), "rt_acr_inbox_steal", sym("w"), sym("wid"), sym("victim"), sym("v_stc"), sym("snap")]]], vec![sym("if"), vec![sym("!="), sym("isa"), 0], vec![sym("ret"), sym("isa")]]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("go"), 0], vec![sym("or"), vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 8], 0], vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 80], 0]], vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 0], 0]], vec![sym("let-mv"), vec![vec![sym("old_lk"), sym("i64")], vec![sym("got_lk"), sym("b1")]], vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 0, 0, 1], vec![sym("if"), sym("got_lk"), vec![sym("let*"), vec![vec![sym("cur"), sym("i64"), 0], vec![sym("prev"), sym("i64"), 0], vec![sym("want"), sym("i64"), vec![sym("shr"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 152], 1]], vec![sym("lim"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("want"), 1], 1, vec![sym("if"), vec![sym(">"), sym("want"), 32], 32, sym("want")]]], vec![sym("got"), sym("i64"), 0], vec![sym("scanned"), sym("i64"), 0], vec![sym("first"), sym("i64"), 0], vec![sym("last"), sym("i64"), 0]], vec![sym("set!"), sym("cur"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 8]], vec![sym("while"), vec![sym("and"), vec![sym("!="), sym("cur"), 0], vec![sym("<"), sym("got"), sym("lim")], vec![sym("<"), sym("scanned"), 64]], vec![sym("let"), vec![vec![sym("vnxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 56]]], vec![sym("set!"), sym("scanned"), vec![sym("+"), sym("scanned"), 1]], vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 16], 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 144], 0]], vec![sym("progn"), vec![sym("if"), vec![sym("=="), sym("prev"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 8, sym("vnxt")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("prev")], 56, sym("vnxt")]], vec![sym("if"), vec![sym("=="), sym("vnxt"), 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 16, sym("prev")]], vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("wid")], vec![sym("if"), vec![sym("=="), sym("first"), 0], vec![sym("set!"), sym("first"), sym("cur")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("last")], 56, sym("cur")]], vec![sym("set!"), sym("last"), sym("cur")], vec![sym("set!"), sym("got"), vec![sym("+"), sym("got"), 1]]], vec![sym("set!"), sym("prev"), sym("cur")]], vec![sym("set!"), sym("cur"), sym("vnxt")]]], vec![sym("if"), vec![sym(">"), sym("got"), 0], vec![sym("progn"), vec![sym("call-void"), "rt_acr_runq_dec_locked", sym("victim"), sym("got")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 56, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 56], sym("got")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("last")], 56, 0], vec![sym("call-void"), "rt_spin_unlock", sym("victim")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 8, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("first")], 16, 1], vec![sym("let"), vec![vec![sym("rest"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("first")], 56]], vec![sym("ldp"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48], 127576]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("first")], 56, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0], sym("got")]], vec![sym("if"), vec![sym("!="), sym("rest"), 0], vec![sym("progn"), vec![sym("while"), vec![sym("!="), sym("rest"), 0], vec![sym("let"), vec![vec![sym("rn"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("rest")], 56]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rest")], 56, 0], xa_acr_cl_push_pub_form(sym("w"), sym("rest"), None), vec![sym("set!"), sym("rest"), sym("rn")]]], vec![sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]]]], vec![sym("ret"), sym("first")]], vec![sym("let"), vec![vec![sym("vrn"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 80]]], vec![sym("if"), vec![sym("and"), vec![sym("!="), sym("vrn"), 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vrn")], 16], 0], vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("vrn")], 144], 0], vec![sym("=="), vec![sym("call"), "rt_acr_rn_tag", sym("victim")], vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 0]]], vec![sym("let-mv"), vec![vec![sym("_old_rn"), sym("i64")], vec![sym("rn_ok"), sym("b1")]], vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 80, sym("vrn"), 0], vec![sym("if"), sym("rn_ok"), vec![sym("progn"), vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("vrn")], 8, sym("wid")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("vrn")], 56, 0], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("vrn")], 16, 1], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 56, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("victim")], 56], 1]], vec![sym("call-void"), "rt_spin_unlock", sym("victim")], vec![sym("let"), vec![vec![sym("ldp"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48], 127576]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0, vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ldp")], 0], 1]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("snap")], 8, 0], vec![sym("ret"), sym("vrn")]], vec![sym("call-void"), "rt_spin_unlock", sym("victim")]]], vec![sym("call-void"), "rt_spin_unlock", sym("victim")]]]]]]]]], vec![sym("set!"), sym("vid"), vec![sym("+"), sym("vid"), 1]], vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 168, sym("seen")], vec![sym("ret"), 0]]]]]
}

/// Emit worker wake claims and local I/O notification.
// local
fn xa_acr_rt_core_io_wake() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_claim_worker_wake_ex",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("wp"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]],
                    vec![sym("sf"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("wp"), 176]]
                ],
                vec![sym("if"), vec![sym("=="), sym("sf"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("sf"), 1],
                    vec![
                        sym("let-mv"),
                        vec![vec![sym("_old"), sym("i64")], vec![sym("claimed"), sym("b1")]],
                        vec![sym("cas"), sym("i64"), sym("wp"), 176, 1, 0],
                        vec![
                            sym("if"),
                            sym("claimed"),
                            vec![sym("progn"), vec![sym("xadd"), sym("i64"), sym("wp"), 32, 1], vec![sym("ret"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("impl"),
                    vec![sym("acr-no-reactor"), vec![sym("progn")]],
                    vec![
                        sym("portable"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("sf"), 2],
                            vec![
                                sym("let-mv"),
                                vec![vec![sym("_old2"), sym("i64")], vec![sym("claimed2"), sym("b1")]],
                                vec![sym("cas"), sym("i64"), sym("wp"), 176, 2, 0],
                                vec![
                                    sym("if"),
                                    sym("claimed2"),
                                    vec![sym("progn"), vec![sym("xadd"), sym("i64"), sym("wp"), 32, 1], vec![sym("ret"), 2]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            vec![sym("ret"), 0]
        ],
        vec![
            sym("routine"),
            "rt_acr_claim_worker_wake",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("k"), sym("i64"), vec![sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]],
                vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("k"), 0], 1, 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_shard_has_waiters",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("shs"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("shs"), 0], vec![sym("ret"), 0]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72]],
                        vec![
                            sym("nsh"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("wid"), 0], vec![sym(">="), sym("wid"), sym("nsh")]],
                        vec![sym("ret"), 0]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sh"), sym("i64"), vec![sym("+"), sym("shs"), vec![sym("shl"), sym("wid"), 7]]]],
                        vec![
                            sym("if"),
                            vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 32], 0],
                            vec![sym("ret"), 1]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 48], 0],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 0, 1], 0],
                            vec![sym("call-void"), "rt_spin_lock", sym("sh")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("r"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 48]],
                                vec![
                                    sym("act"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("!="), sym("r"), 0],
                                            vec![
                                                sym("or"),
                                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 232], 0],
                                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 392], 0],
                                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("r")], 216], 0]
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("sh")], 0, 0],
                            vec![sym("ret"), sym("act")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_reactor_kick_worker",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("shs"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_wshards"]],
                            0
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("shs"), 0], vec![sym("ret")]],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("wid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72]],
                        vec![
                            sym("nsh"),
                            sym("i64"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_reactor_nwshards"]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("or"), vec![sym("<"), sym("wid"), 0], vec![sym(">="), sym("wid"), sym("nsh")]],
                        vec![sym("ret")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("evfd"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("shs"), vec![sym("shl"), sym("wid"), 7]]],
                                    16
                                ]
                            ],
                            vec![sym("one"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("evfd"), 0],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("one")], 0, 1],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("rc"), sym("i64"), vec![sym("sys"), sym("write"), sym("evfd"), sym("one"), 8]]],
                                    vec![
                                        sym("while"),
                                        vec![sym("=="), sym("rc"), -4],
                                        vec![sym("set!"), sym("rc"), vec![sym("sys"), sym("write"), sym("evfd"), sym("one"), 8]]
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
            "rt_acr_signal_worker",
            vec![vec![sym("w"), sym("i64")], vec![sym("kind"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("kind"), 1],
                vec![sym("sys-void"), sym("futex"), vec![sym("+"), sym("w"), 32], 129, 1, 0, 0, 0],
                vec![
                    sym("impl"),
                    vec![sym("acr-no-reactor"), vec![sym("progn")]],
                    vec![
                        sym("portable"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("kind"), 2],
                            vec![sym("call-void"), "rt_acr_reactor_kick_worker", sym("w")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_wake_local_io",
            vec![
                vec![sym("w"), sym("i64")],
                vec![sym("wid"), sym("i64")],
                vec![sym("act"), sym("i64")],
                vec![sym("waiter"), sym("i64")],
                vec![sym("take"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_spin_lock", sym("w")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8], sym("wid")],
                    vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16], 5]
                ],
                vec![sym("progn"), vec![sym("call-void"), "rt_spin_unlock", sym("w")], vec![sym("ret"), 0]]
            ],
            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("waiter")], 56, 1],
            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 1],
            vec![
                sym("store"),
                sym("i64"),
                vec![sym("i64->ptr"), sym("act")],
                16,
                vec![sym("if"), vec![sym("!="), sym("take"), 0], 1, 0]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("take"), 0],
                vec![sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")]
            ],
            vec![sym("call-void"), "rt_spin_unlock", sym("w")],
            vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("take"), 0], 2, 1]]
        ]
    ]
}

/// Emit batched I/O wakeup and handoff bookkeeping.
// local
fn xa_acr_rt_core_io_wake_batch() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_wake_batch_on_worker",
            vec![
                vec![sym("w"), sym("i64")],
                vec![sym("wlist"), sym("i64")],
                vec![sym("take_first"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("warr"),
                        sym("i64"),
                        vec![
                            sym("load-acq"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_workers_ptr"]],
                            0
                        ]
                    ],
                    vec![sym("wid"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 72]],
                    vec![
                        sym("self_act"),
                        sym("i64"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("+"), vec![sym("tc-load"), sym("base")], 122888]],
                            0
                        ]
                    ],
                    vec![sym("first_act"), sym("i64"), 0],
                    vec![sym("pushed_w"), sym("i64"), 0],
                    vec![sym("cur"), sym("i64"), sym("wlist")],
                    vec![sym("rest_head"), sym("i64"), 0],
                    vec![sym("rest_tail"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 1], 0],
                    vec![sym("call-void"), "rt_spin_lock", sym("w")]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("bh"), sym("i64"), 0], vec![sym("bt"), sym("i64"), 0], vec![sym("bc"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("!="), sym("cur"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                                vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 40]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("!="), sym("act"), 0], vec![sym("=="), sym("act"), sym("self_act")]],
                                vec![
                                    sym("progn"),
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216, 1],
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 56, 1]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("!="), sym("act"), 0],
                                        vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8], sym("wid")],
                                        vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16], 5]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("take"),
                                                sym("i64"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("and"), vec![sym("=="), sym("first_act"), 0], vec![sym("!="), sym("take_first"), 0]],
                                                    1,
                                                    0
                                                ]
                                            ]
                                        ],
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 56, 1],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 1],
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, sym("take")],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("take"), 0],
                                            vec![sym("set!"), sym("first_act"), sym("act")],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 56, 0],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("bt"), 0],
                                                    vec![sym("set!"), sym("bh"), sym("act")],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bt")], 56, sym("act")]
                                                ],
                                                vec![sym("set!"), sym("bt"), sym("act")],
                                                vec![sym("set!"), sym("bc"), vec![sym("+"), sym("bc"), 1]]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, 0],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("rest_tail"), 0],
                                            vec![sym("set!"), sym("rest_head"), sym("cur")],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("rest_tail")], 0, sym("cur")]
                                        ],
                                        vec![sym("set!"), sym("rest_tail"), sym("cur")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("bc"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("wp"), sym("ptr"), vec![sym("i64->ptr"), sym("w")]],
                                vec![sym("tl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 16]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("wp"),
                                152,
                                vec![sym("+"), vec![sym("load"), sym("i64"), sym("wp"), 152], sym("bc")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("tl"), 0],
                                vec![sym("store"), sym("i64"), sym("wp"), 8, sym("bh")],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("tl")], 56, sym("bh")]
                            ],
                            vec![sym("store"), sym("i64"), sym("wp"), 16, sym("bt")],
                            vec![sym("set!"), sym("pushed_w"), 1]
                        ]
                    ]
                ],
                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 0, 0],
                vec![sym("set!"), sym("cur"), sym("rest_head")],
                vec![
                    sym("while"),
                    vec![sym("!="), sym("cur"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("nxt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0]],
                            vec![sym("act"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 40]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("act"), 0],
                                vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8], sym("wid")]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("local"),
                                        sym("i64"),
                                        vec![
                                            sym("call"),
                                            "rt_acr_wake_local_io",
                                            sym("w"),
                                            sym("wid"),
                                            sym("act"),
                                            sym("cur"),
                                            vec![sym("if"), vec![sym("=="), sym("first_act"), 0], sym("take_first"), 0]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("local"), 0],
                                    vec![
                                        sym("progn"),
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("local"), 2],
                                            vec![sym("set!"), sym("first_act"), sym("act")],
                                            vec![sym("set!"), sym("pushed_w"), 1]
                                        ],
                                        vec![sym("set!"), sym("cur"), sym("nxt")],
                                        vec![sym("continue")]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("act"), 0],
                            vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 208, 1]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 0, 0],
                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 56, 1],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("act"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("mlk"), sym("i64"), vec![sym("+"), sym("act"), 64]]],
                                vec![sym("call-void"), "rt_spin_lock", sym("mlk")],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 216, 1],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("widx"),
                                            sym("i64"),
                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("widx"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                            vec![sym("sys-void"), sym("futex"), vec![sym("+"), sym("act"), 216], 129, 1, 0, 0, 0]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![sym("ow"), sym("i64"), 0],
                                                vec![sym("taken"), sym("i64"), 0],
                                                vec![sym("need_wake"), sym("i64"), 0],
                                                vec![sym("wake_peer"), sym("i64"), 0]
                                            ],
                                            vec![
                                                sym("while"),
                                                vec![sym("=="), 1, 1],
                                                vec![sym("set!"), sym("ow"), vec![sym("+"), sym("warr"), vec![sym("*"), sym("widx"), 192]]],
                                                vec![sym("call-void"), "rt_spin_lock", sym("ow")],
                                                vec![
                                                    sym("let"),
                                                    vec![
                                                        vec![
                                                            sym("widx2"),
                                                            sym("i64"),
                                                            vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("widx2"), sym("widx")],
                                                        vec![
                                                            sym("progn"),
                                                            vec![
                                                                sym("if"),
                                                                vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16], 5],
                                                                vec![
                                                                    sym("progn"),
                                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 128, 0],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![
                                                                            sym("and"),
                                                                            vec![sym("!="), sym("ow"), sym("w")],
                                                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 144], 0]
                                                                        ],
                                                                        vec![
                                                                            sym("progn"),
                                                                            vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 8, sym("wid")],
                                                                            vec![
                                                                                sym("store"),
                                                                                sym("i64"),
                                                                                vec![sym("i64->ptr"), sym("ow")],
                                                                                56,
                                                                                vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ow")], 56], 1]
                                                                            ],
                                                                            vec![sym("call-void"), "rt_spin_unlock", sym("ow")],
                                                                            vec![sym("set!"), sym("ow"), sym("w")],
                                                                            vec![sym("call-void"), "rt_spin_lock", sym("ow")],
                                                                            vec![
                                                                                sym("store"),
                                                                                sym("i64"),
                                                                                vec![sym("i64->ptr"), sym("w")],
                                                                                56,
                                                                                vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 56], 1]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    vec![
                                                                        sym("if"),
                                                                        vec![
                                                                            sym("and"),
                                                                            vec![sym("=="), sym("ow"), sym("w")],
                                                                            vec![sym("!="), sym("take_first"), 0],
                                                                            vec![sym("=="), sym("first_act"), 0]
                                                                        ],
                                                                        vec![
                                                                            sym("progn"),
                                                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 1],
                                                                            vec![sym("set!"), sym("first_act"), sym("act")],
                                                                            vec![sym("set!"), sym("taken"), 1]
                                                                        ],
                                                                        vec![
                                                                            sym("progn"),
                                                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("act")], 16, 0],
                                                                            vec![sym("call-void"), "rt_acr_runq_push_locked", sym("ow"), sym("act")],
                                                                            vec![
                                                                                sym("if"),
                                                                                vec![sym("=="), sym("ow"), sym("w")],
                                                                                vec![sym("set!"), sym("pushed_w"), 1],
                                                                                vec![
                                                                                    sym("progn"),
                                                                                    vec![sym("set!"), sym("wake_peer"), 1],
                                                                                    vec![sym("set!"), sym("need_wake"), vec![sym("call"), "rt_acr_claim_worker_wake_ex", sym("ow")]],
                                                                                    vec![
                                                                                        sym("if"),
                                                                                        vec![
                                                                                            sym("and"),
                                                                                            vec![sym("!="), sym("need_wake"), 0],
                                                                                            vec![
                                                                                                sym("=="),
                                                                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ow")], 8],
                                                                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ow")], 16]
                                                                                            ]
                                                                                        ],
                                                                                        vec![sym("set!"), sym("wake_peer"), 0]
                                                                                    ]
                                                                                ]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            vec![sym("call-void"), "rt_spin_unlock", sym("ow")],
                                                            vec![sym("break")]
                                                        ],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("call-void"), "rt_spin_unlock", sym("ow")],
                                                            vec![sym("set!"), sym("widx"), sym("widx2")],
                                                            vec![sym("if"), vec![sym("<"), sym("widx"), 0], vec![sym("break")]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            vec![sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("need_wake"), 0],
                                                vec![sym("call-void"), "rt_acr_signal_worker", sym("ow"), sym("need_wake")]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("wake_peer"), 0],
                                                vec![sym("call-void"), "rt_acr_wake_sleeping_peer", sym("ow")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("act"), 0],
                            vec![sym("call-void"), "rt_acr_desc_release", sym("act")]
                        ],
                        vec![sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("pushed_w"), 0],
                    vec![sym("call-void"), "rt_acr_wake_sleeping_peer_io", sym("w")]
                ],
                vec![sym("ret"), sym("first_act")]
            ]
        ]
    ]
}

/// Emit pooled 4 KiB (16 KiB AArch64) closure-capture block allocation and bounded release.
// local
fn xa_acr_rt_core_cap_pool() -> Val {
    vec![vec![sym("routine"), "rt_acr_cap_pgz", None, sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("ret"), vec![sym("if"), vec![sym("=="), vec![sym("arch-id")], 1], 16384, 4096]]], vec![sym("routine"), "rt_acr_cap_alloc", None, sym("->"), vec![sym("i64")], vec![sym("attrs"), sym("noguard")], vec![sym("let"), vec![vec![sym("mslot"), sym("i64"), vec![sym("call"), "rt_acr_mag_slot", 127520]]], vec![sym("if"), vec![sym("!="), sym("mslot"), 0], vec![sym("let"), vec![vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]]], vec![sym("if"), vec![sym("!="), sym("hd"), 0], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], 1]], vec![sym("ret"), sym("hd")]]]]]], vec![sym("let"), vec![vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_cap_lock"]], vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_cap_free"]], vec![sym("cp"), sym("i64"), vec![sym("sym-addr"), "acr_cap_cnt"]]], vec![sym("call-void"), "rt_spin_lock", sym("lk")], vec![sym("let"), vec![vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]]], vec![sym("if"), vec![sym("!="), sym("hd"), 0], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0], 1]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_act"]], 0, 1], vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret"), sym("hd")]]]], vec![sym("call-void"), "rt_spin_unlock", sym("lk")]], vec![sym("let*"), vec![vec![sym("pgz"), sym("i64"), vec![sym("call"), "rt_acr_cap_pgz"]], vec![sym("m"), sym("i64"), vec![sym("sys"), sym("mmap"), 0, sym("pgz"), 3, 34, -1, 0]]], vec![sym("if"), vec![sym("or"), vec![sym("<="), sym("m"), 0], vec![sym("u>"), sym("m"), -4096]], vec![sym("ret"), 0]], vec![sym("ret"), sym("m")]]], vec![sym("routine"), "rt_acr_cap_release", vec![vec![sym("base"), sym("i64")], vec![sym("sz"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("or"), vec![sym("=="), sym("base"), 0], vec![sym("<="), sym("sz"), 0]], vec![sym("ret")]], vec![sym("let"), vec![vec![sym("pgz"), sym("i64"), vec![sym("call"), "rt_acr_cap_pgz"]], vec![sym("pcap"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0]]], vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("sz"), sym("pgz")], vec![sym(">"), sym("pcap"), 0]], vec![sym("progn"), vec![sym("let"), vec![vec![sym("mslot"), sym("i64"), vec![sym("call"), "rt_acr_mag_slot", 127520]], vec![sym("wcap"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("pcap"), 16], sym("pcap"), 16]]], vec![sym("if"), vec![sym("!="), sym("mslot"), 0], vec![sym("let"), vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8]]], vec![sym("if"), vec![sym("<"), sym("cnt"), sym("wcap")], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("base")], 0, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0, sym("base")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8, vec![sym("+"), sym("cnt"), 1]], vec![sym("if"), vec![sym("=="), sym("cnt"), 4], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_act"]], 0, 1]], vec![sym("ret")]]]]]], vec![sym("let*"), vec![vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_cap_lock"]], vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_cap_free"]], vec![sym("cp"), sym("i64"), vec![sym("sym-addr"), "acr_cap_cnt"]], vec![sym("nw_c"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_nworkers"]], 0]], vec![sym("gmax"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("nw_c"), 16], vec![sym("shl"), sym("nw_c"), 4], 256]], vec![sym("gcap"), sym("i64"), vec![sym("if"), vec![sym("<"), sym("pcap"), 16], sym("pcap"), sym("gmax")]]], vec![sym("call-void"), "rt_spin_lock", sym("lk")], vec![sym("let"), vec![vec![sym("gcnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0]]], vec![sym("if"), vec![sym("<"), sym("gcnt"), sym("gcap")], vec![sym("progn"), vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("base")], 0, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, sym("base")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0, vec![sym("+"), sym("gcnt"), 1]], vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_act"]], 0, 1], vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("ret")]]]], vec![sym("call-void"), "rt_spin_unlock", sym("lk")]]]]], vec![sym("sys-void"), sym("munmap"), sym("base"), sym("sz")], vec![sym("ret")]], vec![sym("routine"), "rt_acr_cap_reclaim_idle", vec![vec![sym("w"), sym("i64")], vec![sym("wseq_s"), sym("i64")], vec![sym("dl"), sym("i64")]], sym("->"), None, vec![sym("attrs"), sym("noguard")], vec![sym("let*"), vec![vec![sym("pcap"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_pool_cap"]], 0]], vec![sym("keep"), sym("i64"), vec![sym("if"), vec![sym("<="), sym("pcap"), 16], 0, 4]], vec![sym("pgz"), sym("i64"), vec![sym("call"), "rt_acr_cap_pgz"]], vec![sym("epfd"), sym("i64"), -1], vec![sym("mslot"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 48], 127520]]], xa_acr_rt_core_idle_epfd(), vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("keep"), 0], vec![sym("<="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], sym("keep")], vec![sym("<="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_cap_cnt"]], 0], sym("keep")]], vec![sym("ret")]], vec![sym("if"), vec![sym("and"), vec![sym(">"), sym("keep"), 0], vec![sym("=="), vec![sym("call"), "rt_acr_cap_trim_ready"], 0]], vec![sym("ret")]], vec![sym("while"), vec![sym("and"), vec![sym(">"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], sym("keep")], vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0], 0], vec![sym("=="), vec![sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], vec![sym("let*"), vec![vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]], vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0, sym("nx")], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8, vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], 1]], vec![sym("sys-void"), sym("munmap"), sym("hd"), sym("pgz")]]], vec![sym("let"), vec![vec![sym("cp"), sym("i64"), vec![sym("sym-addr"), "acr_cap_cnt"]], vec![sym("fp"), sym("i64"), vec![sym("sym-addr"), "acr_cap_free"]], vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_cap_lock"]]], vec![sym("while"), vec![sym("and"), vec![sym(">"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0], sym("keep")], vec![sym("=="), vec![sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], vec![sym("let"), vec![vec![sym("batch"), sym("i64"), 0]], vec![sym("call-void"), "rt_spin_lock", sym("lk")], vec![sym("let"), vec![vec![sym("gcnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0]]], vec![sym("if"), vec![sym("and"), vec![sym("=="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("w")], 32], sym("wseq_s")], vec![sym(">"), sym("gcnt"), sym("keep")]], vec![sym("let"), vec![vec![sym("want"), sym("i64"), vec![sym("-"), sym("gcnt"), sym("keep")]], vec![sym("n"), sym("i64"), 0]], vec![sym("if"), vec![sym(">"), sym("want"), 16], vec![sym("set!"), sym("want"), 16]], vec![sym("while"), vec![sym("<"), sym("n"), sym("want")], vec![sym("let"), vec![vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]]], vec![sym("if"), vec![sym("=="), sym("hd"), 0], vec![sym("break")]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, sym("batch")], vec![sym("set!"), sym("batch"), sym("hd")], vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]]], vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0, vec![sym("-"), sym("gcnt"), sym("n")]]]]], vec![sym("call-void"), "rt_spin_unlock", sym("lk")], vec![sym("if"), vec![sym("=="), sym("batch"), 0], vec![sym("break")]], vec![sym("while"), vec![sym("!="), sym("batch"), 0], vec![sym("let"), vec![vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("batch")], 0]]], vec![sym("sys-void"), sym("munmap"), sym("batch"), sym("pgz")], vec![sym("set!"), sym("batch"), sym("nx")]]]]]], vec![sym("ret")]]]]
}

/// Emit zero-mmap small closure-capture copying with fallback to rt_w2p_copy_capture.
// local
fn xa_acr_rt_core_cap_copy() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_cap_copy_one_small",
            vec![
                vec![sym("vw"), sym("i64")],
                vec![sym("ns"), sym("i64")],
                vec![sym("hp"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("ob"), sym("i64")],
                vec![sym("tab"), sym("i64")],
                vec![sym("cnt_slot"), sym("i64")],
                vec![sym("bump_slot"), sym("i64")],
                vec![sym("end_lim"), sym("i64")],
                vec![sym("dst_tc"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("tg"), sym("i64"), vec![sym("and"), sym("vw"), 7]]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("tg"), 0], vec![sym("=="), sym("vw"), 7]],
                    vec![sym("ret"), sym("vw")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("vw"), sym("tg")]],
                        vec![
                            sym("in_src"),
                            sym("b1"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("ns"), 0],
                                    vec![sym("u>="), sym("obj"), sym("ns")],
                                    vec![sym("u<"), sym("obj"), sym("hp")]
                                ],
                                vec![
                                    sym("and"),
                                    vec![sym("!="), sym("os"), 0],
                                    vec![sym("u>="), sym("obj"), sym("os")],
                                    vec![sym("u<"), sym("obj"), sym("ob")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("not"), sym("in_src")],
                        vec![
                            sym("progn"),
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("tg"), 5],
                                    vec![
                                        sym("=="),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0], 248],
                                        40
                                    ]
                                ],
                                vec![sym("ret"), -1]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("tg"), 2], vec![sym("=="), sym("tg"), 5]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]]],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("or"),
                                            vec![sym("!="), vec![sym("and"), sym("hdr"), 4], 0],
                                            vec![sym("=="), vec![sym("and"), sym("hdr"), 248], 144]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("=="),
                                                vec![sym("call"), "rt_w2p_sbin_register_tc", sym("dst_tc"), vec![sym("-"), sym("obj"), 16]],
                                                0
                                            ],
                                            vec![sym("ret"), -3]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("tg"), 5],
                                    vec![
                                        sym("=="),
                                        vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0], 248],
                                        176
                                    ]
                                ],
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
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pend"), 64]], 0, 1]
                                    ]
                                ]
                            ],
                            vec![sym("ret"), sym("vw")]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("idx"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("xor"), vec![sym("shr"), sym("obj"), 3], vec![sym("shr"), sym("obj"), 10]],
                                    63
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("=="), 1, 1],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("k"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("idx"), 4]]],
                                            0
                                        ]
                                    ]
                                ],
                                vec![sym("if"), vec![sym("=="), sym("k"), 0], vec![sym("break")]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("k"), sym("obj")],
                                    vec![
                                        sym("ret"),
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("idx"), 4]]],
                                            8
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("idx"), vec![sym("and"), vec![sym("+"), sym("idx"), 1], 63]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("cnt"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cnt_slot")], 0]
                                ],
                                vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 0]],
                                vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                                vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                                vec![
                                    sym("dst"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bump_slot")], 0]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("=="), sym("tg"), 5], vec![sym("=="), sym("sub"), 40]],
                                vec![sym("ret"), -1]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("or"),
                                    vec![sym(">="), sym("cnt"), 48],
                                    vec![sym("u>"), vec![sym("+"), sym("dst"), sym("totb")], sym("end_lim")]
                                ],
                                vec![sym("ret"), -2]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("and"), vec![sym("=="), sym("tg"), 5], vec![sym("=="), sym("sub"), 176]],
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
                                        vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pend"), 64]], 0, 1]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("nv"), sym("i64"), vec![sym("or"), sym("dst"), sym("tg")]]],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("bump_slot")],
                                    0,
                                    vec![sym("+"), sym("dst"), sym("totb")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("idx"), 4]]],
                                    0,
                                    sym("obj")
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), vec![sym("shl"), sym("idx"), 4]]],
                                    8,
                                    sym("nv")
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("cnt_slot")],
                                    0,
                                    vec![sym("+"), sym("cnt"), 1]
                                ],
                                vec![
                                    sym("memcpy"),
                                    vec![sym("i64->ptr"), sym("dst")],
                                    vec![sym("i64->ptr"), sym("obj")],
                                    sym("totb")
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("and"), vec![sym("=="), sym("tg"), 5], vec![sym("=="), sym("sub"), 176]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("pend2"),
                                                sym("i64"),
                                                vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("dst")], 16]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("and"),
                                                vec![sym("!="), sym("pend2"), 0],
                                                vec![sym("!="), sym("pend2"), 1],
                                                vec![sym("!="), sym("pend2"), 2]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("=="),
                                                    vec![sym("call"), "rt_w1s_fut_weak_reg_tc", sym("dst_tc"), sym("dst"), sym("pend2"), 0],
                                                    0
                                                ],
                                                vec![sym("ret"), -3],
                                                vec![sym("xadd"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("pend2"), 56]], 0, 1]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("ret"), sym("nv")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_copy_capture",
            vec![vec![sym("clo"), sym("val")], vec![sym("dst_tc"), sym("i64")]],
            sym("->"),
            vec![sym("val"), sym("i64"), sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cw"), sym("i64"), vec![sym("val->i64"), sym("clo")]],
                    vec![sym("cobj"), sym("i64"), vec![sym("-"), sym("cw"), 4]],
                    vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                    vec![sym("hp"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("os"), sym("i64"), vec![sym("tc-load"), sym("old-start")]],
                    vec![sym("ob"), sym("i64"), vec![sym("tc-load"), sym("old-bump")]],
                    vec![
                        sym("in_n"),
                        sym("b1"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("ns"), 0],
                            vec![sym("u>="), sym("cobj"), sym("ns")],
                            vec![sym("u<"), sym("cobj"), sym("hp")]
                        ]
                    ],
                    vec![
                        sym("in_o"),
                        sym("b1"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("os"), 0],
                            vec![sym("u>="), sym("cobj"), sym("os")],
                            vec![sym("u<"), sym("cobj"), sym("ob")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("not"), vec![sym("or"), sym("in_n"), sym("in_o")]],
                    vec![sym("ret"), sym("clo"), 0, 0, 0]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("pgz"), sym("i64"), vec![sym("call"), "rt_acr_cap_pgz"]],
                        vec![sym("blk"), sym("i64"), vec![sym("call"), "rt_acr_cap_alloc"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("blk"), 0],
                        vec![sym("tailcall"), "rt_w2p_copy_capture", sym("clo"), sym("dst_tc")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("tab"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 1024]]],
                            vec![sym("cnt_slot"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![sym("bump_slot"), sym("i64"), vec![sym("ptr->i64"), vec![sym("alloca"), 8]]],
                            vec![sym("end_lim"), sym("i64"), vec![sym("+"), sym("blk"), sym("pgz")]],
                            vec![sym("zi"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("zi"), 1024],
                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("tab"), sym("zi")]], 0, 0],
                            vec![sym("set!"), sym("zi"), vec![sym("+"), sym("zi"), 16]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cnt_slot")], 0, 0],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("bump_slot")], 0, sym("blk")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ncw"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_acr_cap_copy_one_small",
                                        sym("cw"),
                                        sym("ns"),
                                        sym("hp"),
                                        sym("os"),
                                        sym("ob"),
                                        sym("tab"),
                                        sym("cnt_slot"),
                                        sym("bump_slot"),
                                        sym("end_lim"),
                                        sym("dst_tc")
                                    ]
                                ],
                                vec![sym("ovf"), sym("i64"), 0]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("ncw"), -1], vec![sym("=="), sym("ncw"), -3]],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_acr_cap_release", sym("blk"), sym("pgz")],
                                    vec![sym("ret"), vec![None], sym("ncw"), 0, 0]
                                ]
                            ],
                            vec![sym("if"), vec![sym("=="), sym("ncw"), -2], vec![sym("set!"), sym("ovf"), 1]],
                            vec![
                                sym("let"),
                                vec![vec![sym("scan"), sym("i64"), sym("blk")]],
                                vec![
                                    sym("while"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("ovf"), 0],
                                        vec![
                                            sym("u<"),
                                            sym("scan"),
                                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bump_slot")], 0]
                                        ]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("hdr"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("scan")], 0]],
                                            vec![sym("sub"), sym("i64"), vec![sym("and"), sym("hdr"), 248]],
                                            vec![sym("totb"), sym("i64"), vec![sym("shr"), sym("hdr"), 8]],
                                            vec![sym("sbeg"), sym("i64"), 0],
                                            vec![sym("send"), sym("i64"), 0]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("=="), sym("sub"), 8],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("sbeg"), vec![sym("+"), sym("scan"), 8]],
                                                vec![sym("set!"), sym("send"), vec![sym("+"), sym("scan"), 24]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("or"),
                                                    vec![sym("=="), sym("sub"), 24],
                                                    vec![sym("=="), sym("sub"), 64],
                                                    vec![sym("=="), sym("sub"), 120],
                                                    vec![sym("=="), sym("sub"), 152],
                                                    vec![sym("=="), sym("sub"), 176],
                                                    vec![sym("=="), sym("sub"), 200]
                                                ],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("set!"), sym("sbeg"), vec![sym("+"), sym("scan"), 8]],
                                                    vec![sym("set!"), sym("send"), vec![sym("+"), sym("scan"), 16]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("sub"), 168],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("set!"), sym("sbeg"), vec![sym("+"), sym("scan"), 16]],
                                                        vec![sym("set!"), sym("send"), vec![sym("+"), sym("scan"), 24]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("sub"), 32],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("set!"), sym("sbeg"), vec![sym("+"), sym("scan"), 32]],
                                                            vec![sym("set!"), sym("send"), vec![sym("+"), sym("scan"), sym("totb")]]
                                                        ],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("or"), vec![sym("=="), sym("sub"), 104], vec![sym("=="), sym("sub"), 232]],
                                                            vec![
                                                                sym("progn"),
                                                                vec![sym("set!"), sym("sbeg"), vec![sym("+"), sym("scan"), 16]],
                                                                vec![sym("set!"), sym("send"), vec![sym("+"), sym("scan"), sym("totb")]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("p"), sym("i64"), sym("sbeg")]],
                                            vec![
                                                sym("while"),
                                                vec![sym("u<"), sym("p"), sym("send")],
                                                vec![
                                                    sym("let*"),
                                                    vec![
                                                        vec![sym("ov"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0]],
                                                        vec![
                                                            sym("nv"),
                                                            sym("i64"),
                                                            vec![
                                                                sym("call"),
                                                                "rt_acr_cap_copy_one_small",
                                                                sym("ov"),
                                                                sym("ns"),
                                                                sym("hp"),
                                                                sym("os"),
                                                                sym("ob"),
                                                                sym("tab"),
                                                                sym("cnt_slot"),
                                                                sym("bump_slot"),
                                                                sym("end_lim"),
                                                                sym("dst_tc")
                                                            ]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("or"), vec![sym("=="), sym("nv"), -1], vec![sym("=="), sym("nv"), -3]],
                                                        vec![
                                                            sym("progn"),
                                                            vec![sym("call-void"), "rt_acr_cap_release", sym("blk"), sym("pgz")],
                                                            vec![sym("ret"), vec![None], sym("nv"), 0, 0]
                                                        ]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("=="), sym("nv"), -2],
                                                        vec![sym("progn"), vec![sym("set!"), sym("ovf"), 1], vec![sym("break")]]
                                                    ],
                                                    vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, sym("nv")]
                                                ],
                                                vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 8]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("scan"), vec![sym("+"), sym("scan"), sym("totb")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("ovf"), 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("dst_tc"), 1],
                                    vec![sym("call-void"), "rt_w1s_fut_weak_release_all", sym("dst_tc"), 0],
                                    vec![sym("call-void"), "rt_w2p_fut_drain_dead", sym("dst_tc")],
                                    vec![sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("dst_tc")],
                                    vec![sym("call-void"), "rt_acr_cap_release", sym("blk"), sym("pgz")],
                                    vec![sym("tailcall"), "rt_w2p_copy_capture", sym("clo"), sym("dst_tc")]
                                ]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("i64->val"), sym("ncw")],
                                sym("blk"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("bump_slot")], 0],
                                sym("end_lim")
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit the ACR old-gen slab pool's size classes (buckets: 64K, 128K, 256K, 512K, 1M, 2M), the promotion limit of a
/// pooled slab, and the byte cap with its CAS reservation.
// local
fn xa_acr_rt_core_old_pool_sizing() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_old_bucket",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("if"), vec![sym("=="), sym("sz"), 65536], vec![sym("ret"), 0]],
            vec![sym("if"), vec![sym("=="), sym("sz"), 131072], vec![sym("ret"), 1]],
            vec![sym("if"), vec![sym("=="), sym("sz"), 262144], vec![sym("ret"), 2]],
            vec![sym("if"), vec![sym("=="), sym("sz"), 524288], vec![sym("ret"), 3]],
            vec![sym("if"), vec![sym("=="), sym("sz"), 1048576], vec![sym("ret"), 4]],
            vec![sym("if"), vec![sym("=="), sym("sz"), 2097152], vec![sym("ret"), 5]],
            vec![sym("ret"), -1]
        ],
        vec![
            sym("routine"),
            "rt_acr_old_soft_end",
            vec![
                vec![sym("tc"), sym("i64")],
                vec![sym("os"), sym("i64")],
                vec![sym("oe"), sym("i64")],
                vec![sym("nsz"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("osz"), sym("i64"), vec![sym("-"), sym("oe"), sym("os")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("osz"), 65536],
                        vec![sym("u>"), sym("osz"), 2097152],
                        vec![sym("!="), vec![sym("and"), sym("osz"), vec![sym("-"), sym("osz"), 1]], 0],
                        vec![sym("!="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 122904], 0]
                    ],
                    vec![sym("ret"), sym("oe")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("semi"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("tc")], 80]],
                        vec![
                            sym("lim"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![
                                    sym("+"),
                                    sym("os"),
                                    vec![sym("+"), vec![sym("if"), vec![sym("u<"), sym("semi"), 65536], 65536, sym("semi")], sym("nsz")]
                                ],
                                4096
                            ]
                        ]
                    ],
                    vec![sym("ret"), vec![sym("if"), vec![sym("u<"), sym("lim"), sym("oe")], sym("lim"), sym("oe")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_old_pool_reserve",
            vec![vec![sym("sz"), sym("i64")], vec![sym("cap"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_bytes"]]]],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("cur"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("bp"), 0]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("<"), sym("cur"), 0],
                                vec![sym("u>"), vec![sym("+"), sym("cur"), sym("sz")], sym("cap")]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("_old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![sym("cas"), sym("i64"), sym("bp"), 0, sym("cur"), vec![sym("+"), sym("cur"), sym("sz")]],
                            vec![sym("if"), sym("ok"), vec![sym("ret"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_old_pool_cap",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("cp"), sym("i64"), vec![sym("sym-addr"), "acr_old_pool_cap"]],
                    vec![sym("raw"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("raw"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ocap"),
                                sym("i64"),
                                vec![
                                    sym("call"),
                                    "rt_acr_parse_env_u64",
                                    vec![sym("val->i64"), vec![sym("data"), "acr_d_env_old_pool_cap"]],
                                    23,
                                    67108864,
                                    0,
                                    1073741824
                                ]
                            ]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("old"), sym("i64")], vec![sym("ok"), sym("b1")]],
                            vec![sym("cas"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0, 0, vec![sym("+"), sym("ocap"), 1]],
                            vec![
                                sym("set!"),
                                sym("raw"),
                                vec![sym("if"), sym("ok"), vec![sym("+"), sym("ocap"), 1], sym("old")]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("if"), vec![sym(">"), sym("raw"), 0], vec![sym("-"), sym("raw"), 1], 0]]
            ]
        ]
    ]
}

/// Emit byte-capped power-of-2 ACR old-gen slab pool allocation and release (zero-filled reuse, warm or page-dropped).
// local
fn xa_acr_rt_core_old_pool() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_acr_old_alloc",
            vec![vec![sym("sz"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("b"), sym("i64"), vec![sym("call"), "rt_acr_old_bucket", sym("sz")]],
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym(">="), sym("b"), 0], vec![sym("call"), "rt_acr_old_pool_cap"], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">="), sym("b"), 0], vec![sym(">"), sym("cap"), 0]],
                    vec![
                        sym("progn"),
                        vec![
                            sym("xadd"),
                            sym("i64"),
                            vec![
                                sym("i64->ptr"),
                                vec![sym("+"), vec![sym("sym-addr"), "acr_old_bkt_act"], vec![sym("shl"), sym("b"), 3]]
                            ],
                            0,
                            1
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("mslot"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_acr_mag_slot", vec![sym("+"), 127792, vec![sym("shl"), sym("b"), 4]]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("mslot"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("hd"), 0],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("mslot")],
                                                0,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("mslot")],
                                                8,
                                                vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8], 1]
                                            ],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, 0],
                                            vec![
                                                sym("xadd"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_bytes"]],
                                                0,
                                                vec![sym("-"), 0, sym("sz")]
                                            ],
                                            vec![
                                                sym("xadd"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_hits"]],
                                                0,
                                                1
                                            ],
                                            vec![sym("ret"), sym("hd")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_old_pool_lock"]],
                                vec![
                                    sym("fp"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("sym-addr"), "acr_old_pool_free"], vec![sym("shl"), sym("b"), 3]]
                                ],
                                vec![
                                    sym("cp"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("sym-addr"), "acr_old_pool_cnt"], vec![sym("shl"), sym("b"), 3]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0], 0],
                                vec![
                                    sym("progn"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                        vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("hd"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("hd"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("fp")],
                                                    0,
                                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0]
                                                ],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), sym("cp")],
                                                    0,
                                                    vec![sym("-"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0], 1]
                                                ],
                                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0],
                                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("hd")], 0, 0],
                                                vec![
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_bytes"]],
                                                    0,
                                                    vec![sym("-"), 0, sym("sz")]
                                                ],
                                                vec![
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_hits"]],
                                                    0,
                                                    1
                                                ],
                                                vec![sym("ret"), sym("hd")]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("xadd"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_misses"]],
                            0,
                            1
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_old_dn_zero",
            vec![vec![sym("p"), sym("i64")], vec![sym("pg"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("impl"),
                vec![sym("apple"), vec![sym("ret"), 0]],
                vec![
                    sym("portable"),
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("st"), sym("i64"), vec![sym("sym-addr"), "acr_old_pool_dnz"]],
                            vec![sym("v"), sym("i64"), vec![sym("load-acq"), sym("i64"), vec![sym("i64->ptr"), sym("st")], 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("v"), 0],
                            vec![sym("ret"), vec![sym("if"), vec![sym("=="), sym("v"), 1], 1, 0]]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, -1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("rc"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_acr_madvise_inward", sym("p"), vec![sym("+"), sym("p"), sym("pg")]]
                                ],
                                vec![
                                    sym("ok"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("and"),
                                            vec![sym("=="), sym("rc"), 0],
                                            vec![sym("=="), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0], 0]
                                        ],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ok"), 0],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0, 0]
                            ],
                            vec![
                                sym("store-rel"),
                                sym("i64"),
                                vec![sym("i64->ptr"), sym("st")],
                                0,
                                vec![sym("if"), vec![sym("=="), sym("ok"), 0], 2, 1]
                            ],
                            vec![sym("ret"), sym("ok")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_old_zero",
            vec![vec![sym("p"), sym("i64")], vec![sym("sz"), sym("i64")], vec![sym("zlen"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("pg"), sym("i64"), vec![sym("call"), "rt_acr_pagesz"]]],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![
                            sym("u>"),
                            vec![
                                sym("load-acq"),
                                sym("i64"),
                                vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_bytes"]],
                                0
                            ],
                            vec![sym("call"), "rt_acr_old_warm_cap"]
                        ],
                        vec![sym(">="), sym("pg"), 4096],
                        vec![sym("u<"), sym("pg"), sym("zlen")],
                        vec![sym("=="), vec![sym("and"), sym("p"), vec![sym("-"), sym("pg"), 1]], 0],
                        vec![sym("=="), vec![sym("and"), sym("sz"), vec![sym("-"), sym("pg"), 1]], 0],
                        vec![
                            sym("!="),
                            vec![sym("call"), "rt_acr_old_dn_zero", vec![sym("+"), sym("p"), sym("pg")], sym("pg")],
                            0
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("memset"), vec![sym("i64->ptr"), sym("p")], vec![sym("trunc"), sym("i8"), 0], sym("pg")],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("call"),
                                    "rt_acr_madvise_inward",
                                    vec![sym("+"), sym("p"), sym("pg")],
                                    vec![
                                        sym("+"),
                                        sym("p"),
                                        vec![
                                            sym("and"),
                                            vec![sym("+"), sym("zlen"), vec![sym("-"), sym("pg"), 1]],
                                            vec![sym("-"), 0, sym("pg")]
                                        ]
                                    ]
                                ],
                                0
                            ],
                            vec![
                                sym("memset"),
                                vec![sym("i64->ptr"), vec![sym("+"), sym("p"), sym("pg")]],
                                vec![sym("trunc"), sym("i8"), 0],
                                vec![sym("-"), sym("zlen"), sym("pg")]
                            ]
                        ]
                    ],
                    vec![sym("memset"), vec![sym("i64->ptr"), sym("p")], vec![sym("trunc"), sym("i8"), 0], sym("zlen")]
                ],
                vec![sym("ret")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_acr_old_free",
            vec![vec![sym("p"), sym("i64")], vec![sym("sz"), sym("i64")], vec![sym("used"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("or"), vec![sym("=="), sym("p"), 0], vec![sym("<="), sym("sz"), 0]],
                vec![sym("ret")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("sz"), vec![sym("call"), "rt_acr_cap_pgz"]],
                vec![sym("tailcall"), "rt_acr_cap_release", sym("p"), sym("sz")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("b"), sym("i64"), vec![sym("call"), "rt_acr_old_bucket", sym("sz")]],
                    vec![
                        sym("cap"),
                        sym("i64"),
                        vec![sym("if"), vec![sym(">="), sym("b"), 0], vec![sym("call"), "rt_acr_old_pool_cap"], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">="), sym("b"), 0], vec![sym(">"), sym("cap"), 0]],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("call"), "rt_acr_old_pool_reserve", sym("sz"), sym("cap")], 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("zlen0"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<"), sym("used"), 0], vec![sym("u>"), sym("used"), sym("sz")]],
                                        sym("sz"),
                                        vec![sym("and"), vec![sym("+"), sym("used"), 7], -8]
                                    ]
                                ],
                                vec![
                                    sym("zlen"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("u>"), sym("zlen0"), sym("sz")], sym("sz"), sym("zlen0")]
                                ],
                                vec![
                                    sym("mslot"),
                                    sym("i64"),
                                    vec![sym("call"), "rt_acr_mag_slot", vec![sym("+"), 127792, vec![sym("shl"), sym("b"), 4]]]
                                ],
                                vec![
                                    sym("wcap"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym(">"), sym("b"), 3], 1, vec![sym("shr"), 8, sym("b")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("mslot"), 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("cnt"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 8]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("cnt"), sym("wcap")],
                                        vec![
                                            sym("progn"),
                                            vec![
                                                sym("if"),
                                                vec![sym(">"), sym("zlen"), 0],
                                                vec![sym("memset"), vec![sym("i64->ptr"), sym("p")], vec![sym("trunc"), sym("i8"), 0], sym("zlen")]
                                            ],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("p")],
                                                0,
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0]
                                            ],
                                            vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("mslot")], 0, sym("p")],
                                            vec![
                                                sym("store"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), sym("mslot")],
                                                8,
                                                vec![sym("+"), sym("cnt"), 1]
                                            ],
                                            vec![sym("ret")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("zlen"), 0],
                                vec![sym("call-void"), "rt_acr_old_zero", sym("p"), sym("sz"), sym("zlen")]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("lk"), sym("i64"), vec![sym("sym-addr"), "acr_old_pool_lock"]],
                                    vec![
                                        sym("fp"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("sym-addr"), "acr_old_pool_free"], vec![sym("shl"), sym("b"), 3]]
                                    ],
                                    vec![
                                        sym("cp"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("sym-addr"), "acr_old_pool_cnt"], vec![sym("shl"), sym("b"), 3]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), vec![sym("xchg"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                    vec![sym("call-void"), "rt_spin_lock", sym("lk")]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("p")],
                                    0,
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0]
                                ],
                                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("fp")], 0, sym("p")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), sym("cp")],
                                    0,
                                    vec![sym("+"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("cp")], 0], 1]
                                ],
                                vec![sym("store-rel"), sym("i64"), vec![sym("i64->ptr"), sym("lk")], 0, 0]
                            ],
                            vec![
                                sym("if"),
                                vec![
                                    sym("u>"),
                                    vec![
                                        sym("load-acq"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("sym-addr"), "acr_old_pool_bytes"]],
                                        0
                                    ],
                                    vec![sym("call"), "rt_acr_old_warm_cap"]
                                ],
                                vec![sym("call-void"), "rt_acr_old_pool_trim_idle", 0, 0, 0, -1]
                            ],
                            vec![sym("ret")]
                        ]
                    ]
                ]
            ],
            vec![sym("sys-void"), sym("munmap"), sym("p"), sym("sz")],
            vec![sym("ret")]
        ]
    ]
}

/// Return Alien-S v2 routines for env config parsing, the refcounted descriptor pool,
/// 65536-bucket actor hash table, runqueue helpers, and lazy main actor setup.
pub fn xa_acr_rt_core_routines() -> Val {
    vec![unquote_splicing(xa_acr_rt_core_env_and_tc_cleanup()), unquote_splicing(xa_acr_rt_core_slab_alloc()), unquote_splicing(xa_acr_rt_core_slab_release()), unquote_splicing(xa_acr_rt_core_slab_idle()), unquote_splicing(xa_acr_rt_core_tc_pool_get()), unquote_splicing(xa_acr_rt_core_tc_pool_state()), unquote_splicing(xa_acr_rt_core_cap_pool()), unquote_splicing(xa_acr_rt_core_cap_copy()), unquote_splicing(xa_acr_rt_core_old_pool_sizing()), unquote_splicing(xa_acr_rt_core_old_pool()), unquote_splicing(xa_acr_rt_old_pool_maint()), unquote_splicing(xa_acr_rt_old_pool_drain()), unquote_splicing(xa_acr_rt_core_compact_blocks()), unquote_splicing(xa_acr_rt_core_msg_mag()), unquote_splicing(xa_acr_rt_core_msg_pool()), unquote_splicing(xa_acr_rt_core_msg_pool_maint()), unquote_splicing(xa_acr_rt_core_sparse_snapshot()), unquote_splicing(xa_acr_rt_core_stack_image()), unquote_splicing(xa_acr_rt_core_stack_attach()), unquote_splicing(xa_acr_rt_core_spawn_args()), unquote_splicing(xa_acr_rt_core_descriptors()), unquote_splicing(xa_acr_rt_core_actor_table()), unquote_splicing(xa_acr_rt_core_actor_table_unlink()), unquote_splicing(xa_acr_rt_core_timer_heap()), unquote_splicing(xa_acr_rt_core_runqueue_pop()), unquote_splicing(xa_acr_rt_core_peer_wake()), unquote_splicing(xa_acr_rt_core_steal()), unquote_splicing(xa_acr_rt_core_io_wake()), unquote_splicing(xa_acr_rt_core_io_wake_batch()), unquote_splicing(xa_acr_rt_core_main_actor())]
}

