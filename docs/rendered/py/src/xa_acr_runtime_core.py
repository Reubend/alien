# [Alien pure view (python) | 29 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))

# Emit configuration parsing, simulator RNG, and TC cleanup routines.
# local
def xa_acr_rt_core_env_and_tc_cleanup():
    return [
        [
            sym("routine"),
            "rt_acr_parse_env_u64",
            [
                [sym("key_ptr"), sym("i64")],
                [sym("key_len"), sym("i64")],
                [sym("def_val"), sym("i64")],
                [sym("min_val"), sym("i64")],
                [sym("max_val"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("vp"), sym("i64")], [sym("vl"), sym("i64")]],
                [sym("call"), "rt_w2p_env_get", sym("key_ptr"), sym("key_len")],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("vp"), 0], [sym("<="), sym("vl"), 0]],
                    [sym("ret"), sym("def_val")]
                ],
                [
                    sym("let"),
                    [[sym("acc"), sym("i64"), 0], [sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("vl")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("c"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("vp")], sym("i")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("<"), sym("c"), 48], [sym(">"), sym("c"), 57]],
                                [sym("ret"), sym("def_val")]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("acc"), 900000000000000000],
                                [sym("set!"), sym("acc"), sym("max_val")],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10], [sym("-"), sym("c"), 48]]],
                                    [sym("if"), [sym(">"), sym("acc"), sym("max_val")], [sym("set!"), sym("acc"), sym("max_val")]]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("if"), [sym("<"), sym("acc"), sym("min_val")], [sym("ret"), sym("min_val")]],
                    [sym("if"), [sym(">"), sym("acc"), sym("max_val")], [sym("ret"), sym("max_val")]],
                    [sym("ret"), sym("acc")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_parse_sim_seed",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("vp"), sym("i64")], [sym("vl"), sym("i64")]],
                [sym("call"), "rt_w2p_env_get", [sym("val->i64"), [sym("data"), "acr_d_env_sim_seed"]], 19],
                [sym("if"), [sym("or"), [sym("=="), sym("vp"), 0], [sym("<="), sym("vl"), 0]], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("acc"), sym("i64"), 0], [sym("i"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("vl")],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("c"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("vp")], sym("i")]]
                                ],
                                [sym("digit"), sym("i64"), [sym("-"), sym("c"), 48]]
                            ],
                            [sym("if"), [sym("or"), [sym("<"), sym("c"), 48], [sym(">"), sym("c"), 57]], [sym("ret"), 0]],
                            [
                                sym("if"),
                                [sym("u>"), sym("acc"), [sym("udiv"), [sym("-"), -1, sym("digit")], 10]],
                                [sym("ret"), 0]
                            ],
                            [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10], sym("digit")]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [sym("ret"), sym("acc")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_sim_rand",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("rp"), sym("i64"), [sym("sym-addr"), "acr_sim_rng"]],
                    [sym("x0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rp")], 0]],
                    [sym("x1"), sym("i64"), [sym("xor"), sym("x0"), [sym("shr"), sym("x0"), 12]]],
                    [sym("x2"), sym("i64"), [sym("xor"), sym("x1"), [sym("shl"), sym("x1"), 25]]],
                    [sym("x3"), sym("i64"), [sym("xor"), sym("x2"), [sym("shr"), sym("x2"), 27]]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rp")], 0, sym("x3")],
                [sym("ret"), [sym("*"), sym("x3"), 2685821657736338717]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_scrub_qwords",
            [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("if"),
                        [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8, 0], 0],
                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8, 0, 0]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_scrub_tc",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_acr_scrub_qwords", sym("tc"), 64],
            [sym("call-void"), "rt_acr_scrub_qwords", [sym("+"), sym("tc"), 63392], 4],
            [sym("call-void"), "rt_acr_scrub_qwords", [sym("+"), sym("tc"), 65472], 8],
            [sym("call-void"), "rt_acr_scrub_qwords", [sym("+"), sym("tc"), 69632], 21],
            [sym("call-void"), "rt_acr_scrub_qwords", [sym("+"), sym("tc"), 72704], 126],
            [sym("call-void"), "rt_acr_scrub_qwords", [sym("+"), sym("tc"), 122880], 16]
        ],
        [
            sym("routine"),
            "rt_acr_tc_ffi_release",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("cur"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70064]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70064]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 74224]], 0, 0],
                        [
                            sym("while"),
                            [sym("!="), sym("cur"), 0],
                            [
                                sym("let"),
                                [
                                    [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                    [sym("sz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8]]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), sym("sz"), 1],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24, 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32, 0]
                                    ],
                                    [sym("if"), [sym("u>="), sym("sz"), 4096], [sym("sys-void"), sym("munmap"), sym("cur"), sym("sz")]]
                                ],
                                [sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70080]], 0], 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70080]], 0, 0]
            ]
        ]
    ]

# Emit the cold-slot ledger and actor-region allocator.
# local
def xa_acr_rt_core_slab_alloc():
    return [
        [
            sym("routine"),
            "rt_acr_slab_cold_push_locked",
            [[sym("stk"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_slab_cold_pages"]],
                    [sym("pg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("pg"), 0],
                        [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8], 510]
                    ],
                    [
                        sym("let"),
                        [[sym("np"), sym("i64"), [sym("sys"), sym("mmap"), 0, 4096, 3, 34, -1, 0]]],
                        [sym("if"), [sym("or"), [sym("<="), sym("np"), 0], [sym("u>"), sym("np"), -4096]], [sym("ret")]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("np")], 0, sym("pg")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("np")], 8, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0, sym("np")],
                        [sym("set!"), sym("pg"), sym("np")]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8]]],
                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("pg")], sym("cnt"), 8, 16, sym("stk")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8, [sym("+"), sym("cnt"), 1]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_slab_cold_pop_locked",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_slab_cold_pages"]],
                    [sym("pg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0]]
                ],
                [sym("if"), [sym("=="), sym("pg"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8]]],
                    [
                        sym("if"),
                        [sym("<="), sym("cnt"), 0],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("cp")],
                                0,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 0]
                            ],
                            [sym("sys-void"), sym("munmap"), sym("pg"), 4096],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ni"), sym("i64"), [sym("-"), sym("cnt"), 1]],
                            [sym("stk"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pg")], sym("ni"), 8, 16]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("ni"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("cp")],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 0]
                                ],
                                [sym("sys-void"), sym("munmap"), sym("pg"), 4096]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8, sym("ni")]
                        ],
                        [sym("ret"), sym("stk")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_alloc_actor_region",
            None,
            sym("->"),
            [sym("i64"), sym("i64"), sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [
                        sym("ssz"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stack_bytes"]], 0]
                    ],
                    [
                        sym("nsz"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0]
                    ],
                    [
                        sym("slab"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("slab"), 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("slot_sz"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), sym("ssz"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 147456, 135168]],
                                    sym("nsz")
                                ]
                            ],
                            [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("slot_sz"), 3, 34, -1, 0]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                            [sym("ret"), 0, 0, 0, 0]
                        ],
                        [
                            sym("if"),
                            [
                                sym("<"),
                                [
                                    sym("sys"),
                                    sym("mprotect"),
                                    sym("m"),
                                    [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096],
                                    0
                                ],
                                0
                            ],
                            [sym("progn"), [sym("sys-void"), sym("munmap"), sym("m"), sym("slot_sz")], [sym("ret"), 0, 0, 0, 0]]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("tc"), sym("i64"), [sym("+"), sym("m"), sym("ssz")]],
                                [sym("ns"), sym("i64"), [sym("+"), sym("tc"), 123008]]
                            ],
                            [sym("ret"), sym("m"), sym("tc"), sym("ns"), [sym("+"), sym("ns"), sym("nsz")]]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("slot_sz"),
                            sym("i64"),
                            [
                                sym("+"),
                                [sym("+"), sym("ssz"), sym("nsz")],
                                [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 12288]
                            ]
                        ],
                        [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_slab_lock"]],
                        [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_slab_free"]],
                        [sym("stk"), sym("i64"), 0]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("mw"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                            ],
                            [
                                sym("mslot"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("mw"), 0],
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48], 124064],
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("mslot"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("b"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_acr_mag_pop",
                                            sym("mslot"),
                                            112,
                                            120,
                                            sym("lk"),
                                            [sym("sym-addr"), "acr_slab_batches"]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("b"), 0],
                                    [
                                        sym("let"),
                                        [[sym("ns"), sym("i64"), [sym("+"), sym("b"), 896]]],
                                        [
                                            sym("ret"),
                                            [sym("-"), [sym("-"), sym("b"), sym("ssz")], 2560],
                                            0,
                                            sym("ns"),
                                            [sym("+"), sym("ns"), sym("nsz")]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                    [
                        sym("let"),
                        [
                            [
                                sym("b"),
                                sym("i64"),
                                [sym("call"), "rt_acr_glob_pop", sym("fp"), [sym("sym-addr"), "acr_slab_batches"], 112, 120]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("b"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_slab_warm_add_locked", -1],
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [
                                    sym("let"),
                                    [[sym("ns"), sym("i64"), [sym("+"), sym("b"), 896]]],
                                    [
                                        sym("ret"),
                                        [sym("-"), [sym("-"), sym("b"), sym("ssz")], 2560],
                                        0,
                                        sym("ns"),
                                        [sym("+"), sym("ns"), sym("nsz")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("cstk"), sym("i64"), [sym("call"), "rt_acr_slab_cold_pop_locked"]]],
                        [
                            sym("if"),
                            [sym("!="), sym("cstk"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [
                                    sym("let"),
                                    [[sym("ns"), sym("i64"), [sym("+"), [sym("+"), sym("cstk"), sym("ssz")], 3456]]],
                                    [sym("ret"), sym("cstk"), 0, sym("ns"), [sym("+"), sym("ns"), sym("nsz")]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("chunk_sz"), sym("i64"), [sym("*"), sym("slot_sz"), 256]]],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("cur"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cur"]], 0]
                                    ],
                                    [
                                        sym("end"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_end"]], 0]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("cur"), 0],
                                        [sym("u<="), [sym("+"), sym("cur"), sym("slot_sz")], sym("end")]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("stk"), sym("cur")],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cur"]],
                                            0,
                                            [sym("+"), sym("cur"), sym("slot_sz")]
                                        ],
                                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                        [sym("break")]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_growing"]], 0],
                                        0
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_growing"]], 0, 1],
                                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                        [
                                            sym("let"),
                                            [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("chunk_sz"), 3, 34, -1, 0]]],
                                            [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_growing"]], 0, 0],
                                            [
                                                sym("if"),
                                                [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                                                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), 0, 0, 0, 0]]
                                            ],
                                            [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_track", sym("m"), sym("chunk_sz")]]],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_end"]],
                                                0,
                                                [sym("+"), sym("m"), sym("chunk_sz")]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cur"]],
                                                0,
                                                [sym("+"), sym("m"), sym("slot_sz")]
                                            ],
                                            [sym("set!"), sym("stk"), sym("m")],
                                            [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                            [sym("break")]
                                        ]
                                    ]
                                ],
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [
                                    sym("let"),
                                    [[sym("spn"), sym("i64"), 0]],
                                    [
                                        sym("while"),
                                        [
                                            sym("!="),
                                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_growing"]], 0],
                                            0
                                        ],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("spn"), 64],
                                            [sym("progn"), [sym("spin-hint")], [sym("set!"), sym("spn"), [sym("+"), sym("spn"), 1]]],
                                            [sym("progn"), [sym("sys-void"), sym("sched_yield")], [sym("set!"), sym("spn"), 0]]
                                        ]
                                    ]
                                ],
                                [sym("call-void"), "rt_acr_pool_lock", sym("lk")]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("ns"), sym("i64"), [sym("+"), [sym("+"), sym("stk"), sym("ssz")], 3456]]],
                        [sym("ret"), sym("stk"), 0, sym("ns"), [sym("+"), sym("ns"), sym("nsz")]]
                    ]
                ]
            ]
        ]
    ]

# Emit slot release and bounded slab reclamation on yield.
# local
def xa_acr_rt_core_slab_release():
    return [
        [
            sym("routine"),
            "rt_acr_free_actor_region",
            [
                [sym("stk"), sym("i64")],
                [sym("tc"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("rb"), sym("i64")],
                [sym("ssz"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("or"), [sym("=="), sym("stk"), 0], [sym("<="), sym("ssz"), 0]], [sym("ret")]],
            [
                sym("let*"),
                [
                    [
                        sym("nsz"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0]
                    ],
                    [
                        sym("slab"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0]
                    ],
                    [sym("b"), sym("i64"), [sym("+"), [sym("+"), sym("stk"), sym("ssz")], 2560]],
                    [
                        sym("cns"),
                        sym("i64"),
                        [sym("if"), [sym("=="), sym("slab"), 0], [sym("+"), sym("tc"), 123008], [sym("+"), sym("b"), 896]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("ns"), 0], [sym("!="), sym("ns"), sym("cns")]],
                    [sym("call-void"), "rt_acr_nur_free", sym("ns"), sym("nsz")]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("rb"), 0], [sym("!="), sym("rb"), [sym("+"), sym("cns"), sym("nsz")]]],
                    [sym("sys-void"), sym("munmap"), sym("rb"), 4096]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("slab"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_slab_lock"]],
                            [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_slab_free"]],
                            [
                                sym("mw"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                            ],
                            [
                                sym("mslot"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("mw"), 0],
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48], 124064],
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("mslot"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("call-void"),
                                    "rt_acr_mag_push",
                                    sym("mslot"),
                                    sym("b"),
                                    112,
                                    120,
                                    sym("lk"),
                                    [sym("sym-addr"), "acr_slab_batches"]
                                ],
                                [sym("ret")]
                            ]
                        ],
                        [sym("call-void"), "rt_spin_lock", sym("lk")],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("b")],
                            112,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, sym("b")],
                        [sym("call-void"), "rt_acr_slab_warm_add_locked", 1],
                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tc"), [sym("+"), sym("stk"), sym("ssz")]],
                    [
                        sym("sys-void"),
                        sym("munmap"),
                        sym("stk"),
                        [
                            sym("+"),
                            [sym("+"), sym("ssz"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 147456, 135168]],
                            sym("nsz")
                        ]
                    ],
                    [
                        sym("progn"),
                        [sym("sys-void"), sym("munmap"), sym("tc"), 131072],
                        [sym("sys-void"), sym("munmap"), sym("stk"), sym("ssz")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_slab_warm_add_locked",
            [[sym("delta"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_warm_count"]]]],
                [
                    sym("store-rel"),
                    sym("i64"),
                    sym("p"),
                    0,
                    [sym("+"), [sym("load"), sym("i64"), sym("p"), 0], sym("delta")]
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_act"]], 0, 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_slab_detach_excess",
            [[sym("gb"), sym("i64")], [sym("fp"), sym("i64")], [sym("keep"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("bp"), sym("i64"), sym("gb")],
                    [sym("sp"), sym("i64"), sym("fp")],
                    [sym("room"), sym("i64"), sym("keep")]
                ],
                [
                    sym("while"),
                    [sym(">="), sym("room"), 32],
                    [
                        sym("let"),
                        [[sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0]]],
                        [sym("if"), [sym("=="), sym("b"), 0], [sym("break")]],
                        [sym("set!"), sym("bp"), [sym("+"), sym("b"), 120]],
                        [sym("set!"), sym("room"), [sym("-"), sym("room"), 32]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0]]],
                    [
                        sym("if"),
                        [sym("!="), sym("b"), 0],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("bp")],
                                0,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 120]
                            ],
                            [sym("call-void"), "rt_acr_slab_warm_add_locked", -32],
                            [sym("ret"), sym("b")]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("room"), 0],
                    [
                        sym("let"),
                        [[sym("s"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0]]],
                        [sym("if"), [sym("=="), sym("s"), 0], [sym("ret"), 0]],
                        [sym("set!"), sym("sp"), [sym("+"), sym("s"), 112]],
                        [sym("set!"), sym("room"), [sym("-"), sym("room"), 1]]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("s"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0]]],
                    [
                        sym("if"),
                        [sym("!="), sym("s"), 0],
                        [
                            sym("let"),
                            [[sym("last"), sym("i64"), sym("s")], [sym("k"), sym("i64"), 1]],
                            [
                                sym("while"),
                                [
                                    sym("and"),
                                    [sym("<"), sym("k"), 32],
                                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("last")], 112], 0]
                                ],
                                [sym("set!"), sym("last"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("last")], 112]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("sp")],
                                0,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("last")], 112]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("last")], 112, 0],
                            [sym("call-void"), "rt_acr_slab_warm_add_locked", [sym("-"), 0, sym("k")]]
                        ]
                    ],
                    [sym("ret"), sym("s")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_slab_reclaim_yield",
            [
                [sym("w"), sym("i64")],
                [sym("wseq_s"), sym("i64")],
                [sym("dl"), sym("i64")],
                [sym("epfd"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 32], sym("wseq_s")],
                [sym("ret"), 1]
            ],
            [
                sym("if"),
                [sym(">"), sym("dl"), 0],
                [
                    sym("let"),
                    [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("now"), 0], [sym(">="), sym("now"), sym("dl")]],
                        [sym("ret"), 1]
                    ]
                ]
            ],
            [
                sym("impl"),
                [sym("acr-no-reactor"), [sym("progn")]],
                [
                    sym("portable"),
                    [
                        sym("if"),
                        [sym(">="), sym("epfd"), 0],
                        [sym("if"), [sym(">"), [sym("call"), "rt_w1s_ppoll_fd", sym("epfd"), 1, 0], 0], [sym("ret"), 1]]
                    ]
                ]
            ],
            [sym("ret"), 0]
        ]
    ]

# Set the idle reclaimer's optional epoll fd; no shard state exists in the actor-only variant.
# local
def xa_acr_rt_core_idle_epfd():
    return [
        sym("impl"),
        [sym("acr-no-reactor"), [sym("progn")]],
        [
            sym("portable"),
            [
                sym("let*"),
                [
                    [
                        sym("shs"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
                    ],
                    [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72]],
                    [
                        sym("sh"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("shs"), 0],
                                [sym(">="), sym("wid"), 0],
                                [
                                    sym("<"),
                                    sym("wid"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                                ]
                            ],
                            [sym("+"), sym("shs"), [sym("shl"), sym("wid"), 7]],
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("sh"), 0],
                        [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 32], 0]
                    ],
                    [sym("set!"), sym("epfd"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sh")], 8]]
                ]
            ]
        ]
    ]

# Emit the idle slab reclamation path.
# local
def xa_acr_rt_core_slab_idle():
    return [[sym("routine"), "rt_acr_slab_reclaim_idle", [[sym("w"), sym("i64")], [sym("wseq_s"), sym("i64")], [sym("dl"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0], 0], [sym("progn"), [sym("call-void"), "rt_acr_msg_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), -1], [sym("call-void"), "rt_acr_old_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), -1], [sym("ret")]]], [sym("let*"), [[sym("ssz"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stack_bytes"]], 0]], [sym("nsz"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0]], [sym("slot_sz"), sym("i64"), [sym("+"), [sym("+"), sym("ssz"), sym("nsz")], [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 12288]]], [sym("pcap"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0]], [sym("nw_r"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]], [sym("keep"), sym("i64"), [sym("if"), [sym("<="), sym("pcap"), 16], 0, [sym("if"), [sym(">"), sym("nw_r"), 16], [sym("shl"), sym("nw_r"), 2], 64]]], [sym("warm"), sym("i64"), [sym("sym-addr"), "acr_slab_warm_count"]], [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_slab_lock"]], [sym("gb"), sym("i64"), [sym("sym-addr"), "acr_slab_batches"]], [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_slab_free"]], [sym("sp_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 256]]], [sym("epfd"), sym("i64"), -1], [sym("trim_ok"), sym("i64"), 0]], xa_acr_rt_core_idle_epfd(), [sym("if"), [sym("<="), sym("pcap"), 16], [sym("let"), [[sym("mslot"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48], 124064]]], [sym("while"), [sym("and"), [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], sym("pcap")], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], [sym("let*"), [[sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]], [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 112]], [sym("s0"), sym("i64"), [sym("-"), [sym("-"), sym("b"), sym("ssz")], 2560]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0, sym("nxt")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], 1]], [sym("call-void"), "rt_acr_madvise_inward", sym("s0"), [sym("+"), sym("s0"), sym("slot_sz")]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("call-void"), "rt_acr_slab_cold_push_locked", sym("s0")], [sym("call-void"), "rt_spin_unlock", sym("lk")]]]]], [sym("if"), [sym("or"), [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("warm")], 0], sym("keep")], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_batches"]], 0], 0]], [sym("set!"), sym("trim_ok"), [sym("call"), "rt_acr_slab_trim_ready"]]], [sym("while"), [sym("and"), [sym("!="), sym("trim_ok"), 0], [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("warm")], 0], sym("keep")], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], [sym("let"), [[sym("batch"), sym("i64"), 0], [sym("cnt"), sym("i64"), 0]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 32], sym("wseq_s")], [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("warm")], 0], sym("keep")]], [sym("set!"), sym("batch"), [sym("call"), "rt_acr_slab_detach_excess", sym("gb"), sym("fp"), sym("keep")]]], [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("if"), [sym("=="), sym("batch"), 0], [sym("break")]], [sym("let"), [[sym("cur"), sym("i64"), sym("batch")]], [sym("while"), [sym("!="), sym("cur"), 0], [sym("let"), [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112]], [sym("s0"), sym("i64"), [sym("-"), [sym("-"), sym("cur"), sym("ssz")], 2560]]], [sym("call-void"), "rt_acr_madvise_inward", sym("s0"), [sym("+"), sym("s0"), sym("slot_sz")]], [sym("if"), [sym("<"), sym("cnt"), 32], [sym("progn"), [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("sp_buf")], sym("cnt"), 8, 0, sym("s0")], [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1]]], [sym("progn"), [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("call-void"), "rt_acr_slab_cold_push_locked", sym("s0")], [sym("call-void"), "rt_spin_unlock", sym("lk")]]], [sym("set!"), sym("cur"), sym("nxt")]]]], [sym("if"), [sym(">"), sym("cnt"), 0], [sym("progn"), [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("let"), [[sym("j"), sym("i64"), 0]], [sym("while"), [sym("<"), sym("j"), sym("cnt")], [sym("call-void"), "rt_acr_slab_cold_push_locked", [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("sp_buf")], sym("j"), 8, 0]], [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]]], [sym("call-void"), "rt_spin_unlock", sym("lk")]]]]], [sym("let"), [[sym("tlk"), sym("i64"), [sym("sym-addr"), "acr_tcp_lock"]], [sym("tgb"), sym("i64"), [sym("sym-addr"), "acr_tcp_batches"]], [sym("keep_b"), sym("i64"), [sym("if"), [sym("<="), sym("pcap"), 16], 0, [sym("if"), [sym(">"), sym("nw_r"), 16], [sym("shr"), [sym("+"), sym("nw_r"), 15], 4], 2]]]], [sym("while"), [sym("and"), [sym("!="), sym("trim_ok"), 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tgb")], 0], 0], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], [sym("let"), [[sym("tb"), sym("i64"), 0]], [sym("call-void"), "rt_spin_lock", sym("tlk")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 32], sym("wseq_s")], [sym("let"), [[sym("prev"), sym("i64"), 0], [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tgb")], 0]], [sym("seen"), sym("i64"), 0]], [sym("while"), [sym("and"), [sym("!="), sym("cur"), 0], [sym("<"), sym("seen"), sym("keep_b")]], [sym("set!"), sym("prev"), sym("cur")], [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), 122952]], 0]], [sym("set!"), sym("seen"), [sym("+"), sym("seen"), 1]]], [sym("if"), [sym("and"), [sym("!="), sym("cur"), 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), 122992]], 0], 0]], [sym("let"), [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), 122952]], 0]]], [sym("if"), [sym("=="), sym("prev"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tgb")], 0, sym("nxt")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("prev"), 122952]], 0, sym("nxt")]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), 122952]], 0, 0], [sym("set!"), sym("tb"), sym("cur")]]]]], [sym("call-void"), "rt_spin_unlock", sym("tlk")], [sym("if"), [sym("=="), sym("tb"), 0], [sym("break")]], [sym("let"), [[sym("c"), sym("i64"), sym("tb")]], [sym("while"), [sym("!="), sym("c"), 0], [sym("let"), [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("c"), 122944]], 0]]], [sym("call-void"), "rt_acr_tc_drop_cold_pages", sym("c")], [sym("set!"), sym("c"), sym("nx")]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tb"), 122992]], 0, 1], [sym("call-void"), "rt_spin_lock", sym("tlk")], [sym("let"), [[sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tgb")], 0]]], [sym("if"), [sym("=="), sym("tail"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tgb")], 0, sym("tb")], [sym("progn"), [sym("while"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tail"), 122952]], 0], 0], [sym("set!"), sym("tail"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tail"), 122952]], 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tail"), 122952]], 0, sym("tb")]]]], [sym("call-void"), "rt_spin_unlock", sym("tlk")]]]], [sym("if"), [sym("!="), sym("trim_ok"), 0], [sym("if"), [sym("and"), [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("warm")], 0], sym("keep")], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_trim_ns"]], 0, 0]]], [sym("call-void"), "rt_acr_msg_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], [sym("call-void"), "rt_acr_old_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], [sym("call-void"), "rt_acr_nur_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")]]]]

# Emit batch and TC acquisition plus cold-page advice.
# local
def xa_acr_rt_core_tc_pool_get():
    return [
        [
            sym("routine"),
            "rt_acr_glob_pop",
            [
                [sym("fp"), sym("i64")],
                [sym("gbatch"), sym("i64")],
                [sym("link"), sym("i64")],
                [sym("blink"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]]],
                [
                    sym("if"),
                    [sym("!="), sym("h"), 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("fp")],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("h"), sym("link")]], 0]
                        ],
                        [sym("ret"), sym("h")]
                    ]
                ]
            ],
            [
                sym("let"),
                [[sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gbatch")], 0]]],
                [sym("if"), [sym("=="), sym("b"), 0], [sym("ret"), 0]],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("gbatch")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), sym("blink")]], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("fp")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), sym("link")]], 0]
                ],
                [sym("ret"), sym("b")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tc_bump",
            [[sym("cp"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("while"),
                [sym("=="), 0, 0],
                [
                    sym("let*"),
                    [
                        [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0]],
                        [sym("slot"), sym("i64"), [sym("and"), sym("cur"), 63]]
                    ],
                    [sym("if"), [sym("or"), [sym("=="), sym("cur"), 0], [sym("=="), sym("slot"), 32]], [sym("ret"), 0]],
                    [
                        sym("let-mv"),
                        [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
                        [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0, sym("cur"), [sym("+"), sym("cur"), 1]],
                        [
                            sym("if"),
                            sym("ok"),
                            [sym("ret"), [sym("+"), [sym("-"), sym("cur"), sym("slot")], [sym("*"), sym("slot"), 135168]]]
                        ]
                    ]
                ]
            ],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_acr_tc_get_ex",
            None,
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_tcp_lock"]],
                    [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_tcp_free"]],
                    [sym("batches"), sym("i64"), [sym("sym-addr"), "acr_tcp_batches"]],
                    [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_tcp_cur"]],
                    [
                        sym("mw"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ],
                    [
                        sym("mslot"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("mw"), 0],
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48], 124088],
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("mslot"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("tc"),
                                sym("i64"),
                                [sym("call"), "rt_acr_mag_pop", sym("mslot"), 122944, 122952, sym("lk"), sym("batches")]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("tc"), 0], [sym("ret"), sym("tc"), 0]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0], 0],
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("batches")], 0], 0]
                    ],
                    [
                        sym("let"),
                        [[sym("tc"), sym("i64"), [sym("call"), "rt_acr_tc_bump", sym("cp")]]],
                        [sym("if"), [sym("!="), sym("tc"), 0], [sym("ret"), sym("tc"), 1]]
                    ]
                ],
                [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                [
                    sym("let"),
                    [[sym("tc"), sym("i64"), [sym("call"), "rt_acr_glob_pop", sym("fp"), sym("batches"), 122944, 122952]]],
                    [
                        sym("if"),
                        [sym("!="), sym("tc"), 0],
                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("tc"), 0]]
                    ]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("tc"), sym("i64"), [sym("call"), "rt_acr_tc_bump", sym("cp")]]],
                        [
                            sym("if"),
                            [sym("!="), sym("tc"), 0],
                            [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("tc"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_growing"]], 0],
                            0
                        ],
                        [
                            sym("progn"),
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_growing"]], 0, 1],
                            [sym("call-void"), "rt_spin_unlock", sym("lk")],
                            [
                                sym("let"),
                                [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 4325376, 3, 34, -1, 0]]],
                                [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_growing"]], 0, 0],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                                    [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), 0, 0]]
                                ],
                                [
                                    sym("impl"),
                                    [
                                        sym("acr-lib"),
                                        [sym("call-void"), "rt_acr_lib_track", sym("m"), [sym("or"), 4325376, [sym("shl"), 1, 62]]]
                                    ]
                                ],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0, [sym("+"), sym("m"), 1]],
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("ret"), sym("m"), 1]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                    [
                        sym("let"),
                        [[sym("spn"), sym("i64"), 0]],
                        [
                            sym("while"),
                            [
                                sym("!="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_growing"]], 0],
                                0
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("spn"), 64],
                                [sym("progn"), [sym("spin-hint")], [sym("set!"), sym("spn"), [sym("+"), sym("spn"), 1]]],
                                [sym("progn"), [sym("sys-void"), sym("sched_yield")], [sym("set!"), sym("spn"), 0]]
                            ]
                        ]
                    ],
                    [sym("call-void"), "rt_acr_pool_lock", sym("lk")]
                ],
                [sym("ret"), 0, 0]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tc_get",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("tc"), sym("i64")], [sym("_fresh"), sym("i64")]],
                [sym("call"), "rt_acr_tc_get_ex"],
                [sym("ret"), sym("tc")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_madvise_pages",
            [[sym("lo"), sym("i64")], [sym("hi"), sym("i64")], [sym("pg"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("a"),
                        sym("i64"),
                        [sym("and"), [sym("+"), sym("lo"), [sym("-"), sym("pg"), 1]], [sym("-"), 0, sym("pg")]]
                    ],
                    [sym("b"), sym("i64"), [sym("and"), sym("hi"), [sym("-"), 0, sym("pg")]]]
                ],
                [sym("if"), [sym("u>="), sym("a"), sym("b")], [sym("ret"), 0]],
                [sym("ret"), [sym("call"), "rt_acr_madvise", sym("a"), [sym("-"), sym("b"), sym("a")], 4]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_pagesz",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("pg"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_pgsz"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("pg"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("pg"), [sym("call"), "rt_acr_probe_pagesz"]],
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_pgsz"]],
                            0,
                            [sym("if"), [sym("=="), sym("pg"), 0], -1, sym("pg")]
                        ]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym("<"), sym("pg"), 0], 0, sym("pg")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_madvise_inward",
            [[sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("pg"), sym("i64"), 0]],
                [
                    sym("impl"),
                    [sym("apple"), [sym("set!"), sym("pg"), 16384]],
                    [sym("portable"), [sym("set!"), sym("pg"), [sym("call"), "rt_acr_pagesz"]]]
                ],
                [sym("ret"), [sym("call"), "rt_acr_madvise_pages", sym("lo"), sym("hi"), sym("pg")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tc_drop_cold_pages",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("pg"), sym("i64"), 0],
                    [
                        sym("room"),
                        sym("i64"),
                        [
                            sym("if"),
                            [
                                sym("u<"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69936]], 0],
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69944]], 0]
                            ],
                            1,
                            0
                        ]
                    ]
                ],
                [
                    sym("impl"),
                    [sym("apple"), [sym("set!"), sym("pg"), 16384]],
                    [sym("portable"), [sym("set!"), sym("pg"), [sym("call"), "rt_acr_pagesz"]]]
                ],
                [sym("if"), [sym("=="), sym("pg"), 0], [sym("ret")]],
                [
                    sym("if"),
                    [sym("!="), sym("room"), 0],
                    [
                        sym("progn"),
                        [sym("call-void"), "rt_acr_madvise_pages", sym("tc"), [sym("+"), sym("tc"), 69632], sym("pg")],
                        [
                            sym("call-void"),
                            "rt_acr_madvise_pages",
                            [sym("+"), sym("tc"), 73760],
                            [sym("+"), sym("tc"), 122880],
                            sym("pg")
                        ]
                    ],
                    [sym("call-void"), "rt_acr_madvise_pages", sym("tc"), [sym("+"), sym("tc"), 122880], sym("pg")]
                ],
                [sym("ret")]
            ]
        ]
    ]

# Emit TC pooling, acquisition policy, and state snapshots.
# local
def xa_acr_rt_core_tc_pool_state():
    return [
        [
            sym("routine"),
            "rt_acr_tc_put",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_tcp_lock"]],
                    [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_tcp_free"]],
                    [
                        sym("mw"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ],
                    [
                        sym("mslot"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("mw"), 0],
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48], 124088],
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("mslot"), 0],
                        [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0], 64]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("mslot"), 24]]],
                            [sym("d"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("dp"), 0], 1]]
                        ],
                        [
                            sym("if"),
                            [sym("<="), sym("d"), -16],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), sym("dp"), 0, 0],
                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0, sym("d")]
                            ],
                            [sym("store"), sym("i64"), sym("dp"), 0, sym("d")]
                        ]
                    ],
                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0, -1]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 123000]], 0, 0],
                [
                    sym("if"),
                    [
                        sym("<="),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0],
                        16
                    ],
                    [sym("call-void"), "rt_acr_tc_drop_cold_pages", sym("tc")]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("mslot"), 0],
                    [
                        sym("progn"),
                        [
                            sym("call-void"),
                            "rt_acr_mag_push",
                            sym("mslot"),
                            sym("tc"),
                            122944,
                            122952,
                            sym("lk"),
                            [sym("sym-addr"), "acr_tcp_batches"]
                        ],
                        [sym("ret")]
                    ]
                ],
                [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 122944]],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, sym("tc")],
                [sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tc_fresh",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("tc"), sym("i64")], [sym("fresh"), sym("i64")]],
                [sym("call"), "rt_acr_tc_alloc_ex"],
                [sym("if"), [sym("=="), sym("tc"), 0], [sym("ret"), 0]],
                [sym("if"), [sym("=="), sym("fresh"), 0], [sym("call-void"), "rt_acr_clear_tc", sym("tc")]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 0, sym("tc")],
                [sym("ret"), sym("tc")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tc_alloc_ex",
            None,
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("tc"), sym("i64")], [sym("fresh"), sym("i64")]],
                [sym("call"), "rt_acr_tc_get_ex"],
                [
                    sym("if"),
                    [sym("!="), sym("tc"), 0],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("=="), sym("fresh"), 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992]], 0, 0]
                        ],
                        [
                            sym("let"),
                            [[sym("mslot"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 124088]]],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("mslot"), 0],
                                    [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0], 64]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("mslot"), 24]]],
                                        [sym("d"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("dp"), 0], 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("d"), 16],
                                        [
                                            sym("progn"),
                                            [sym("store"), sym("i64"), sym("dp"), 0, 0],
                                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0, sym("d")]
                                        ],
                                        [sym("store"), sym("i64"), sym("dp"), 0, sym("d")]
                                    ]
                                ],
                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0, 1]
                            ]
                        ]
                    ]
                ],
                [sym("ret"), sym("tc"), sym("fresh")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tc_alloc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let-mv"),
                [[sym("tc"), sym("i64")], [sym("_fresh"), sym("i64")]],
                [sym("call"), "rt_acr_tc_alloc_ex"],
                [sym("ret"), sym("tc")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_fn_needs_tc",
            [[sym("fn"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fn")], 4]],
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("hp"), sym("i64"), [sym("hp-get")]],
                    [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                    [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]]
                ],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [
                                sym("and"),
                                [sym("!="), sym("ns"), 0],
                                [sym("u>="), sym("obj"), sym("ns")],
                                [sym("u<"), sym("obj"), sym("hp")]
                            ],
                            [
                                sym("and"),
                                [sym("!="), sym("os"), 0],
                                [sym("u>="), sym("obj"), sym("os")],
                                [sym("u<"), sym("obj"), sym("ob")]
                            ]
                        ],
                        1,
                        0
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tc_clean",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
                [
                    sym("ret"),
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 208], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 200], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 320], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 400], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 65472], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 65496], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 69632], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 70040], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 70056], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 70064], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 73696], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 73704], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 122904], 0],
                            [sym("!="), [sym("load"), sym("i64"), sym("tp"), 122984], 0]
                        ],
                        0,
                        1
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tc_snapshot",
            [[sym("tc"), sym("i64")], [sym("b"), sym("i64")], [sym("restore"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("restore"), 0],
                [
                    sym("progn"),
                    [sym("memcpy"), [sym("i64->ptr"), sym("b")], [sym("i64->ptr"), [sym("+"), sym("tc"), 122880]], 112],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("b"), 112]],
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 8]],
                        504
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("b"), 616]],
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 63392]],
                        32
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("b"), 648]],
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 65472]],
                        64
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("b"), 712]],
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 69632]],
                        168
                    ]
                ],
                [
                    sym("progn"),
                    [sym("memcpy"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122880]], [sym("i64->ptr"), sym("b")], 112],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 8]],
                        [sym("i64->ptr"), [sym("+"), sym("b"), 112]],
                        504
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 63392]],
                        [sym("i64->ptr"), [sym("+"), sym("b"), 616]],
                        32
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 65472]],
                        [sym("i64->ptr"), [sym("+"), sym("b"), 648]],
                        64
                    ],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("tc"), 69632]],
                        [sym("i64->ptr"), [sym("+"), sym("b"), 712]],
                        168
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 0, sym("tc")]
                ]
            ]
        ]
    ]

# Emit allocation and recycling for compact parked-actor blocks.
# local
def xa_acr_rt_core_compact_blocks():
    return [
        [
            sym("routine"),
            "rt_acr_cblk_alloc",
            [[sym("cls"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cblk_lock"]],
                    [sym("fp"), sym("i64"), [sym("+"), [sym("sym-addr"), "acr_cblk_free"], [sym("shl"), sym("cls"), 3]]],
                    [
                        sym("gb"),
                        sym("i64"),
                        [sym("+"), [sym("sym-addr"), "acr_cblk_batches"], [sym("shl"), sym("cls"), 3]]
                    ],
                    [sym("bsz"), sym("i64"), [sym("shl"), [sym("+"), sym("cls"), 1], 6]],
                    [
                        sym("mw"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ],
                    [
                        sym("stc"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("mw"), 0],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48],
                            0
                        ]
                    ],
                    [
                        sym("mslot"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("stc"), 0],
                            [sym("+"), sym("stc"), [sym("+"), 124128, [sym("shl"), sym("cls"), 4]]],
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("mslot"), 0],
                    [
                        sym("let"),
                        [[sym("mb"), sym("i64"), [sym("call"), "rt_acr_mag_pop", sym("mslot"), 0, 8, sym("lk"), sym("gb")]]],
                        [sym("if"), [sym("!="), sym("mb"), 0], [sym("ret"), sym("mb")]],
                        [
                            sym("if"),
                            [sym("<"), sym("cls"), 31],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("ub"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_acr_mag_pop",
                                            [sym("+"), sym("mslot"), 16],
                                            0,
                                            8,
                                            sym("lk"),
                                            [sym("+"), sym("gb"), 8]
                                        ]
                                    ]
                                ],
                                [sym("if"), [sym("!="), sym("ub"), 0], [sym("ret"), sym("ub")]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("bp"), sym("i64"), [sym("+"), sym("stc"), 124640]],
                                [sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0]]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), sym("p"), 0],
                                    [
                                        sym("u>"),
                                        [sym("+"), sym("p"), sym("bsz")],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 8]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 262144, 3, 32802, -1, 0]]],
                                    [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), 0]],
                                    [sym("set!"), sym("p"), sym("m")],
                                    [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_track", sym("m"), 262144]]],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bp")], 8, [sym("+"), sym("m"), 262144]]
                                ]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0, [sym("+"), sym("p"), sym("bsz")]],
                            [sym("ret"), sym("p")]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                [
                    sym("let"),
                    [[sym("gbk"), sym("i64"), [sym("call"), "rt_acr_glob_pop", sym("fp"), sym("gb"), 0, 8]]],
                    [
                        sym("if"),
                        [sym("!="), sym("gbk"), 0],
                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("gbk")]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("p"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_ptr"]], 0]
                        ],
                        [
                            sym("e"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_end"]], 0]
                        ],
                        [sym("drop_m"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("p"), 0], [sym("u>"), [sym("+"), sym("p"), sym("bsz")], sym("e")]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_spin_unlock", sym("lk")],
                            [
                                sym("let"),
                                [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 1048576, 3, 34, -1, 0]]],
                                [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), 0]],
                                [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                [
                                    sym("set!"),
                                    sym("p"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_ptr"]], 0]
                                ],
                                [
                                    sym("set!"),
                                    sym("e"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_end"]], 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("p"), 0], [sym("u<="), [sym("+"), sym("p"), sym("bsz")], sym("e")]],
                                    [sym("set!"), sym("drop_m"), sym("m")],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("p"), sym("m")],
                                        [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_track", sym("m"), 1048576]]],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_end"]],
                                            0,
                                            [sym("+"), sym("m"), 1048576]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_ptr"]],
                        0,
                        [sym("+"), sym("p"), sym("bsz")]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                    [sym("if"), [sym("!="), sym("drop_m"), 0], [sym("sys-void"), sym("munmap"), sym("drop_m"), 1048576]],
                    [sym("ret"), sym("p")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_cblk_pop_free",
            [[sym("cls"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cblk_lock"]],
                    [sym("fp"), sym("i64"), [sym("+"), [sym("sym-addr"), "acr_cblk_free"], [sym("shl"), sym("cls"), 3]]],
                    [
                        sym("gb"),
                        sym("i64"),
                        [sym("+"), [sym("sym-addr"), "acr_cblk_batches"], [sym("shl"), sym("cls"), 3]]
                    ],
                    [
                        sym("mslot"),
                        sym("i64"),
                        [sym("call"), "rt_acr_mag_slot", [sym("+"), 124128, [sym("shl"), sym("cls"), 4]]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("mslot"), 0],
                    [
                        sym("let"),
                        [[sym("mb"), sym("i64"), [sym("call"), "rt_acr_mag_pop", sym("mslot"), 0, 8, sym("lk"), sym("gb")]]],
                        [sym("if"), [sym("!="), sym("mb"), 0], [sym("ret"), sym("mb")]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0], 0],
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0], 0]
                    ],
                    [sym("ret"), 0]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("let"),
                    [[sym("gbk"), sym("i64"), [sym("call"), "rt_acr_glob_pop", sym("fp"), sym("gb"), 0, 8]]],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                    [sym("ret"), sym("gbk")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_cblk_shrink",
            [
                [sym("act"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("ncls"), sym("i64")],
                [sym("used_bytes"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("cls"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 0]],
                    [sym("bp"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 124640]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("bp"), 0],
                        [sym("<"), sym("ncls"), 0],
                        [sym(">="), sym("ncls"), sym("cls")]
                    ],
                    [sym("ret")]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("newest"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("=="),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0],
                                    [sym("+"), sym("b"), [sym("shl"), [sym("+"), sym("cls"), 1], 6]]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("mslot"),
                            sym("i64"),
                            [sym("call"), "rt_acr_mag_slot", [sym("+"), 124128, [sym("shl"), sym("ncls"), 4]]]
                        ],
                        [
                            sym("has_free"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("mslot"), 0],
                                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0], 0]
                                    ],
                                    [
                                        sym("!="),
                                        [
                                            sym("load-acq"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_cblk_batches"], [sym("shl"), sym("ncls"), 3]]],
                                            0
                                        ],
                                        0
                                    ],
                                    [
                                        sym("!="),
                                        [
                                            sym("load-acq"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_cblk_free"], [sym("shl"), sym("ncls"), 3]]],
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
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("has_free"), 0],
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 16], 0]
                        ],
                        [
                            sym("let"),
                            [[sym("nb"), sym("i64"), [sym("call"), "rt_acr_cblk_pop_free", sym("ncls")]]],
                            [
                                sym("if"),
                                [sym("!="), sym("nb"), 0],
                                [
                                    sym("progn"),
                                    [sym("memcpy"), [sym("i64->ptr"), sym("nb")], [sym("i64->ptr"), sym("b")], sym("used_bytes")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nb")], 0, sym("ncls")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 248, sym("nb")],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("newest"), 0],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0, sym("b")],
                                        [sym("call-void"), "rt_acr_cblk_free", sym("b")]
                                    ],
                                    [sym("ret")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("newest"), 0],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("bp")],
                                0,
                                [sym("+"), sym("b"), [sym("shl"), [sym("+"), sym("ncls"), 1], 6]]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("b")], 0, sym("ncls")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_cblk_free",
            [[sym("b"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cls"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 0]],
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cblk_lock"]],
                    [sym("fp"), sym("i64"), [sym("+"), [sym("sym-addr"), "acr_cblk_free"], [sym("shl"), sym("cls"), 3]]],
                    [
                        sym("mw"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ],
                    [
                        sym("mslot"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("mw"), 0],
                            [
                                sym("+"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48],
                                [sym("+"), 124128, [sym("shl"), sym("cls"), 4]]
                            ],
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("mslot"), 0],
                    [
                        sym("progn"),
                        [
                            sym("call-void"),
                            "rt_acr_mag_push",
                            sym("mslot"),
                            sym("b"),
                            0,
                            8,
                            sym("lk"),
                            [sym("+"), [sym("sym-addr"), "acr_cblk_batches"], [sym("shl"), sym("cls"), 3]]
                        ],
                        [sym("ret")]
                    ]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("b")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, sym("b")],
                [sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ]
    ]

# Emit the per-worker message-node magazine: a lock-free [head, count] list at sched TC+127600 that refills from
# and spills to acr_msg_batches in B-node batches (B = 32 x 4 KiB on x86-64, 8 x 16 KiB on AArch64), so steady fanout
# takes acr_msg_lock once per B nodes. A magazine keeps at most 2B nodes (256 KiB) warm per worker and is never trimmed;
# the global pool counts only nodes on acr_msg_head and acr_msg_batches (acr_msg_cnt = |head| + B * |batches|).
# local
def xa_acr_rt_core_msg_mag():
    return [
        [
            sym("routine"),
            "rt_acr_msg_mag",
            [[sym("cap"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("<"), sym("cap"), 512], [sym("ret"), 0]],
            [sym("tailcall"), "rt_acr_mag_slot", 127600]
        ],
        [
            sym("routine"),
            "rt_acr_msg_node_init",
            [[sym("n"), sym("i64")], [sym("nsz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 0, 0],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 8, sym("nsz")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 16, 0],
            [sym("ret"), sym("n")]
        ],
        [
            sym("routine"),
            "rt_acr_msg_refill",
            [[sym("ms"), sym("i64")], [sym("nsz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]],
                    [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_msg_head"]],
                    [sym("gb"), sym("i64"), [sym("sym-addr"), "acr_msg_batches"]],
                    [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]],
                    [sym("ga"), sym("i64"), [sym("sym-addr"), "acr_msg_gact"]],
                    [sym("bsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 8, 32]],
                    [sym("fst"), sym("i64"), 0],
                    [sym("n"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0], 0],
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0], 0]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                    [sym("call-void"), "rt_spin_lock", sym("lk")]
                ],
                [sym("set!"), sym("fst"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0]],
                [
                    sym("if"),
                    [sym("!="), sym("fst"), 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("gb")],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fst")], 8]
                        ],
                        [sym("set!"), sym("n"), sym("bsz")]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]],
                            [sym("lst"), sym("i64"), 0]
                        ],
                        [sym("set!"), sym("fst"), sym("cur")],
                        [
                            sym("while"),
                            [sym("and"), [sym("!="), sym("cur"), 0], [sym("<"), sym("n"), sym("bsz")]],
                            [sym("set!"), sym("lst"), sym("cur")],
                            [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("lst"), 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("lst")], 0, 0]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, sym("cur")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("n"), 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("ca")],
                            0,
                            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0], sym("n")]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("ga")],
                            0,
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ga")], 0], 1]
                        ]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                [sym("if"), [sym("=="), sym("n"), 0], [sym("ret"), 0]],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("ms")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fst")], 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8, [sym("-"), sym("n"), 1]],
                [sym("tailcall"), "rt_acr_msg_node_init", sym("fst"), sym("nsz")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_msg_spill",
            [[sym("ms"), sym("i64")], [sym("cap"), sym("i64")], [sym("nsz"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0]],
                    [sym("lst"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0]],
                    [sym("bsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 8, 32]],
                    [sym("i"), sym("i64"), 1],
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]],
                    [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("bsz")],
                    [sym("set!"), sym("lst"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lst")], 0]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("ms")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lst")], 0]
                ],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("ms")],
                    8,
                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8], sym("bsz")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("lst")], 0, 0],
                [
                    sym("if"),
                    [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                    [sym("call-void"), "rt_spin_lock", sym("lk")]
                ],
                [
                    sym("let"),
                    [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0]]],
                    [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("cnt"), sym("bsz")], sym("cap")],
                        [
                            sym("let"),
                            [
                                [sym("gb"), sym("i64"), [sym("sym-addr"), "acr_msg_batches"]],
                                [sym("ga"), sym("i64"), [sym("sym-addr"), "acr_msg_gact"]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("b")],
                                8,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0, sym("b")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0, [sym("+"), sym("cnt"), sym("bsz")]],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("ga")],
                                0,
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ga")], 0], 1]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                            [sym("ret")]
                        ]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                [
                    sym("while"),
                    [sym("!="), sym("b"), 0],
                    [
                        sym("let"),
                        [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 0]]],
                        [sym("sys-void"), sym("munmap"), sym("b"), sym("nsz")],
                        [sym("set!"), sym("b"), sym("nx")]
                    ]
                ]
            ]
        ]
    ]

# Emit ACR-dedicated message-node pool (page-size-aware 16 MiB default cap, overridable via
# ALIEN_ACR_MSG_POOL_CAP) and wire encoder so high-fanout non-immediate bursts reuse nodes without
# 256-node munmap TLB shootdowns or touching stock w2_par.
# local
def xa_acr_rt_core_msg_pool():
    return [
        [
            sym("routine"),
            "rt_acr_msg_alloc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]],
                    [
                        sym("raw_cap"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cap"]], 0]
                    ],
                    [
                        sym("cap"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym(">"), sym("raw_cap"), 0],
                            [sym("-"), sym("raw_cap"), 1],
                            [sym("if"), [sym("=="), [sym("arch-id")], 1], 1024, 4096]
                        ]
                    ],
                    [sym("ms"), sym("i64"), [sym("call"), "rt_acr_msg_mag", sym("cap")]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("ms"), 0],
                    [
                        sym("let"),
                        [[sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0]]],
                        [
                            sym("if"),
                            [sym("!="), sym("h"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("ms")],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("ms")],
                                    8,
                                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8], 1]
                                ],
                                [sym("tailcall"), "rt_acr_msg_node_init", sym("h"), sym("nsz")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("r"), sym("i64"), [sym("call"), "rt_acr_msg_refill", sym("ms"), sym("nsz")]]],
                            [sym("if"), [sym("!="), sym("r"), 0], [sym("ret"), sym("r")]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [
                                sym("!="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_head"]], 0],
                                0
                            ],
                            [
                                sym("!="),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_batches"]], 0],
                                0
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]], [sym("n"), sym("i64"), 0]],
                            [
                                sym("if"),
                                [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                [sym("call-void"), "rt_spin_lock", sym("lk")]
                            ],
                            [
                                sym("set!"),
                                sym("n"),
                                [
                                    sym("call"),
                                    "rt_acr_glob_pop",
                                    [sym("sym-addr"), "acr_msg_head"],
                                    [sym("sym-addr"), "acr_msg_batches"],
                                    0,
                                    8
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("n"), 0],
                                [
                                    sym("let"),
                                    [
                                        [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]],
                                        [sym("ga"), sym("i64"), [sym("sym-addr"), "acr_msg_gact"]]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("ca")],
                                        0,
                                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0], 1]
                                    ],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("ga")],
                                        0,
                                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ga")], 0], 1]
                                    ]
                                ]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                            [
                                sym("if"),
                                [sym("!="), sym("n"), 0],
                                [sym("tailcall"), "rt_acr_msg_node_init", sym("n"), sym("nsz")]
                            ]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_acr_msg_alloc_fresh", sym("ms"), sym("cap"), sym("nsz")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_msg_alloc_fresh",
            [[sym("ms"), sym("i64")], [sym("cap"), sym("i64")], [sym("nsz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("nsh"), sym("i64"), [sym("if"), [sym("=="), sym("nsz"), 16384], 14, 12]],
                    [sym("nper"), sym("i64"), [sym("shr"), 65536, sym("nsh")]],
                    [sym("bm"), sym("i64"), [sym("sys"), sym("mmap"), 0, 65536, 3, 34, -1, 0]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("bm"), 0], [sym("u>"), sym("bm"), -4096]],
                    [sym("tailcall"), "rt_w2p_msg_alloc", 0]
                ],
                [
                    sym("let"),
                    [[sym("k"), sym("i64"), 1]],
                    [
                        sym("while"),
                        [sym("<"), sym("k"), [sym("-"), sym("nper"), 1]],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("bm"), [sym("shl"), sym("k"), sym("nsh")]]],
                            0,
                            [sym("+"), sym("bm"), [sym("shl"), [sym("+"), sym("k"), 1], sym("nsh")]]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("ms"), 0],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0, [sym("+"), sym("bm"), sym("nsz")]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8, [sym("-"), sym("nper"), 1]],
                        [sym("tailcall"), "rt_acr_msg_node_init", sym("bm"), sym("nsz")]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]],
                        [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_msg_head"]],
                        [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                        [sym("call-void"), "rt_spin_lock", sym("lk")]
                    ],
                    [
                        sym("let"),
                        [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0]]],
                        [
                            sym("if"),
                            [sym("<"), [sym("+"), sym("cnt"), [sym("-"), sym("nper"), 1]], sym("cap")],
                            [
                                sym("let"),
                                [[sym("ga"), sym("i64"), [sym("sym-addr"), "acr_msg_gact"]]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("bm"), [sym("-"), 65536, sym("nsz")]]],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, [sym("+"), sym("bm"), sym("nsz")]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("ca")],
                                    0,
                                    [sym("+"), sym("cnt"), [sym("-"), sym("nper"), 1]]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("ga")],
                                    0,
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ga")], 0], 1]
                                ],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0]
                            ],
                            [
                                sym("progn"),
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                                [sym("sys-void"), sym("munmap"), [sym("+"), sym("bm"), sym("nsz")], [sym("-"), 65536, sym("nsz")]]
                            ]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_acr_msg_node_init", sym("bm"), sym("nsz")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_msg_free",
            [[sym("msg"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("msg"), 0], [sym("ret")]],
            [
                sym("let*"),
                [
                    [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 16]],
                    [sym("ab"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 8]],
                    [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]],
                    [
                        sym("raw_cap"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cap"]], 0]
                    ],
                    [
                        sym("cap"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym(">"), sym("raw_cap"), 0],
                            [sym("-"), sym("raw_cap"), 1],
                            [sym("if"), [sym("=="), [sym("arch-id")], 1], 1024, 4096]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("=="), [sym("and"), sym("fl"), 3746994889972252672], 0],
                        [sym("=="), sym("ab"), sym("nsz")]
                    ],
                    [
                        sym("let"),
                        [[sym("ms"), sym("i64"), [sym("call"), "rt_acr_msg_mag", sym("cap")]]],
                        [
                            sym("if"),
                            [sym("!="), sym("ms"), 0],
                            [
                                sym("let"),
                                [[sym("c"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8], 1]]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("msg")],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0, sym("msg")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8, sym("c")],
                                [
                                    sym("if"),
                                    [sym("<"), sym("c"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16, 64]],
                                    [sym("ret")]
                                ],
                                [sym("tailcall"), "rt_acr_msg_spill", sym("ms"), sym("cap"), sym("nsz")]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]],
                                [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_msg_head"]],
                                [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                [sym("call-void"), "rt_spin_lock", sym("lk")]
                            ],
                            [
                                sym("let"),
                                [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0]]],
                                [
                                    sym("if"),
                                    [sym("<"), sym("cnt"), sym("cap")],
                                    [
                                        sym("let"),
                                        [[sym("ga"), sym("i64"), [sym("sym-addr"), "acr_msg_gact"]]],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("msg")],
                                            0,
                                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]
                                        ],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, sym("msg")],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0, [sym("+"), sym("cnt"), 1]],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), sym("ga")],
                                            0,
                                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ga")], 0], 1]
                                        ],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                                        [sym("ret")]
                                    ]
                                ]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w2p_msg_free", sym("msg")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_wire_encode",
            [[sym("v"), sym("val")], [sym("is_remote"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("v")]],
            [
                sym("let"),
                [[sym("msg"), sym("i64"), [sym("call"), "rt_acr_msg_alloc"]]],
                [
                    sym("if"),
                    [sym("=="), sym("msg"), 0],
                    [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("est"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 56]]],
                        [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]]
                    ],
                    [sym("store"), sym("i64"), sym("ep"), 0, sym("msg")],
                    [sym("store"), sym("i64"), sym("ep"), 8, 0],
                    [
                        sym("store"),
                        sym("i64"),
                        sym("ep"),
                        16,
                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 8], 24]
                    ],
                    [sym("store"), sym("i64"), sym("ep"), 24, [sym("and"), sym("is_remote"), 255]],
                    [sym("store"), sym("i64"), sym("ep"), 32, 1],
                    [sym("store"), sym("i64"), sym("ep"), 40, 0],
                    [sym("store"), sym("i64"), sym("ep"), 48, [sym("shr"), sym("is_remote"), 8]],
                    [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("v"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("ep2"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
                            [sym("fmsg"), sym("i64"), [sym("load"), sym("i64"), sym("ep2"), 0]],
                            [sym("used"), sym("i64"), [sym("load"), sym("i64"), sym("ep2"), 8]],
                            [sym("ek"), sym("i64"), [sym("load"), sym("i64"), sym("ep2"), 40]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("fmsg"), 0],
                            [
                                sym("let"),
                                [[sym("old_fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fmsg")], 16]]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("fmsg")],
                                    16,
                                    [sym("or"), [sym("and"), sym("old_fl"), [sym("shl"), 1, 60]], sym("used")]
                                ],
                                [sym("ret"), sym("fmsg")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("ek"), 1],
                            [sym("call-void"), "rt_prim_oob"],
                            [
                                sym("if"),
                                [sym("=="), sym("ek"), 2],
                                [sym("call-void"), "rt_gc_oom"],
                                [
                                    sym("if"),
                                    [sym("=="), sym("ek"), 3],
                                    [sym("call-void"), "rt_sb_stack_err"],
                                    [
                                        sym("if"),
                                        [sym("=="), sym("ek"), 4],
                                        [sym("call-void"), "rt_sandbox_fuel_err"],
                                        [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_unser"]]
                                    ]
                                ]
                            ]
                        ],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]

# Emit ACR message-node pool shutdown drain (no-TC, for --acr --lib) and the hysteresis-gated idle trimmer.
# local
def xa_acr_rt_core_msg_pool_maint():
    return [
        [
            sym("routine"),
            "rt_acr_msg_pool_drain",
            None,
            sym("->"),
            None,
            [sym("attrs"), sym("noguard"), sym("no-tc")],
            [
                sym("let*"),
                [
                    [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]],
                    [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_lock"]]],
                    [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_msg_head"]],
                    [sym("gb"), sym("i64"), [sym("sym-addr"), "acr_msg_batches"]],
                    [sym("cur"), sym("i64"), 0],
                    [sym("bat"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("!="), [sym("xchg"), sym("i64"), sym("lp"), 0, 1], 0],
                    [sym("while"), [sym("!="), [sym("load-acq"), sym("i64"), sym("lp"), 0], 0], [sym("spin-hint")]]
                ],
                [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]],
                [sym("set!"), sym("bat"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cnt"]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_gact"]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_act"]], 0, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_ns"]], 0, 0],
                [sym("store-rel"), sym("i64"), sym("lp"), 0, 0],
                [
                    sym("while"),
                    [sym("!="), sym("bat"), 0],
                    [
                        sym("let"),
                        [[sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bat")], 8]]],
                        [
                            sym("while"),
                            [sym("!="), sym("bat"), 0],
                            [
                                sym("let"),
                                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bat")], 0]]],
                                [sym("call-void"), "rt_pal_munmap_raw", sym("bat"), sym("nsz")],
                                [sym("set!"), sym("bat"), sym("nx")]
                            ]
                        ],
                        [sym("set!"), sym("bat"), sym("nb")]
                    ]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let"),
                        [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                        [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("nsz")],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_msg_trim_ready",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("act"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_gact"]], 0]
                    ],
                    [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                    [
                        sym("ts"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_ns"]], 0]
                    ]
                ],
                [sym("if"), [sym("<="), sym("now"), 0], [sym("ret"), 1]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("ts"), 0],
                        [
                            sym("!="),
                            sym("act"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_act"]], 0]
                        ]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_act"]],
                            0,
                            sym("act")
                        ],
                        [
                            sym("store-rel"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_ns"]],
                            0,
                            sym("now")
                        ],
                        [sym("ret"), 0]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym(">="), [sym("-"), sym("now"), sym("ts")], 250000000], 1, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_msg_trim_due",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("keep"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 64, 256]],
                    [
                        sym("ts"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_ns"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("ts"), 0],
                        [
                            sym("<="),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cnt"]], 0],
                            sym("keep")
                        ]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("let"),
                    [
                        [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
                        [sym("due"), sym("i64"), [sym("+"), sym("ts"), 251000000]]
                    ],
                    [sym("if"), [sym("<="), sym("now"), 0], [sym("ret"), 0]],
                    [
                        sym("ret"),
                        [sym("if"), [sym(">"), sym("due"), sym("now")], sym("due"), [sym("+"), sym("now"), 10000000]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_msg_trim_detach",
            [[sym("keep"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]],
                    [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_msg_head"]],
                    [sym("gb"), sym("i64"), [sym("sym-addr"), "acr_msg_batches"]],
                    [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]],
                    [sym("batch"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                    [sym("call-void"), "rt_spin_lock", sym("lk")]
                ],
                [
                    sym("let"),
                    [
                        [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0]],
                        [sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym(">"), sym("cnt"), sym("keep")],
                            [sym("!="), sym("b"), 0],
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0], 0]
                        ],
                        [
                            sym("progn"),
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("gb")],
                                0,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 8]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("ca")],
                                0,
                                [sym("-"), sym("cnt"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 8, 32]]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                            [sym("ret"), sym("b")]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]],
                            [sym("n"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [
                                sym("and"),
                                [sym(">"), sym("cnt"), sym("keep")],
                                [sym("!="), sym("cur"), 0],
                                [sym("<"), sym("n"), 64]
                            ],
                            [
                                sym("let"),
                                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, sym("batch")],
                                [sym("set!"), sym("batch"), sym("cur")],
                                [sym("set!"), sym("cur"), sym("nxt")],
                                [sym("set!"), sym("cnt"), [sym("-"), sym("cnt"), 1]],
                                [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, sym("cur")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0, sym("cnt")]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                [sym("ret"), sym("batch")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_msg_pool_trim_idle",
            [
                [sym("w"), sym("i64")],
                [sym("wseq_s"), sym("i64")],
                [sym("dl"), sym("i64")],
                [sym("epfd"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]],
                    [sym("keep"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 64, 256]],
                    [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]],
                    [sym("done"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0], sym("keep")],
                    [sym("ret")]
                ],
                [sym("if"), [sym("=="), [sym("call"), "rt_acr_msg_trim_ready"], 0], [sym("ret")]],
                [
                    sym("while"),
                    [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0], sym("keep")],
                    [sym("if"), [sym("and"), [sym("=="), sym("w"), 0], [sym(">="), sym("done"), 256]], [sym("ret")]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("w"), 0],
                            [
                                sym("!="),
                                [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                                0
                            ]
                        ],
                        [sym("ret")]
                    ],
                    [
                        sym("let"),
                        [[sym("batch"), sym("i64"), [sym("call"), "rt_acr_msg_trim_detach", sym("keep")]]],
                        [sym("if"), [sym("=="), sym("batch"), 0], [sym("ret")]],
                        [
                            sym("while"),
                            [sym("!="), sym("batch"), 0],
                            [
                                sym("let"),
                                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("batch")], 0]]],
                                [sym("sys-void"), sym("munmap"), sym("batch"), sym("nsz")],
                                [sym("set!"), sym("batch"), sym("nxt")],
                                [sym("set!"), sym("done"), [sym("+"), sym("done"), 1]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the sparse TC encoding used for parked actors.
# local
def xa_acr_rt_core_sparse_snapshot():
    return [
        [
            sym("routine"),
            "rt_acr_nz_range",
            [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0], [sym("c"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("if"),
                        [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8, 0], 0],
                        [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("c")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_snap_nnz",
            [[sym("tc"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("+"),
                    [
                        sym("+"),
                        [
                            sym("+"),
                            [sym("call"), "rt_acr_nz_range", [sym("+"), sym("tc"), 122880], 14],
                            [sym("call"), "rt_acr_nz_range", [sym("+"), sym("tc"), 8], 63]
                        ],
                        [
                            sym("+"),
                            [sym("call"), "rt_acr_nz_range", [sym("+"), sym("tc"), 63392], 4],
                            [sym("call"), "rt_acr_nz_range", [sym("+"), sym("tc"), 65472], 8]
                        ]
                    ],
                    [sym("call"), "rt_acr_nz_range", [sym("+"), sym("tc"), 69632], 21]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_spk_pack",
            [
                [sym("p"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("bm"), sym("i64")],
                [sym("bit0"), sym("i64")],
                [sym("d"), sym("i64")],
                [sym("lim"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("d"), 0], [sym("ret"), 0]],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0], [sym("q"), sym("i64"), sym("d")]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let"),
                        [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8, 0]]],
                        [
                            sym("if"),
                            [sym("!="), sym("v"), 0],
                            [
                                sym("let*"),
                                [
                                    [sym("bit"), sym("i64"), [sym("+"), sym("bit0"), sym("i")]],
                                    [sym("wp"), sym("i64"), [sym("+"), sym("bm"), [sym("shl"), [sym("shr"), sym("bit"), 6], 3]]]
                                ],
                                [sym("if"), [sym("u>"), [sym("+"), sym("q"), 8], sym("lim")], [sym("ret"), 0]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("wp")],
                                    0,
                                    [
                                        sym("or"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0],
                                        [sym("shl"), 1, [sym("and"), sym("bit"), 63]]
                                    ]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("q")], 0, sym("v")],
                                [sym("set!"), sym("q"), [sym("+"), sym("q"), 8]]
                            ]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [sym("ret"), sym("q")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_spk_unpack",
            [
                [sym("p"), sym("i64")],
                [sym("n"), sym("i64")],
                [sym("bm"), sym("i64")],
                [sym("bit0"), sym("i64")],
                [sym("q0"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0], [sym("q"), sym("i64"), sym("q0")]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("n")],
                    [
                        sym("let*"),
                        [
                            [sym("bit"), sym("i64"), [sym("+"), sym("bit0"), sym("i")]],
                            [sym("sh"), sym("i64"), [sym("and"), sym("bit"), 63]],
                            [sym("room"), sym("i64"), [sym("-"), 64, sym("sh")]],
                            [
                                sym("take"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("<"), [sym("-"), sym("n"), sym("i")], sym("room")],
                                    [sym("-"), sym("n"), sym("i")],
                                    sym("room")
                                ]
                            ],
                            [
                                sym("wv0"),
                                sym("i64"),
                                [
                                    sym("shr"),
                                    [
                                        sym("load"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("+"), sym("bm"), [sym("shl"), [sym("shr"), sym("bit"), 6], 3]]],
                                        0
                                    ],
                                    sym("sh")
                                ]
                            ],
                            [
                                sym("wv"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("<"), sym("take"), 64],
                                    [sym("and"), sym("wv0"), [sym("-"), [sym("shl"), 1, sym("take")], 1]],
                                    sym("wv0")
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("wv"), 0],
                            [
                                sym("storex"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("p")],
                                [sym("+"), sym("i"), [sym("ctz"), sym("wv")]],
                                8,
                                0,
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("q")], 0]
                            ],
                            [sym("set!"), sym("q"), [sym("+"), sym("q"), 8]],
                            [sym("set!"), sym("wv"), [sym("and"), sym("wv"), [sym("-"), sym("wv"), 1]]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("take")]]
                    ]
                ],
                [sym("ret"), sym("q")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_snap_sparse",
            [
                [sym("tc"), sym("i64")],
                [sym("s"), sym("i64")],
                [sym("restore"), sym("i64")],
                [sym("lim"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("restore"), 0],
                [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("s")], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("s")], 8, 0],
                    [
                        sym("let*"),
                        [
                            [
                                sym("d0"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_acr_spk_pack",
                                    [sym("+"), sym("tc"), 122880],
                                    14,
                                    sym("s"),
                                    0,
                                    [sym("+"), sym("s"), 16],
                                    sym("lim")
                                ]
                            ],
                            [
                                sym("d1"),
                                sym("i64"),
                                [sym("call"), "rt_acr_spk_pack", [sym("+"), sym("tc"), 8], 63, sym("s"), 14, sym("d0"), sym("lim")]
                            ],
                            [
                                sym("d2"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_acr_spk_pack",
                                    [sym("+"), sym("tc"), 63392],
                                    4,
                                    sym("s"),
                                    77,
                                    sym("d1"),
                                    sym("lim")
                                ]
                            ],
                            [
                                sym("d3"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_acr_spk_pack",
                                    [sym("+"), sym("tc"), 65472],
                                    8,
                                    sym("s"),
                                    81,
                                    sym("d2"),
                                    sym("lim")
                                ]
                            ]
                        ],
                        [
                            sym("ret"),
                            [
                                sym("call"),
                                "rt_acr_spk_pack",
                                [sym("+"), sym("tc"), 69632],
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
            [
                sym("let*"),
                [
                    [
                        sym("q0"),
                        sym("i64"),
                        [
                            sym("call"),
                            "rt_acr_spk_unpack",
                            [sym("+"), sym("tc"), 122880],
                            14,
                            sym("s"),
                            0,
                            [sym("+"), sym("s"), 16]
                        ]
                    ],
                    [
                        sym("q1"),
                        sym("i64"),
                        [sym("call"), "rt_acr_spk_unpack", [sym("+"), sym("tc"), 8], 63, sym("s"), 14, sym("q0")]
                    ],
                    [
                        sym("q2"),
                        sym("i64"),
                        [sym("call"), "rt_acr_spk_unpack", [sym("+"), sym("tc"), 63392], 4, sym("s"), 77, sym("q1")]
                    ],
                    [
                        sym("q3"),
                        sym("i64"),
                        [sym("call"), "rt_acr_spk_unpack", [sym("+"), sym("tc"), 65472], 8, sym("s"), 81, sym("q2")]
                    ],
                    [
                        sym("q4"),
                        sym("i64"),
                        [sym("call"), "rt_acr_spk_unpack", [sym("+"), sym("tc"), 69632], 21, sym("s"), 89, sym("q3")]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 0, sym("tc")],
                [sym("ret"), sym("q4")]
            ]
        ]
    ]

# Emit stack detachment and restoration routines.
# local
def xa_acr_rt_core_stack_image():
    return [
        [
            sym("routine"),
            "rt_acr_stk_detach",
            [[sym("act"), sym("i64")], [sym("atc"), sym("i64")], [sym("blk"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("stk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40]],
                    [
                        sym("top"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), sym("stk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 48]],
                            2560
                        ]
                    ],
                    [sym("srsp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 24]],
                    [sym("used"), sym("i64"), [sym("-"), sym("top"), sym("srsp")]],
                    [sym("prev"), sym("i64"), sym("srsp")],
                    [
                        sym("fp"),
                        sym("i64"),
                        [
                            sym("load"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("srsp"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 40, 0]]],
                            0
                        ]
                    ],
                    [
                        sym("sv"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("atc"), 122920]], 0]
                    ],
                    [
                        sym("cap"),
                        sym("i64"),
                        [sym("shl"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0], 1], 6]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24], 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 128], 0]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("<="), sym("used"), 0],
                        [sym(">"), sym("used"), 4096],
                        [sym("!="), [sym("and"), sym("used"), 7], 0]
                    ],
                    [sym("ret"), 0]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("u<"), sym("sv"), sym("srsp")], [sym("u>"), [sym("+"), sym("sv"), 48], sym("top")]],
                    [sym("ret"), 0]
                ],
                [
                    sym("while"),
                    [sym("!="), sym("fp"), 0],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("!="), [sym("and"), sym("fp"), 7], 0],
                            [sym("u<="), sym("fp"), sym("prev")],
                            [sym("u>"), [sym("+"), sym("fp"), 16], sym("top")]
                        ],
                        [sym("ret"), 0]
                    ],
                    [sym("set!"), sym("prev"), sym("fp")],
                    [sym("set!"), sym("fp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("soff"),
                            sym("i64"),
                            [
                                sym("+"),
                                64,
                                [sym("and"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16], 15], -16]
                            ]
                        ],
                        [
                            sym("hkey"),
                            sym("i64"),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 56], 1099511627775]
                        ],
                        [
                            sym("hinted"),
                            sym("i64"),
                            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 56], 40]
                        ],
                        [
                            sym("dend"),
                            sym("i64"),
                            [
                                sym("call"),
                                "rt_acr_dimg_store",
                                sym("act"),
                                sym("atc"),
                                sym("blk"),
                                sym("soff"),
                                sym("srsp"),
                                sym("used"),
                                sym("top"),
                                [sym("+"), sym("blk"), sym("cap")]
                            ]
                        ],
                        [
                            sym("send"),
                            sym("i64"),
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("!="), sym("dend"), 0],
                                    [
                                        sym("u>"),
                                        [
                                            sym("+"),
                                            [sym("+"), 96, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16]],
                                            sym("used")
                                        ],
                                        sym("cap")
                                    ]
                                ],
                                0,
                                [
                                    sym("call"),
                                    "rt_acr_snap_sparse",
                                    sym("atc"),
                                    [sym("+"), sym("blk"), sym("soff")],
                                    0,
                                    [sym("+"), sym("blk"), [sym("and"), [sym("-"), sym("cap"), sym("used")], -16]]
                                ]
                            ]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("dend"), 0], [sym("call-void"), "rt_acr_dimg_learn", sym("hkey"), -1]],
                    [
                        sym("if"),
                        [sym("!="), sym("dend"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 32, sym("used")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40, sym("top")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 48, sym("soff")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 56, 0],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24, 1],
                            [
                                sym("if"),
                                [sym("=="), sym("hinted"), 0],
                                [
                                    sym("call-void"),
                                    "rt_acr_cblk_shrink",
                                    sym("act"),
                                    sym("blk"),
                                    [sym("shr"), [sym("+"), [sym("-"), sym("dend"), sym("blk")], 31], 6],
                                    [sym("-"), sym("dend"), sym("blk")]
                                ]
                            ],
                            [sym("ret"), 1]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("send"), 0], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [[sym("stoff"), sym("i64"), [sym("and"), [sym("+"), [sym("-"), sym("send"), sym("blk")], 15], -16]]],
                        [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("blk"), sym("stoff")]],
                            [sym("i64->ptr"), sym("srsp")],
                            sym("used")
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 32, sym("used")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40, sym("top")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 48, sym("soff")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 56, sym("stoff")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24, 1],
                        [
                            sym("call-void"),
                            "rt_acr_cblk_shrink",
                            sym("act"),
                            sym("blk"),
                            [sym("shr"), [sym("-"), [sym("+"), sym("stoff"), sym("used")], 1], 6],
                            [sym("+"), sym("stoff"), sym("used")]
                        ],
                        [sym("ret"), 1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_snap_word",
            [[sym("s"), sym("i64")], [sym("idx"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0], [sym("q"), sym("i64"), [sym("+"), sym("s"), 16]]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("idx")],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("and"),
                                [
                                    sym("load"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("s"), [sym("shl"), [sym("shr"), sym("i"), 6], 3]]],
                                    0
                                ],
                                [sym("shl"), 1, [sym("and"), sym("i"), 63]]
                            ],
                            0
                        ],
                        [sym("set!"), sym("q"), [sym("+"), sym("q"), 8]]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [
                            sym("and"),
                            [
                                sym("load"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("s"), [sym("shl"), [sym("shr"), sym("idx"), 6], 3]]],
                                0
                            ],
                            [sym("shl"), 1, [sym("and"), sym("idx"), 63]]
                        ],
                        0
                    ],
                    [sym("ret"), 0]
                ],
                [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("q")], 0]]
            ]
        ]
    ]

# Emit the release and the re-attach of a stack-detached parked image.
# local
def xa_acr_rt_core_stack_attach():
    return [
        [
            sym("routine"),
            "rt_acr_stk_drop",
            [[sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("blk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248]],
                    [sym("os"), sym("i64"), [sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 18]],
                    [sym("oe"), sym("i64"), [sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 19]],
                    [sym("ob"), sym("i64"), [sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 20]],
                    [sym("os_split"), sym("i64"), [sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 36]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("os"), 0], [sym("u>"), sym("oe"), sym("os")]],
                    [
                        sym("if"),
                        [sym("!="), sym("os_split"), 0],
                        [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]],
                        [
                            sym("call-void"),
                            "rt_acr_old_free",
                            sym("os"),
                            [sym("-"), sym("oe"), sym("os")],
                            [
                                sym("if"),
                                [sym("u>="), sym("ob"), sym("os")],
                                [sym("-"), sym("ob"), sym("os")],
                                [sym("-"), sym("oe"), sym("os")]
                            ]
                        ]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 248, 0],
                [sym("call-void"), "rt_acr_cblk_free", sym("blk")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_stk_attach",
            [[sym("act"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("blk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248]],
                    [
                        sym("bend"),
                        sym("i64"),
                        [
                            sym("+"),
                            sym("blk"),
                            [sym("shl"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0], 1], 6]
                        ]
                    ],
                    [sym("tp"), sym("i64"), [sym("+"), sym("blk"), 64]],
                    [sym("tch"), sym("i64"), 0],
                    [sym("ntc"), sym("i64"), 0],
                    [sym("nfresh"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("u<"), sym("tp"), sym("bend")],
                    [
                        sym("set!"),
                        sym("tch"),
                        [sym("xor"), sym("tch"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0]]
                    ],
                    [sym("set!"), sym("tp"), [sym("+"), sym("tp"), 64]]
                ],
                [sym("if"), [sym("=="), sym("tch"), 1], [sym("spin-hint")]],
                [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sim_tc_oom"]], 0], 0],
                    [
                        sym("let-mv"),
                        [[sym("tc0"), sym("i64")], [sym("fr0"), sym("i64")]],
                        [sym("call"), "rt_acr_tc_alloc_ex"],
                        [sym("set!"), sym("ntc"), sym("tc0")],
                        [sym("set!"), sym("nfresh"), sym("fr0")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("ntc"), 0],
                    [sym("progn"), [sym("call-void"), "rt_acr_stk_drop", sym("act")], [sym("ret"), 0]]
                ],
                [
                    sym("let-mv"),
                    [
                        [sym("stk"), sym("i64")],
                        [sym("_tc0"), sym("i64")],
                        [sym("ns"), sym("i64")],
                        [sym("rb"), sym("i64")]
                    ],
                    [sym("call"), "rt_acr_alloc_actor_region"],
                    [
                        sym("if"),
                        [sym("=="), sym("stk"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_tc_put", sym("ntc")],
                            [sym("call-void"), "rt_acr_stk_drop", sym("act")],
                            [sym("ret"), 0]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 48]],
                            [sym("top"), sym("i64"), [sym("+"), [sym("+"), sym("stk"), sym("ssz")], 2560]],
                            [sym("used"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 32]],
                            [sym("otop"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40]],
                            [sym("ostk"), sym("i64"), [sym("-"), [sym("-"), sym("otop"), 2560], sym("ssz")]],
                            [sym("delta"), sym("i64"), [sym("-"), sym("top"), sym("otop")]],
                            [
                                sym("srsp"),
                                sym("i64"),
                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 24], sym("delta")]
                            ],
                            [
                                sym("nsz"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0]
                            ],
                            [sym("x64"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0], 1, 0]],
                            [sym("slot"), sym("i64"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0], 40, 0]]]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 8], 0],
                            [
                                sym("call-void"),
                                "rt_acr_dimg_restore",
                                sym("act"),
                                sym("blk"),
                                sym("ntc"),
                                sym("top"),
                                sym("nfresh")
                            ],
                            [
                                sym("progn"),
                                [sym("if"), [sym("=="), sym("nfresh"), 0], [sym("call-void"), "rt_acr_clear_tc", sym("ntc")]],
                                [
                                    sym("call"),
                                    "rt_acr_snap_sparse",
                                    sym("ntc"),
                                    [sym("+"), sym("blk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 48]],
                                    1,
                                    0
                                ],
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), [sym("-"), sym("top"), sym("used")]],
                                    [
                                        sym("i64->ptr"),
                                        [sym("+"), sym("blk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 56]]
                                    ],
                                    sym("used")
                                ]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let"),
                                [[sym("ofp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]]],
                                [sym("if"), [sym("=="), sym("ofp"), 0], [sym("break")]],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, [sym("+"), sym("ofp"), sym("delta")]],
                                [sym("set!"), sym("slot"), [sym("+"), sym("ofp"), sym("delta")]]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("sv"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122920]], 0]
                                ],
                                [
                                    sym("mvm"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 224]], 0]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("ntc"), 122920]],
                                0,
                                [sym("+"), sym("sv"), sym("delta")]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("u>="), sym("mvm"), sym("ostk")], [sym("u<"), sym("mvm"), sym("otop")]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("ntc"), 224]],
                                    0,
                                    [sym("+"), sym("mvm"), sym("delta")]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 16]], 0, sym("ns")],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("ntc"), 24]],
                            0,
                            [sym("+"), sym("ns"), sym("nsz")]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 120]], 0, sym("rb")],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), sym("ntc"), 504]],
                            0,
                            [
                                sym("+"),
                                sym("stk"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_guard_bytes"]], 0]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("hd"),
                                    sym("i64"),
                                    [sym("call"), "rt_acr_park_heap_direct", sym("ntc"), sym("blk"), sym("srsp"), sym("ns")]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0], 24, 80]]],
                                0,
                                [
                                    sym("+"),
                                    sym("ns"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hd"), 0],
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16],
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0], 16, 72]]],
                                0,
                                [sym("+"), sym("ns"), sym("nsz")]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24, 0],
                            [
                                sym("if"),
                                [sym("!="), sym("hd"), 0],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 248, 0],
                                    [sym("call-void"), "rt_acr_cblk_free", sym("blk")]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("pol"),
                                    sym("i64"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_max"]], 0]
                                ]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("+"), sym("ntc"), 122992]],
                                0,
                                [sym("if"), [sym("<"), sym("pol"), 0], [sym("-"), 0, sym("pol")], sym("pol")]
                            ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 123000]], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 24, sym("srsp")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 40, sym("stk")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 32, sym("ntc")],
                        [sym("ret"), 1]
                    ]
                ]
            ]
        ]
    ]

# Emit inline and compact spawn-argument handling.
# local
def xa_acr_rt_core_spawn_args():
    return [
        [
            sym("routine"),
            "rt_acr_sarg_try_inline",
            [[sym("args"), sym("val")]],
            sym("->"),
            [sym("i64"), sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("aw"), sym("i64"), [sym("val->i64"), sym("args")]]],
                [sym("if"), [sym("=="), sym("aw"), 7], [sym("ret"), 0, 0, 0]],
                [sym("if"), [sym("!="), [sym("and"), sym("aw"), 7], 1], [sym("ret"), -1, 0, 0]],
                [
                    sym("let*"),
                    [
                        [sym("true_w"), sym("i64"), [sym("val->i64"), [sym("true")]]],
                        [sym("a0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("aw"), 1]], 8]],
                        [sym("tl1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("aw"), 1]], 16]],
                        [sym("w0"), sym("i64"), 0],
                        [sym("p0"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [
                            sym("or"),
                            [sym("=="), [sym("and"), sym("a0"), 7], 0],
                            [sym("=="), [sym("and"), sym("a0"), 7], 3],
                            [sym("=="), sym("a0"), 7],
                            [sym("=="), sym("a0"), sym("true_w")]
                        ],
                        [sym("set!"), sym("w0"), [sym("if"), [sym("=="), sym("a0"), sym("true_w")], 6, sym("a0")]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("and"), sym("a0"), 7], 5],
                                [
                                    sym("=="),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("a0"), 5]], 0], 248],
                                    72
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("set!"), sym("w0"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("a0"), 5]], 8]],
                                [sym("set!"), sym("p0"), 4]
                            ],
                            [sym("ret"), -1, 0, 0]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("tl1"), 7], [sym("ret"), [sym("or"), 1, sym("p0")], sym("w0"), 0]],
                    [sym("if"), [sym("!="), [sym("and"), sym("tl1"), 7], 1], [sym("ret"), -1, 0, 0]],
                    [
                        sym("let"),
                        [
                            [
                                sym("tl2"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("tl1"), 1]], 16]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("tl2"), 7], [sym("ret"), -1, 0, 0]],
                        [
                            sym("let"),
                            [
                                [sym("a1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("tl1"), 1]], 8]],
                                [sym("w1"), sym("i64"), 0],
                                [sym("p1"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym("=="), [sym("and"), sym("a1"), 7], 0],
                                    [sym("=="), [sym("and"), sym("a1"), 7], 3],
                                    [sym("=="), sym("a1"), 7],
                                    [sym("=="), sym("a1"), sym("true_w")]
                                ],
                                [sym("set!"), sym("w1"), [sym("if"), [sym("=="), sym("a1"), sym("true_w")], 6, sym("a1")]],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("=="), [sym("and"), sym("a1"), 7], 5],
                                        [
                                            sym("=="),
                                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("a1"), 5]], 0], 248],
                                            72
                                        ]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("w1"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("a1"), 5]], 8]],
                                        [sym("set!"), sym("p1"), 8]
                                    ],
                                    [sym("ret"), -1, 0, 0]
                                ]
                            ],
                            [sym("ret"), [sym("or"), [sym("or"), 2, sym("p0")], sym("p1")], sym("w0"), sym("w1")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_sarg_compact",
            [[sym("m"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("u<="), sym("m"), 15], [sym("ret"), sym("m")]],
            [
                sym("let*"),
                [
                    [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 16]],
                    [sym("plen"), sym("i64"), [sym("and"), sym("fl"), 4294967295]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("!="), [sym("shr"), sym("fl"), 32], 0], [sym("u>"), sym("plen"), 232]],
                    [sym("ret"), sym("m")]
                ],
                [
                    sym("let"),
                    [
                        [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_sarg_lock"]],
                        [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_sarg_free"]],
                        [sym("slot"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 124048]],
                        [sym("c"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("slot"), 0],
                        [
                            sym("set!"),
                            sym("c"),
                            [
                                sym("call"),
                                "rt_acr_mag_pop",
                                sym("slot"),
                                0,
                                16,
                                sym("lk"),
                                [sym("sym-addr"), "acr_sarg_batches"]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("c"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                            [
                                sym("set!"),
                                sym("c"),
                                [sym("call"), "rt_acr_glob_pop", sym("fp"), [sym("sym-addr"), "acr_sarg_batches"], 0, 16]
                            ],
                            [
                                sym("let"),
                                [[sym("drop_m"), sym("i64"), 0]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("c"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("p"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_ptr"]], 0]
                                            ],
                                            [
                                                sym("e"),
                                                sym("i64"),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_end"]], 0]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("=="), sym("p"), 0], [sym("u>"), [sym("+"), sym("p"), 256], sym("e")]],
                                            [
                                                sym("progn"),
                                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                                [
                                                    sym("let"),
                                                    [[sym("nm"), sym("i64"), [sym("sys"), sym("mmap"), 0, 1048576, 3, 34, -1, 0]]],
                                                    [
                                                        sym("if"),
                                                        [sym("or"), [sym("<="), sym("nm"), 0], [sym("u>"), sym("nm"), -4096]],
                                                        [sym("ret"), sym("m")]
                                                    ],
                                                    [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                                    [
                                                        sym("set!"),
                                                        sym("p"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_ptr"]], 0]
                                                    ],
                                                    [
                                                        sym("set!"),
                                                        sym("e"),
                                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_end"]], 0]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("and"), [sym("!="), sym("p"), 0], [sym("u<="), [sym("+"), sym("p"), 256], sym("e")]],
                                                        [sym("set!"), sym("drop_m"), sym("nm")],
                                                        [
                                                            sym("progn"),
                                                            [sym("set!"), sym("p"), sym("nm")],
                                                            [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_track", sym("nm"), 1048576]]],
                                                            [
                                                                sym("store"),
                                                                sym("i64"),
                                                                [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_end"]],
                                                                0,
                                                                [sym("+"), sym("nm"), 1048576]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_ptr"]],
                                            0,
                                            [sym("+"), sym("p"), 256]
                                        ],
                                        [sym("set!"), sym("c"), sym("p")]
                                    ]
                                ],
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("if"), [sym("!="), sym("drop_m"), 0], [sym("sys-void"), sym("munmap"), sym("drop_m"), 1048576]]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 0, 0],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 8, 256],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 16, sym("fl")],
                    [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("c"), 24]],
                        [sym("i64->ptr"), [sym("+"), sym("m"), 24]],
                        sym("plen")
                    ],
                    [sym("call-void"), "rt_acr_msg_free", sym("m")],
                    [sym("ret"), sym("c")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_sarg_free",
            [[sym("m"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("u<="), sym("m"), 15], [sym("ret")]],
            [
                sym("if"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 8], 256],
                [sym("tailcall"), "rt_acr_msg_free", sym("m")]
            ],
            [
                sym("let"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_sarg_lock"]],
                    [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_sarg_free"]],
                    [sym("slot"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 124048]]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("slot"), 0],
                    [
                        sym("progn"),
                        [
                            sym("call-void"),
                            "rt_acr_mag_push",
                            sym("slot"),
                            sym("m"),
                            0,
                            16,
                            sym("lk"),
                            [sym("sym-addr"), "acr_sarg_batches"]
                        ],
                        [sym("ret")]
                    ]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("m")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, sym("m")],
                [sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ]
    ]

# Emit slab magazines and descriptor allocation and recycling.
# local
def xa_acr_rt_core_descriptors():
    return [
        [
            sym("routine"),
            "rt_acr_mag_slot",
            [[sym("off"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("w"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("w"), 0], [sym("ret"), 0]],
                [sym("ret"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48], sym("off")]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_mag_pop",
            [
                [sym("slot"), sym("i64")],
                [sym("link"), sym("i64")],
                [sym("blink"), sym("i64")],
                [sym("glock"), sym("i64")],
                [sym("gbatch"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]]],
                [
                    sym("if"),
                    [sym("!="), sym("h"), 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("slot")],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("h"), sym("link")]], 0]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("slot")],
                            8,
                            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8], 1]
                        ],
                        [sym("ret"), sym("h")]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("gbatch")], 0], 0],
                [sym("ret"), 0]
            ],
            [sym("call-void"), "rt_acr_pool_lock", sym("glock")],
            [
                sym("let"),
                [[sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gbatch")], 0]]],
                [
                    sym("if"),
                    [sym("!="), sym("b"), 0],
                    [
                        sym("progn"),
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("gbatch")],
                            0,
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), sym("blink")]], 0]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("gbatch"), [sym("sym-addr"), "acr_slab_batches"]],
                            [sym("call-void"), "rt_acr_slab_warm_add_locked", -32],
                            [
                                sym("if"),
                                [sym("=="), sym("gbatch"), [sym("sym-addr"), "acr_tcp_batches"]],
                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_act"]], 0, 1]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("glock")],
                [sym("if"), [sym("=="), sym("b"), 0], [sym("ret"), 0]],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("slot")],
                    0,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), sym("link")]], 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8, 31],
                [sym("ret"), sym("b")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_mag_push",
            [
                [sym("slot"), sym("i64")],
                [sym("node"), sym("i64")],
                [sym("link"), sym("i64")],
                [sym("blink"), sym("i64")],
                [sym("glock"), sym("i64")],
                [sym("gbatch"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("node"), sym("link")]],
                0,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, sym("node")],
            [
                sym("let"),
                [[sym("c"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8], 1]]],
                [
                    sym("if"),
                    [sym("<"), sym("c"), 64],
                    [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8, sym("c")],
                        [sym("ret")]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("last"), sym("i64"), sym("node")], [sym("i"), sym("i64"), 1]],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), 32],
                        [
                            sym("set!"),
                            sym("last"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("last"), sym("link")]], 0]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("slot")],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("last"), sym("link")]], 0]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8, 32],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("last"), sym("link")]], 0, 0],
                    [sym("call-void"), "rt_acr_pool_lock", sym("glock")],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("node"), sym("blink")]],
                        0,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gbatch")], 0]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("gbatch")], 0, sym("node")],
                    [
                        sym("if"),
                        [sym("=="), sym("gbatch"), [sym("sym-addr"), "acr_slab_batches"]],
                        [sym("call-void"), "rt_acr_slab_warm_add_locked", 32],
                        [
                            sym("if"),
                            [sym("=="), sym("gbatch"), [sym("sym-addr"), "acr_tcp_batches"]],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_act"]], 0, 1]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("glock")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_desc_alloc",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_desc_lock"]],
                    [sym("pp"), sym("i64"), [sym("sym-addr"), "acr_desc_ptr"]],
                    [sym("pe"), sym("i64"), [sym("sym-addr"), "acr_desc_end"]],
                    [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_desc_free"]],
                    [
                        sym("mw"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ],
                    [
                        sym("slot"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("mw"), 0],
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48], 124032],
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("slot"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("mp"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_acr_mag_pop",
                                    sym("slot"),
                                    160,
                                    168,
                                    sym("lk"),
                                    [sym("sym-addr"), "acr_desc_batches"]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("mp"), 0],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_acr_clear_desc", sym("mp")],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mp")], 208, 1],
                                [sym("ret"), sym("mp")]
                            ]
                        ]
                    ]
                ],
                [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                [
                    sym("let"),
                    [
                        [
                            sym("free"),
                            sym("i64"),
                            [sym("call"), "rt_acr_glob_pop", sym("fp"), [sym("sym-addr"), "acr_desc_batches"], 160, 168]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("free"), 0],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_spin_unlock", sym("lk")],
                            [sym("call-void"), "rt_acr_clear_desc", sym("free")],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("free")], 208, 1],
                            [sym("ret"), sym("free")]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0]],
                        [sym("e"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pe")], 0]],
                        [sym("want"), sym("i64"), [sym("if"), [sym("!="), sym("slot"), 0], 8192, 256]],
                        [sym("drop_m"), sym("i64"), 0]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("=="), sym("p"), 0], [sym("u>"), [sym("+"), sym("p"), sym("want")], sym("e")]],
                        [
                            sym("progn"),
                            [sym("call-void"), "rt_spin_unlock", sym("lk")],
                            [
                                sym("let"),
                                [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 1048576, 3, 34, -1, 0]]],
                                [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), 0]],
                                [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                                [sym("set!"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0]],
                                [sym("set!"), sym("e"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pe")], 0]],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("!="), sym("p"), 0], [sym("u<="), [sym("+"), sym("p"), sym("want")], sym("e")]],
                                    [sym("set!"), sym("drop_m"), sym("m")],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("p"), sym("m")],
                                        [sym("set!"), sym("e"), [sym("+"), sym("m"), 1048576]],
                                        [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_track", sym("m"), 1048576]]],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pe")], 0, sym("e")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0, [sym("+"), sym("p"), sym("want")]],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                    [sym("if"), [sym("!="), sym("drop_m"), 0], [sym("sys-void"), sym("munmap"), sym("drop_m"), 1048576]],
                    [
                        sym("if"),
                        [sym("!="), sym("slot"), 0],
                        [
                            sym("let"),
                            [[sym("i"), sym("i64"), 1]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), 32],
                                [
                                    sym("let"),
                                    [[sym("d"), sym("i64"), [sym("+"), sym("p"), [sym("*"), sym("i"), 256]]]],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("d")],
                                        160,
                                        [sym("if"), [sym("<"), sym("i"), 31], [sym("+"), sym("d"), 256], 0]
                                    ]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, [sym("+"), sym("p"), 256]],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8, 31]
                        ]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("p")], 208, 1],
                    [sym("ret"), sym("p")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_desc_recycle",
            [[sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_desc_lock"]],
                    [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_desc_free"]],
                    [
                        sym("mw"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896]], 0]
                    ],
                    [
                        sym("slot"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("mw"), 0],
                            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48], 124032],
                            0
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("slot"), 0],
                    [
                        sym("progn"),
                        [
                            sym("call-void"),
                            "rt_acr_mag_push",
                            sym("slot"),
                            sym("act"),
                            160,
                            168,
                            sym("lk"),
                            [sym("sym-addr"), "acr_desc_batches"]
                        ],
                        [sym("ret")]
                    ]
                ],
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("act")],
                    160,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, sym("act")],
                [sym("call-void"), "rt_spin_unlock", sym("lk")]
            ]
        ]
    ]

# Emit sharded actor-table operations and reference acquisition.
# local
def xa_acr_rt_core_actor_table():
    return [
        [
            sym("routine"),
            "rt_acr_tbl_ensure",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("tp"), sym("i64"), [sym("sym-addr"), "acr_tbl_ptr"]],
                    [sym("tbl"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0]]
                ],
                [sym("if"), [sym("!="), sym("tbl"), 0], [sym("ret"), sym("tbl")]],
                [
                    sym("let"),
                    [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_tbl_lock"]]],
                    [sym("call-void"), "rt_spin_lock", sym("lk")],
                    [sym("set!"), sym("tbl"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0]],
                    [
                        sym("if"),
                        [sym("!="), sym("tbl"), 0],
                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("tbl")]]
                    ],
                    [
                        sym("let"),
                        [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, 2113536, 3, 34, -1, 0]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                [sym("call-void"), "rt_gc_oom"],
                                [sym("ret"), 0]
                            ]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0, sym("m")],
                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                        [sym("ret"), sym("m")]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tbl_insert",
            [[sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tbl"), sym("i64"), [sym("call"), "rt_acr_tbl_ensure"]]],
                [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret")]],
                [
                    sym("let*"),
                    [
                        [
                            sym("lid"),
                            sym("i64"),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0], 4294967295]
                        ],
                        [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 262143]],
                        [
                            sym("lk"),
                            sym("i64"),
                            [sym("+"), [sym("+"), sym("tbl"), 2097152], [sym("shl"), [sym("and"), sym("bkt"), 255], 6]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                        [sym("call-void"), "rt_spin_lock", sym("lk")]
                    ],
                    [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("act")],
                        160,
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("tbl")], sym("bkt"), 8, 0]
                    ],
                    [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("bkt"), 3]]],
                        0,
                        sym("act")
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tbl_lookup",
            [[sym("local_id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("local_id"), 1],
                [
                    sym("let"),
                    [
                        [
                            sym("main"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_main_act"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("main"), 0],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("main")], 208, 1]
                    ],
                    [sym("ret"), sym("main")]
                ]
            ],
            [
                sym("let"),
                [
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tbl_ptr"]], 0]
                    ],
                    [sym("lid"), sym("i64"), [sym("and"), sym("local_id"), 4294967295]]
                ],
                [sym("if"), [sym("or"), [sym("=="), sym("tbl"), 0], [sym("=="), sym("lid"), 0]], [sym("ret"), 0]],
                [
                    sym("let*"),
                    [
                        [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 262143]],
                        [
                            sym("lk"),
                            sym("i64"),
                            [sym("+"), [sym("+"), sym("tbl"), 2097152], [sym("shl"), [sym("and"), sym("bkt"), 255], 6]]
                        ],
                        [sym("sqp"), sym("i64"), [sym("+"), sym("lk"), 8]],
                        [sym("hdp"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), sym("bkt"), 3]]],
                        [sym("tries"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("tries"), 4],
                        [
                            sym("let"),
                            [
                                [sym("s1"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sqp")], 0]],
                                [sym("cur"), sym("i64"), 0],
                                [sym("steps"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("s1"), 1], 0],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hdp")], 0]],
                                    [
                                        sym("while"),
                                        [sym("and"), [sym("!="), sym("cur"), 0], [sym("<"), sym("steps"), 64]],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("lid")],
                                            [
                                                sym("let"),
                                                [[sym("r"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 208]]],
                                                [
                                                    sym("while"),
                                                    [sym(">"), sym("r"), 0],
                                                    [
                                                        sym("let-mv"),
                                                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                                        [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("cur")], 208, sym("r"), [sym("+"), sym("r"), 1]],
                                                        [
                                                            sym("if"),
                                                            sym("ok"),
                                                            [
                                                                sym("progn"),
                                                                [
                                                                    sym("if"),
                                                                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("lid")],
                                                                    [sym("ret"), sym("cur")]
                                                                ],
                                                                [sym("call-void"), "rt_acr_desc_release", sym("cur")],
                                                                [sym("set!"), sym("r"), 0]
                                                            ],
                                                            [sym("set!"), sym("r"), sym("old")]
                                                        ]
                                                    ]
                                                ],
                                                [sym("ret"), 0]
                                            ]
                                        ],
                                        [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 160]],
                                        [sym("set!"), sym("steps"), [sym("+"), sym("steps"), 1]]
                                    ],
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("=="), sym("cur"), 0],
                                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sqp")], 0], sym("s1")]
                                        ],
                                        [sym("ret"), 0]
                                    ]
                                ],
                                [sym("spin-hint")]
                            ],
                            [sym("set!"), sym("tries"), [sym("+"), sym("tries"), 1]]
                        ]
                    ],
                    [sym("call-void"), "rt_spin_lock", sym("lk")],
                    [
                        sym("let"),
                        [
                            [
                                sym("cur"),
                                sym("i64"),
                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("tbl")], sym("bkt"), 8, 0]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("cur"), 0],
                            [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("lid")],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 88], 2],
                                        [sym("spin-hint")]
                                    ],
                                    [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("cur")], 208, 1],
                                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                                    [sym("ret"), sym("cur")]
                                ]
                            ],
                            [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 160]]
                        ],
                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                        [sym("ret"), 0]
                    ]
                ]
            ]
        ]
    ]

# Emit lock-free actor liveness and stripe-unlinked removal routines.
# local
def xa_acr_rt_core_actor_table_unlink():
    return [
        [
            sym("routine"),
            "rt_acr_tbl_alive_lf",
            [[sym("local_id"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("lid"), sym("i64"), [sym("and"), sym("local_id"), 4294967295]]],
                [sym("if"), [sym("=="), sym("lid"), 0], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("=="), sym("lid"), 1],
                    [
                        sym("let"),
                        [
                            [
                                sym("main"),
                                sym("i64"),
                                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_main_act"]], 0]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("main"), 0], [sym("ret"), 0]],
                        [
                            sym("ret"),
                            [sym("if"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("main")], 88], 0], 1, 0]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("tbl"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tbl_ptr"]], 0]
                        ]
                    ],
                    [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret"), 0]],
                    [
                        sym("let*"),
                        [
                            [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 262143]],
                            [
                                sym("sqp"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("+"), sym("tbl"), 2097152], [sym("shl"), [sym("and"), sym("bkt"), 255], 6]],
                                    8
                                ]
                            ],
                            [sym("hdp"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), sym("bkt"), 3]]],
                            [sym("tries"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("tries"), 4],
                            [
                                sym("let"),
                                [
                                    [sym("s1"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sqp")], 0]],
                                    [sym("cur"), sym("i64"), 0],
                                    [sym("steps"), sym("i64"), 0]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("s1"), 1], 0],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hdp")], 0]],
                                        [
                                            sym("while"),
                                            [sym("and"), [sym("!="), sym("cur"), 0], [sym("<"), sym("steps"), 64]],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("lid")],
                                                [
                                                    sym("let"),
                                                    [[sym("live"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 88]]],
                                                    [
                                                        sym("ret"),
                                                        [
                                                            sym("if"),
                                                            [
                                                                sym("and"),
                                                                [sym("!="), sym("live"), 0],
                                                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0], sym("lid")]
                                                            ],
                                                            1,
                                                            0
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 160]],
                                            [sym("set!"), sym("steps"), [sym("+"), sym("steps"), 1]]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("=="), sym("cur"), 0],
                                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sqp")], 0], sym("s1")]
                                            ],
                                            [sym("ret"), 0]
                                        ]
                                    ],
                                    [sym("spin-hint")]
                                ],
                                [sym("set!"), sym("tries"), [sym("+"), sym("tries"), 1]]
                            ]
                        ],
                        [sym("ret"), -1]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_tbl_unlink",
            [[sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("tbl"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tbl_ptr"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("tbl"), 0], [sym("ret")]],
                [
                    sym("let*"),
                    [
                        [
                            sym("lid"),
                            sym("i64"),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0], 4294967295]
                        ],
                        [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 262143]],
                        [
                            sym("lk"),
                            sym("i64"),
                            [sym("+"), [sym("+"), sym("tbl"), 2097152], [sym("shl"), [sym("and"), sym("bkt"), 255], 6]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                        [sym("call-void"), "rt_spin_lock", sym("lk")]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("cur"),
                                sym("i64"),
                                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("tbl")], sym("bkt"), 8, 0]
                            ],
                            [sym("prev"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("!="), sym("cur"), 0],
                            [
                                sym("let"),
                                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 160]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("cur"), sym("act")],
                                    [
                                        sym("let"),
                                        [[sym("sq"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lk")], 8]]],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 8, [sym("+"), sym("sq"), 1]],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("prev"), 0],
                                            [
                                                sym("store-rel"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("bkt"), 3]]],
                                                0,
                                                sym("nxt")
                                            ],
                                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("prev")], 160, sym("nxt")]
                                        ],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 160, 0],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 8, [sym("+"), sym("sq"), 2]],
                                        [sym("break")]
                                    ]
                                ],
                                [sym("set!"), sym("prev"), sym("cur")],
                                [sym("set!"), sym("cur"), sym("nxt")]
                            ]
                        ]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0]
                ]
            ]
        ]
    ]

# Emit runqueue push and timer-heap bookkeeping.
# local
def xa_acr_rt_core_timer_heap():
    return [
        [
            sym("routine"),
            "rt_acr_runq_push_locked",
            [[sym("w"), sym("i64")], [sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]],
                    [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]]
                ],
                [sym("store"), sym("i64"), sym("ap"), 56, 0],
                [sym("store"), sym("i64"), sym("wp"), 152, [sym("+"), [sym("load"), sym("i64"), sym("wp"), 152], 1]],
                [
                    sym("let"),
                    [[sym("tl"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), 16]]],
                    [
                        sym("if"),
                        [sym("=="), sym("tl"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("wp"), 8, sym("act")],
                            [sym("store"), sym("i64"), sym("wp"), 16, sym("act")]
                        ],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tl")], 56, sym("act")],
                            [sym("store"), sym("i64"), sym("wp"), 16, sym("act")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_theap_up",
            [[sym("h"), sym("i64")], [sym("i"), sym("i64")], [sym("dl"), sym("i64")], [sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("h")]], [sym("j"), sym("i64"), sym("i")]],
                [
                    sym("while"),
                    [sym(">"), sym("j"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("p"), sym("i64"), [sym("shr"), [sym("-"), sym("j"), 1], 1]],
                            [sym("pdl"), sym("i64"), [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("p"), 1], 8, 16]]
                        ],
                        [sym("if"), [sym("<="), sym("pdl"), sym("dl")], [sym("break")]],
                        [
                            sym("let"),
                            [[sym("pact"), sym("i64"), [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("p"), 1], 8, 24]]],
                            [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1], 8, 16, sym("pdl")],
                            [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1], 8, 24, sym("pact")],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pact")], 136, sym("j")]
                        ],
                        [sym("set!"), sym("j"), sym("p")]
                    ]
                ],
                [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1], 8, 16, sym("dl")],
                [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1], 8, 24, sym("act")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 136, sym("j")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_theap_down",
            [[sym("h"), sym("i64")], [sym("i"), sym("i64")], [sym("dl"), sym("i64")], [sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("h")]],
                    [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0]],
                    [sym("j"), sym("i64"), sym("i")]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("c"), sym("i64"), [sym("+"), [sym("shl"), sym("j"), 1], 1]]],
                        [sym("if"), [sym(">="), sym("c"), sym("n")], [sym("break")]],
                        [
                            sym("let"),
                            [[sym("cdl"), sym("i64"), [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("c"), 1], 8, 16]]],
                            [
                                sym("if"),
                                [sym("<"), [sym("+"), sym("c"), 1], sym("n")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("c2dl"),
                                            sym("i64"),
                                            [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), [sym("+"), sym("c"), 1], 1], 8, 16]
                                        ]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("c2dl"), sym("cdl")],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("c"), [sym("+"), sym("c"), 1]],
                                            [sym("set!"), sym("cdl"), sym("c2dl")]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("if"), [sym(">="), sym("cdl"), sym("dl")], [sym("break")]],
                            [
                                sym("let"),
                                [[sym("cact"), sym("i64"), [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("c"), 1], 8, 24]]],
                                [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1], 8, 16, sym("cdl")],
                                [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1], 8, 24, sym("cact")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cact")], 136, sym("j")]
                            ],
                            [sym("set!"), sym("j"), sym("c")]
                        ]
                    ]
                ],
                [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1], 8, 16, sym("dl")],
                [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1], 8, 24, sym("act")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 136, sym("j")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_theap_delete",
            [[sym("h"), sym("i64")], [sym("i"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("h")]],
                    [sym("last"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("hp"), 0], 1]]
                ],
                [sym("store"), sym("i64"), sym("hp"), 0, sym("last")],
                [
                    sym("if"),
                    [sym("!="), sym("i"), sym("last")],
                    [
                        sym("let"),
                        [
                            [sym("ldl"), sym("i64"), [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("last"), 1], 8, 16]],
                            [
                                sym("lact"),
                                sym("i64"),
                                [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("last"), 1], 8, 24]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("i"), 0],
                                [
                                    sym("<"),
                                    sym("ldl"),
                                    [
                                        sym("loadx"),
                                        sym("i64"),
                                        sym("hp"),
                                        [sym("shl"), [sym("shr"), [sym("-"), sym("i"), 1], 1], 1],
                                        8,
                                        16
                                    ]
                                ]
                            ],
                            [sym("call-void"), "rt_acr_theap_up", sym("h"), sym("i"), sym("ldl"), sym("lact")],
                            [sym("call-void"), "rt_acr_theap_down", sym("h"), sym("i"), sym("ldl"), sym("lact")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_timer_insert_locked",
            [[sym("w"), sym("i64")], [sym("act"), sym("i64")], [sym("dl"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("h"), 0],
                        [
                            sym(">="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 8]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("ocap"),
                                sym("i64"),
                                [sym("if"), [sym("=="), sym("h"), 0], 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 8]]
                            ],
                            [sym("obytes"), sym("i64"), [sym("+"), [sym("shl"), sym("ocap"), 4], 16]],
                            [
                                sym("nbytes"),
                                sym("i64"),
                                [sym("if"), [sym("=="), sym("h"), 0], 4096, [sym("shl"), sym("obytes"), 1]]
                            ],
                            [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("nbytes"), 3, 34, -1, 0]]
                        ],
                        [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), 0]],
                        [
                            sym("if"),
                            [sym("!="), sym("h"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("memcpy"),
                                    [sym("i64->ptr"), sym("m")],
                                    [sym("i64->ptr"), sym("h")],
                                    [sym("+"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0], 4], 16]
                                ],
                                [sym("sys-void"), sym("munmap"), sym("h"), sym("obytes")]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("m")],
                            8,
                            [sym("-"), [sym("shr"), sym("nbytes"), 4], 1]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 24, sym("m")],
                        [sym("set!"), sym("h"), sym("m")]
                    ]
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208, 1],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 144, 1],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("h")], 0, [sym("+"), sym("n"), 1]],
                    [sym("call-void"), "rt_acr_theap_up", sym("h"), sym("n"), sym("dl"), sym("act")]
                ],
                [sym("ret"), 1]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_timer_update_locked",
            [[sym("w"), sym("i64")], [sym("act"), sym("i64")], [sym("dl"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24]],
                    [sym("i"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 136]],
                    [
                        sym("old"),
                        sym("i64"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("h")], [sym("shl"), sym("i"), 1], 8, 16]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("dl"), sym("old")],
                    [sym("call-void"), "rt_acr_theap_up", sym("h"), sym("i"), sym("dl"), sym("act")],
                    [sym("call-void"), "rt_acr_theap_down", sym("h"), sym("i"), sym("dl"), sym("act")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_timer_remove_locked",
            [[sym("w"), sym("i64")], [sym("act"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144], 0],
                [sym("ret")]
            ],
            [
                sym("let*"),
                [
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24]],
                    [sym("i"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 136]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("=="), sym("h"), 0],
                        [sym("u>="), sym("i"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0]],
                        [
                            sym("!="),
                            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("h")], [sym("shl"), sym("i"), 1], 8, 24],
                            sym("act")
                        ]
                    ],
                    [sym("progn"), [sym("sys-void"), sym("exit_group"), 125], [sym("ret")]]
                ],
                [sym("call-void"), "rt_acr_theap_delete", sym("h"), sym("i")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 144, 0],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 136, 0],
                [sym("call-void"), "rt_acr_desc_release", sym("act")]
            ]
        ]
    ]

# Emit runqueue accounting and ready-actor selection.
# local
def xa_acr_rt_core_runqueue_pop():
    return [
        [
            sym("routine"),
            "rt_acr_runq_dec_locked",
            [[sym("w"), sym("i64")], [sym("n"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("l"),
                        sym("i64"),
                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 152], sym("n")]
                    ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 152, sym("l")],
                [
                    sym("if"),
                    [sym("=="), sym("l"), 0],
                    [
                        sym("let"),
                        [[sym("stc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("stc"), 0],
                                [
                                    sym("and"),
                                    [
                                        sym("<="),
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128064]], 0],
                                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127936]], 0]
                                    ],
                                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304]], 0], 0]
                                ]
                            ],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("w")], 160, 1]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_pop_ready",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]],
                    [sym("sim"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 184]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("sim"), 0],
                    [
                        sym("let"),
                        [[sym("act"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), 80]]],
                        [
                            sym("if"),
                            [sym("!="), sym("act"), 0],
                            [sym("store"), sym("i64"), sym("wp"), 80, 0],
                            [
                                sym("progn"),
                                [sym("set!"), sym("act"), [sym("load"), sym("i64"), sym("wp"), 8]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("act"), 0],
                                    [
                                        sym("let"),
                                        [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 56]]],
                                        [sym("store"), sym("i64"), sym("wp"), 8, sym("nxt")],
                                        [sym("store"), sym("i64"), sym("wp"), 152, [sym("-"), [sym("load"), sym("i64"), sym("wp"), 152], 1]],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("load"), sym("i64"), sym("wp"), 152], 0],
                                            [
                                                sym("store-rel"),
                                                sym("i64"),
                                                sym("wp"),
                                                160,
                                                [sym("+"), [sym("load"), sym("i64"), sym("wp"), 160], 1]
                                            ]
                                        ],
                                        [sym("if"), [sym("=="), sym("nxt"), 0], [sym("store"), sym("i64"), sym("wp"), 16, 0]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("act"), 0],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 56, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 1]
                            ]
                        ],
                        [sym("ret"), sym("act")]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("rn"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), 80]]],
                    [
                        sym("if"),
                        [sym("!="), sym("rn"), 0],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("wp"), 80, 0],
                            [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("rn")]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [[sym("head"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), 8]]],
                    [sym("if"), [sym("=="), sym("head"), 0], [sym("ret"), 0]],
                    [
                        sym("let"),
                        [[sym("qlen"), sym("i64"), 0], [sym("cur"), sym("i64"), sym("head")]],
                        [
                            sym("while"),
                            [sym("!="), sym("cur"), 0],
                            [sym("set!"), sym("qlen"), [sym("+"), sym("qlen"), 1]],
                            [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56]]
                        ],
                        [
                            sym("let"),
                            [
                                [sym("pick"), sym("i64"), [sym("urem"), [sym("call"), "rt_acr_sim_rand"], sym("qlen")]],
                                [sym("prev"), sym("i64"), 0]
                            ],
                            [sym("set!"), sym("cur"), sym("head")],
                            [
                                sym("while"),
                                [sym(">"), sym("pick"), 0],
                                [sym("set!"), sym("prev"), sym("cur")],
                                [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56]],
                                [sym("set!"), sym("pick"), [sym("-"), sym("pick"), 1]]
                            ],
                            [
                                sym("let"),
                                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56]]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("prev"), 0],
                                    [sym("store"), sym("i64"), sym("wp"), 8, sym("nxt")],
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 56, sym("nxt")]
                                ],
                                [sym("store"), sym("i64"), sym("wp"), 152, [sym("-"), [sym("load"), sym("i64"), sym("wp"), 152], 1]],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), sym("wp"), 152], 0],
                                    [
                                        sym("store-rel"),
                                        sym("i64"),
                                        sym("wp"),
                                        160,
                                        [sym("+"), [sym("load"), sym("i64"), sym("wp"), 160], 1]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("load"), sym("i64"), sym("wp"), 16], sym("cur")],
                                    [sym("store"), sym("i64"), sym("wp"), 16, sym("prev")]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56, 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16, 1],
                                [sym("ret"), sym("cur")]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit idle peer wakeups and runnext probes.
# local
def xa_acr_rt_core_peer_wake():
    return [[sym("routine"), "rt_acr_wake_sleeping_peer", [[sym("skip_w"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_steal_enabled"]], 0], 0], [sym("ret")]], [sym("let"), [[sym("cl_q"), sym("i64"), 0], [sym("stc_q"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("skip_w")], 48]]], xa_acr_cl_len_set_form(sym("skip_w"), sym("cl_q")), [sym("let"), [[sym("ql"), sym("i64"), [sym("+"), [sym("+"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("skip_w")], 152], sym("cl_q")], [sym("if"), [sym("and"), [sym("!="), sym("stc_q"), 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc_q"), 130304]], 0], 0]], 1, 0]]]], [sym("if"), [sym("<="), sym("ql"), 0], [sym("ret")]], [sym("if"), [sym("and"), [sym("!="), sym("ql"), 2], [sym("or"), [sym("<"), sym("ql"), 256], [sym("!="), [sym("and"), sym("ql"), 255], 0]]], [sym("progn"), [sym("fence")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0], [sym("ret")]]]]]], [sym("tailcall"), "rt_acr_signal_sleeping_peer", sym("skip_w")]], [sym("routine"), "rt_acr_wake_sleeping_peer_io", [[sym("w"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_steal_enabled"]], 0], 0], [sym("ret")]], [sym("let"), [[sym("cl_q"), sym("i64"), 0]], xa_acr_cl_len_set_form(sym("w"), sym("cl_q")), [sym("let"), [[sym("ql"), sym("i64"), [sym("+"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 152], sym("cl_q")]]], [sym("if"), [sym("<="), sym("ql"), 0], [sym("ret")]], [sym("fence")], [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0], 0]], [sym("tailcall"), "rt_acr_signal_sleeping_peer", sym("w")]], [sym("if"), [sym("<="), sym("ql"), 1], [sym("ret")]], [sym("let"), [[sym("ep"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 160]], [sym("slot"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48], 124120]]], [sym("if"), [sym("!="), sym("ep"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0, sym("ep")], [sym("ret")]]]], [sym("if"), [sym("or"), [sym("=="), sym("ql"), 2], [sym("and"), [sym(">="), sym("ql"), 256], [sym("=="), [sym("and"), sym("ql"), 255], 0]]], [sym("tailcall"), "rt_acr_signal_sleeping_peer", sym("w")]]]]], [sym("routine"), "rt_acr_peer_runnext_locked", [[sym("w"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [[sym("nw"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]], [sym("warr"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]], [sym("k"), sym("i64"), 0]], [sym("if"), [sym("or"), [sym("<="), sym("nw"), 1], [sym("=="), sym("warr"), 0]], [sym("ret"), 0]], [sym("fence")], [sym("while"), [sym("<"), sym("k"), sym("nw")], [sym("let*"), [[sym("peer"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("k"), 192]]], [sym("stc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 48]]], [sym("if"), [sym("and"), [sym("!="), sym("peer"), sym("w")], [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 80], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 152], 0], [sym("and"), [sym("!="), sym("stc"), 0], [sym("or"), [sym("<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127936]], 0], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128000]], 0]], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304]], 0], 0]]]]], [sym("ret"), 1]]], [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]], [sym("ret"), 0]]], [sym("routine"), "rt_acr_rn_tag", [[sym("w"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("ret"), [sym("or"), [sym("shl"), [sym("+"), [sym("shl"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 144], 7], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 120]], 1], 1]]]]

# Emit the cross-worker stealing path (lock-free Chase-Lev steal first, then overflow FIFO & runnext rescue).
# local
def xa_acr_rt_core_steal():
    return [[sym("routine"), "rt_acr_try_steal", [[sym("w"), sym("i64")], [sym("full"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_steal_enabled"]], 0], 0], [sym("ret"), 0]], [sym("let"), [[sym("nw_s"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]]], [sym("if"), [sym("<="), sym("nw_s"), 1], [sym("ret"), 0]], [sym("let*"), [[sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72]], [sym("warr_s"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]], [sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48]], [sym("bounded"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), sym("full"), 0], [sym(">"), sym("nw_s"), 17]], 1, 0]], [sym("max_k"), sym("i64"), [sym("if"), [sym("!="), sym("bounded"), 0], 16, [sym("-"), sym("nw_s"), 1]]], [sym("cur_c"), sym("i64"), [sym("if"), [sym("!="), sym("bounded"), 0], [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 123008]], 0], 0]], [sym("vid"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("bounded"), 0], [sym(">"), sym("cur_c"), 0], [sym("<="), sym("cur_c"), sym("nw_s")]], [sym("-"), sym("cur_c"), 1], [sym("+"), sym("wid"), 1]]], [sym("seen"), sym("i64"), 0], [sym("k"), sym("i64"), 0]], [sym("if"), [sym("=="), sym("warr_s"), 0], [sym("ret"), 0]], [sym("if"), [sym(">="), sym("vid"), sym("nw_s")], [sym("set!"), sym("vid"), 0]], [sym("if"), [sym("!="), sym("bounded"), 0], [sym("let"), [[sym("nc"), sym("i64"), [sym("+"), sym("vid"), 16]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 123008]], 0, [sym("+"), [sym("if"), [sym(">="), sym("nc"), sym("nw_s")], [sym("-"), sym("nc"), sym("nw_s")], sym("nc")], 1]]]], [sym("while"), [sym("<"), sym("k"), sym("max_k")], [sym("if"), [sym(">="), sym("vid"), sym("nw_s")], [sym("set!"), sym("vid"), 0]], [sym("if"), [sym("=="), sym("vid"), sym("wid")], [sym("progn"), [sym("set!"), sym("vid"), [sym("+"), sym("vid"), 1]], [sym("if"), [sym(">="), sym("vid"), sym("nw_s")], [sym("set!"), sym("vid"), 0]]]], [sym("let*"), [[sym("victim"), sym("i64"), [sym("+"), sym("warr_s"), [sym("*"), sym("vid"), 192]]], [sym("v_stc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 48]], [sym("v_cl0"), sym("i64"), [sym("if"), [sym("!="), sym("v_stc"), 0], [sym("-"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("v_stc"), 128000]], 0], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("v_stc"), 127936]], 0]], 0]], [sym("v_cl"), sym("i64"), [sym("if"), [sym(">"), sym("v_cl0"), 0], sym("v_cl0"), 0]], [sym("v_inb"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("v_stc"), 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("v_stc"), 130304]], 0], 0]], 1, 0]], [sym("vlen"), sym("i64"), [sym("+"), [sym("+"), sym("v_cl"), sym("v_inb")], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 152]]], [sym("vrn_h"), sym("i64"), [sym("if"), [sym(">"), sym("vlen"), 0], 0, [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 80]]], [sym("snap"), sym("i64"), [sym("+"), [sym("+"), sym("stc"), 114688], [sym("shl"), [sym("and"), sym("vid"), 255], 4]]], [sym("go"), sym("i64"), [sym("if"), [sym(">="), sym("vlen"), 256], 1, 0]]], [sym("if"), [sym(">"), sym("vlen"), 0], [sym("set!"), sym("seen"), [sym("or"), sym("seen"), 1]]], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 176], 0], [sym("set!"), sym("seen"), [sym("or"), sym("seen"), 2]]], [sym("if"), [sym("and"), [sym("or"), [sym(">"), sym("vlen"), 0], [sym("!="), sym("vrn_h"), 0]], [sym("=="), sym("go"), 0]], [sym("let"), [[sym("tag"), sym("i64"), [sym("if"), [sym(">"), sym("vlen"), 0], [sym("shl"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 160], 1], [sym("call"), "rt_acr_rn_tag", sym("victim")]]]], [sym("if"), [sym("!="), sym("tag"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("snap")], 0]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 0, sym("tag")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8, 0], [sym("if"), [sym("!="), sym("vrn_h"), 0], [sym("set!"), sym("seen"), [sym("or"), sym("seen"), 2]]]], [sym("let"), [[sym("now"), sym("i64"), [sym("call"), "rt_acr_clock_now", sym("stc")]], [sym("t0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8]]], [sym("set!"), sym("seen"), [sym("or"), sym("seen"), 1]], [sym("if"), [sym("=="), sym("t0"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8, [sym("if"), [sym("=="), sym("now"), 0], 1, sym("now")]], [sym("if"), [sym("or"), [sym("<"), sym("now"), sym("t0")], [sym(">="), [sym("-"), sym("now"), sym("t0")], 200000]], [sym("set!"), sym("go"), 1]]]]]]], [sym("if"), [sym("and"), [sym("!="), sym("go"), 0], [sym(">"), sym("v_cl"), 0], [sym("!="), sym("v_stc"), 0]], xa_acr_cl_steal_victim_form(
        sym("w"),
        sym("wid"),
        sym("victim"),
        sym("v_stc"),
        sym("v_cl"),
        sym("snap")
    )], [sym("if"), [sym("and"), [sym("!="), sym("go"), 0], [sym("!="), sym("v_inb"), 0], [sym("!="), sym("v_stc"), 0]], [sym("let"), [[sym("isa"), sym("i64"), [sym("call"), "rt_acr_inbox_steal", sym("w"), sym("wid"), sym("victim"), sym("v_stc"), sym("snap")]]], [sym("if"), [sym("!="), sym("isa"), 0], [sym("ret"), sym("isa")]]]], [sym("if"), [sym("and"), [sym("!="), sym("go"), 0], [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 8], 0], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 80], 0]], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 0], 0]], [sym("let-mv"), [[sym("old_lk"), sym("i64")], [sym("got_lk"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("victim")], 0, 0, 1], [sym("if"), sym("got_lk"), [sym("let*"), [[sym("cur"), sym("i64"), 0], [sym("prev"), sym("i64"), 0], [sym("want"), sym("i64"), [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("victim")], 152], 1]], [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("want"), 1], 1, [sym("if"), [sym(">"), sym("want"), 32], 32, sym("want")]]], [sym("got"), sym("i64"), 0], [sym("scanned"), sym("i64"), 0], [sym("first"), sym("i64"), 0], [sym("last"), sym("i64"), 0]], [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("victim")], 8]], [sym("while"), [sym("and"), [sym("!="), sym("cur"), 0], [sym("<"), sym("got"), sym("lim")], [sym("<"), sym("scanned"), 64]], [sym("let"), [[sym("vnxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56]]], [sym("set!"), sym("scanned"), [sym("+"), sym("scanned"), 1]], [sym("if"), [sym("and"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16], 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 144], 0]], [sym("progn"), [sym("if"), [sym("=="), sym("prev"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("victim")], 8, sym("vnxt")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 56, sym("vnxt")]], [sym("if"), [sym("=="), sym("vnxt"), 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("victim")], 16, sym("prev")]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8, sym("wid")], [sym("if"), [sym("=="), sym("first"), 0], [sym("set!"), sym("first"), sym("cur")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("last")], 56, sym("cur")]], [sym("set!"), sym("last"), sym("cur")], [sym("set!"), sym("got"), [sym("+"), sym("got"), 1]]], [sym("set!"), sym("prev"), sym("cur")]], [sym("set!"), sym("cur"), sym("vnxt")]]], [sym("if"), [sym(">"), sym("got"), 0], [sym("progn"), [sym("call-void"), "rt_acr_runq_dec_locked", sym("victim"), sym("got")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("victim")], 56, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("victim")], 56], sym("got")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("last")], 56, 0], [sym("call-void"), "rt_spin_unlock", sym("victim")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("first")], 16, 1], [sym("let"), [[sym("rest"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("first")], 56]], [sym("ldp"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48], 127576]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("first")], 56, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0], sym("got")]], [sym("if"), [sym("!="), sym("rest"), 0], [sym("progn"), [sym("while"), [sym("!="), sym("rest"), 0], [sym("let"), [[sym("rn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rest")], 56]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rest")], 56, 0], xa_acr_cl_push_pub_form(sym("w"), sym("rest"), None), [sym("set!"), sym("rest"), sym("rn")]]], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]]]], [sym("ret"), sym("first")]], [sym("let"), [[sym("vrn"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 80]]], [sym("if"), [sym("and"), [sym("!="), sym("vrn"), 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vrn")], 16], 0], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vrn")], 144], 0], [sym("=="), [sym("call"), "rt_acr_rn_tag", sym("victim")], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("snap")], 0]]], [sym("let-mv"), [[sym("_old_rn"), sym("i64")], [sym("rn_ok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("victim")], 80, sym("vrn"), 0], [sym("if"), sym("rn_ok"), [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("vrn")], 8, sym("wid")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vrn")], 56, 0], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vrn")], 16, 1], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("victim")], 56, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("victim")], 56], 1]], [sym("call-void"), "rt_spin_unlock", sym("victim")], [sym("let"), [[sym("ldp"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48], 127576]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0], 1]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8, 0], [sym("ret"), sym("vrn")]], [sym("call-void"), "rt_spin_unlock", sym("victim")]]], [sym("call-void"), "rt_spin_unlock", sym("victim")]]]]]]]]], [sym("set!"), sym("vid"), [sym("+"), sym("vid"), 1]], [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 168, sym("seen")], [sym("ret"), 0]]]]]

# Emit worker wake claims and local I/O notification.
# local
def xa_acr_rt_core_io_wake():
    return [
        [
            sym("routine"),
            "rt_acr_claim_worker_wake_ex",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]],
                    [sym("sf"), sym("i64"), [sym("load-acq"), sym("i64"), sym("wp"), 176]]
                ],
                [sym("if"), [sym("=="), sym("sf"), 0], [sym("ret"), 0]],
                [
                    sym("if"),
                    [sym("=="), sym("sf"), 1],
                    [
                        sym("let-mv"),
                        [[sym("_old"), sym("i64")], [sym("claimed"), sym("b1")]],
                        [sym("cas"), sym("i64"), sym("wp"), 176, 1, 0],
                        [
                            sym("if"),
                            sym("claimed"),
                            [sym("progn"), [sym("xadd"), sym("i64"), sym("wp"), 32, 1], [sym("ret"), 1]]
                        ]
                    ]
                ],
                [
                    sym("impl"),
                    [sym("acr-no-reactor"), [sym("progn")]],
                    [
                        sym("portable"),
                        [
                            sym("if"),
                            [sym("=="), sym("sf"), 2],
                            [
                                sym("let-mv"),
                                [[sym("_old2"), sym("i64")], [sym("claimed2"), sym("b1")]],
                                [sym("cas"), sym("i64"), sym("wp"), 176, 2, 0],
                                [
                                    sym("if"),
                                    sym("claimed2"),
                                    [sym("progn"), [sym("xadd"), sym("i64"), sym("wp"), 32, 1], [sym("ret"), 2]]
                                ]
                            ]
                        ]
                    ]
                ]
            ],
            [sym("ret"), 0]
        ],
        [
            sym("routine"),
            "rt_acr_claim_worker_wake",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("k"), sym("i64"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]],
                [sym("ret"), [sym("if"), [sym("!="), sym("k"), 0], 1, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_shard_has_waiters",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("shs"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("shs"), 0], [sym("ret"), 0]],
                [
                    sym("let"),
                    [
                        [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72]],
                        [
                            sym("nsh"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("wid"), 0], [sym(">="), sym("wid"), sym("nsh")]],
                        [sym("ret"), 0]
                    ],
                    [
                        sym("let"),
                        [[sym("sh"), sym("i64"), [sym("+"), sym("shs"), [sym("shl"), sym("wid"), 7]]]],
                        [
                            sym("if"),
                            [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 32], 0],
                            [sym("ret"), 1]
                        ],
                        [
                            sym("if"),
                            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 48], 0],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("if"),
                            [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sh")], 0, 1], 0],
                            [sym("call-void"), "rt_spin_lock", sym("sh")]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sh")], 48]],
                                [
                                    sym("act"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("!="), sym("r"), 0],
                                            [
                                                sym("or"),
                                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 232], 0],
                                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 392], 0],
                                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216], 0]
                                            ]
                                        ],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sh")], 0, 0],
                            [sym("ret"), sym("act")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_reactor_kick_worker",
            [[sym("w"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("shs"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0]
                    ]
                ],
                [sym("if"), [sym("=="), sym("shs"), 0], [sym("ret")]],
                [
                    sym("let"),
                    [
                        [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72]],
                        [
                            sym("nsh"),
                            sym("i64"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("wid"), 0], [sym(">="), sym("wid"), sym("nsh")]],
                        [sym("ret")]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("evfd"),
                                sym("i64"),
                                [
                                    sym("load"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("shs"), [sym("shl"), sym("wid"), 7]]],
                                    16
                                ]
                            ],
                            [sym("one"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("evfd"), 0],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("one")], 0, 1],
                                [
                                    sym("let"),
                                    [[sym("rc"), sym("i64"), [sym("sys"), sym("write"), sym("evfd"), sym("one"), 8]]],
                                    [
                                        sym("while"),
                                        [sym("=="), sym("rc"), -4],
                                        [sym("set!"), sym("rc"), [sym("sys"), sym("write"), sym("evfd"), sym("one"), 8]]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_signal_worker",
            [[sym("w"), sym("i64")], [sym("kind"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), sym("kind"), 1],
                [sym("sys-void"), sym("futex"), [sym("+"), sym("w"), 32], 129, 1, 0, 0, 0],
                [
                    sym("impl"),
                    [sym("acr-no-reactor"), [sym("progn")]],
                    [
                        sym("portable"),
                        [sym("if"), [sym("=="), sym("kind"), 2], [sym("call-void"), "rt_acr_reactor_kick_worker", sym("w")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_wake_local_io",
            [
                [sym("w"), sym("i64")],
                [sym("wid"), sym("i64")],
                [sym("act"), sym("i64")],
                [sym("waiter"), sym("i64")],
                [sym("take"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_spin_lock", sym("w")],
            [
                sym("if"),
                [
                    sym("or"),
                    [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8], sym("wid")],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 16], 5]
                ],
                [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("w")], [sym("ret"), 0]]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("waiter")], 56, 1],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 1],
            [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("act")],
                16,
                [sym("if"), [sym("!="), sym("take"), 0], 1, 0]
            ],
            [
                sym("if"),
                [sym("=="), sym("take"), 0],
                [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("w")],
            [sym("ret"), [sym("if"), [sym("!="), sym("take"), 0], 2, 1]]
        ]
    ]

# Emit batched I/O wakeup and handoff bookkeeping.
# local
def xa_acr_rt_core_io_wake_batch():
    return [
        [
            sym("routine"),
            "rt_acr_wake_batch_on_worker",
            [[sym("w"), sym("i64")], [sym("wlist"), sym("i64")], [sym("take_first"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("warr"),
                        sym("i64"),
                        [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0]
                    ],
                    [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72]],
                    [
                        sym("self_act"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888]], 0]
                    ],
                    [sym("first_act"), sym("i64"), 0],
                    [sym("pushed_w"), sym("i64"), 0],
                    [sym("cur"), sym("i64"), sym("wlist")],
                    [sym("rest_head"), sym("i64"), 0],
                    [sym("rest_tail"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 1], 0],
                    [sym("call-void"), "rt_spin_lock", sym("w")]
                ],
                [
                    sym("let"),
                    [[sym("bh"), sym("i64"), 0], [sym("bt"), sym("i64"), 0], [sym("bc"), sym("i64"), 0]],
                    [
                        sym("while"),
                        [sym("!="), sym("cur"), 0],
                        [
                            sym("let*"),
                            [
                                [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                                [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 40]]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("!="), sym("act"), 0], [sym("=="), sym("act"), sym("self_act")]],
                                [
                                    sym("progn"),
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216, 1],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56, 1]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("!="), sym("act"), 0],
                                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8], sym("wid")],
                                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 16], 5]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("take"),
                                                sym("i64"),
                                                [sym("if"), [sym("and"), [sym("=="), sym("first_act"), 0], [sym("!="), sym("take_first"), 0]], 1, 0]
                                            ]
                                        ],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56, 1],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 1],
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, sym("take")],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("take"), 0],
                                            [sym("set!"), sym("first_act"), sym("act")],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 56, 0],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("bt"), 0],
                                                    [sym("set!"), sym("bh"), sym("act")],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bt")], 56, sym("act")]
                                                ],
                                                [sym("set!"), sym("bt"), sym("act")],
                                                [sym("set!"), sym("bc"), [sym("+"), sym("bc"), 1]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, 0],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("rest_tail"), 0],
                                            [sym("set!"), sym("rest_head"), sym("cur")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rest_tail")], 0, sym("cur")]
                                        ],
                                        [sym("set!"), sym("rest_tail"), sym("cur")]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("cur"), sym("nxt")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("bc"), 0],
                        [
                            sym("let"),
                            [
                                [sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]],
                                [sym("tl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16]]
                            ],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("wp"),
                                152,
                                [sym("+"), [sym("load"), sym("i64"), sym("wp"), 152], sym("bc")]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("tl"), 0],
                                [sym("store"), sym("i64"), sym("wp"), 8, sym("bh")],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tl")], 56, sym("bh")]
                            ],
                            [sym("store"), sym("i64"), sym("wp"), 16, sym("bt")],
                            [sym("set!"), sym("pushed_w"), 1]
                        ]
                    ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0, 0],
                [sym("set!"), sym("cur"), sym("rest_head")],
                [
                    sym("while"),
                    [sym("!="), sym("cur"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0]],
                            [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 40]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("act"), 0],
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8], sym("wid")]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("local"),
                                        sym("i64"),
                                        [
                                            sym("call"),
                                            "rt_acr_wake_local_io",
                                            sym("w"),
                                            sym("wid"),
                                            sym("act"),
                                            sym("cur"),
                                            [sym("if"), [sym("=="), sym("first_act"), 0], sym("take_first"), 0]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("local"), 0],
                                    [
                                        sym("progn"),
                                        [
                                            sym("if"),
                                            [sym("=="), sym("local"), 2],
                                            [sym("set!"), sym("first_act"), sym("act")],
                                            [sym("set!"), sym("pushed_w"), 1]
                                        ],
                                        [sym("set!"), sym("cur"), sym("nxt")],
                                        [sym("continue")]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("act"), 0],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208, 1]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0, 0],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56, 1],
                        [
                            sym("if"),
                            [sym("!="), sym("act"), 0],
                            [
                                sym("let"),
                                [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64]]],
                                [sym("call-void"), "rt_spin_lock", sym("mlk")],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216, 1],
                                [
                                    sym("let"),
                                    [[sym("widx"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8]]],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("widx"), 0],
                                        [
                                            sym("progn"),
                                            [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                            [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 216], 129, 1, 0, 0, 0]
                                        ],
                                        [
                                            sym("let"),
                                            [
                                                [sym("ow"), sym("i64"), 0],
                                                [sym("taken"), sym("i64"), 0],
                                                [sym("need_wake"), sym("i64"), 0],
                                                [sym("wake_peer"), sym("i64"), 0]
                                            ],
                                            [
                                                sym("while"),
                                                [sym("=="), 1, 1],
                                                [sym("set!"), sym("ow"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192]]],
                                                [sym("call-void"), "rt_spin_lock", sym("ow")],
                                                [
                                                    sym("let"),
                                                    [[sym("widx2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8]]],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("widx2"), sym("widx")],
                                                        [
                                                            sym("progn"),
                                                            [
                                                                sym("if"),
                                                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 16], 5],
                                                                [
                                                                    sym("progn"),
                                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128, 0],
                                                                    [
                                                                        sym("if"),
                                                                        [
                                                                            sym("and"),
                                                                            [sym("!="), sym("ow"), sym("w")],
                                                                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144], 0]
                                                                        ],
                                                                        [
                                                                            sym("progn"),
                                                                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 8, sym("wid")],
                                                                            [
                                                                                sym("store"),
                                                                                sym("i64"),
                                                                                [sym("i64->ptr"), sym("ow")],
                                                                                56,
                                                                                [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 56], 1]
                                                                            ],
                                                                            [sym("call-void"), "rt_spin_unlock", sym("ow")],
                                                                            [sym("set!"), sym("ow"), sym("w")],
                                                                            [sym("call-void"), "rt_spin_lock", sym("ow")],
                                                                            [
                                                                                sym("store"),
                                                                                sym("i64"),
                                                                                [sym("i64->ptr"), sym("w")],
                                                                                56,
                                                                                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 56], 1]
                                                                            ]
                                                                        ]
                                                                    ],
                                                                    [
                                                                        sym("if"),
                                                                        [
                                                                            sym("and"),
                                                                            [sym("=="), sym("ow"), sym("w")],
                                                                            [sym("!="), sym("take_first"), 0],
                                                                            [sym("=="), sym("first_act"), 0]
                                                                        ],
                                                                        [
                                                                            sym("progn"),
                                                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 1],
                                                                            [sym("set!"), sym("first_act"), sym("act")],
                                                                            [sym("set!"), sym("taken"), 1]
                                                                        ],
                                                                        [
                                                                            sym("progn"),
                                                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16, 0],
                                                                            [sym("call-void"), "rt_acr_runq_push_locked", sym("ow"), sym("act")],
                                                                            [
                                                                                sym("if"),
                                                                                [sym("=="), sym("ow"), sym("w")],
                                                                                [sym("set!"), sym("pushed_w"), 1],
                                                                                [
                                                                                    sym("progn"),
                                                                                    [sym("set!"), sym("wake_peer"), 1],
                                                                                    [sym("set!"), sym("need_wake"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("ow")]],
                                                                                    [
                                                                                        sym("if"),
                                                                                        [
                                                                                            sym("and"),
                                                                                            [sym("!="), sym("need_wake"), 0],
                                                                                            [
                                                                                                sym("=="),
                                                                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 8],
                                                                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 16]
                                                                                            ]
                                                                                        ],
                                                                                        [sym("set!"), sym("wake_peer"), 0]
                                                                                    ]
                                                                                ]
                                                                            ]
                                                                        ]
                                                                    ]
                                                                ]
                                                            ],
                                                            [sym("call-void"), "rt_spin_unlock", sym("ow")],
                                                            [sym("break")]
                                                        ],
                                                        [
                                                            sym("progn"),
                                                            [sym("call-void"), "rt_spin_unlock", sym("ow")],
                                                            [sym("set!"), sym("widx"), sym("widx2")],
                                                            [sym("if"), [sym("<"), sym("widx"), 0], [sym("break")]]
                                                        ]
                                                    ]
                                                ]
                                            ],
                                            [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("need_wake"), 0],
                                                [sym("call-void"), "rt_acr_signal_worker", sym("ow"), sym("need_wake")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("!="), sym("wake_peer"), 0],
                                                [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("ow")]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [sym("if"), [sym("!="), sym("act"), 0], [sym("call-void"), "rt_acr_desc_release", sym("act")]],
                        [sym("set!"), sym("cur"), sym("nxt")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("pushed_w"), 0],
                    [sym("call-void"), "rt_acr_wake_sleeping_peer_io", sym("w")]
                ],
                [sym("ret"), sym("first_act")]
            ]
        ]
    ]

# Emit pooled 4 KiB (16 KiB AArch64) closure-capture block allocation and bounded release.
# local
def xa_acr_rt_core_cap_pool():
    return [[sym("routine"), "rt_acr_cap_pgz", None, sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("ret"), [sym("if"), [sym("=="), [sym("arch-id")], 1], 16384, 4096]]], [sym("routine"), "rt_acr_cap_alloc", None, sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [[sym("mslot"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 127520]]], [sym("if"), [sym("!="), sym("mslot"), 0], [sym("let"), [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]]], [sym("if"), [sym("!="), sym("hd"), 0], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], 1]], [sym("ret"), sym("hd")]]]]]], [sym("let"), [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cap_lock"]], [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_cap_free"]], [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_cap_cnt"]]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("let"), [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]]], [sym("if"), [sym("!="), sym("hd"), 0], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0], 1]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_act"]], 0, 1], [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("hd")]]]], [sym("call-void"), "rt_spin_unlock", sym("lk")]], [sym("let*"), [[sym("pgz"), sym("i64"), [sym("call"), "rt_acr_cap_pgz"]], [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0, sym("pgz"), 3, 34, -1, 0]]], [sym("if"), [sym("or"), [sym("<="), sym("m"), 0], [sym("u>"), sym("m"), -4096]], [sym("ret"), 0]], [sym("ret"), sym("m")]]], [sym("routine"), "rt_acr_cap_release", [[sym("base"), sym("i64")], [sym("sz"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("if"), [sym("or"), [sym("=="), sym("base"), 0], [sym("<="), sym("sz"), 0]], [sym("ret")]], [sym("let"), [[sym("pgz"), sym("i64"), [sym("call"), "rt_acr_cap_pgz"]], [sym("pcap"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0]]], [sym("if"), [sym("and"), [sym("=="), sym("sz"), sym("pgz")], [sym(">"), sym("pcap"), 0]], [sym("progn"), [sym("let"), [[sym("mslot"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 127520]], [sym("wcap"), sym("i64"), [sym("if"), [sym("<"), sym("pcap"), 16], sym("pcap"), 16]]], [sym("if"), [sym("!="), sym("mslot"), 0], [sym("let"), [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8]]], [sym("if"), [sym("<"), sym("cnt"), sym("wcap")], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("base")], 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0, sym("base")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8, [sym("+"), sym("cnt"), 1]], [sym("if"), [sym("=="), sym("cnt"), 4], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_act"]], 0, 1]], [sym("ret")]]]]]], [sym("let*"), [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cap_lock"]], [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_cap_free"]], [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_cap_cnt"]], [sym("nw_c"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0]], [sym("gmax"), sym("i64"), [sym("if"), [sym(">"), sym("nw_c"), 16], [sym("shl"), sym("nw_c"), 4], 256]], [sym("gcap"), sym("i64"), [sym("if"), [sym("<"), sym("pcap"), 16], sym("pcap"), sym("gmax")]]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("let"), [[sym("gcnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0]]], [sym("if"), [sym("<"), sym("gcnt"), sym("gcap")], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("base")], 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, sym("base")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0, [sym("+"), sym("gcnt"), 1]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_act"]], 0, 1], [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]]], [sym("call-void"), "rt_spin_unlock", sym("lk")]]]]], [sym("sys-void"), sym("munmap"), sym("base"), sym("sz")], [sym("ret")]], [sym("routine"), "rt_acr_cap_reclaim_idle", [[sym("w"), sym("i64")], [sym("wseq_s"), sym("i64")], [sym("dl"), sym("i64")]], sym("->"), None, [sym("attrs"), sym("noguard")], [sym("let*"), [[sym("pcap"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0]], [sym("keep"), sym("i64"), [sym("if"), [sym("<="), sym("pcap"), 16], 0, 4]], [sym("pgz"), sym("i64"), [sym("call"), "rt_acr_cap_pgz"]], [sym("epfd"), sym("i64"), -1], [sym("mslot"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48], 127520]]], xa_acr_rt_core_idle_epfd(), [sym("if"), [sym("and"), [sym(">"), sym("keep"), 0], [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], sym("keep")], [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_cnt"]], 0], sym("keep")]], [sym("ret")]], [sym("if"), [sym("and"), [sym(">"), sym("keep"), 0], [sym("=="), [sym("call"), "rt_acr_cap_trim_ready"], 0]], [sym("ret")]], [sym("while"), [sym("and"), [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], sym("keep")], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0], 0], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], [sym("let*"), [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]], [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0, sym("nx")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], 1]], [sym("sys-void"), sym("munmap"), sym("hd"), sym("pgz")]]], [sym("let"), [[sym("cp"), sym("i64"), [sym("sym-addr"), "acr_cap_cnt"]], [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_cap_free"]], [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cap_lock"]]], [sym("while"), [sym("and"), [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0], sym("keep")], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0]], [sym("let"), [[sym("batch"), sym("i64"), 0]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("let"), [[sym("gcnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0]]], [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 32], sym("wseq_s")], [sym(">"), sym("gcnt"), sym("keep")]], [sym("let"), [[sym("want"), sym("i64"), [sym("-"), sym("gcnt"), sym("keep")]], [sym("n"), sym("i64"), 0]], [sym("if"), [sym(">"), sym("want"), 16], [sym("set!"), sym("want"), 16]], [sym("while"), [sym("<"), sym("n"), sym("want")], [sym("let"), [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]]], [sym("if"), [sym("=="), sym("hd"), 0], [sym("break")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, sym("batch")], [sym("set!"), sym("batch"), sym("hd")], [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0, [sym("-"), sym("gcnt"), sym("n")]]]]], [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("if"), [sym("=="), sym("batch"), 0], [sym("break")]], [sym("while"), [sym("!="), sym("batch"), 0], [sym("let"), [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("batch")], 0]]], [sym("sys-void"), sym("munmap"), sym("batch"), sym("pgz")], [sym("set!"), sym("batch"), sym("nx")]]]]]], [sym("ret")]]]]

# Emit zero-mmap small closure-capture copying with fallback to rt_w2p_copy_capture.
# local
def xa_acr_rt_core_cap_copy():
    return [
        [
            sym("routine"),
            "rt_acr_cap_copy_one_small",
            [
                [sym("vw"), sym("i64")],
                [sym("ns"), sym("i64")],
                [sym("hp"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("ob"), sym("i64")],
                [sym("tab"), sym("i64")],
                [sym("cnt_slot"), sym("i64")],
                [sym("bump_slot"), sym("i64")],
                [sym("end_lim"), sym("i64")],
                [sym("dst_tc"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("tg"), sym("i64"), [sym("and"), sym("vw"), 7]]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("tg"), 0], [sym("=="), sym("vw"), 7]],
                    [sym("ret"), sym("vw")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("-"), sym("vw"), sym("tg")]],
                        [
                            sym("in_src"),
                            sym("b1"),
                            [
                                sym("or"),
                                [
                                    sym("and"),
                                    [sym("!="), sym("ns"), 0],
                                    [sym("u>="), sym("obj"), sym("ns")],
                                    [sym("u<"), sym("obj"), sym("hp")]
                                ],
                                [
                                    sym("and"),
                                    [sym("!="), sym("os"), 0],
                                    [sym("u>="), sym("obj"), sym("os")],
                                    [sym("u<"), sym("obj"), sym("ob")]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("not"), sym("in_src")],
                        [
                            sym("progn"),
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("tg"), 5],
                                    [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0], 248], 40]
                                ],
                                [sym("ret"), -1]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("tg"), 2], [sym("=="), sym("tg"), 5]],
                                [
                                    sym("let"),
                                    [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]]],
                                    [
                                        sym("if"),
                                        [
                                            sym("or"),
                                            [sym("!="), [sym("and"), sym("hdr"), 4], 0],
                                            [sym("=="), [sym("and"), sym("hdr"), 248], 144]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), [sym("call"), "rt_w2p_sbin_register_tc", sym("dst_tc"), [sym("-"), sym("obj"), 16]], 0],
                                            [sym("ret"), -3]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("and"),
                                    [sym("=="), sym("tg"), 5],
                                    [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0], 248], 176]
                                ],
                                [
                                    sym("let"),
                                    [[sym("pend"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16]]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("pend"), 0], [sym("!="), sym("pend"), 1], [sym("!="), sym("pend"), 2]],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 64]], 0, 1]
                                    ]
                                ]
                            ],
                            [sym("ret"), sym("vw")]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("idx"),
                                sym("i64"),
                                [sym("and"), [sym("xor"), [sym("shr"), sym("obj"), 3], [sym("shr"), sym("obj"), 10]], 63]
                            ]
                        ],
                        [
                            sym("while"),
                            [sym("=="), 1, 1],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("k"),
                                        sym("i64"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("idx"), 4]]], 0]
                                    ]
                                ],
                                [sym("if"), [sym("=="), sym("k"), 0], [sym("break")]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("k"), sym("obj")],
                                    [
                                        sym("ret"),
                                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("idx"), 4]]], 8]
                                    ]
                                ],
                                [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1], 63]]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cnt_slot")], 0]],
                                [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0]],
                                [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]],
                                [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]],
                                [sym("dst"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0]]
                            ],
                            [sym("if"), [sym("and"), [sym("=="), sym("tg"), 5], [sym("=="), sym("sub"), 40]], [sym("ret"), -1]],
                            [
                                sym("if"),
                                [
                                    sym("or"),
                                    [sym(">="), sym("cnt"), 48],
                                    [sym("u>"), [sym("+"), sym("dst"), sym("totb")], sym("end_lim")]
                                ],
                                [sym("ret"), -2]
                            ],
                            [
                                sym("if"),
                                [sym("and"), [sym("=="), sym("tg"), 5], [sym("=="), sym("sub"), 176]],
                                [
                                    sym("let"),
                                    [[sym("pend"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16]]],
                                    [
                                        sym("if"),
                                        [sym("and"), [sym("!="), sym("pend"), 0], [sym("!="), sym("pend"), 1], [sym("!="), sym("pend"), 2]],
                                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 64]], 0, 1]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("nv"), sym("i64"), [sym("or"), sym("dst"), sym("tg")]]],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("bump_slot")],
                                    0,
                                    [sym("+"), sym("dst"), sym("totb")]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("idx"), 4]]],
                                    0,
                                    sym("obj")
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("idx"), 4]]],
                                    8,
                                    sym("nv")
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cnt_slot")], 0, [sym("+"), sym("cnt"), 1]],
                                [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("obj")], sym("totb")],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("tg"), 5], [sym("=="), sym("sub"), 176]],
                                    [
                                        sym("let"),
                                        [[sym("pend2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("dst")], 16]]],
                                        [
                                            sym("if"),
                                            [
                                                sym("and"),
                                                [sym("!="), sym("pend2"), 0],
                                                [sym("!="), sym("pend2"), 1],
                                                [sym("!="), sym("pend2"), 2]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("=="), [sym("call"), "rt_w1s_fut_weak_reg_tc", sym("dst_tc"), sym("dst"), sym("pend2"), 0], 0],
                                                [sym("ret"), -3],
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend2"), 56]], 0, 1]
                                            ]
                                        ]
                                    ]
                                ],
                                [sym("ret"), sym("nv")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_copy_capture",
            [[sym("clo"), sym("val")], [sym("dst_tc"), sym("i64")]],
            sym("->"),
            [sym("val"), sym("i64"), sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cw"), sym("i64"), [sym("val->i64"), sym("clo")]],
                    [sym("cobj"), sym("i64"), [sym("-"), sym("cw"), 4]],
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("hp"), sym("i64"), [sym("hp-get")]],
                    [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                    [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
                    [
                        sym("in_n"),
                        sym("b1"),
                        [
                            sym("and"),
                            [sym("!="), sym("ns"), 0],
                            [sym("u>="), sym("cobj"), sym("ns")],
                            [sym("u<"), sym("cobj"), sym("hp")]
                        ]
                    ],
                    [
                        sym("in_o"),
                        sym("b1"),
                        [
                            sym("and"),
                            [sym("!="), sym("os"), 0],
                            [sym("u>="), sym("cobj"), sym("os")],
                            [sym("u<"), sym("cobj"), sym("ob")]
                        ]
                    ]
                ],
                [sym("if"), [sym("not"), [sym("or"), sym("in_n"), sym("in_o")]], [sym("ret"), sym("clo"), 0, 0, 0]],
                [
                    sym("let*"),
                    [
                        [sym("pgz"), sym("i64"), [sym("call"), "rt_acr_cap_pgz"]],
                        [sym("blk"), sym("i64"), [sym("call"), "rt_acr_cap_alloc"]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("blk"), 0],
                        [sym("tailcall"), "rt_w2p_copy_capture", sym("clo"), sym("dst_tc")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("tab"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024]]],
                            [sym("cnt_slot"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [sym("bump_slot"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8]]],
                            [sym("end_lim"), sym("i64"), [sym("+"), sym("blk"), sym("pgz")]],
                            [sym("zi"), sym("i64"), 0]
                        ],
                        [
                            sym("while"),
                            [sym("<"), sym("zi"), 1024],
                            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), sym("zi")]], 0, 0],
                            [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 16]]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cnt_slot")], 0, 0],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0, sym("blk")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("ncw"),
                                    sym("i64"),
                                    [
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
                                [sym("ovf"), sym("i64"), 0]
                            ],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("ncw"), -1], [sym("=="), sym("ncw"), -3]],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_acr_cap_release", sym("blk"), sym("pgz")],
                                    [sym("ret"), [None], sym("ncw"), 0, 0]
                                ]
                            ],
                            [sym("if"), [sym("=="), sym("ncw"), -2], [sym("set!"), sym("ovf"), 1]],
                            [
                                sym("let"),
                                [[sym("scan"), sym("i64"), sym("blk")]],
                                [
                                    sym("while"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("ovf"), 0],
                                        [sym("u<"), sym("scan"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0]]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 0]],
                                            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248]],
                                            [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8]],
                                            [sym("sbeg"), sym("i64"), 0],
                                            [sym("send"), sym("i64"), 0]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("=="), sym("sub"), 8],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 8]],
                                                [sym("set!"), sym("send"), [sym("+"), sym("scan"), 24]]
                                            ],
                                            [
                                                sym("if"),
                                                [
                                                    sym("or"),
                                                    [sym("=="), sym("sub"), 24],
                                                    [sym("=="), sym("sub"), 64],
                                                    [sym("=="), sym("sub"), 120],
                                                    [sym("=="), sym("sub"), 152],
                                                    [sym("=="), sym("sub"), 176],
                                                    [sym("=="), sym("sub"), 200]
                                                ],
                                                [
                                                    sym("progn"),
                                                    [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 8]],
                                                    [sym("set!"), sym("send"), [sym("+"), sym("scan"), 16]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [sym("=="), sym("sub"), 168],
                                                    [
                                                        sym("progn"),
                                                        [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 16]],
                                                        [sym("set!"), sym("send"), [sym("+"), sym("scan"), 24]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("sub"), 32],
                                                        [
                                                            sym("progn"),
                                                            [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 32]],
                                                            [sym("set!"), sym("send"), [sym("+"), sym("scan"), sym("totb")]]
                                                        ],
                                                        [
                                                            sym("if"),
                                                            [sym("or"), [sym("=="), sym("sub"), 104], [sym("=="), sym("sub"), 232]],
                                                            [
                                                                sym("progn"),
                                                                [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 16]],
                                                                [sym("set!"), sym("send"), [sym("+"), sym("scan"), sym("totb")]]
                                                            ]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        [
                                            sym("let"),
                                            [[sym("p"), sym("i64"), sym("sbeg")]],
                                            [
                                                sym("while"),
                                                [sym("u<"), sym("p"), sym("send")],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [sym("ov"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0]],
                                                        [
                                                            sym("nv"),
                                                            sym("i64"),
                                                            [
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
                                                    [
                                                        sym("if"),
                                                        [sym("or"), [sym("=="), sym("nv"), -1], [sym("=="), sym("nv"), -3]],
                                                        [
                                                            sym("progn"),
                                                            [sym("call-void"), "rt_acr_cap_release", sym("blk"), sym("pgz")],
                                                            [sym("ret"), [None], sym("nv"), 0, 0]
                                                        ]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("=="), sym("nv"), -2],
                                                        [sym("progn"), [sym("set!"), sym("ovf"), 1], [sym("break")]]
                                                    ],
                                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, sym("nv")]
                                                ],
                                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 8]]
                                            ]
                                        ],
                                        [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("ovf"), 0],
                                [
                                    sym("progn"),
                                    [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("dst_tc"), 1],
                                    [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("dst_tc"), 0],
                                    [sym("call-void"), "rt_w2p_fut_drain_dead", sym("dst_tc")],
                                    [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("dst_tc")],
                                    [sym("call-void"), "rt_acr_cap_release", sym("blk"), sym("pgz")],
                                    [sym("tailcall"), "rt_w2p_copy_capture", sym("clo"), sym("dst_tc")]
                                ]
                            ],
                            [
                                sym("ret"),
                                [sym("i64->val"), sym("ncw")],
                                sym("blk"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0],
                                sym("end_lim")
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit the ACR old-gen slab pool's size classes (buckets: 64K, 128K, 256K, 512K, 1M, 2M), the promotion limit of a
# pooled slab, and the byte cap with its CAS reservation.
# local
def xa_acr_rt_core_old_pool_sizing():
    return [
        [
            sym("routine"),
            "rt_acr_old_bucket",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("sz"), 65536], [sym("ret"), 0]],
            [sym("if"), [sym("=="), sym("sz"), 131072], [sym("ret"), 1]],
            [sym("if"), [sym("=="), sym("sz"), 262144], [sym("ret"), 2]],
            [sym("if"), [sym("=="), sym("sz"), 524288], [sym("ret"), 3]],
            [sym("if"), [sym("=="), sym("sz"), 1048576], [sym("ret"), 4]],
            [sym("if"), [sym("=="), sym("sz"), 2097152], [sym("ret"), 5]],
            [sym("ret"), -1]
        ],
        [
            sym("routine"),
            "rt_acr_old_soft_end",
            [
                [sym("tc"), sym("i64")],
                [sym("os"), sym("i64")],
                [sym("oe"), sym("i64")],
                [sym("nsz"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("osz"), sym("i64"), [sym("-"), sym("oe"), sym("os")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u<"), sym("osz"), 65536],
                        [sym("u>"), sym("osz"), 2097152],
                        [sym("!="), [sym("and"), sym("osz"), [sym("-"), sym("osz"), 1]], 0],
                        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904], 0]
                    ],
                    [sym("ret"), sym("oe")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("semi"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 80]],
                        [
                            sym("lim"),
                            sym("i64"),
                            [
                                sym("+"),
                                [
                                    sym("+"),
                                    sym("os"),
                                    [sym("+"), [sym("if"), [sym("u<"), sym("semi"), 65536], 65536, sym("semi")], sym("nsz")]
                                ],
                                4096
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("if"), [sym("u<"), sym("lim"), sym("oe")], sym("lim"), sym("oe")]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_old_pool_reserve",
            [[sym("sz"), sym("i64")], [sym("cap"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]]]],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("bp"), 0]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("cur"), 0], [sym("u>"), [sym("+"), sym("cur"), sym("sz")], sym("cap")]],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), sym("bp"), 0, sym("cur"), [sym("+"), sym("cur"), sym("sz")]],
                            [sym("if"), sym("ok"), [sym("ret"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_old_pool_cap",
            None,
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_old_pool_cap"]],
                    [sym("raw"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("raw"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("ocap"),
                                sym("i64"),
                                [
                                    sym("call"),
                                    "rt_acr_parse_env_u64",
                                    [sym("val->i64"), [sym("data"), "acr_d_env_old_pool_cap"]],
                                    23,
                                    67108864,
                                    0,
                                    1073741824
                                ]
                            ]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0, 0, [sym("+"), sym("ocap"), 1]],
                            [sym("set!"), sym("raw"), [sym("if"), sym("ok"), [sym("+"), sym("ocap"), 1], sym("old")]]
                        ]
                    ]
                ],
                [sym("ret"), [sym("if"), [sym(">"), sym("raw"), 0], [sym("-"), sym("raw"), 1], 0]]
            ]
        ]
    ]

# Emit byte-capped power-of-2 ACR old-gen slab pool allocation and release (zero-filled reuse, warm or page-dropped).
# local
def xa_acr_rt_core_old_pool():
    return [
        [
            sym("routine"),
            "rt_acr_old_alloc",
            [[sym("sz"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("b"), sym("i64"), [sym("call"), "rt_acr_old_bucket", sym("sz")]],
                    [
                        sym("cap"),
                        sym("i64"),
                        [sym("if"), [sym(">="), sym("b"), 0], [sym("call"), "rt_acr_old_pool_cap"], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("b"), 0], [sym(">"), sym("cap"), 0]],
                    [
                        sym("progn"),
                        [
                            sym("xadd"),
                            sym("i64"),
                            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_act"], [sym("shl"), sym("b"), 3]]],
                            0,
                            1
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("mslot"),
                                    sym("i64"),
                                    [sym("call"), "rt_acr_mag_slot", [sym("+"), 127792, [sym("shl"), sym("b"), 4]]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("mslot"), 0],
                                [
                                    sym("let"),
                                    [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("hd"), 0],
                                        [
                                            sym("progn"),
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("mslot")],
                                                0,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("mslot")],
                                                8,
                                                [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8], 1]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, 0],
                                            [
                                                sym("xadd"),
                                                sym("i64"),
                                                [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]],
                                                0,
                                                [sym("-"), 0, sym("sz")]
                                            ],
                                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_hits"]], 0, 1],
                                            [sym("ret"), sym("hd")]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_old_pool_lock"]],
                                [
                                    sym("fp"),
                                    sym("i64"),
                                    [sym("+"), [sym("sym-addr"), "acr_old_pool_free"], [sym("shl"), sym("b"), 3]]
                                ],
                                [
                                    sym("cp"),
                                    sym("i64"),
                                    [sym("+"), [sym("sym-addr"), "acr_old_pool_cnt"], [sym("shl"), sym("b"), 3]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0], 0],
                                [
                                    sym("progn"),
                                    [
                                        sym("if"),
                                        [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                        [sym("call-void"), "rt_spin_lock", sym("lk")]
                                    ],
                                    [
                                        sym("let"),
                                        [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("hd"), 0],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("fp")],
                                                    0,
                                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0]
                                                ],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), sym("cp")],
                                                    0,
                                                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0], 1]
                                                ],
                                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0],
                                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0, 0],
                                                [
                                                    sym("xadd"),
                                                    sym("i64"),
                                                    [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]],
                                                    0,
                                                    [sym("-"), 0, sym("sz")]
                                                ],
                                                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_hits"]], 0, 1],
                                                [sym("ret"), sym("hd")]
                                            ]
                                        ]
                                    ],
                                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0]
                                ]
                            ]
                        ],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_misses"]], 0, 1]
                    ]
                ],
                [sym("ret"), [sym("sys"), sym("mmap"), 0, sym("sz"), 3, 34, -1, 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_old_dn_zero",
            [[sym("p"), sym("i64")], [sym("pg"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("impl"),
                [sym("apple"), [sym("ret"), 0]],
                [
                    sym("portable"),
                    [
                        sym("let*"),
                        [
                            [sym("st"), sym("i64"), [sym("sym-addr"), "acr_old_pool_dnz"]],
                            [sym("v"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("st")], 0]]
                        ],
                        [sym("if"), [sym("!="), sym("v"), 0], [sym("ret"), [sym("if"), [sym("=="), sym("v"), 1], 1, 0]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, -1],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("rc"),
                                    sym("i64"),
                                    [sym("call"), "rt_acr_madvise_inward", sym("p"), [sym("+"), sym("p"), sym("pg")]]
                                ],
                                [
                                    sym("ok"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [
                                            sym("and"),
                                            [sym("=="), sym("rc"), 0],
                                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0], 0]
                                        ],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("=="), sym("ok"), 0],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0, 0]
                            ],
                            [
                                sym("store-rel"),
                                sym("i64"),
                                [sym("i64->ptr"), sym("st")],
                                0,
                                [sym("if"), [sym("=="), sym("ok"), 0], 2, 1]
                            ],
                            [sym("ret"), sym("ok")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_old_zero",
            [[sym("p"), sym("i64")], [sym("sz"), sym("i64")], [sym("zlen"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("pg"), sym("i64"), [sym("call"), "rt_acr_pagesz"]]],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [
                            sym("u>"),
                            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]], 0],
                            [sym("call"), "rt_acr_old_warm_cap"]
                        ],
                        [sym(">="), sym("pg"), 4096],
                        [sym("u<"), sym("pg"), sym("zlen")],
                        [sym("=="), [sym("and"), sym("p"), [sym("-"), sym("pg"), 1]], 0],
                        [sym("=="), [sym("and"), sym("sz"), [sym("-"), sym("pg"), 1]], 0],
                        [sym("!="), [sym("call"), "rt_acr_old_dn_zero", [sym("+"), sym("p"), sym("pg")], sym("pg")], 0]
                    ],
                    [
                        sym("progn"),
                        [sym("memset"), [sym("i64->ptr"), sym("p")], [sym("trunc"), sym("i8"), 0], sym("pg")],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [
                                    sym("call"),
                                    "rt_acr_madvise_inward",
                                    [sym("+"), sym("p"), sym("pg")],
                                    [
                                        sym("+"),
                                        sym("p"),
                                        [sym("and"), [sym("+"), sym("zlen"), [sym("-"), sym("pg"), 1]], [sym("-"), 0, sym("pg")]]
                                    ]
                                ],
                                0
                            ],
                            [
                                sym("memset"),
                                [sym("i64->ptr"), [sym("+"), sym("p"), sym("pg")]],
                                [sym("trunc"), sym("i8"), 0],
                                [sym("-"), sym("zlen"), sym("pg")]
                            ]
                        ]
                    ],
                    [sym("memset"), [sym("i64->ptr"), sym("p")], [sym("trunc"), sym("i8"), 0], sym("zlen")]
                ],
                [sym("ret")]
            ]
        ],
        [
            sym("routine"),
            "rt_acr_old_free",
            [[sym("p"), sym("i64")], [sym("sz"), sym("i64")], [sym("used"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("or"), [sym("=="), sym("p"), 0], [sym("<="), sym("sz"), 0]], [sym("ret")]],
            [
                sym("if"),
                [sym("=="), sym("sz"), [sym("call"), "rt_acr_cap_pgz"]],
                [sym("tailcall"), "rt_acr_cap_release", sym("p"), sym("sz")]
            ],
            [
                sym("let*"),
                [
                    [sym("b"), sym("i64"), [sym("call"), "rt_acr_old_bucket", sym("sz")]],
                    [
                        sym("cap"),
                        sym("i64"),
                        [sym("if"), [sym(">="), sym("b"), 0], [sym("call"), "rt_acr_old_pool_cap"], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("b"), 0], [sym(">"), sym("cap"), 0]],
                    [
                        sym("if"),
                        [sym("!="), [sym("call"), "rt_acr_old_pool_reserve", sym("sz"), sym("cap")], 0],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("zlen0"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("<"), sym("used"), 0], [sym("u>"), sym("used"), sym("sz")]],
                                        sym("sz"),
                                        [sym("and"), [sym("+"), sym("used"), 7], -8]
                                    ]
                                ],
                                [
                                    sym("zlen"),
                                    sym("i64"),
                                    [sym("if"), [sym("u>"), sym("zlen0"), sym("sz")], sym("sz"), sym("zlen0")]
                                ],
                                [
                                    sym("mslot"),
                                    sym("i64"),
                                    [sym("call"), "rt_acr_mag_slot", [sym("+"), 127792, [sym("shl"), sym("b"), 4]]]
                                ],
                                [sym("wcap"), sym("i64"), [sym("if"), [sym(">"), sym("b"), 3], 1, [sym("shr"), 8, sym("b")]]]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("mslot"), 0],
                                [
                                    sym("let"),
                                    [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8]]],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("cnt"), sym("wcap")],
                                        [
                                            sym("progn"),
                                            [
                                                sym("if"),
                                                [sym(">"), sym("zlen"), 0],
                                                [sym("memset"), [sym("i64->ptr"), sym("p")], [sym("trunc"), sym("i8"), 0], sym("zlen")]
                                            ],
                                            [
                                                sym("store"),
                                                sym("i64"),
                                                [sym("i64->ptr"), sym("p")],
                                                0,
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0]
                                            ],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0, sym("p")],
                                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8, [sym("+"), sym("cnt"), 1]],
                                            [sym("ret")]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">"), sym("zlen"), 0],
                                [sym("call-void"), "rt_acr_old_zero", sym("p"), sym("sz"), sym("zlen")]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_old_pool_lock"]],
                                    [
                                        sym("fp"),
                                        sym("i64"),
                                        [sym("+"), [sym("sym-addr"), "acr_old_pool_free"], [sym("shl"), sym("b"), 3]]
                                    ],
                                    [
                                        sym("cp"),
                                        sym("i64"),
                                        [sym("+"), [sym("sym-addr"), "acr_old_pool_cnt"], [sym("shl"), sym("b"), 3]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 1], 0],
                                    [sym("call-void"), "rt_spin_lock", sym("lk")]
                                ],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("p")],
                                    0,
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0]
                                ],
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0, sym("p")],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    [sym("i64->ptr"), sym("cp")],
                                    0,
                                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0], 1]
                                ],
                                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0, 0]
                            ],
                            [
                                sym("if"),
                                [
                                    sym("u>"),
                                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]], 0],
                                    [sym("call"), "rt_acr_old_warm_cap"]
                                ],
                                [sym("call-void"), "rt_acr_old_pool_trim_idle", 0, 0, 0, -1]
                            ],
                            [sym("ret")]
                        ]
                    ]
                ]
            ],
            [sym("sys-void"), sym("munmap"), sym("p"), sym("sz")],
            [sym("ret")]
        ]
    ]

# Return Alien-S v2 routines for env config parsing, the refcounted descriptor pool,
# 65536-bucket actor hash table, runqueue helpers, and lazy main actor setup.
def xa_acr_rt_core_routines():
    return [*xa_acr_rt_core_env_and_tc_cleanup(), *xa_acr_rt_core_slab_alloc(), *xa_acr_rt_core_slab_release(), *xa_acr_rt_core_slab_idle(), *xa_acr_rt_core_tc_pool_get(), *xa_acr_rt_core_tc_pool_state(), *xa_acr_rt_core_cap_pool(), *xa_acr_rt_core_cap_copy(), *xa_acr_rt_core_old_pool_sizing(), *xa_acr_rt_core_old_pool(), *xa_acr_rt_old_pool_maint(), *xa_acr_rt_old_pool_drain(), *xa_acr_rt_core_compact_blocks(), *xa_acr_rt_core_msg_mag(), *xa_acr_rt_core_msg_pool(), *xa_acr_rt_core_msg_pool_maint(), *xa_acr_rt_core_sparse_snapshot(), *xa_acr_rt_core_stack_image(), *xa_acr_rt_core_stack_attach(), *xa_acr_rt_core_spawn_args(), *xa_acr_rt_core_descriptors(), *xa_acr_rt_core_actor_table(), *xa_acr_rt_core_actor_table_unlink(), *xa_acr_rt_core_timer_heap(), *xa_acr_rt_core_runqueue_pop(), *xa_acr_rt_core_peer_wake(), *xa_acr_rt_core_steal(), *xa_acr_rt_core_io_wake(), *xa_acr_rt_core_io_wake_batch(), *xa_acr_rt_core_main_actor()]

